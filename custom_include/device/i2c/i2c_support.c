#include "i2c_support.h"

#include <string.h>
#include "pmsis.h"


/* I2C device */
struct pi_device i2c_device;

#define I2C_ITF (0)
#define SLAVE_Address (0x41)
#define PAD_GPIO_GD1    (PI_PAD_033) /* This GPIO is connected to GD32 */
#define PAD_GPIO_GD2    (PI_PAD_039) /* This GPIO is connected to GD32 */

#if (GAP9_INDEX == 1)
#define I2C_Enable_PAD      (PAD_GPIO_GD1) /* I2C Enable PAD */
#define I2C_Check_PAD_1     (PAD_GPIO_GD2) /* I2C Check PAD 1: check if BUS is free */
#elif (GAP9_INDEX == 2)
#define I2C_Enable_PAD      (PAD_GPIO_GD2) /* I2C Enable PAD */
#define I2C_Check_PAD_1     (PAD_GPIO_GD1) /* I2C Check PAD 1: check if BUS is free */
#endif  
/* GAP9_INDEX */

/****************************** I2C Function ******************************/

/**************** Declaration ****************/
uint8_t i2c_init(uint8_t itf, uint8_t addr);
void ready_pin_init(void);

/**************** Implement ****************/
void open_i2c(void)
{
    i2c_init(I2C_ITF, SLAVE_Address);
}

void close_i2c(void)
{
    pi_i2c_close(&i2c_device);
}

void ready_pin_init(void)
{
    /* set pad to gpio mode */
    /* This will open the gpio automatically */
    pi_pad_function_set(I2C_Enable_PAD, PI_PAD_FUNC1);
    pi_pad_function_set(I2C_Check_PAD_1, PI_PAD_FUNC1);

    /* configure gpio output */
    pi_gpio_pin_configure(I2C_Enable_PAD, PI_GPIO_OUTPUT);
    pi_gpio_pin_configure(I2C_Check_PAD_1, PI_GPIO_INPUT);

    pi_gpio_pin_write(I2C_Enable_PAD, 0);  
}

/* I2C init function
 *
 * Before opening I2C bus, you must:
 * - Set pads for the 2 lines SDA and SCL. Depend of the i2c's interface.
 * - Create an I2C configuration *pi_i2c_conf_t*:
 *      - pi_i2c_conf_init call: this will set all fields of the configuration structure with a default value.
 *        See documentation for more details.
 *      - Personalizing configuration fields.
 *      - pi_open_from_conf call to attach the configuration to the device.
 * Then, you can open the device.
 */
uint8_t i2c_init(uint8_t itf, uint8_t addr)
{
    ready_pin_init();

    if (itf == 0)
    {
        // Setting pads 42 & 43 to Alternate 0 function to enable I2C1 peripheral
        pi_pad_function_set(PI_PAD_040, PI_PAD_FUNC0);
        pi_pad_function_set(PI_PAD_041, PI_PAD_FUNC0);
    }
    else if (itf == 1)
    {
        // Setting pads 42 & 43 to Alternate 0 function to enable I2C1 peripheral
        pi_pad_function_set(PI_PAD_042, PI_PAD_FUNC0);
        pi_pad_function_set(PI_PAD_043, PI_PAD_FUNC0);
    }
    else if (itf == 3)
    {
        // Setting pads 46 & 47 to Alternate 2 function to enable I2C3 peripheral
        pi_pad_function_set(PI_PAD_046, PI_PAD_FUNC2);
        pi_pad_function_set(PI_PAD_047, PI_PAD_FUNC2);
    }
    else if (itf == 2)
    {
        printf("No implementation have been made for this interface.\n");
        printf("Please, feel free to do it or change for interface 1 or 3.\n");
        return 1;
    }
    else
    {
        printf("Wrong interface number. Please scan one of our 4 interfaces (0 to 3).\n");
        return 1;
    }

    // Creating an I2C configuration
    pi_i2c_conf_t i2c_conf;
    pi_i2c_conf_init(&i2c_conf);
    i2c_conf.itf = itf;
    i2c_conf.max_baudrate = 400000;
    pi_i2c_conf_set_slave_addr(&i2c_conf, addr << 1, 0);
    // pi_i2c_conf_set_wait_cycles(conf, 2048);

    pi_open_from_conf(&i2c_device, &i2c_conf);
    // Trying to open the device
    if (pi_i2c_open(&i2c_device))
    {
        printf("I2C open failed\n");
        pmsis_exit(-1);
    }

    return 0;
}

uint8_t i2c_write(uint8_t *buf, uint16_t size, int need_crc)  // crc：校验位
{
    uint8_t tx_size = need_crc ? (size + 3) : (size + 2);
    uint8_t *tx = (uint8_t *)pi_l2_malloc(tx_size);

    uint8_t message_head = 0xFA;
    uint8_t message_tail = 0xFF;

    /* need_crc = 0 : head buf tail */
    tx[0] = message_head;
    tx[tx_size - 1] = message_tail;
    memcpy(tx + 1, buf, size);  // 从tx的索引1开始，复制buf到tx中

    /* need_crc = 1 : head buf crc tail */
    if (need_crc)
    {
        uint8_t checkSum = 0;
        for (size_t i = 0; i < size; i++)
            checkSum += buf[i];
        checkSum += message_head;
        checkSum += message_tail;
        uint8_t crc_value = 256 - checkSum;
        tx[tx_size - 2] = crc_value;
    }

    /* Here we write 'buf' to the bus.
     * The transfert starts with a START bit and end with a END bit due to the options given.
     * See documentation for more details.
     */
    int32_t res;
    uint32_t status_1 = 0;
    while (1)
    {   
        /* Check status of other Pads on BUS */
        pi_gpio_pin_read(I2C_Check_PAD_1, &status_1);
        // printf("status_1=%d\n", status_1);

        /* i2c write data */
        if (status_1 == 0)   
        {
            pi_gpio_pin_write(I2C_Enable_PAD, 1);
            res = pi_i2c_write(&i2c_device, tx, tx_size, PI_I2C_XFER_START | PI_I2C_XFER_STOP);
            pi_time_wait_us(1000);
            pi_gpio_pin_write(I2C_Enable_PAD, 0);
            break;
        }
    }

    pi_l2_free(tx, tx_size);

    // Checking the returned value to see if the transfert went well
    if (res == PI_OK)
    {
        /* We received an ACK (OK) */
        return 1;
    }
    /* We received a NACK (ERROR) */
    return 0;
}

uint8_t i2c_read(uint8_t *buf, uint16_t size)
{
    /* Here we write 'buf' to the bus.
     * The transfert starts with a START bit and end with a END bit due to the options given.
     * See documentation for more details.
     */
    int32_t res = pi_i2c_read(&i2c_device, buf, size, PI_I2C_XFER_START | PI_I2C_XFER_STOP);

    // Checking the returned value to see if the transfert went well
    if (res == PI_OK)
    {
        /* We received an ACK (OK) */
        return 1;
    }
    /* We received a NACK (ERROR) */
    return 0;
}