#ifndef	_IOE16_H_
#define	_IOE16_H_

#include    "base.h"

#define     I2C1_TIMEOUT_MAX         0x3000
#define     I2C1_SPEED              100000
#define     IOE_FND_ADDR            0x70            // 1110000
#define     IOE_DIPSW_ADDR          0x71            // 1110001

// FND //
#define     FND_0       0x3F
#define     FND_1       0x06
#define     FND_2       0x5B
#define     FND_3       0x4F
#define     FND_4       0x66
#define     FND_5       0x6D
#define     FND_6       0x7D
#define     FND_7       0x07
#define     FND_8       0x7F
#define     FND_9       0x6F
#define     FND_A       0x77
#define     FND_B       0x7C
#define     FND_C       0x39
#define     FND_D       0x5E
#define     FND_E       0x79
#define     FND_F       0x71
#define     FND_G       0x3D
#define     FND_H       0x76
#define     FND_I       0x30
#define     FND_J       0x0E
#define     FND_K       0x7A
#define     FND_L       0x38
#define     FND_M       0x15
#define     FND_N       0x54
#define     FND_O       0x3F
#define     FND_P       0x73
#define     FND_Q       0x67
#define     FND_R       0x50
#define     FND_S       0x6D
#define     FND_T       0x78
#define     FND_U       0x3E
#define     FND_V       0x62
#define     FND_W       0x2A
#define     FND_X       0x64
#define     FND_Y       0x6E
#define     FND_Z       0x49
#define     FND_DASH    0x40 
#define     FND__       0x00



void IOE16_Config(void);
void IOE16_GPIO_Config(void);
void IOE16_I2C_Config(void);
void IOE16_I2C_WriteDeviceRegister(uint8_t  IOE_ADDR, uint8_t   RegisterAddr,   uint8_t RegisterValue);
uint8_t IOE16_I2C_ReadDeviceRegister(uint8_t IOE16_ADDR, uint8_t RegisterAddr);
uint32_t FndOut(void);
void UpdataFnddata (void);

extern  char FndData[];
extern  uint32_t FndCnt;


#endif	// _IOE16_H_

