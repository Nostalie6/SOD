#include "sd_card.h"


//记录卡的类型
uint8_t  SD_Type = SD_TYPE_NOT_SD;	//存储卡的类型
SD_CardInfo SDCardInfo;	//用于存储卡的信息

// Spi Master configuration
#define SPI_MASTER_BAUDRATE             250000
#define SPI_MASTER_WORDSIZE             PI_SPI_WORDSIZE_8
#define SPI_MASTER_ENDIANESS            1
#define SPI_MASTER_POLARITY             PI_SPI_POLARITY_0
#define SPI_MASTER_PHASE                PI_SPI_PHASE_0
// #define SPI_MASTER_CS                   1           // CS1 (GPIO67) // on the EVK CS0 has conflicts so use CS1
#define SPI_MASTER_CS                   0           // CSO (GPIO34)
#define SPI_MASTER_ITF                  2                                   // SPI1 peripheral is set as master
#define SPI_MASTER_DUMMY_CYCLE          0
#define SPI_MASTER_DUMMY_CYCLE_MODE     PI_SPI_DUMMY_CLK_CYCLE_BEFORE_CS

// Spi Master pad configuration
#define SPI_MASTER_PAD_SCK              PI_PAD_056  // Ball B2          > CN2 connector, pin 5
#define SPI_MASTER_PAD_CS0              PI_PAD_057  // Ball E4          > CN2 connector, pin 4
#define SPI_MASTER_PAD_SDO              PI_PAD_059  // Ball A1  (MOSI)  > CN2 connector, pin 1
#define SPI_MASTER_PAD_SDI              PI_PAD_058  // Ball E3  (MISO)  > CN3 connector, pin 5
#define SPI_MASTER_PAD_FUNC             PI_PAD_FUNC2
#define SPI_MASTER_IS_SLAVE             0

#define SPI_NO_OPTION                   0 // No option applied for SPI transfer

#define SD_DUMMY_BYTE   0xFF

pi_device_t spi_master;
static uint8_t debug = 0;

PI_L2 unsigned char  *spi_master_rx_buf;
PI_L2 unsigned char  *spi_master_tx_buf;

// GPIO Initialization ****************************************************************************
static void spi_master_pad_init()
{
    pi_pad_function_set(SPI_MASTER_PAD_SCK, SPI_MASTER_PAD_FUNC);
    pi_pad_function_set(SPI_MASTER_PAD_SDO, SPI_MASTER_PAD_FUNC);
    pi_pad_function_set(SPI_MASTER_PAD_SDI, SPI_MASTER_PAD_FUNC);
    pi_pad_function_set(SPI_MASTER_PAD_CS0, SPI_MASTER_PAD_FUNC);
}

// SPI Initialization *****************************************************************************
static void spi_master_init(pi_device_t* spi_master, struct pi_spi_conf* spi_master_conf, int baudtate)
{
    pi_assert(spi_master);
    pi_assert(spi_master_conf);

    pi_spi_conf_init(spi_master_conf);
    spi_master_conf->wordsize = SPI_MASTER_WORDSIZE;
    spi_master_conf->big_endian = SPI_MASTER_ENDIANESS;
    spi_master_conf->max_baudrate = baudtate;
    spi_master_conf->polarity = SPI_MASTER_POLARITY;
    spi_master_conf->phase = SPI_MASTER_PHASE;
    spi_master_conf->itf = SPI_MASTER_ITF;
    spi_master_conf->cs = SPI_MASTER_CS;
    spi_master_conf->dummy_clk_cycle = SPI_MASTER_DUMMY_CYCLE;
    spi_master_conf->dummy_clk_cycle_mode = SPI_MASTER_DUMMY_CYCLE_MODE;
    spi_master_conf->is_slave = SPI_MASTER_IS_SLAVE;
    pi_open_from_conf(spi_master, spi_master_conf);

    // printf("INFO: Dummy clock cycle number : %d\n", spi_master_conf->dummy_clk_cycle);
    // printf("INFO: Dummy clock cycle mode   : %d\n", spi_master_conf->dummy_clk_cycle_mode);
}

/**
 * @brief   Slave SPI callback on receiving data.
 *          The context is a notification that block the execution
 *          of the test until the SPI slave receive step is over.
 * @param context End notification.
 */
static void master_callback(void* context)
{
    if(debug) printf("INFO: Master SPI RX & TX is finished\n");
}

struct pi_spi_conf spi_master_conf;

void spi_init(void)
{
    pi_freq_set(PI_FREQ_DOMAIN_PERIPH, 50*1000*1000); 

    // Initialize Gap9 EVK GPIOs
    spi_master_pad_init();

    spi_master_init(&spi_master, &spi_master_conf, 250000);

    if (pi_spi_open(&spi_master))
    {
        printf("ERROR: Failed to open SPI peripheral\n");
    }       
    printf("SPI init done\n");

    pi_pad_function_set(SPI_MASTER_PAD_CS0, PI_PAD_FUNC1);
    pi_gpio_pin_configure(SPI_MASTER_PAD_CS0, PI_GPIO_OUTPUT);
    pi_gpio_pin_write(SPI_MASTER_PAD_CS0, 1);   

    pi_freq_set(PI_FREQ_DOMAIN_PERIPH, 370*1000*1000);  
}

void spi_reinit(void)
{
    spi_master_init(&spi_master, &spi_master_conf, 10000000);

    if (pi_spi_open(&spi_master))
    {
        printf("ERROR: Failed to open SPI peripheral\n");
    }         
}

uint8_t SD_WriteByte(uint8_t Data)
{
    pi_evt_t master_task;

    uint8_t txData, rxData;

    txData = Data;

    pi_spi_transfer(&spi_master, &txData, &rxData, 8,  SPI_NO_OPTION);

    return rxData;
}

uint8_t SD_ReadByte(void)
{
    pi_evt_t master_task;

    uint8_t txData, rxData;

    txData = SD_DUMMY_BYTE;

    pi_spi_transfer(&spi_master, &txData, &rxData, 8,  SPI_NO_OPTION);
 
    return rxData;
}

