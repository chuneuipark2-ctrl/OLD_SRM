
#include    "base.h"

uint32_t IOE16_TimeOut = I2C1_TIMEOUT_MAX;
char    FndData[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ- ";
char    *pFndData = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ- ";
uint32_t FndCnt;
int32_t FndTest = 0;
int32_t FndTest1 = 0;
int32_t FndTest2 = 0;

void IOE16_Config(void)
{
    /* Configure the needed IO pins */
    IOE16_GPIO_Config(); 
  
    /* I2C initialization */
    IOE16_I2C_Config();
    
    IOE16_I2C_WriteDeviceRegister((IOE_FND_ADDR << 1),   3,  0);           //OUTPUT
    IOE16_I2C_WriteDeviceRegister((IOE_DIPSW_ADDR << 1),   2,  0xFF);      //INPUT Polarity
    IOE16_I2C_WriteDeviceRegister((IOE_DIPSW_ADDR << 1),   3,  0xFF);      //INPUT
}


void IOE16_GPIO_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
  
    /* Enable I2C, I2C GPIO_PORT & Alternate Function clocks */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);
  
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_I2C1, ENABLE);
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_I2C1, DISABLE); 
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource8, GPIO_AF_I2C1);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource9, GPIO_AF_I2C1); 
    
    /* I2C SCL and SDA pins configuration */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_OD;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}


void IOE16_I2C_Config(void)
{
    I2C_InitTypeDef I2C_InitStructure;

    I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
    I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
    I2C_InitStructure.I2C_OwnAddress1 = 0;
    I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
    I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
    I2C_InitStructure.I2C_ClockSpeed = I2C1_SPEED;
  
    /* Initialize the I2C peripheral */
    I2C_Init(I2C1, &I2C_InitStructure);
  
    /* Enable the I2C peripheral */
    I2C_Cmd(I2C1, ENABLE);
}

void IOE16_I2C_WriteDeviceRegister(uint8_t IOE_ADDR, uint8_t RegisterAddr, uint8_t RegisterValue)
{
    /* Begin the configuration sequence */
    I2C_GenerateSTART(I2C1, ENABLE);

    /* Test on EV5 and clear it */
    IOE16_TimeOut = I2C1_TIMEOUT_MAX;
    while (!I2C_GetFlagStatus(I2C1, I2C_FLAG_SB))
    {
        if (IOE16_TimeOut-- == 0) return;
    }

    /* Transmit the slave address and enable writing operation */
    I2C_Send7bitAddress(I2C1, IOE_ADDR, I2C_Direction_Transmitter);
  
    /* Test on EV6 and clear it */
    IOE16_TimeOut = I2C1_TIMEOUT_MAX;  
    while (!I2C_GetFlagStatus(I2C1, I2C_FLAG_ADDR))
    {
        if (IOE16_TimeOut-- == 0) return;
    }
  
    /* Read status register 2 to clear ADDR flag */
    I2C1->SR2;
  
    /* Test on EV8_1 and clear it */
    IOE16_TimeOut = I2C1_TIMEOUT_MAX;
    while (!I2C_GetFlagStatus(I2C1, I2C_FLAG_TXE))
    {
        if (IOE16_TimeOut-- == 0) return;
    }
  
    /* Transmit the first address for r/w operations */
    I2C_SendData(I2C1, RegisterAddr);
  
    /* Test on EV8 and clear it */
    IOE16_TimeOut = I2C1_TIMEOUT_MAX;
    while (!I2C_GetFlagStatus(I2C1, I2C_FLAG_TXE))
    {
        if (IOE16_TimeOut-- == 0) return;
    }
  
    /* Prepare the register value to be sent */
    I2C_SendData(I2C1, RegisterValue);
  
    /* Test on EV8_2 and clear it */
    IOE16_TimeOut = I2C1_TIMEOUT_MAX;
    while ((!I2C_GetFlagStatus(I2C1, I2C_FLAG_TXE)) || (!I2C_GetFlagStatus(I2C1, I2C_FLAG_BTF)))
    {
        if (IOE16_TimeOut-- == 0) return;
    }
  
    /* End the configuration sequence */
    I2C_GenerateSTOP(I2C1, ENABLE);
}


