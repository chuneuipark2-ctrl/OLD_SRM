#include    "base.h"

uint32_t    cnt_SSI;
SSI_type    SSI_ENC;

void InitSPI2(void) 
{ 
    GPIO_InitTypeDef GPIO_InitStructure;
    SPI_InitTypeDef  SPI_InitStructure;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOI | RCC_AHB1Periph_GPIOH, ENABLE);
  
    GPIO_PinAFConfig(GPIOI, GPIO_PinSource1, GPIO_AF_SPI2);
    GPIO_PinAFConfig(GPIOI, GPIO_PinSource2, GPIO_AF_SPI2);
    GPIO_PinAFConfig(GPIOI, GPIO_PinSource3, GPIO_AF_SPI2);

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_DOWN;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
    GPIO_Init(GPIOI, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOH, &GPIO_InitStructure);
    
    FRAM_CS_OFF();
    
      /*!< SPI configuration */
    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
    SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
    SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;
    SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_4;
    SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
    SPI_InitStructure.SPI_CRCPolynomial = 7;
    SPI_Init(SPI2, &SPI_InitStructure);

    SPI_Cmd(SPI2, ENABLE);
    
    SPI_WriteEnable();
    SPI_WriteStatusRegister(0x00);
}


uint8_t SPI8Driver(uint8_t byte)
{
  /*!< Loop while DR register in not emplty */
  while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_TXE) == RESET);

  /*!< Send byte through the SPI2 peripheral */
  SPI_I2S_SendData(SPI2, byte);

  /*!< Wait to receive a byte */
  while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_RXNE) == RESET);

  /*!< Return the byte read from the SPI bus */
  return SPI_I2S_ReceiveData(SPI2);
}


void SPI_WriteEnable(void)
{
	FRAM_CS_ON();

	SPI8Driver(FRAM_WREN);

	FRAM_CS_OFF();
}


void SPI_WriteDisable(void)
{
	FRAM_CS_ON();
	
	SPI8Driver(FRAM_WRDI);
	
	FRAM_CS_OFF();
}


void SPI_WriteStatusRegister (int8_t Data)
{
	FRAM_CS_ON();
	
	SPI8Driver(FRAM_WRSR);
	SPI8Driver(Data);
	
	FRAM_CS_OFF();
}


int16_t SPI_ReadBit16(uint16_t Addr)
{
    uint16_t    result;
    
    FRAM_CS_ON();

    SPI8Driver(FRAM_READ);
    SPI8Driver((Addr & 0xFF00) >> 8);
    SPI8Driver(Addr & 0xFF);
    result = SPI8Driver(0xFF) << 8;
    result |= (SPI8Driver(0xFF) & 0xFF);

    FRAM_CS_OFF();

    return  result;
}


int32_t SPI_ReadBit32(uint16_t Addr)
{
    uint32_t    result;
    
    FRAM_CS_ON();

    SPI8Driver(FRAM_READ);
    SPI8Driver((Addr & 0xFF00) >> 8);
    SPI8Driver(Addr & 0xFF);
    result = ((uint32_t)SPI8Driver(0xFF)) << 24;
    result |= ((uint32_t)SPI8Driver(0xFF)) << 16;
    result |= ((uint32_t)SPI8Driver(0xFF)) << 8;
    result |= ((uint32_t)SPI8Driver(0xFF));

    FRAM_CS_OFF();

    return  result;
}


void SPI_WriteBit16(uint16_t Addr, int16_t Data)
{
    SPI_WriteEnable();
    
    FRAM_CS_ON();
    	
	SPI8Driver(FRAM_WRITE);
	SPI8Driver((Addr & 0xFF00) >> 8);
	SPI8Driver(Addr & 0xFF);
	SPI8Driver((Data & 0xFF00) >> 8);
	SPI8Driver(Data & 0xFF);
	
	FRAM_CS_OFF();    
}


void SPI_WriteBit32(uint16_t Addr, int32_t Data)
{
    SPI_WriteEnable();
    
    FRAM_CS_ON();
    	
	SPI8Driver(FRAM_WRITE);
	SPI8Driver((Addr >> 8) & 0xFF);
	SPI8Driver(Addr & 0xFF);
	SPI8Driver((Data >> 24) & 0xFF);
    SPI8Driver((Data >> 16) & 0xFF);
    SPI8Driver((Data >> 8) & 0xFF);
	SPI8Driver(Data & 0xFF);
	
	FRAM_CS_OFF();    
}


// SSI 통신 //
void InitSPI3(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    SPI_InitTypeDef  SPI_InitStructure;
    
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI3, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
  
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
    GPIO_Init(GPIOC, &GPIO_InitStructure);
    
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource10, GPIO_AF_SPI3);
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource11, GPIO_AF_SPI3);
        
    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_RxOnly;
    SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_16b;
    SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;
    SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_256;
    SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
    SPI_Init(SPI3, &SPI_InitStructure);
    
    SPI3->CR2 |= SPI_CR2_RXNEIE;            // RXNE interrupt 사용
    
}

uint32_t Gray2Binary32 (uint32_t num)
{
    num = num ^ (num >> 16);
    num = num ^ (num >> 8);
    num = num ^ (num >> 4);
    num = num ^ (num >> 2);
    num = num ^ (num >> 1);
    return num;
}

uint32_t Binary2Gray (uint32_t num)
{
    return  num ^ (num >> 1);
    
}

void SPI3_IRQHandler(void)
{
    static uint32_t SPI3_temp = 0;
    
    switch (cnt_SSI)
    {
        case 0 :
            SPI3_temp = (SPI3->DR & 0x7FFF) << 16;
            cnt_SSI = 1;
            break;
        
        case 1 :
            SSI_ENC.all = SPI3_temp | (SPI3->DR & 0xFFFF);
            SPI3->CR1 &= ~SPI_CR1_SPE;
            cnt_SSI = 0;
            break;
        
        default :
            SPI3->CR1 &= ~SPI_CR1_SPE;
            cnt_SSI = 0;
            break;
    }
}
