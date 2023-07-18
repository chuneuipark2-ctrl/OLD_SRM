#ifndef _SPI_H_
#define _SPI_H_

#include    "base.h"

//FRAM Op-code Commands
#define	FRAM_WREN	0x06		//	Set Write Enable Latch
#define	FRAM_WRDI	0x04		//	Write Disable
#define	FRAM_RDSR	0x05		//	Read Status Register
#define	FRAM_WRSR	0x01		//	Write Status Register
#define	FRAM_READ	0x03		//	Read Memory	Data
#define	FRAM_WRITE	0x02		//	Write Memory Data

#define FRAM_CS_ON()       GPIO_ResetBits(GPIOH, GPIO_Pin_7)
#define FRAM_CS_OFF()      GPIO_SetBits(GPIOH, GPIO_Pin_7)   

void     InitSPI2 (void);
void     SPI_WriteEnable(void);
void     SPI_WriteStatusRegister(int8_t Data);
int16_t SPI_ReadBit16(uint16_t Addr);
int32_t SPI_ReadBit32(uint16_t Addr);
void     SPI_WriteBit16(uint16_t Addr, int16_t Data);
void     SPI_WriteBit32(uint16_t Addr, int32_t Data);
void        InitSPI3(void);
uint32_t    Gray2Binary32 (uint32_t num);
uint32_t Binary2Gray (uint32_t num);

typedef union
{
    uint32_t all;
    struct
    {
        uint32_t    dummy1       : 1;
        uint32_t    STURN        : 18;
        uint32_t    MTURN        : 12;
        uint32_t    dummy2       : 1;
    }bit;
        
}SSI_type;

extern  SSI_type    SSI_ENC;
extern  uint32_t    cnt_SSI;

#endif