void SD_WriteData(uint8_t *txData, uint16_t dataLength)
{
    pi_evt_t master_task;

    uint8_t *rxData = pi_l2_malloc(dataLength);

    pi_spi_transfer(&spi_master, txData, rxData, dataLength * 8,  SPI_NO_OPTION);

    pi_l2_free(rxData, dataLength);
}

void SD_ReadData(uint8_t *rxData, uint16_t dataLength)
{
    pi_evt_t master_task;

    pi_spi_receive(&spi_master, rxData, dataLength * 8,  SPI_NO_OPTION);
}

uint8_t SD_ReadOneByte(void)
{
    pi_evt_t master_task;

    uint8_t rxData[2];

    pi_spi_receive(&spi_master, rxData, 16,  SPI_NO_OPTION);

    return rxData[1];
}

/**
  * @brief  Initializes the SD/SD communication.
  * @param  None
  * @retval The SD Response: 
  *         - SD_RESPONSE_FAILURE: Sequence failed
  *         - SD_RESPONSE_NO_ERROR: Sequence succeed
  */
// uint8_t dummyData[10];
SD_Error SD_Init(void)
{
    uint32_t i = 0;
    uint8_t dummyData[10];

    /*!< SD chip select high */
    SD_CS_HIGH();

    /*!< Send dummy byte 0xFF, 10 times with CS high */
    /*!< Rise CS and MOSI for 80 clocks cycles */
    for (i = 0; i <= 9; i++)
    {
        /*!< Send dummy byte 0xFF */
        dummyData[i] = SD_DUMMY_BYTE;
        SD_WriteData(&dummyData[i], 1);
    } 

    //获取卡的类型,最多尝试10次
    i=0;
    do
    {		
        /*------------Put SD in SPI mode--------------*/
        /*!< SD initialized and set to SPI mode properly */
        SD_GoIdleState();

        /*Get card type*/
        SD_GetCardType();
        
    }while(SD_Type == SD_TYPE_NOT_SD && i++ >10);

    //不支持的卡
    if(SD_Type == SD_TYPE_NOT_SD)
        return SD_RESPONSE_FAILURE;
            
    return SD_GetCardInfo(&SDCardInfo);	
}

/**
 * @brief  Detect if SD card is correctly plugged in the memory slot.
 * @param  None
 * @retval Return if SD is detected or not
 */
uint8_t SD_Detect(void)
{
    __IO uint8_t status = SD_PRESENT;

  /*!< Check GPIO to detect SD */
//  if (GPIO_ReadInputData(SD_DETECT_GPIO_PORT) & SD_DETECT_PIN)
//  {
//    status = SD_NOT_PRESENT;
//  }
    return status;
}

/**
  * @brief  Returns information about specific card.
  * @param  cardinfo: pointer to a SD_CardInfo structure that contains all SD 
  *         card information.
  * @retval The SD Response:
  *         - SD_RESPONSE_FAILURE: Sequence failed
  *         - SD_RESPONSE_NO_ERROR: Sequence succeed
  */
SD_Error SD_GetCardInfo(SD_CardInfo *cardinfo)
{
    SD_Error status = SD_RESPONSE_FAILURE;

    status = SD_GetCSDRegister(&(cardinfo->SD_csd));
    status = SD_GetCIDRegister(&(cardinfo->SD_cid));

    if ((SD_Type == SD_TYPE_V1) || (SD_Type == SD_TYPE_V2))
    {
        cardinfo->CardCapacity = (cardinfo->SD_csd.DeviceSize + 1) ;
        cardinfo->CardCapacity *= (1 << (cardinfo->SD_csd.DeviceSizeMul + 2));
        cardinfo->CardBlockSize = 1 << (cardinfo->SD_csd.RdBlockLen);
        cardinfo->CardCapacity *= cardinfo->CardBlockSize;
    }
    else if (SD_Type == SD_TYPE_V2HC)
    {
        cardinfo->CardCapacity = (uint64_t)(cardinfo->SD_csd.DeviceSize + 1) * 512 * 1024;
        cardinfo->CardBlockSize = 512;    
    }	

    /*!< Returns the reponse */
    return status;
}

/**
  * @brief  Reads a block of data from the SD.
  * @param  pBuffer: pointer to the buffer that receives the data read from the 
  *                  SD.
  * @param  ReadAddr: SD's internal address to read from.
  * @param  BlockSize: the SD card Data block size.
  * @retval The SD Response:
  *         - SD_RESPONSE_FAILURE: Sequence failed
  *         - SD_RESPONSE_NO_ERROR: Sequence succeed
  */
SD_Error SD_ReadBlock(uint8_t* pBuffer, uint64_t ReadAddr, uint16_t BlockSize)
{
    uint32_t i = 0;
    SD_Error rvalue = SD_RESPONSE_FAILURE;

    //SDHC卡块大小固定为512，且读命令中的地址的单位是sector
    if (SD_Type == SD_TYPE_V2HC)
    {
        BlockSize = 512;
        ReadAddr /= 512;
    }

    /*!< SD chip select low */
    SD_CS_LOW();

    /*!< Send CMD17 (SD_CMD_READ_SINGLE_BLOCK) to read one block */
    SD_SendCmd(SD_CMD_READ_SINGLE_BLOCK, ReadAddr, 0xFF);

    /*!< Check if the SD acknowledged the read block command: R1 response (0x00: no errors) */
    if (!SD_GetResponse(SD_RESPONSE_NO_ERROR))
    {
        /*!< Now look for the data token to signify the start of the data */
        if (!SD_GetResponse(SD_START_DATA_SINGLE_BLOCK_READ))
        {
            /*!< Read the SD block data : read NumByteToRead data */
            for (i = 0; i < BlockSize; i++)
            {
                /*!< Save the received data */
                *pBuffer = SD_ReadByte();
                
                /*!< Point to the next location where the byte read will be saved */
                pBuffer++;
            }
            /*!< Get CRC bytes (not really needed by us, but required by SD) */
            SD_ReadByte();
            SD_ReadByte();
            /*!< Set response value to success */
            rvalue = SD_RESPONSE_NO_ERROR;
        }
    }
    /*!< SD chip select high */
    SD_CS_HIGH();

    /*!< Send dummy byte: 8 Clock pulses of delay */
    SD_WriteByte(SD_DUMMY_BYTE);

    /*!< Returns the reponse */
    return rvalue;
}

