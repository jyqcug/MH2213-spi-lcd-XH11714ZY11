#include "RS485_api.h"

RS485_U4_t rs485u4_t;

// uint8_t cmdKeyTbuf[6];
uint8_t cmdKeyRbuf[RX_DATA_LEN];
static void ct_uart_key_isr_cb(void *ut_bus, u32 status);

const uart_bus_t *key_uart_bus;


const struct uart_platform_data_t u_arg = 
{
    .tx_pin = UartKeyTxPIN,
    .rx_pin = UartKeyRxPin,
    .rx_cbuf = cmdKeyRbuf,
    .rx_cbuf_size = RX_DATA_LEN,
    .frame_length = RX_DATA_LEN,
    .rx_timeout = 1, // ms,兼容波特率较,
    .isr_cbfun = ct_uart_key_isr_cb,
    .baud = UartBaud,
    .is_9bit = 0,
};
static void ct_uart_key_isr_cb(void *ut_bus, u32 status)
{
    struct sys_event e;
    /* printf("{##%d}"); */

    if (status == UT_RX || status == UT_RX_OT)
    {
        e.type = SYS_DEVICE_EVENT;
        e.arg = (void *)DEVICE_EVENT_FROM_AT_UART;
        e.u.dev.event = 0;
        e.u.dev.value = 0;
        sys_event_notify(&e);
        rs485u4_t._RX_f = 1;
    }
    if (status == UT_TX)
    {
        rs485u4_t._TX_f = 1;
    }
}


void keyUartInit(void)
{
    key_uart_bus = uart_dev_open(&u_arg);
    printf("keyUartInit\r\n");
    if (key_uart_bus != NULL)
    {
        printf("uart_dev_open() success\n");
    }
    os_task_create(key_master_test, NULL, 31, 1024 * 4, NULL, "key_master_test");
    os_task_create(key_masterrx_test, NULL, 31, 1024 * 4, NULL, "key_masterrx_test");
}

void uart_key_write(uint8_t *data, uint16_t len)
{
    key_uart_bus->write((uint8_t *)data, len);
}
uint8_t getRS485_RXf(void)
{
    return rs485u4_t._RX_f;
}

uint8_t *getRS485_RXBUF(void)
{
    return cmdKeyRbuf;
}

void clearRS485_RXBUF(uint16_t inidat)
{
    if (inidat < RX_DATA_LEN)
    {
        for (uint16_t i = 0; i < inidat; i++)
        {
            cmdKeyRbuf[i] = 0;
        }
    }
}

void setRS485_RXf(uint8_t i)
{
    rs485u4_t._RX_f = i;
}
void key_master_test(void)
{
    while(1)
    {
        #if UartxEnable
        masterRS485_RX_SEND_TEST();
        #endif
        os_time_dly(40);
    }
}

void key_masterrx_test(void)
{
    while (1)
    {
#if UartxEnable
        masterRS485_RX_TEST();
#endif
        os_time_dly(40);
    }
}