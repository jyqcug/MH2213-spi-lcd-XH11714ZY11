#include "user_dmx512.h"



 u8 dmx_data[DMX_MAX_CHANNELS + 1]; // 存储通道数据的数组，索引0预留，通道1对应索引1，更直观。
 u8  dmx_current_channel ;// 数据接收完成标志位
 u8  dmx_received_flag ;// 当前接收到的通道计数器
// extern RCC_ClocksTypeDef clocks;
void userDmx512UartInit(void)
{
  // GPIO TXD3=PB10;RXD=PB11 端口设置
  GPIO_InitTypeDef GPIO_InitStructure;
  USART_InitTypeDef USART_InitStruct;
  NVIC_InitTypeDef NVIC_InitStructure;
  // USART_ClockInitTypeDef USART_ClockInitStruct;
  /* USART_ClockInitStruct members default value */
  // USART_ClockInitStruct->USART_Clock = USART_Clock_Disable;
  // USART_ClockInitStruct->USART_CPOL = USART_CPOL_Low;
  // USART_ClockInitStruct->USART_CPHA = USART_CPHA_1Edge;
  // USART_ClockInitStruct->USART_LastBit = USART_LastBit_Enable;
  // USART_ClockInit(USART_TypeDef* USARTx, USART_ClockInitTypeDef* USART_ClockInitStruct);

  //===使能时钟
  RCC_APB2PeriphClockCmd(RCC_APB1Periph_USART3 | RCC_APB2Periph_GPIOB, ENABLE);

  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
  GPIO_Init(GPIOB, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11; // RXD
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
  GPIO_Init(GPIOB, &GPIO_InitStructure);

  /* USART_InitStruct members default value */
  USART_InitStruct.USART_BaudRate = 250000;
  USART_InitStruct.USART_WordLength = USART_WordLength_8b;
  USART_InitStruct.USART_StopBits = USART_StopBits_2;
  USART_InitStruct.USART_Parity = USART_Parity_No;
  USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_CR1_RXNEIE | USART_CR1_IDLEIE; // |  |USART_CR1_RXNEIE;// 接收使能 空闲中断 接收中断
                                                                                      // USART_InitStruct->USART_HardwareFlowControl = USART_HardwareFlowControl_None;
  USART_Init(USART3, &USART_InitStruct);

  // USART_ITConfig(USART3,USART_CR1_RXNEIE,ENABLE ); //使能指定的TIM3中断,允许更新中断

  // 中断优先级NVIC设置
  NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;         // TIM2_IRQn;//TIM1_UP_TIM10_IRQn;  //TIM3中断
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0; // 先占优先级0级
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;        // 从优先级3级
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;           // IRQ通道被使能
  NVIC_Init(&NVIC_InitStructure);                           // 初始化NVIC寄存器
  USART_Cmd(USART3, ENABLE);

  // 4. 初始状态：等待Break，暂不启动接收
  dmx_current_channel = 0;
  dmx_received_flag = 0;
}

void USART3_IRQHandler(void)
{
  u8 received_byte;
  if ((USART3->SR) & USART_IT_IDLE) // 清除空闲中断
  {
    USART3->SR &= (~USART_IT_IDLE);
    // 当检测到空闲状态，意味着一帧DMX数据结束
    // 设置接收完成标志，主循环可以处理dmx_data数组了
    dmx_received_flag = 1;
    // 准备接收下一组dmx数据
    dmx_current_channel = 0;
  }
  // if(USART_GetITStatus(USART3,USART_IT_RXNE)!=RESET)
  if ((USART3->SR) & USART_FLAG_RXNE)
  {
    received_byte = USART3->DR; // 读取接收到的数据

    // 状态机：判断当前接收阶段
    if (dmx_current_channel == 0)
    {
      // 阶段一：等待起始码
      if (received_byte == DMX_STARTCODE)
      {
        // 收到正确的起始码，开始接收通道数据
        dmx_current_channel = 1;
      }
      // 如果收到其他值，则忽略，继续等待起始码0x00
    }
    else
    {
      // 阶段二：接收通道数据
      if (dmx_current_channel <= DMX_MAX_CHANNELS)
      {
        // 将数据存入数组，索引与通道号对应
        dmx_data[dmx_current_channel] = received_byte;
        dmx_current_channel++;
      }
      else
      {
        // 通道数超过512，忽略多余数据
        // 可以做错误处理
      }
    }
  }
}