/**
  * @brief  Reads multiple block of data from the SD.
  * @param  pBuffer: pointer to the buffer that receives the data read from the 
  *                  SD.
  * @param  ReadAddr: SD's internal address to read from.
  * @param  BlockSize: the SD card Data block size.
  * @param  NumberOfBlocks: number of blocks to be read.
  * @retval The SD Response:
  *         - SD_RESPONSE_FAILURE: Sequence failed
  *         - SD_RESPONSE_NO_ERROR: Sequence succeed
  */
SD_Error SD_ReadMultiBlocks(uint8_t* pBuffer, uint64_t ReadAddr, uint16_t BlockSize, uint32_t NumberOfBlocks)
{
    uint32_t i = 0, Offset = 0;
    SD_Error rvalue = SD_RESPONSE_FAILURE;

    //SDHC卡块大小固定为512，且读命令中的地址的单位是sector
    if (SD_Type == SD_TYPE_V2HC)
    {
        BlockSize = 512;
        // ReadAddr /= 512;
    }

    /*!< SD chip select low */
    SD_CS_LOW();
    /*!< Data transfer */
    while (NumberOfBlocks--)
    {
        /*!< Send CMD17 (SD_CMD_READ_SINGLE_BLOCK) to read one block */
        SD_SendCmd (SD_CMD_READ_SINGLE_BLOCK, ReadAddr+Offset/512, 0xFF);
        /*!< Check if the SD acknowledged the read block command: R1 response (0x00: no errors) */
        if (SD_GetResponse(SD_RESPONSE_NO_ERROR))
        {
            printf("read no Response\n");
            return  SD_RESPONSE_FAILURE;
        }
        /*!< Now look for the data token to signify the start of the data */
        if (!SD_GetResponse(SD_START_DATA_SINGLE_BLOCK_READ))
        {
            /*!< Read the SD block data : read NumByteToRead data */
            for (i = 0; i < BlockSize; i++)
            {
                /*!< Read the pointed data */
                *pBuffer = SD_ReadByte();
                /*!< Point to the next location where the byte read will be saved */
                pBuffer++;
            }
            // SD_ReadData(pBuffer, BlockSize);
            /*!< Set next read address*/
            Offset += 512;
            /*!< get CRC bytes (not really needed by us, but required by SD) */
            SD_ReadByte();
            SD_ReadByte();
            /*!< Set response value to success */
            rvalue = SD_RESPONSE_NO_ERROR;
        }
        else
        {
            /*!< Set response value to failure */
            rvalue = SD_RESPONSE_FAILURE;
        }

        /* 添加 Send dummy byte 防止读操作失败 */
        SD_WriteByte(SD_DUMMY_BYTE);
    }
    /*!< SD chip select high */
    SD_CS_HIGH();
    /*!< Send dummy byte: 8 Clock pulses of delay */
    SD_WriteByte(SD_DUMMY_BYTE);
    /*!< Returns the reponse */
    return rvalue;
}

/**
  * @brief  Writes a block on the SD
  * @param  pBuffer: pointer to the buffer containing the data to be written on 
  *                  the SD.
  * @param  WriteAddr: address to write on.
  * @param  BlockSize: the SD card Data block size.
  * @retval The SD Response: 
  *         - SD_RESPONSE_FAILURE: Sequence failed
  *         - SD_RESPONSE_NO_ERROR: Sequence succeed
  */
SD_Error SD_WriteBlock(uint8_t* pBuffer, uint64_t WriteAddr, uint16_t BlockSize)
{
    uint32_t i = 0;
    SD_Error rvalue = SD_RESPONSE_FAILURE;

    //SDHC卡块大小固定为512，且写命令中的地址的单位是sector
    if (SD_Type == SD_TYPE_V2HC)
    {
        BlockSize = 512;
        WriteAddr /= 512;
    }

    /*!< SD chip select low */
    SD_CS_LOW();

    /*!< Send CMD24 (SD_CMD_WRITE_SINGLE_BLOCK) to write multiple block */
    SD_SendCmd(SD_CMD_WRITE_SINGLE_BLOCK, WriteAddr, 0xFF);

    /*!< Check if the SD acknowledged the write block command: R1 response (0x00: no errors) */
    if (!SD_GetResponse(SD_RESPONSE_NO_ERROR))
    {
        /*!< Send a dummy byte */
        SD_WriteByte(SD_DUMMY_BYTE);

        /*!< Send the data token to signify the start of the data */
        SD_WriteByte(0xFE);

        /*!< Write the block data to SD : write count data by block */
        for (i = 0; i < BlockSize; i++)
        {
            /*!< Send the pointed byte */
            SD_WriteByte(*pBuffer);
            /*!< Point to the next location where the byte read will be saved */
            pBuffer++;
        }
        /*!< Put CRC bytes (not really needed by us, but required by SD) */
        SD_ReadByte();
        SD_ReadByte();

        /*!< Read data response */
        if (SD_GetDataResponse() == SD_DATA_OK)
        {
            rvalue = SD_RESPONSE_NO_ERROR;
        }
    }
    /*!< SD chip select high */
    SD_CS_HIGH();
    /*!< Send dummy byte: 8 Clock pulses of delay */
    SD_WriteByte(SD_DUMMY_BYTE);

    /*!< Returns the reponse */
    return rvalue;
}