uint8_t IOE16_I2C_ReadDeviceRegister(uint8_t IOE16_ADDR, uint8_t RegisterAddr)
{
    uint8_t tmp = 0;
  
    /* Enable the I2C peripheral */
    I2C_GenerateSTART(I2C1, ENABLE);
 
    /* Test on EV5 and clear it */
    IOE16_TimeOut = I2C1_TIMEOUT_MAX;
    while (!I2C_GetFlagStatus(I2C1, I2C_FLAG_SB))
    {
        if (IOE16_TimeOut-- == 0) return 0;
    }
    /* Disable Acknowledgement */
    I2C_AcknowledgeConfig(I2C1, DISABLE);
  
    /* Transmit the slave address and enable writing operation */
    I2C_Send7bitAddress(I2C1, IOE16_ADDR, I2C_Direction_Transmitter);
  
    /* Test on EV6 and clear it */
    IOE16_TimeOut = I2C1_TIMEOUT_MAX;  
    while (!I2C_GetFlagStatus(I2C1, I2C_FLAG_ADDR))
    {
        if (IOE16_TimeOut-- == 0) return 0;
    }
  
    /* Read status register 2 to clear ADDR flag */
    I2C1->SR2;
  
    /* Test on EV8 and clear it */
    IOE16_TimeOut = I2C1_TIMEOUT_MAX;
    while (!I2C_GetFlagStatus(I2C1, I2C_FLAG_TXE))
    {
        if (IOE16_TimeOut-- == 0) return 0;
    }
  
    /* Transmit the first address for r/w operations */
    I2C_SendData(I2C1, RegisterAddr);
  
    /* Test on EV8 and clear it */
    IOE16_TimeOut = I2C1_TIMEOUT_MAX;
    while ((!I2C_GetFlagStatus(I2C1, I2C_FLAG_TXE)) || (!I2C_GetFlagStatus(I2C1, I2C_FLAG_BTF)))
    {
        if (IOE16_TimeOut-- == 0) return 0;
    }
  
    /* Regenerate a start condition */
    I2C_GenerateSTART(I2C1, ENABLE);
  
    /* Test on EV5 and clear it */
    IOE16_TimeOut = I2C1_TIMEOUT_MAX;
    while (!I2C_GetFlagStatus(I2C1, I2C_FLAG_SB))
    {
        if (IOE16_TimeOut-- == 0) return 0;
    }
  
    /* Transmit the slave address and enable writing operation */
    I2C_Send7bitAddress(I2C1, IOE16_ADDR, I2C_Direction_Receiver);
  
    /* Test on EV6 and clear it */
    IOE16_TimeOut = I2C1_TIMEOUT_MAX;
    while (!I2C_GetFlagStatus(I2C1, I2C_FLAG_ADDR))
    {
        if (IOE16_TimeOut-- == 0) return 0;
    }
  
    /* Read status register 2 to clear ADDR flag */
    I2C1->SR2;
  
    /* Test on EV7 and clear it */
    IOE16_TimeOut = I2C1_TIMEOUT_MAX;
    while (!I2C_GetFlagStatus(I2C1, I2C_FLAG_RXNE))
    {
        if (IOE16_TimeOut-- == 0) return 0;
    }
  
    /* End the configuration sequence */
    I2C_GenerateSTOP(I2C1, ENABLE);
  
    /* Load the register value */
    tmp = I2C_ReceiveData(I2C1);
  
    /* Enable Acknowledgement */
    I2C_AcknowledgeConfig(I2C1, ENABLE);
  
    /* Return the read value */
    return tmp;
}
/*
uint32_t FndOut(void)
{
    static uint32_t result = FND__;
    
    if (SC_STATE != FAULT)
    {
        switch (SC_STATE)
        {
            case    INIT   :
                pFndData = "1";
                break;
            case    PRE_MANUAL :
                pFndData = "2";
                break;
            case    MANUAL  :
                pFndData = "3";
                break;                
            case    PRE_ONLINE  :
                pFndData = "4";
                break;                
            case    ONLINE  :
                pFndData = "5";
                break;                
            case    HOME_MODE   :
                pFndData = "6";
                break;                
            case    PRE_FORCED  :
                pFndData = "7";
                break;                
            case    FORCED_MODE :
                pFndData = "8";
                break;                
            case    SETUP_MODE  :
                pFndData = "9";
                break;                
            default :
                pFndData = "0";
     
        FndCnt = 0;
        }
    }
    else
    {
        // 에러코드 출력
    }
    switch (*(pFndData + FndCnt++))
    {
        case 0x30 :                     // 0
            result = FND_0;     break;
        case 0x31 :                     // 1
            result = FND_1;     break;
        case 0x32 :                     // 2
            result = FND_2;     break;
        case 0x33 :                     // 3
            result = FND_3;     break;
        case 0x34 :                     // 4
            result = FND_4;     break;
        case 0x35 :                     // 5
            result = FND_5;     break;
        case 0x36 :                     // 6
            result = FND_6;     break;
        case 0x37 :                     // 7
            result = FND_7;     break;
        case 0x38 :                     // 8
            result = FND_8;     break;
        case 0x39 :                     // 9
            result = FND_9;     break;
        case 0x41 :                     // A
            result = FND_A;     break;
        case 0x42 :                     // B
            result = FND_B;     break;
        case 0x43 :                     // C
            result = FND_C;     break;
        case 0x44 :                     // D
            result = FND_D;     break;
        case 0x45 :                     // E
            result = FND_E;     break;
        case 0x46 :                     // F
            result = FND_F;     break;
        case 0x47 :                     // G
            result = FND_G;     break;
        case 0x48 :                     // H
            result = FND_H;     break;
        case 0x49 :                     // I
            result = FND_I;     break;
        case 0x4A :                     // J
            result = FND_J;     break;
        case 0x4B :                     // K
            result = FND_K;     break;
        case 0x4C :                     // L
            result = FND_L;     break;
        case 0x4D :                     // M
            result = FND_M;     break;
        case 0x4E :                     // N
            result = FND_N;     break;
        case 0x4F :                     // O
            result = FND_O;     break;
        case 0x50 :                     // P
            result = FND_P;     break;
        case 0x51 :                     // Q
            result = FND_Q;     break;
        case 0x52 :                     // R
            result = FND_R;     break;
        case 0x53 :                     // S
            result = FND_S;     break;
        case 0x54 :                     // T
            result = FND_T;     break;
        case 0x55 :                     // U
            result = FND_U;     break;
        case 0x56 :                     // V
            result = FND_V;     break;
        case 0x57 :                     // W
            result = FND_W;     break;
        case 0x58 :                     // X
            result = FND_X;     break;
        case 0x59 :                     // Y
            result = FND_Y;     break;
        case 0x5A :                     // Z
            result = FND_Z;     break;
        case 0x2D :                     // -
            result = FND_DASH;  break;
        case 0x20 :
            result = FND__;     break;  // Space        
        case 0x00 :                     // NULL
            FndCnt = 0;         break;
        default : 
            result = FND__;     break;
    }
    return result;
}
*/
uint32_t FndOut(void)
{
    static uint32_t result = FND__;
    
    switch (FndData[FndCnt++])
    {
        case 0x30 :                     // 0
            result = FND_0;     break;
        case 0x31 :                     // 1
            result = FND_1;     break;
        case 0x32 :                     // 2
            result = FND_2;     break;
        case 0x33 :                     // 3
            result = FND_3;     break;
        case 0x34 :                     // 4
            result = FND_4;     break;
        case 0x35 :                     // 5
            result = FND_5;     break;
        case 0x36 :                     // 6
            result = FND_6;     break;
        case 0x37 :                     // 7
            result = FND_7;     break;
        case 0x38 :                     // 8
            result = FND_8;     break;
        case 0x39 :                     // 9
            result = FND_9;     break;
        case 0x41 :                     // A
            result = FND_A;     break;
        case 0x42 :                     // B
            result = FND_B;     break;
        case 0x43 :                     // C
            result = FND_C;     break;
        case 0x44 :                     // D
            result = FND_D;     break;
        case 0x45 :                     // E
            result = FND_E;     break;
        case 0x46 :                     // F
            result = FND_F;     break;
        case 0x47 :                     // G
            result = FND_G;     break;
        case 0x48 :                     // H
            result = FND_H;     break;
        case 0x49 :                     // I
            result = FND_I;     break;
        case 0x4A :                     // J
            result = FND_J;     break;
        case 0x4B :                     // K
            result = FND_K;     break;
        case 0x4C :                     // L
            result = FND_L;     break;
        case 0x4D :                     // M
            result = FND_M;     break;
        case 0x4E :                     // N
            result = FND_N;     break;
        case 0x4F :                     // O
            result = FND_O;     break;
        case 0x50 :                     // P
            result = FND_P;     break;
        case 0x51 :                     // Q
            result = FND_Q;     break;
        case 0x52 :                     // R
            result = FND_R;     break;
        case 0x53 :                     // S
            result = FND_S;     break;
        case 0x54 :                     // T
            result = FND_T;     break;
        case 0x55 :                     // U
            result = FND_U;     break;
        case 0x56 :                     // V
            result = FND_V;     break;
        case 0x57 :                     // W
            result = FND_W;     break;
        case 0x58 :                     // X
            result = FND_X;     break;
        case 0x59 :                     // Y
            result = FND_Y;     break;
        case 0x5A :                     // Z
            result = FND_Z;     break;
        case 0x2D :                     // -
            result = FND_DASH;  break;
        case 0x20 :
            result = FND__;     break;  // Space        
        case 0x00 :                     // NULL
            FndCnt = 0;         break;
        default : 
            result = FND__;     break;
    }
    return result;
}


