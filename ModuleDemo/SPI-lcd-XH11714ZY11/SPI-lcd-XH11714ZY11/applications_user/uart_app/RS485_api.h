#ifndef _RS485_API_H_
#define _RS485_API_H_

#include "asm/clock.h"
#include "asm/uart_dev.h"
#include "asm/cpu.h"
#include "generic/gpio.h"
#include "spinlock.h"
#include "event.h"


#define UartxEnable 1
#define UartX 0
#define UartKeyTxPIN IO_PORT_DP
#define UartKeyRxPin IO_PORT_DM

#define UartBaud 115200

#define RX_DATA_LEN 64

typedef struct
{
    uint8_t _RX_f;    // 串口接收完成标志位
    uint8_t _TX_f;    // 串口发送完成标志位
    uint32_t _OutT_C; // 串口接收超时时间

} RS485_U4_t;


void keyUartInit(void);
void uart_key_write(uint8_t *data, uint16_t len);
uint8_t getRS485_RXf(void);
uint8_t *getRS485_RXBUF(void);
void setRS485_RXf(uint8_t i);
void key_master_test(void);
void key_masterrx_test(void);
void clearRS485_RXBUF(uint16_t inidat);
#endif