/**
  * @brief  Writes many blocks on the SD
  * @param  pBuffer: pointer to the buffer containing the data to be written on 
  *                  the SD.
  * @param  WriteAddr: address to write on.
  * @param  BlockSize: the SD card Data block size.
  * @param  NumberOfBlocks: number of blocks to be written.
  * @retval The SD Response: 
  *         - SD_RESPONSE_FAILURE: Sequence failed
  *         - SD_RESPONSE_NO_ERROR: Sequence succeed
  */
SD_Error SD_WriteMultiBlocks(uint8_t* pBuffer, uint64_t WriteAddr, uint16_t BlockSize, uint32_t NumberOfBlocks)
{
    uint32_t i = 0, Offset = 0;
    SD_Error rvalue = SD_RESPONSE_FAILURE;

    //SDHC卡块大小固定为512，且写命令中的地址的单位是sector
    if (SD_Type == SD_TYPE_V2HC)
    {
        BlockSize = 512;
        // WriteAddr /= 512;
    }

    /*!< SD chip select low */
    SD_CS_LOW();
    /*!< Data transfer */
    while (NumberOfBlocks--)
    {
        /*!< Send CMD24 (SD_CMD_WRITE_SINGLE_BLOCK) to write blocks */
        SD_SendCmd(SD_CMD_WRITE_SINGLE_BLOCK, WriteAddr+Offset/512, 0xFF);
        /*!< Check if the SD acknowledged the write block command: R1 response (0x00: no errors) */
        if (SD_GetResponse(SD_RESPONSE_NO_ERROR))
        {
            printf("write No Response\n");
            return SD_RESPONSE_FAILURE;
        }

        /*!< Send dummy byte */
        SD_WriteByte(SD_DUMMY_BYTE);
        /*!< Send the data token to signify the start of the data */
        SD_WriteByte(SD_START_DATA_SINGLE_BLOCK_WRITE);
        /*!< Write the block data to SD : write count data by block */
        for (i = 0; i < BlockSize; i++)
        {
            /*!< Send the pointed byte */
            SD_WriteByte(*pBuffer);
            /*!< Point to the next location where the byte read will be saved */
            pBuffer++;
        }
        // SD_WriteData(pBuffer, BlockSize);
        /*!< Set next write address */
        Offset += 512;
        /*!< Put CRC bytes (not really needed by us, but required by SD) */
        SD_ReadByte();
        SD_ReadByte();
        /*!< Read data response */
        if (SD_GetDataResponse() == SD_DATA_OK)
        {
            /*!< Set response value to success */
            rvalue = SD_RESPONSE_NO_ERROR;
        }
        else
        {
            /*!< Set response value to failure */
            rvalue = SD_RESPONSE_FAILURE;
        }
    }
    /*!< SD chip select high */
    SD_CS_HIGH();
    /*!< Send dummy byte: 8 Clock pulses of delay */
    SD_WriteByte(SD_DUMMY_BYTE);
    /*!< Returns the reponse */
    return rvalue;
}

/**
  * @brief  Read the CSD card register.
  *         Reading the contents of the CSD register in SPI mode is a simple 
  *         read-block transaction.
  * @param  SD_csd: pointer on an SCD register structure
  * @retval The SD Response: 
  *         - SD_RESPONSE_FAILURE: Sequence failed
  *         - SD_RESPONSE_NO_ERROR: Sequence succeed
  */