void UpdataFnddata (void)
{    
    int32_t FCode1, FCode2, FCode3, FCode4;
    // 임시
    //FndCnt = 0;
    //FndData[0] = HEX2ASC(SC_STATE);
    //FndData[1] = 0;
     
    switch (SC_STATE)
    {
        case INIT           : FndData[0] = 'I';   FndData[1] = 0;                           break;
        case PRE_MANUAL     : FndData[0] = 'M';   FndData[1] = ' ';     FndData[2] = 0;     break;   // M_
        case MANUAL         : FndData[0] = 'M';   FndData[1] = 0;                           break;   // M
        case PRE_ONLINE     : FndData[0] = 'A';   FndData[1] = ' ';     FndData[2] = 0;     break;   // A_
        case ONLINE         : FndData[0] = 'A';   FndData[1] = 0;                           break;   // A
        case FAULT          :
            FCode1 = (FltCode / 10) % 10;
            FCode2 = (FltCode) % 10;
            FCode3 = (FltSubCode / 10) % 10;
            FCode4 = (FltSubCode) % 10;
            FndData[0] = 'E';
            FndData[1] = 'E';
            FndData[2] = 'E';
            FndData[3] = 'E';
            FndData[4] = '0' + FCode1;
            FndData[5] = '0' + FCode1;
            FndData[6] = '0' + FCode2;
            FndData[7] = '0' + FCode2;    
            FndData[8] = '-';
            FndData[9] = '-';
            FndData[10] = '0' + FCode3;
            FndData[11] = '0' + FCode3;    
            FndData[12] = '0' + FCode4;
            FndData[13] = '0' + FCode4;
            FndData[14] = ' ';
            FndData[15] = 0;
            break;   // F
        case HOME_MODE      : FndData[0] = 'H';     FndData[1] = 0;                         break;   // H
        case PRE_FORCED     : FndData[0] = 'F';     FndData[1] = ' ';   FndData[2] = 0;     break;   // F_
        case FORCED_MODE    : FndData[0] = 'F';     FndData[1] = 0;                         break;   // F
        case SETUP_MODE     : FndData[0] = 'S';     FndData[1] = 0;                         break;   // S
        case CALIBRATION    : FndData[0] = 'C';     FndData[1] = 0;                         break;
        default :             FndData[0] = ' ';     FndData[1] = 0;                         break;
    }
} 
