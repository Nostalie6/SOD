/* PMSIS includes. */
#include "pmsis.h"


struct pi_device uart;
uint8_t message_head = 0xFA;
uint8_t message_tail = 0xFF;
uint8_t crc_value;


void setup_pads()
{
    // pi_pad_function_set(PI_PAD_060, PI_PAD_FUNC0); // RX - CN7 Pin 1
    pi_pad_function_set(PI_PAD_061, PI_PAD_FUNC0); // TX - CN7 Pin 4
}

void open_uart()
{
    setup_pads();

    struct pi_uart_conf conf;

    /* Init & open uart. */
    pi_uart_conf_init(&conf);
    conf.enable_tx = 1;
    conf.enable_rx = 0;
    conf.baudrate_bps = 115200;
    pi_open_from_conf(&uart, &conf);
    if (pi_uart_open(&uart))
    {
        printf("Uart open failed !\n");
        pmsis_exit(-1);
    }
    printf("UART init done\n");
}

void uart_trans_data(uint8_t *uart_data, uint32_t size)
{
    /* tx */
    uint8_t checkSum = 0;
    for (size_t i = 0; i < size; i++)
        checkSum += uart_data[i];
    checkSum += message_head;
    checkSum += message_tail;
    crc_value = 256 - checkSum;

    pi_uart_write(&uart, &message_head, 1);
    pi_uart_write(&uart, uart_data, size);
    pi_uart_write(&uart, &crc_value, 1);
    pi_uart_write(&uart, &message_tail, 1);

    /* rx */
    // pi_uart_read(&uart, uart_data, size);
}