SD_Error SD_GetCSDRegister(SD_CSD* SD_csd)
{
    uint32_t i = 0;
    SD_Error rvalue = SD_RESPONSE_FAILURE;
    uint8_t CSD_Tab[16];

    /*!< SD chip select low */
    SD_CS_LOW();
    /*!< Send CMD9 (CSD register) or CMD10(CSD register) */
    SD_SendCmd(SD_CMD_SEND_CSD, 0, 0xFF);
    /*!< Wait for response in the R1 format (0x00 is no errors) */
    if (!SD_GetResponse(SD_RESPONSE_NO_ERROR))
    {
        if (!SD_GetResponse(SD_START_DATA_SINGLE_BLOCK_READ))
        {
            for (i = 0; i < 16; i++)
            {
                /*!< Store CSD register value on CSD_Tab */
                CSD_Tab[i] = SD_ReadByte();
            }
        }
        /*!< Get CRC bytes (not really needed by us, but required by SD) */
        SD_WriteByte(SD_DUMMY_BYTE);
        SD_WriteByte(SD_DUMMY_BYTE);
        /*!< Set response value to success */
        rvalue = SD_RESPONSE_NO_ERROR;
    }
    /*!< SD chip select high */
    SD_CS_HIGH();
    /*!< Send dummy byte: 8 Clock pulses of delay */
    SD_WriteByte(SD_DUMMY_BYTE);

    /*!< Byte 0 */
    SD_csd->CSDStruct = (CSD_Tab[0] & 0xC0) >> 6;
    SD_csd->SysSpecVersion = (CSD_Tab[0] & 0x3C) >> 2;
    SD_csd->Reserved1 = CSD_Tab[0] & 0x03;

    /*!< Byte 1 */
    SD_csd->TAAC = CSD_Tab[1];

    /*!< Byte 2 */
    SD_csd->NSAC = CSD_Tab[2];

    /*!< Byte 3 */
    SD_csd->MaxBusClkFrec = CSD_Tab[3];

    /*!< Byte 4 */
    SD_csd->CardComdClasses = CSD_Tab[4] << 4;

    /*!< Byte 5 */
    SD_csd->CardComdClasses |= (CSD_Tab[5] & 0xF0) >> 4;
    SD_csd->RdBlockLen = CSD_Tab[5] & 0x0F;

    /*!< Byte 6 */
    SD_csd->PartBlockRead = (CSD_Tab[6] & 0x80) >> 7;
    SD_csd->WrBlockMisalign = (CSD_Tab[6] & 0x40) >> 6;
    SD_csd->RdBlockMisalign = (CSD_Tab[6] & 0x20) >> 5;
    SD_csd->DSRImpl = (CSD_Tab[6] & 0x10) >> 4;
    SD_csd->Reserved2 = 0; /*!< Reserved */

    SD_csd->DeviceSize = (CSD_Tab[6] & 0x03) << 10;

    //V1卡与SDSC卡的信息
    if ((SD_Type == SD_TYPE_V1) || (SD_Type == SD_TYPE_V2))
    {
        /*!< Byte 7 */
        SD_csd->DeviceSize |= (CSD_Tab[7]) << 2;

        /*!< Byte 8 */
        SD_csd->DeviceSize |= (CSD_Tab[8] & 0xC0) >> 6;

        SD_csd->MaxRdCurrentVDDMin = (CSD_Tab[8] & 0x38) >> 3;
        SD_csd->MaxRdCurrentVDDMax = (CSD_Tab[8] & 0x07);

        /*!< Byte 9 */
        SD_csd->MaxWrCurrentVDDMin = (CSD_Tab[9] & 0xE0) >> 5;
        SD_csd->MaxWrCurrentVDDMax = (CSD_Tab[9] & 0x1C) >> 2;
        SD_csd->DeviceSizeMul = (CSD_Tab[9] & 0x03) << 1;
        /*!< Byte 10 */
        SD_csd->DeviceSizeMul |= (CSD_Tab[10] & 0x80) >> 7;
    }
    //SDHC卡的信息
    else if (SD_Type == SD_TYPE_V2HC)
    {
        SD_csd->DeviceSize = (CSD_Tab[7] & 0x3F) << 16;

        SD_csd->DeviceSize |= (CSD_Tab[8] << 8);

        SD_csd->DeviceSize |= (CSD_Tab[9]);		
    }
        
        
    SD_csd->EraseGrSize = (CSD_Tab[10] & 0x40) >> 6;
    SD_csd->EraseGrMul = (CSD_Tab[10] & 0x3F) << 1;

    /*!< Byte 11 */
    SD_csd->EraseGrMul |= (CSD_Tab[11] & 0x80) >> 7;
    SD_csd->WrProtectGrSize = (CSD_Tab[11] & 0x7F);

    /*!< Byte 12 */
    SD_csd->WrProtectGrEnable = (CSD_Tab[12] & 0x80) >> 7;
    SD_csd->ManDeflECC = (CSD_Tab[12] & 0x60) >> 5;
    SD_csd->WrSpeedFact = (CSD_Tab[12] & 0x1C) >> 2;
    SD_csd->MaxWrBlockLen = (CSD_Tab[12] & 0x03) << 2;

    /*!< Byte 13 */
    SD_csd->MaxWrBlockLen |= (CSD_Tab[13] & 0xC0) >> 6;
    SD_csd->WriteBlockPaPartial = (CSD_Tab[13] & 0x20) >> 5;
    SD_csd->Reserved3 = 0;
    SD_csd->ContentProtectAppli = (CSD_Tab[13] & 0x01);

    /*!< Byte 14 */
    SD_csd->FileFormatGrouop = (CSD_Tab[14] & 0x80) >> 7;
    SD_csd->CopyFlag = (CSD_Tab[14] & 0x40) >> 6;
    SD_csd->PermWrProtect = (CSD_Tab[14] & 0x20) >> 5;
    SD_csd->TempWrProtect = (CSD_Tab[14] & 0x10) >> 4;
    SD_csd->FileFormat = (CSD_Tab[14] & 0x0C) >> 2;
    SD_csd->ECC = (CSD_Tab[14] & 0x03);

    /*!< Byte 15 */
    SD_csd->CSD_CRC = (CSD_Tab[15] & 0xFE) >> 1;
    SD_csd->Reserved4 = 1;

    /*!< Return the reponse */
    return rvalue;
}

/**
  * @brief  Read the CID card register.
  *         Reading the contents of the CID register in SPI mode is a simple 
  *         read-block transaction.
  * @param  SD_cid: pointer on an CID register structure
  * @retval The SD Response: 
  *         - SD_RESPONSE_FAILURE: Sequence failed
  *         - SD_RESPONSE_NO_ERROR: Sequence succeed
  */
SD_Error SD_GetCIDRegister(SD_CID* SD_cid)
{
    uint32_t i = 0;
    SD_Error rvalue = SD_RESPONSE_FAILURE;
    uint8_t CID_Tab[16];

    /*!< SD chip select low */
    SD_CS_LOW();

    /*!< Send CMD10 (CID register) */
    SD_SendCmd(SD_CMD_SEND_CID, 0, 0xFF);

    /*!< Wait for response in the R1 format (0x00 is no errors) */
    if (!SD_GetResponse(SD_RESPONSE_NO_ERROR))
    {
        if (!SD_GetResponse(SD_START_DATA_SINGLE_BLOCK_READ))
        {
            /*!< Store CID register value on CID_Tab */
            for (i = 0; i < 16; i++)
            {
            CID_Tab[i] = SD_ReadByte();
            }
        }
        /*!< Get CRC bytes (not really needed by us, but required by SD) */
        SD_WriteByte(SD_DUMMY_BYTE);
        SD_WriteByte(SD_DUMMY_BYTE);
        /*!< Set response value to success */
        rvalue = SD_RESPONSE_NO_ERROR;
    }
    /*!< SD chip select high */
    SD_CS_HIGH();
    /*!< Send dummy byte: 8 Clock pulses of delay */
    SD_WriteByte(SD_DUMMY_BYTE);

    /*!< Byte 0 */
    SD_cid->ManufacturerID = CID_Tab[0];

    /*!< Byte 1 */
    SD_cid->OEM_AppliID = CID_Tab[1] << 8;

    /*!< Byte 2 */
    SD_cid->OEM_AppliID |= CID_Tab[2];

    /*!< Byte 3 */
    SD_cid->ProdName1 = CID_Tab[3] << 24;

    /*!< Byte 4 */
    SD_cid->ProdName1 |= CID_Tab[4] << 16;

    /*!< Byte 5 */
    SD_cid->ProdName1 |= CID_Tab[5] << 8;

    /*!< Byte 6 */
    SD_cid->ProdName1 |= CID_Tab[6];

    /*!< Byte 7 */
    SD_cid->ProdName2 = CID_Tab[7];

    /*!< Byte 8 */
    SD_cid->ProdRev = CID_Tab[8];

    /*!< Byte 9 */
    SD_cid->ProdSN = CID_Tab[9] << 24;

    /*!< Byte 10 */
    SD_cid->ProdSN |= CID_Tab[10] << 16;

    /*!< Byte 11 */
    SD_cid->ProdSN |= CID_Tab[11] << 8;

    /*!< Byte 12 */
    SD_cid->ProdSN |= CID_Tab[12];

    /*!< Byte 13 */
    SD_cid->Reserved1 |= (CID_Tab[13] & 0xF0) >> 4;
    SD_cid->ManufactDate = (CID_Tab[13] & 0x0F) << 8;

    /*!< Byte 14 */
    SD_cid->ManufactDate |= CID_Tab[14];

    /*!< Byte 15 */
    SD_cid->CID_CRC = (CID_Tab[15] & 0xFE) >> 1;
    SD_cid->Reserved2 = 1;

    /*!< Return the reponse */
    return rvalue;
}

/**
  * @brief  Send 5 bytes command to the SD card.
  * @param  Cmd: The user expected command to send to SD card.
  * @param  Arg: The command argument.
  * @param  Crc: The CRC.
  * @retval None
  */
void SD_SendCmd(uint8_t Cmd, uint32_t Arg, uint8_t Crc)
{
    uint32_t i = 0x00;

    uint8_t Frame[7];

    Frame[0] = (Cmd | 0x40); /*!< Construct byte 1 */

    Frame[1] = (uint8_t)(Arg >> 24); /*!< Construct byte 2 */

    Frame[2] = (uint8_t)(Arg >> 16); /*!< Construct byte 3 */

    Frame[3] = (uint8_t)(Arg >> 8); /*!< Construct byte 4 */

    Frame[4] = (uint8_t)(Arg); /*!< Construct byte 5 */

    Frame[5] = (Crc); /*!< Construct CRC: byte 6 */

    // SD_WriteData(Frame, 6);
    for(i = 0; i < 6; i++)
    {
        SD_WriteData(&Frame[i], 1);
    }
}

/**
  * @brief  Get SD card data response.
  * @param  None
  * @retval The SD status: Read data response xxx0<status>1
  *         - status 010: Data accecpted
  *         - status 101: Data rejected due to a crc error
  *         - status 110: Data rejected due to a Write error.
  *         - status 111: Data rejected due to other error.
  */
uint8_t SD_GetDataResponse(void)
{
    uint32_t i = 0;
    uint8_t response, rvalue;

    while (i <= 64)
    {
        /*!< Read resonse */
        response = SD_ReadByte();
        /*!< Mask unused bits */
        response &= 0x1F;
        switch (response)
        {
            case SD_DATA_OK:
            {
            rvalue = SD_DATA_OK;
            break;
            }
            case SD_DATA_CRC_ERROR:
            return SD_DATA_CRC_ERROR;
            case SD_DATA_WRITE_ERROR:
            return SD_DATA_WRITE_ERROR;
            default:
            {
            rvalue = SD_DATA_OTHER_ERROR;
            break;
            }
        }
        /*!< Exit loop in case of data ok */
        if (rvalue == SD_DATA_OK)
            break;
        /*!< Increment loop counter */
        i++;
    }

    /*!< Wait null data */
    while (SD_ReadByte() == 0);

    /*!< Return response */
    return response;
}

/**
  * @brief  Returns the SD response.
  * @param  None
  * @retval The SD Response: 
  *         - SD_RESPONSE_FAILURE: Sequence failed
  *         - SD_RESPONSE_NO_ERROR: Sequence succeed
  */
SD_Error SD_GetResponse(uint8_t Response)
{
    uint32_t Count = 0xFF;

    /*!< Check if response is got or a timeout is happen */
// /    while ((SD_ReadByte() != Response) && Count)
    while ((SD_WriteByte(0xFF) != Response) && Count)
    // while ((SD_ReadByte() != Response) && Count)
    // SD_WriteByte
    {
        Count--;
        // pi_time_wait_us(100);
    }
    if (Count == 0)
    {
        /*!< After time out */
        return SD_RESPONSE_FAILURE;
    }
    else
    {
        /*!< Right response got */
        return SD_RESPONSE_NO_ERROR;
    }
}

/**
  * @brief  Returns the SD status.
  * @param  None
  * @retval The SD status.
  */
uint16_t SD_GetStatus(void)
{
    uint16_t Status = 0;

    /*!< SD chip select low */
    SD_CS_LOW();

    /*!< Send CMD13 (SD_SEND_STATUS) to get SD status */
    SD_SendCmd(SD_CMD_SEND_STATUS, 0, 0xFF);

    Status = SD_ReadByte();
    Status |= (uint16_t)(SD_ReadByte() << 8);

    /*!< SD chip select high */
    SD_CS_HIGH();

    /*!< Send dummy byte 0xFF */
    SD_WriteByte(SD_DUMMY_BYTE);

    return Status;
}

/**
  * @brief  获取SD卡的版本类型，并区分SDSC和SDHC
  * @param  无
  * @retval The SD Response: 
  *         - SD_RESPONSE_FAILURE: Sequence failed
  *         - SD_RESPONSE_NO_ERROR: Sequence succeed
  */
// uint8_t R7R3_Resp[4];
SD_Error SD_GetCardType(void)
{
    uint32_t i = 0;
    uint32_t Count = 0xFFF;

    uint8_t R7R3_Resp[4];
    uint8_t R1_Resp;

    SD_CS_HIGH();

    /*!< Send Dummy byte 0xFF */
    SD_WriteByte(SD_DUMMY_BYTE);

    /*!< SD chip select low */
    SD_CS_LOW();	


    /*!< Send CMD8 */
    SD_SendCmd(SD_CMD_SEND_IF_COND, 0x1AA, 0x87); 	

    /*!< Check if response is got or a timeout is happen */
    while (( (R1_Resp = SD_ReadByte()) == 0xFF) && Count)
    {
        Count--;
    }
    if (Count == 0)
    {
        /*!< After time out */
        return SD_RESPONSE_FAILURE;
    }

    //响应 = 0x05   非V2.0的卡
    if(R1_Resp == (SD_IN_IDLE_STATE|SD_ILLEGAL_COMMAND)) 
    {
            /*----------Activates the card initialization process-----------*/
        do
        {
            /*!< SD chip select high */
            SD_CS_HIGH();
            
            /*!< Send Dummy byte 0xFF */
            SD_WriteByte(SD_DUMMY_BYTE);
            
            /*!< SD chip select low */
            SD_CS_LOW();
            
            /*!< 发送CMD1完成V1 版本卡的初始化 */
            SD_SendCmd(SD_CMD_SEND_OP_COND, 0, 0xFF);
            /*!< Wait for no error Response (R1 Format) equal to 0x00 */
        }
        while (SD_GetResponse(SD_RESPONSE_NO_ERROR));
        //V1版本的卡完成初始化
        
        SD_Type = SD_TYPE_V1;
        
        //不处理MMC卡
        
        //初始化正常
            
    }	
    //现在用的SD卡
    //响应 0x01   V2.0的卡
    else if (R1_Resp == SD_IN_IDLE_STATE)
    {
        /*!< 读取CMD8 的R7响应 */
        for (i = 0; i < 4; i++)
        {
        R7R3_Resp[i] = SD_ReadByte();
        }
        //0x00 0x00 0x01 0xAA
            
            /*!< SD chip select high */
            SD_CS_HIGH();
            
            /*!< Send Dummy byte 0xFF */
            SD_WriteByte(SD_DUMMY_BYTE);
            
            /*!< SD chip select low */
            SD_CS_LOW();
            
            //判断该卡是否支持2.7-3.6V电压
            if(R7R3_Resp[2]==0x01 && R7R3_Resp[3]==0xAA)
            {
                //支持电压范围，可以操作
                Count = 200;
                //发卡初始化指令CMD55+ACMD41								
                do
                {
                    //CMD55，以强调下面的是ACMD命令
                    SD_SendCmd(SD_CMD_APP_CMD, 0, 0xFF);					
                    if (!SD_GetResponse(SD_RESPONSE_NO_ERROR)) // SD_IN_IDLE_STATE
                        return SD_RESPONSE_FAILURE; //超时返回

                        //ACMD41命令带HCS检查位
                    SD_SendCmd(SD_ACMD_SD_SEND_OP_COND, 0x40000000, 0xFF);
                
                    if(Count-- == 0)   
                        return SD_RESPONSE_FAILURE; //重试次数超时
                }while(SD_GetResponse(SD_RESPONSE_NO_ERROR));
                
                //初始化指令完成，读取OCR信息，CMD58
                
                //-----------鉴别SDSC SDHC卡类型开始-----------		
            
                Count = 200;
                do
                {
                    /*!< SD chip select high */
                    SD_CS_HIGH();
                    
                    /*!< Send Dummy byte 0xFF */
                    SD_WriteByte(SD_DUMMY_BYTE);
                    
                    /*!< SD chip select low */
                    SD_CS_LOW();
                    
                    /*!< 发送CMD58 读取OCR寄存器 */
                    SD_SendCmd(SD_CMD_READ_OCR, 0, 0xFF);					
                }
                while ( SD_GetResponse(SD_RESPONSE_NO_ERROR) || Count-- == 0);

                if(Count == 0)
                    return SD_RESPONSE_FAILURE; //重试次数超时

                //响应正常，读取R3响应               
                /*!< 读取CMD58的R3响应 */
                for (i = 0; i < 4; i++)
                {
                    R7R3_Resp[i] = SD_ReadByte();
                }		
                
                //检查接收到OCR中的bit30(CCS)
                //CCS = 0:SDSC			 CCS = 1:SDHC
                if(R7R3_Resp[0]&0x40)    //检查CCS标志
                {
                    SD_Type = SD_TYPE_V2HC; 
                }
                else
                {
                    SD_Type = SD_TYPE_V2;
                }
                //-----------鉴别SDSC SDHC版本卡的流程结束-----------			 
            }
    }

    /*!< SD chip select high */
    SD_CS_HIGH();
    /*!< Send dummy byte: 8 Clock pulses of delay */
    SD_WriteByte(SD_DUMMY_BYTE);

    //初始化正常返回
    return SD_RESPONSE_NO_ERROR;
}

/**
  * @brief  Put SD in Idle state.
  * @param  None
  * @retval The SD Response: 
  *         - SD_RESPONSE_FAILURE: Sequence failed
  *         - SD_RESPONSE_NO_ERROR: Sequence succeed
  */
SD_Error SD_GoIdleState(void)
{
    uint8_t i = 0, dummyData[10];
    // uint8_t i = 0;
    /*!< SD chip select low */
    SD_CS_LOW();

    /*!< Send CMD0 (SD_CMD_GO_IDLE_STATE) to put SD in SPI mode */
    SD_SendCmd(SD_CMD_GO_IDLE_STATE, 0, 0x95);

    /*!< Wait for In Idle State Response (R1 Format) equal to 0x01 */
    if (SD_GetResponse(SD_IN_IDLE_STATE))
    {
        /*!< No Idle State Response: return response failue */
        return SD_RESPONSE_FAILURE;
    }

    SD_CS_HIGH();

    /*!< Send Dummy byte 0xFF */
    SD_WriteByte(SD_DUMMY_BYTE);	

    //正常返回
    return SD_RESPONSE_NO_ERROR ;
}


/* Private typedef -----------------------------------------------------------*/
typedef enum {FAILED = 0, PASSED = !FAILED} TestStatus;

/* Private define ------------------------------------------------------------*/
#define BLOCK_SIZE            512 /* Block Size in Bytes */

#define NUMBER_OF_BLOCKS      10  /* For Multi Blocks operation (Read/Write) */
#define MULTI_BUFFER_SIZE    (BLOCK_SIZE * NUMBER_OF_BLOCKS)


volatile TestStatus EraseStatus = FAILED, TransferStatus1 = FAILED, TransferStatus2 = FAILED;
SD_Error Status = SD_RESPONSE_NO_ERROR;

static void Fill_Buffer(uint8_t *pBuffer, uint32_t BufferLength, uint32_t Offset);
static TestStatus Buffercmp(uint8_t* pBuffer1, uint8_t* pBuffer2, uint32_t BufferLength);


void SD_MultiBlockTest_WImg(uint8_t *buff, uint64_t WriteAddr)
{  
  if (Status == SD_RESPONSE_NO_ERROR)
  {
    /* Write multiple block of many bytes on address 0 */
    Status = SD_WriteMultiBlocks(buff, WriteAddr, BLOCK_SIZE, 150); // 320*240*1: 150
  }
}

void SD_MultiBlockTest_RIdx(uint8_t *buff, uint64_t WriteAddr)
{ 
  if (Status == SD_RESPONSE_NO_ERROR)
  {
    /* Read block of many bytes from address 0 */
    Status = SD_ReadMultiBlocks(buff, WriteAddr, BLOCK_SIZE, 1);  
  }
}

void SD_MultiBlockTest_WIdx(uint8_t *buff, uint64_t WriteAddr)
{ 
  if (Status == SD_RESPONSE_NO_ERROR)
  {
    /* Write multiple block of many bytes on address 0 */
    Status = SD_WriteMultiBlocks(buff, WriteAddr, BLOCK_SIZE, 1);
  }
}

void SD_MultiBlockTest_RImg(uint8_t *buff, uint64_t WriteAddr)
{
  if (Status == SD_RESPONSE_NO_ERROR)
  {
    /* Read block of many bytes from address 0 */
    Status = SD_ReadMultiBlocks(buff, WriteAddr, BLOCK_SIZE, 150); 
  }
}

/**
  * @brief  Compares two buffers.
  * @param  pBuffer1, pBuffer2: buffers to be compared.
  * @param  BufferLength: buffer's length
  * @retval PASSED: pBuffer1 identical to pBuffer2
  *         FAILED: pBuffer1 differs from pBuffer2
  */
TestStatus Buffercmp(uint8_t* pBuffer1, uint8_t* pBuffer2, uint32_t BufferLength)
{
  while (BufferLength--)
  {
    if (*pBuffer1 != *pBuffer2)
    {
      return FAILED;
    }

    pBuffer1++;
    pBuffer2++;
  }

  return PASSED;
}

/**
  * @brief  Fills buffer with user predefined data.
  * @param  pBuffer: pointer on the Buffer to fill
  * @param  BufferLength: size of the buffer to fill
  * @param  Offset: first value to fill on the Buffer
  * @retval None
  */
void Fill_Buffer(uint8_t *pBuffer, uint32_t BufferLength, uint32_t Offset)
{
  uint16_t index = 0;

  /* Put in global buffer same values */
  for (index = 0; index < BufferLength; index++)
  {
    pBuffer[index] = index + Offset;
  }
}


void SD_Test_WImg(uint8_t *buff, uint64_t WriteAddr)
{
    /* SD初始化 */
    if((Status = SD_Init()) != SD_RESPONSE_NO_ERROR)
    {    
        printf("SD init fail!\n");
    }
    else
    {
        // printf("SD init success!\n");		 
    }

    pi_spi_close(&spi_master);
    spi_reinit();
    
    if(Status == SD_RESPONSE_NO_ERROR) 
    {
        SD_MultiBlockTest_WImg(buff, WriteAddr);
    }
}

void SD_Test_RIdx(uint8_t *buff, uint64_t WriteAddr)
{
    /* SD初始化 */
    if((Status = SD_Init()) != SD_RESPONSE_NO_ERROR)
    {    
        printf("SD init fail!\n");
    }
    else
    {
        // printf("SD init success!\n");		 
    }

    pi_spi_close(&spi_master);
    spi_reinit();
        
    if(Status == SD_RESPONSE_NO_ERROR) 
    {
        SD_MultiBlockTest_RIdx(buff, WriteAddr);
    }
}

void SD_Test_WIdx(uint8_t *buff, uint64_t WriteAddr)
{
    /* SD初始化 */
    if((Status = SD_Init()) != SD_RESPONSE_NO_ERROR)
    {    
        printf("SD init fail!\n");
    }
    else
    {
        // printf("SD init success!\n");		 
    }
    
    pi_spi_close(&spi_master);
    spi_reinit();
        
    if(Status == SD_RESPONSE_NO_ERROR) 
    {
        SD_MultiBlockTest_WIdx(buff, WriteAddr);
    }
}

void SD_Test_RImg(uint8_t *buff, uint64_t WriteAddr)
{
    /* SD初始化 */
    if((Status = SD_Init()) != SD_RESPONSE_NO_ERROR)
    {    
        printf("SD init fail!\n");
    }
    else
    {
        // printf("SD init success!\n");		 
    }
  
    pi_spi_close(&spi_master);
    spi_reinit();
        
    if(Status == SD_RESPONSE_NO_ERROR) 
    {
        SD_MultiBlockTest_RImg(buff, WriteAddr);
    }
}

void spiTest(void)
{

#if 1  
    SD_CS_HIGH();
    // rxData = SD_WriteByte(0x55);
    // pi_time_wait_us(100000);
    SD_WriteByte(0x55);
    SD_WriteByte(0x55);
    SD_ReadByte();
    SD_ReadByte();

    pi_time_wait_us(100000);
    // printf("SPI Read Done.\n");
#endif
}