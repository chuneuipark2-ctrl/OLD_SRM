#include    "base.h"
#include    <math.h>
#include    <stdlib.h>

CAN_InitTypeDef        CAN_InitStructure;
CAN_FilterInitTypeDef  CAN_FilterInitStructure;
CanTxMsg    TxMessage;
CanRxMsg    RxMessage;
uint32_t    flg_RxCAN;
uint32_t    flg_InvParaChg;

uint32_t    flg_Trav1ParaChg,flg_Trav2ParaChg;
uint32_t    flg_LiftParaChg;
uint32_t    flg_Fork1ParaChg;
uint32_t    flg_Fork2ParaChg;

uint32_t    flg_Trav1ParaState;
uint32_t    flg_LiftParaState;
uint32_t    flg_Fork1ParaState;
uint32_t    flg_Fork2ParaState;

uint32_t cnt_InvStat0;
uint32_t cnt_InvStat1;

uint32_t cnt_TXSDO;
uint32_t    CanopenMode;
int32_t SetMdxParaStep;
int32_t SetMdxParaInv;
int32_t SetMdxParaItem;

// Canopen 테스트 프로그램 변수
uint32_t    CanTestFlag;
uint32_t    TEST_RXCANDATA;
uint32_t    TEST_CanIndex;
uint32_t    TEST_CanSubindex;
uint32_t    TEST_CanData;
uint32_t    TEST_CanNumByte;
uint32_t    TEST_CANopenID = 2;

#ifdef  __USE_MDX
struct invdata MDX61B;
#endif
uint32_t    TXSDO[2][2];

int32_t flgInitMdxRxPdo;    //hsh180703


uint32_t CAN_GetFlagTME(CAN_TypeDef* CANx)
{
    uint32_t    result = 0;
  
    result = (CANx->TSR & 0x1C000000) >> 26;
    return result;
}


void InitCAN1(void)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
  
    /* CAN GPIOs configuration **************************************************/

    /* Enable GPIO clock */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOI | RCC_AHB1Periph_GPIOH, ENABLE);

    /* Connect CAN pins to AF9 */
    GPIO_PinAFConfig(GPIOI, GPIO_PinSource9, GPIO_AF_CAN1);
    GPIO_PinAFConfig(GPIOH, GPIO_PinSource13, GPIO_AF_CAN1); 
  
    /* Configure CAN RX and TX pins */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_Init(GPIOI, &GPIO_InitStructure);
    
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
    GPIO_Init(GPIOH, &GPIO_InitStructure);

    /* CAN configuration ********************************************************/  
    /* Enable CAN clock */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1, ENABLE);
  
    /* CAN register init */
    CAN_DeInit(CAN1);

    /* CAN cell init */
    CAN_InitStructure.CAN_TTCM = DISABLE;
    CAN_InitStructure.CAN_ABOM = DISABLE;
    CAN_InitStructure.CAN_AWUM = DISABLE;
    CAN_InitStructure.CAN_NART = DISABLE;
    CAN_InitStructure.CAN_RFLM = DISABLE;
    CAN_InitStructure.CAN_TXFP = ENABLE;
    CAN_InitStructure.CAN_Mode = CAN_Mode_Normal;
    CAN_InitStructure.CAN_SJW = CAN_SJW_1tq;
    
    /* CAN Baudrate = 500kBps (CAN clocked at 42 MHz) */
    CAN_InitStructure.CAN_BS1 = CAN_BS1_12tq;
    CAN_InitStructure.CAN_BS2 = CAN_BS2_8tq;
    CAN_InitStructure.CAN_Prescaler = 4;
    CAN_Init(CAN1, &CAN_InitStructure);

    /* CAN filter init */
    CAN_FilterInitStructure.CAN_FilterNumber = 0;
    CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdList;
    CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_16bit;
    CAN_FilterInitStructure.CAN_FilterIdLow = (0x182 << 5);             // Filter Num : 0-0    승강 TX-PDO1
    CAN_FilterInitStructure.CAN_FilterMaskIdLow = (0x183 << 5);         // Filter Num : 0-1    주행1 TX-PDO1
    CAN_FilterInitStructure.CAN_FilterIdHigh = (0x184 << 5);            // Filter Num : 0-2    주행2 TX-PDO1
    CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x0000;              // Filter Num : 0-3  
    CAN_FilterInitStructure.CAN_FilterFIFOAssignment = 0;
    CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;
    CAN_FilterInit(&CAN_FilterInitStructure);
    
    CAN_FilterInitStructure.CAN_FilterNumber = 1;
    CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdList;
    CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_16bit;
    CAN_FilterInitStructure.CAN_FilterIdLow = (0x282 << 5);             // Filter Num : 1-0    승강 TX-PDO2
    CAN_FilterInitStructure.CAN_FilterMaskIdLow = (0x283 << 5);         // Filter Num : 1-1    주행1 TX-PDO2
    CAN_FilterInitStructure.CAN_FilterIdHigh = (0x284 << 5);            // Filter Num : 1-2    주행2 TX-PDO2  
    CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x0000;              // Filter Num : 1-3
    CAN_FilterInitStructure.CAN_FilterFIFOAssignment = 1;
    CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;
    CAN_FilterInit(&CAN_FilterInitStructure);
    
    CAN_FilterInitStructure.CAN_FilterNumber = 2;
    CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdList;
    CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_16bit;
    CAN_FilterInitStructure.CAN_FilterIdLow = (0x702 << 5);             // Filter Num : 1-4 
    CAN_FilterInitStructure.CAN_FilterMaskIdLow = (0x703 << 5);         // Filter Num : 1-5
    CAN_FilterInitStructure.CAN_FilterIdHigh = (0x582 << 5);            // Filter Num : 1-6     승강 TX-SDO 
    CAN_FilterInitStructure.CAN_FilterMaskIdHigh = (0x583 << 5);        // Filter Num : 1-7     주행1 TX-SDO
    CAN_FilterInitStructure.CAN_FilterFIFOAssignment = 1;
    CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;
    CAN_FilterInit(&CAN_FilterInitStructure);  
    
    CAN_FilterInitStructure.CAN_FilterNumber = 3;
    CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdList;
    CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_16bit;
    CAN_FilterInitStructure.CAN_FilterIdLow = (0x584 << 5);             // Filter Num : 1-8 
    CAN_FilterInitStructure.CAN_FilterMaskIdLow = (0x0000);         // Filter Num : 
    CAN_FilterInitStructure.CAN_FilterIdHigh = (0x0000);            // Filter Num :      승강 TX-SDO 
    CAN_FilterInitStructure.CAN_FilterMaskIdHigh = (0x0000);        // Filter Num :      주행1 TX-SDO
    CAN_FilterInitStructure.CAN_FilterFIFOAssignment = 1;
    CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;
    CAN_FilterInit(&CAN_FilterInitStructure);  

    CAN_FilterInitStructure.CAN_FilterNumber = 4;
    CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdList;
    CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_16bit;
    CAN_FilterInitStructure.CAN_FilterIdLow = (0x185 << 5);             // Filter Num : 1-8 
    CAN_FilterInitStructure.CAN_FilterMaskIdLow = (0x186 << 5);         // Filter Num : 
    CAN_FilterInitStructure.CAN_FilterIdHigh = (0x187 << 5);            // Filter Num :      승강 TX-SDO 
    CAN_FilterInitStructure.CAN_FilterMaskIdHigh = (0x0000);        // Filter Num :      주행1 TX-SDO
    CAN_FilterInitStructure.CAN_FilterFIFOAssignment = 2;
    CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;
    CAN_FilterInit(&CAN_FilterInitStructure);  

    CAN_FilterInitStructure.CAN_FilterNumber = 5;
    CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdList;
    CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_16bit;
    CAN_FilterInitStructure.CAN_FilterIdLow = (0x285 << 5);             // Filter Num : 1-0    승강 TX-PDO2
    CAN_FilterInitStructure.CAN_FilterMaskIdLow = (0x286 << 5);         // Filter Num : 1-1    주행1 TX-PDO2
    CAN_FilterInitStructure.CAN_FilterIdHigh = (0x287 << 5);            // Filter Num : 1-2    주행2 TX-PDO2  
    CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x0000;              // Filter Num : 1-3
    CAN_FilterInitStructure.CAN_FilterFIFOAssignment = 3;
    CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;
    CAN_FilterInit(&CAN_FilterInitStructure);


    /* Transmit Structure preparation */
    TxMessage.StdId = 0x321;
    TxMessage.ExtId = 0x00;
    TxMessage.RTR = CAN_RTR_DATA;
    TxMessage.IDE = CAN_ID_STD;
    TxMessage.DLC = 2;
    
    /* Enable FIFO 0/1 message pending Interrupt */
    CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE);
    CAN_ITConfig(CAN1, CAN_IT_FMP1, ENABLE);
    
#ifdef  __USE_MDX  
    MDX61B.CONTROL1[LIFT].all = 0;
    MDX61B.CONTROL1[TRAV1].all = 0;
    MDX61B.CONTROL2[LIFT].all = 0;
    MDX61B.CONTROL2[TRAV1].all = 0;
    
    MDX61B.STATE1[LIFT].all = 0;
    MDX61B.STATE1[TRAV1].all = 0;
    MDX61B.STATE1[TRAV2].all = 0;
    MDX61B.STATE2[LIFT].all = 0;
    MDX61B.STATE2[TRAV1].all = 0;
    MDX61B.STATE2[TRAV2].all = 0;
	//RHS210328
	MDX61B.CONTROL1[FORK1].all = 0;
    MDX61B.CONTROL1[FORK2].all = 0;
    MDX61B.CONTROL2[FORK1].all = 0;
    MDX61B.CONTROL2[FORK2].all = 0;
	
	MDX61B.STATE1[FORK1].all = 0;
    MDX61B.STATE2[FORK1].all = 0;
	MDX61B.STATE1[FORK2].all = 0;
    MDX61B.STATE2[FORK2].all = 0;
	
#endif    
    
}


void InitCAN2(void)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
  
    /* CAN GPIOs configuration **************************************************/

    /* Enable GPIO clock */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);

    /* Connect CAN pins to AF9 */
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource12, GPIO_AF_CAN2);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource13, GPIO_AF_CAN2); 
  
    /* Configure CAN RX and TX pins */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    /* CAN configuration ********************************************************/  
    /* Enable CAN clock */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN2, ENABLE);
  
    /* CAN register init */
    CAN_DeInit(CAN2);

    /* CAN cell init */
    CAN_InitStructure.CAN_TTCM = DISABLE;
    CAN_InitStructure.CAN_ABOM = DISABLE;
    CAN_InitStructure.CAN_AWUM = DISABLE;
    CAN_InitStructure.CAN_NART = DISABLE;
    CAN_InitStructure.CAN_RFLM = DISABLE;
    CAN_InitStructure.CAN_TXFP = ENABLE;
    CAN_InitStructure.CAN_Mode = CAN_Mode_Normal;
    CAN_InitStructure.CAN_SJW = CAN_SJW_1tq;
    
    /* CAN Baudrate = 500kBps (CAN clocked at 42 MHz) */
    CAN_InitStructure.CAN_BS1 = CAN_BS1_12tq;
    CAN_InitStructure.CAN_BS2 = CAN_BS2_8tq;
    CAN_InitStructure.CAN_Prescaler = 4;
    CAN_Init(CAN2, &CAN_InitStructure);    
}

#ifdef  __USE_MDX  
void Init_RxMes(CanRxMsg* RxMessage) //RxMessage 초기화
{
  uint8_t ubCounter = 0;

  RxMessage->StdId = 0x00;
  RxMessage->ExtId = 0x00;
  RxMessage->IDE = CAN_ID_STD;
  RxMessage->DLC = 0;
  RxMessage->FMI = 0;
  for (ubCounter = 0; ubCounter < 8; ubCounter++)
  {
    RxMessage->Data[ubCounter] = 0x00;
  }
}

 
uint32_t PdoReadAccess(uint32_t index, uint32_t ID)
{
    uint32_t    temp = 0;
    uint32_t    result = 0;
    
	Init_RxMes(&RxMessage);// RxMessage 초기화
    
    TxMessage.StdId = 0x600 + ID;                                // SDO 
    TxMessage.Data[0] = 0x40;                                   // read
    TxMessage.Data[1] = ((index >> 8) & 0xFF);          // index low
    TxMessage.Data[2] = ((index >> 16) & 0xFF);        // index high
    TxMessage.Data[3] = (index & 0xFF);                   // subindex
    TxMessage.Data[4] = 0x00;
    TxMessage.Data[5] = 0x00;
    TxMessage.Data[6] = 0x00;
    TxMessage.Data[7] = 0x00;
    TxMessage.DLC = 8;
    
    CAN_Transmit(CAN1, &TxMessage);
  
    temp = 0;
    while ((CAN_GetFlagStatus(CAN1, CAN_FLAG_FMP0) < 1) && (temp != 0xFFFF))
    {
        temp++;
    }
    
    CAN_Receive(CAN1, CAN_FIFO1, &RxMessage);
    
    if ((RxMessage.Data[0] & 0x40) == 0x40)
    {    
        result  = (uint32_t)RxMessage.Data[4] + ((uint32_t)RxMessage.Data[5] << 8) + ((uint32_t)RxMessage.Data[6] << 16) + ((uint32_t)RxMessage.Data[7] << 24);
    }
    
    return  result;    
}


void PdoWriteAccess(uint32_t index, uint32_t ID, uint32_t data, uint32_t numbyte)
{
    uint32_t    temp = 0;
    
    Init_RxMes(&RxMessage);
  
    TxMessage.StdId = 0x600 + ID;    // SDO 
    TxMessage.Data[0] = ((4-numbyte) << 2) + 0x23; 
    TxMessage.Data[1] = ((index >> 8) & 0xFF);
    TxMessage.Data[2] = ((index >> 16) & 0xFF);
    TxMessage.Data[3] = (index & 0xFF);                     //Sub Index
    TxMessage.Data[4] = (data & 0xFF);
    TxMessage.Data[5] = ((data >> 8) & 0xFF);
    TxMessage.Data[6] = ((data >> 16) & 0xFF);
    TxMessage.Data[7] = ((data >> 24) & 0xFF);
    TxMessage.DLC = 8;
    
    CAN_Transmit(CAN1, &TxMessage);
    
    temp = 0;
 
    while ((CAN_GetFlagStatus(CAN1, CAN_FLAG_FMP0) < 1) && (temp != 0xFFFF))
    {
        temp++;
    }
    
    CAN_Receive(CAN1, CAN_FIFO1, &RxMessage);    
}


uint32_t InvParameterReadAccess(uint32_t index, uint32_t ID, uint32_t service)
{
    uint32_t    cnt = 0;
    uint32_t    result = 0;
    
    flg_InvParaChg = 1;

    TXSDO[0][0] = 0;
    TXSDO[0][1] = 0;
    
    Init_RxMes(&RxMessage);

    TxMessage.StdId = 0x600 + ID;    // SDO 
    TxMessage.Data[0] = 0x23;   // write 4 bytes
    TxMessage.Data[1] = 0x66; 
    TxMessage.Data[2] = 0x20;
    TxMessage.Data[3] = 0x00; 
    TxMessage.Data[4] = ((index >> 8)& 0xFF);        // index low
    TxMessage.Data[5] = ((index >> 16) & 0xFF);     // index high
    TxMessage.Data[6] = (index & 0xFF);
    TxMessage.Data[7] = (service & 0xFF);
    TxMessage.DLC = 8;
    
    while (CAN_Transmit(CAN1, &TxMessage) == CAN_TxStatus_NoMailBox)
    {
        if (cnt++ > 0xFFFF)
        {
            FaultRaise (94, 5);    // FLT94-5
            cnt = 0;
            break;
        }
    }
    cnt = 0;

    while ((TXSDO[0][0] & 0xFF) != 0x60)
    {
        if (cnt++ > 0x4FFFF)
        {
            FaultRaise (94, 6);    // FLT94-6
            cnt = 0;
            break;
        }
    }
        
    TXSDO[0][0] = 0;
    TXSDO[0][1] = 0;     
    
    Init_RxMes(&RxMessage);

    TxMessage.StdId = 0x600 + ID;    // SDO 
    TxMessage.Data[0] = 0x40;   // read
    TxMessage.Data[1] = 0x67;   // index 2267 Movilink Data
    TxMessage.Data[2] = 0x20;
    TxMessage.Data[3] = 0x00;
    TxMessage.Data[4] = 0x00;
    TxMessage.Data[5] = 0x00;
    TxMessage.Data[6] = 0x00;
    TxMessage.Data[7] = 0x00; 
    TxMessage.DLC = 8;

    cnt = 0;

    while (CAN_Transmit(CAN1, &TxMessage) == CAN_TxStatus_NoMailBox)
    {
        if (cnt++ > 0xFFFF)
        {
            FaultRaise (94, 7);    // FLT94-7
            cnt = 0;
            break;
        }
    }

    cnt = 0;

    while ((TXSDO[0][0] & 0xFF) != 0x43)
    {
        if (cnt++ > 0x4FFFF)
        {
            FaultRaise (94, 8);    // FLT94-8
            cnt = 0;
            break;
        } 
    }
        
    result = TXSDO[0][1];
    
    TXSDO[0][0] = 0;
    TXSDO[0][1] = 0;
    
    flg_InvParaChg = 0;
    
    return  result;
}


void InvParameterWriteAccess(uint32_t index, uint32_t ID, uint32_t data, uint32_t service)
{
    uint32_t    cnt = 0;
    
    flg_InvParaChg = 1;

    TXSDO[0][0] = 0;
    TXSDO[0][1] = 0;
    
    Init_RxMes(&RxMessage);

    TxMessage.StdId = 0x600 + ID;    // SDO 
    TxMessage.Data[0] = 0x23;   // write 4 bytes
    TxMessage.Data[1] = 0x67;   // index 2267 Movilink Data
    TxMessage.Data[2] = 0x20;
    TxMessage.Data[3] = 0x00;
    TxMessage.Data[4] = (data & 0xFF);
    TxMessage.Data[5] = ((data >> 8) & 0xFF);
    TxMessage.Data[6] = ((data >> 16) & 0xFF);
    TxMessage.Data[7] = ((data >> 24) & 0xFF);
    TxMessage.DLC = 8;

    while(CAN_Transmit(CAN1, &TxMessage) == CAN_TxStatus_NoMailBox)
    {
        if (cnt++ > 0xFFFF)
        {
            FaultRaise (94, 9);    // FLT94-9
            cnt = 0;
            break;
        }
    }
 
    cnt = 0;

    while ((TXSDO[0][0] & 0xFFFFFF) != 0x206760)
    {
        if (cnt++ > 0x2FFFF)
        {
            FaultRaise (94, 10);    // FLT94-10
            cnt = 0;
            break;
        } 
    }
    
    TXSDO[0][0] = 0;
    TXSDO[0][1] = 0;
 
    Init_RxMes(&RxMessage);

    TxMessage.StdId = 0x600 + ID;    // SDO 
    TxMessage.Data[0] = 0x23;   // write 4 bytes
    TxMessage.Data[1] = 0x66;   // index 2266 Movilink Data
    TxMessage.Data[2] = 0x20;
    TxMessage.Data[3] = 0x00;
    TxMessage.Data[4] = ((index >> 8) & 0xFF);
    TxMessage.Data[5] = ((index >> 16) & 0xFF);
    TxMessage.Data[6] = (index & 0xFF);
    TxMessage.Data[7] = (service & 0xFF);
    TxMessage.DLC = 8;

    cnt = 0;
    
    while(CAN_Transmit(CAN1, &TxMessage) == CAN_TxStatus_NoMailBox)
    {
        if (cnt++ > 0xFFFF)
        {
            FaultRaise (94, 11);    // FLT94-11
            cnt = 0;
            break;
        }
    }
   
    cnt = 0;

    while ((TXSDO[0][0] & 0xFFFFFF) != 0x206660)
    {
        if (cnt++ > 0x2FFFF)
        {
            FaultRaise (94, 12);    // FLT94-12
            cnt = 0;
			FltRstStep = 0xFF;		//RHS210611
            break;
        }
    }
    
    TXSDO[0][0] = 0;
    TXSDO[0][1] = 0;
    
    flg_InvParaChg = 0;
}


void WriteRXPDO1(uint32_t   ID, uint32_t   control, uint32_t   position)
{
    uint32_t    cnt = 0;
    
    TxMessage.StdId = 0x200 + ID;
    TxMessage.Data[0] = (control & 0xFF);
    TxMessage.Data[1] = ((control >> 8) & 0xFF);
    TxMessage.Data[2] = ((position >>16) & 0xFF);
    TxMessage.Data[3] = ((position >> 24) & 0xFF);
    TxMessage.Data[4] = (position & 0xFF);
    TxMessage.Data[5] = ((position >> 8) & 0xFF);
    TxMessage.Data[6] = 0x00;
    TxMessage.Data[7] = 0x00;
    
    TxMessage.DLC = 8;
    
    while(CAN_Transmit(CAN1, &TxMessage) == CAN_TxStatus_NoMailBox)
    {
        if (cnt++ > 0xFFFF)
        {
            FaultRaise (94, 3);    // FLT94-3
            cnt = 0;
            break;
        }
    }
}


void WriteRXPDO2(uint32_t   ID, uint32_t   speed, uint32_t StartRamp, uint32_t StopRamp)
{
    uint32_t    cnt = 0;
    
    TxMessage.StdId = 0x300 + ID;
    TxMessage.Data[0] = (speed & 0xFF);
    TxMessage.Data[1] = ((speed >> 8) & 0xFF);
    TxMessage.Data[2] = (StartRamp & 0xFF);
    TxMessage.Data[3] = ((StartRamp >> 8) & 0xFF);
    TxMessage.Data[4] = (StopRamp & 0xFF);           //RHS190829
    TxMessage.Data[5] = ((StopRamp >> 8) & 0xFF);    //RHS190829
    TxMessage.Data[6] = 0x00;
    TxMessage.Data[7] = 0x00;
    
    TxMessage.DLC = 8;

    while(CAN_Transmit(CAN1, &TxMessage) == CAN_TxStatus_NoMailBox)
    {
        if (cnt++ > 0xFFFF)
        {
            FaultRaise (94, 4);    // FLT94-4
            cnt = 0;
            break;
        }
    }    
}


uint32_t ChkCOMM (void)
{
    TxMessage.StdId = 0x080;
    TxMessage.DLC = 0;
    
    CAN_Transmit(CAN1, &TxMessage);
    
    return CAN_GetFlagStatus(CAN1, CAN_FLAG_FMP0);
}


void SendSYNC(void)
{
    uint32_t    cnt = 0;
    
    TxMessage.StdId = 0x080;
    TxMessage.DLC = 0;
    
    while(CAN_Transmit(CAN1, &TxMessage) == CAN_TxStatus_NoMailBox)
    {
        if (cnt++ > 0xFFFF)
        {
            FaultRaise (94, 2);    // FLT94-2
            cnt = 0;
            break;
        }
    }  
}


void UpdateInvControl(void)
{
    static struct invdata OldMDX61B;
    
    ChkSwLmt();
    
    MDX61B.CONTROL1[LIFT].part.POSITION = POS_CONTROL[LIFT] + MdxDogPosiOffset[LIFT];
    MDX61B.CONTROL2[LIFT].part.SPEED = SpdData[LIFT].SPEED;
    MDX61B.CONTROL2[LIFT].part.ACC_MSEC = SpdData[LIFT].fACC * 1000;
    MDX61B.CONTROL2[LIFT].part.DEC_MSEC = SpdData[LIFT].fDEC * 1000;
	if(SpdData[LIFT].fJT == 0)	SpdData[LIFT].fJT = 0.2;
	MDX61B.CONTROL2[LIFT].part.JK_TIME = (int16_t)((float)MDX61B.CONTROL2[LIFT].part.ACC_MSEC / SpdData[LIFT].fJT);
	//MDX61B.CONTROL2[LIFT].part.JK_TIME = MDX61B.CONTROL2[LIFT].part.ACC_MSEC = SpdData[LIFT].fACC * 1000;
    //MDX61B.CONTROL2[LIFT].part.JK_TIME = SpdData[LIFT].fJT;
    
	
    MDX61B.CONTROL1[TRAV1].part.POSITION = POS_CONTROL[TRAV1];
    MDX61B.CONTROL2[TRAV1].part.SPEED = SpdData[TRAV1].SPEED;
    MDX61B.CONTROL2[TRAV1].part.ACC_MSEC = SpdData[TRAV1].fACC * 1000;
    MDX61B.CONTROL2[TRAV1].part.DEC_MSEC = SpdData[TRAV1].fDEC * 1000;
	if(SpdData[TRAV1].fJT == 0)	SpdData[TRAV1].fJT = 0.2;
	MDX61B.CONTROL2[TRAV1].part.JK_TIME = (int16_t)((float)MDX61B.CONTROL2[TRAV1].part.ACC_MSEC / SpdData[TRAV1].fJT);
//    MDX61B.CONTROL2[TRAV1].part.JK_TIME = SpdData[TRAV1].fJT;
	
	MDX61B.CONTROL1[FORK1].part.POSITION = POS_CONTROL[FORK1];
    MDX61B.CONTROL2[FORK1].part.SPEED = SpdData[FORK1].SPEED;
	MDX61B.CONTROL2[FORK1].part.ACC_MSEC = SpdData[FORK1].fACC * 10000;
	MDX61B.CONTROL2[FORK1].part.DEC_MSEC = SpdData[FORK1].fDEC * 10000;
	if(SpdData[FORK1].fJT == 0)	SpdData[FORK1].fJT = 0.2;
	MDX61B.CONTROL2[FORK1].part.JK_TIME = (int16_t)((float)MDX61B.CONTROL2[FORK1].part.ACC_MSEC / SpdData[FORK1].fJT);
	//MDX61B.CONTROL2[FORK1].part.JK_TIME = SpdData[FORK1].fJT;	
	/*
	if(SpdData[FORK1].ACC_MSEC < 0)
		MDX61B.CONTROL2[FORK1].part.ACC_MSEC = -SpdData[FORK1].ACC_MSEC;
	else
		MDX61B.CONTROL2[FORK1].part.ACC_MSEC = SpdData[FORK1].ACC_MSEC;
    
	if(SpdData[FORK1].DEC_MSEC < 0)
		MDX61B.CONTROL2[FORK1].part.DEC_MSEC = -SpdData[FORK1].DEC_MSEC;
	else
		MDX61B.CONTROL2[FORK1].part.DEC_MSEC = SpdData[FORK1].DEC_MSEC;
	*/
	MDX61B.CONTROL1[FORK2].part.POSITION = POS_CONTROL[FORK2];
    MDX61B.CONTROL2[FORK2].part.SPEED = SpdData[FORK2].SPEED;
	MDX61B.CONTROL2[FORK2].part.ACC_MSEC = SpdData[FORK2].fACC * 10000;
	MDX61B.CONTROL2[FORK2].part.DEC_MSEC = SpdData[FORK2].fDEC * 10000;
	
	if(SpdData[FORK2].fJT == 0)	SpdData[FORK2].fJT = 0.2;
	MDX61B.CONTROL2[FORK2].part.JK_TIME = (int16_t)((float)MDX61B.CONTROL2[FORK2].part.ACC_MSEC / SpdData[FORK2].fJT);
		
	/*
	if(SpdData[FORK2].ACC_MSEC < 0)
		MDX61B.CONTROL2[FORK2].part.ACC_MSEC = -SpdData[FORK2].ACC_MSEC;
	else
		MDX61B.CONTROL2[FORK2].part.ACC_MSEC = SpdData[FORK2].ACC_MSEC;
    
	if(SpdData[FORK2].DEC_MSEC < 0)
		MDX61B.CONTROL2[FORK2].part.DEC_MSEC = -SpdData[FORK2].DEC_MSEC;
	else
		MDX61B.CONTROL2[FORK2].part.DEC_MSEC = SpdData[FORK2].DEC_MSEC;
	*/
//     if ((MDX61B.CONTROL1[LIFT].all != OldMDX61B.CONTROL1[LIFT].all) || (MDX61B.CONTROL1[TRAV1].all != OldMDX61B.CONTROL1[TRAV1].all) ||
//         (MDX61B.CONTROL2[LIFT].all != OldMDX61B.CONTROL2[LIFT].all) || (MDX61B.CONTROL2[TRAV1].all != OldMDX61B.CONTROL2[TRAV1].all) ||
// 		(MDX61B.CONTROL1[FORK1].all != OldMDX61B.CONTROL1[FORK1].all) || (MDX61B.CONTROL1[FORK2].all != OldMDX61B.CONTROL1[FORK2].all) ||
// 		(MDX61B.CONTROL2[FORK2].all != OldMDX61B.CONTROL2[FORK2].all) || (MDX61B.CONTROL2[FORK2].all != OldMDX61B.CONTROL2[FORK2].all))
//     {
// 			flgInvWrite = 1;
//         //WriteInvControl();
//         OldMDX61B.CONTROL1[LIFT].all = MDX61B.CONTROL1[LIFT].all;
//         OldMDX61B.CONTROL1[TRAV1].all = MDX61B.CONTROL1[TRAV1].all;
//         OldMDX61B.CONTROL2[LIFT].all = MDX61B.CONTROL2[LIFT].all;
//         OldMDX61B.CONTROL2[TRAV1].all = MDX61B.CONTROL2[TRAV1].all;
// 		//RHS210328
// 		OldMDX61B.CONTROL1[FORK1].all = MDX61B.CONTROL1[FORK1].all;
//         OldMDX61B.CONTROL1[FORK2].all = MDX61B.CONTROL1[FORK2].all;
//         OldMDX61B.CONTROL2[FORK1].all = MDX61B.CONTROL2[FORK1].all;
//         OldMDX61B.CONTROL2[FORK2].all = MDX61B.CONTROL2[FORK2].all;
//     }
//     //SendSYNC();
}


void WriteInvControl(void)
{      
    WriteRXPDO1(2, MDX61B.CONTROL1[LIFT].part.CONTROL, MDX61B.CONTROL1[LIFT].part.POSITION);
    WriteRXPDO2(2, MDX61B.CONTROL2[LIFT].part.SPEED,  MDX61B.CONTROL2[LIFT].part.ACC_MSEC,  MDX61B.CONTROL2[LIFT].part.DEC_MSEC);
    WriteRXPDO1(3, MDX61B.CONTROL1[TRAV1].part.CONTROL, MDX61B.CONTROL1[TRAV1].part.POSITION);
    WriteRXPDO2(3, MDX61B.CONTROL2[TRAV1].part.SPEED,  MDX61B.CONTROL2[TRAV1].part.ACC_MSEC,  MDX61B.CONTROL2[TRAV1].part.DEC_MSEC);
	//RHS210328
	WriteRXPDO1(5, MDX61B.CONTROL1[FORK1].part.CONTROL, MDX61B.CONTROL1[FORK1].part.POSITION);
    WriteRXPDO2(5, MDX61B.CONTROL2[FORK1].part.SPEED,  MDX61B.CONTROL2[FORK1].part.ACC_MSEC,  MDX61B.CONTROL2[FORK1].part.DEC_MSEC);
	WriteRXPDO1(6, MDX61B.CONTROL1[FORK2].part.CONTROL, MDX61B.CONTROL1[FORK2].part.POSITION);
    WriteRXPDO2(6, MDX61B.CONTROL2[FORK2].part.SPEED,  MDX61B.CONTROL2[FORK2].part.ACC_MSEC,  MDX61B.CONTROL2[FORK2].part.DEC_MSEC);
}


void CAN1_RX0_IRQHandler(void)
{
    while(CAN_GetFlagStatus(CAN1, CAN_FLAG_FMP0))
    {
        cnt_InvStat0++;
        CAN_Receive(CAN1, CAN_FIFO0, &RxMessage);
		switch (RxMessage.FMI)
        {
            case 0 :    // 승강
            case 1 :    // 주행1
            case 2 :    // 주행2
				MDX61B.STATE1[RxMessage.FMI].part.STATE = (uint16_t) RxMessage.Data[0] | ((uint16_t) RxMessage.Data[1] << 8);
				MDX61B.STATE1[RxMessage.FMI].part.POSITION = (uint32_t) RxMessage.Data[4] | ((uint32_t) RxMessage.Data[5] << 8) | ((uint32_t) RxMessage.Data[2] << 16) | ((uint32_t) RxMessage.Data[3] << 24);
				
				POS_STATE[RxMessage.FMI] = MDX61B.STATE1[RxMessage.FMI].part.POSITION - MdxDogPosiOffset[RxMessage.FMI];    // -OFFSET
				break;
			//RHS210330
			case 3 :		
			case 4 :		//FORK1
			case 5 :		//FORK2
				MDX61B.STATE1[RxMessage.FMI-1].part.STATE = (uint16_t) RxMessage.Data[0] | ((uint16_t) RxMessage.Data[1] << 8);
				MDX61B.STATE1[RxMessage.FMI-1].part.POSITION = (uint32_t) RxMessage.Data[4] | ((uint32_t) RxMessage.Data[5] << 8) | ((uint32_t) RxMessage.Data[2] << 16) | ((uint32_t) RxMessage.Data[3] << 24);
				
				POS_STATE[RxMessage.FMI-1] = MDX61B.STATE1[RxMessage.FMI-1].part.POSITION - MdxDogPosiOffset[RxMessage.FMI-1];    // -OFFSET
				break;
		}		
    }
}


void CAN1_RX1_IRQHandler(void)
{
    while(CAN_GetFlagStatus(CAN1, CAN_FLAG_FMP1))
    {
        cnt_InvStat1++;
        CAN_Receive(CAN1, CAN_FIFO1, &RxMessage);
        switch (RxMessage.FMI)
        {
            case 0 :    // 승강
            case 1 :    // 주행1
            case 2 :    // 주행2
				MDX61B.STATE2[RxMessage.FMI].part.SPEED = (uint16_t) RxMessage.Data[0] | ((uint16_t) RxMessage.Data[1] << 8);
                MDX61B.STATE2[RxMessage.FMI].part.POSERROR = (uint16_t) RxMessage.Data[2] | ((uint16_t) RxMessage.Data[3] << 8);
                MDX61B.STATE2[RxMessage.FMI].part.CURRENT = (uint16_t) RxMessage.Data[4] | ((uint16_t) RxMessage.Data[5] << 8);
				break;
//RHS190829
			case 3 :	// 포크1
			case 4 :	// 포크2
			case 5 :	
                MDX61B.STATE2[RxMessage.FMI-1].part.SPEED = (uint16_t) RxMessage.Data[0] | ((uint16_t) RxMessage.Data[1] << 8);
                MDX61B.STATE2[RxMessage.FMI-1].part.POSERROR = (uint16_t) RxMessage.Data[2] | ((uint16_t) RxMessage.Data[3] << 8);
                MDX61B.STATE2[RxMessage.FMI-1].part.CURRENT = (uint16_t) RxMessage.Data[4] | ((uint16_t) RxMessage.Data[5] << 8);
//RHS190829
//                MDX61B.STATE2[RxMessage.FMI].part.CURRENT = (uint16_t) RxMessage.Data[2] | ((uint16_t) RxMessage.Data[3] << 8);            
//                MDX61B.STATE2[RxMessage.FMI].part.UTILISATION = (uint16_t) RxMessage.Data[4] | ((uint16_t) RxMessage.Data[5] << 8);
                break;
            
            case 6 :    // 승강 SDO
            case 7 :    // 주행 SDO
                cnt_TXSDO++;
                TXSDO[0][0]  = (uint32_t)RxMessage.Data[0] + ((uint32_t)RxMessage.Data[1] << 8) + ((uint32_t)RxMessage.Data[2] << 16) + ((uint32_t)RxMessage.Data[3] << 24);
                TXSDO[0][1]  = (uint32_t)RxMessage.Data[4] + ((uint32_t)RxMessage.Data[5] << 8) + ((uint32_t)RxMessage.Data[6] << 16) + ((uint32_t)RxMessage.Data[7] << 24);            
                break;
        }
    }
}


void CanopenTest (void)
{
    // CANopen 테스트 프로그램
    if (CanTestFlag == 1)   //CANopen Operation모드로 변경
    {
        TxMessage.StdId = 0x000;
        TxMessage.Data[0] = 0x01;
        TxMessage.Data[1] = 0x00;       // 모든 Node 적용
        TxMessage.DLC = 2;
    
        CAN_Transmit(CAN1, &TxMessage);
    }
     else   if (CanTestFlag == 7)   //CANopen Pre_Operation모드로 변경
    {
        TxMessage.StdId = 0x000;
        TxMessage.Data[0] = 0x80;
        TxMessage.Data[1] = 0x00;       // 모든 Node 적용
        TxMessage.DLC = 2;
    
        CAN_Transmit(CAN1, &TxMessage);
    }
    
    else if (CanTestFlag == 2)      // 인버터 파라메터 읽기
    {
        TEST_RXCANDATA = InvParameterReadAccess(TEST_CanIndex, TEST_CANopenID, 0x31);
    }
    else if (CanTestFlag == 3)      // 인버터 파라메터 쓰기
    {
         InvParameterWriteAccess(TEST_CanIndex, TEST_CANopenID, TEST_CanData, 0x33);
    }
    else if (CanTestFlag == 4)      // CANopen Data 읽기
    {
        TEST_RXCANDATA = PdoReadAccess(TEST_CanIndex,  TEST_CANopenID);
        //예) TX-PDO1 Comm. Para. : 0x180101(COB-ID), 2(LIFT)
    }
    else if (CanTestFlag == 5)      // CANopen Data 쓰기
    {
        PdoWriteAccess(TEST_CanIndex, TEST_CANopenID, TEST_CanData, TEST_CanNumByte);
        // 예) TX-PDO1 Comm. Para : 0x180101(COB-ID), 2(LIFT), 0x40000282(data), 4(32=8*4)
    }
    else if (CanTestFlag == 6)      // CONTROL data Update
    {
        //UpdateInvStatus();
        
        WriteRXPDO1(2, MDX61B.CONTROL1[LIFT].part.CONTROL, MDX61B.CONTROL1[LIFT].part.POSITION);
        WriteRXPDO2(2, MDX61B.CONTROL2[LIFT].part.SPEED,  MDX61B.CONTROL2[LIFT].part.ACC_MSEC,  MDX61B.CONTROL2[LIFT].part.DEC_MSEC);//RHS190829
        WriteRXPDO1(3, MDX61B.CONTROL1[TRAV1].part.CONTROL, MDX61B.CONTROL1[TRAV1].part.POSITION);
        while ((CAN_TransmitStatus(CAN1, 0) != CAN_TxStatus_Ok) && (CAN_TransmitStatus(CAN1, 1) != CAN_TxStatus_Ok) && (CAN_TransmitStatus(CAN1, 2) != CAN_TxStatus_Ok));
        WriteRXPDO2(3, MDX61B.CONTROL2[TRAV1].part.SPEED,  MDX61B.CONTROL2[TRAV1].part.ACC_MSEC,  MDX61B.CONTROL2[TRAV1].part.DEC_MSEC);        //RHS190829
        while ((CAN_TransmitStatus(CAN1, 0) != CAN_TxStatus_Ok) && (CAN_TransmitStatus(CAN1, 1) != CAN_TxStatus_Ok) && (CAN_TransmitStatus(CAN1, 2) != CAN_TxStatus_Ok));
        WriteRXPDO1(4, MDX61B.CONTROL1[FORK1].part.CONTROL, MDX61B.CONTROL1[FORK1].part.POSITION);
        while ((CAN_TransmitStatus(CAN1, 0) != CAN_TxStatus_Ok) && (CAN_TransmitStatus(CAN1, 1) != CAN_TxStatus_Ok) && (CAN_TransmitStatus(CAN1, 2) != CAN_TxStatus_Ok));
        WriteRXPDO2(4, MDX61B.CONTROL2[FORK1].part.SPEED,  MDX61B.CONTROL2[FORK1].part.ACC_MSEC,  MDX61B.CONTROL2[FORK1].part.DEC_MSEC);        //RHS190829
        while ((CAN_TransmitStatus(CAN1, 0) != CAN_TxStatus_Ok) && (CAN_TransmitStatus(CAN1, 1) != CAN_TxStatus_Ok) && (CAN_TransmitStatus(CAN1, 2) != CAN_TxStatus_Ok));
        WriteRXPDO1(5, MDX61B.CONTROL1[FORK2].part.CONTROL, MDX61B.CONTROL1[FORK2].part.POSITION);
        while ((CAN_TransmitStatus(CAN1, 0) != CAN_TxStatus_Ok) && (CAN_TransmitStatus(CAN1, 1) != CAN_TxStatus_Ok) && (CAN_TransmitStatus(CAN1, 2) != CAN_TxStatus_Ok));
        WriteRXPDO2(5, MDX61B.CONTROL2[FORK2].part.SPEED,  MDX61B.CONTROL2[FORK2].part.ACC_MSEC,  MDX61B.CONTROL2[FORK2].part.DEC_MSEC);        //RHS190829
        while ((CAN_TransmitStatus(CAN1, 0) != CAN_TxStatus_Ok) && (CAN_TransmitStatus(CAN1, 1) != CAN_TxStatus_Ok) && (CAN_TransmitStatus(CAN1, 2) != CAN_TxStatus_Ok));
        
		SendSYNC();
    }
    CanTestFlag = 0;
}


void CANopenOperationMode(uint16_t  mode)
{
    uint32_t    cnt = 0;

    if (mode)       //CANopen Operation모드로 변경
    {
        TxMessage.StdId = 0x000;
        TxMessage.Data[0] = 0x01;
        TxMessage.Data[1] = 0x00;       // 모든 Node 적용
        TxMessage.DLC = 2;
    }
    else            //CANopen Pre_Operation모드로 변경
    {
        TxMessage.StdId = 0x000;
        TxMessage.Data[0] = 0x80;
        TxMessage.Data[1] = 0x00;       // 모든 Node 적용
        TxMessage.DLC = 2;
    }
    
    while(CAN_Transmit(CAN1, &TxMessage) == CAN_TxStatus_NoMailBox)
    {
        if (cnt++ > 0xFFFF)
        {
            FaultRaise (94, 1);    // FLT94-1
            cnt = 0;
            break;
        }
    }
    
    CanopenMode = mode;
}


void SetLtJerkTime(uint16_t TIME)
{
        InvParameterWriteAccess (JERKTIME, ID_INV1, (uint32_t)((float)TIME * 10.f), WRITE_PARA_VLT_4BYTE);
        JerkTime[LIFT] = TIME;
}
void SetTrJerkTime(uint16_t TIME)//RHS190425
{
        InvParameterWriteAccess (JERKTIME, ID_INV2, (uint32_t)((float)TIME * 10.f), WRITE_PARA_VLT_4BYTE);
        JerkTime[TRAV1] = TIME;
}

void SetFk1JerkTime(uint16_t TIME)//
{
        InvParameterWriteAccess (JERKTIME, ID_INV4, (uint32_t)((float)TIME * 10.f), WRITE_PARA_VLT_4BYTE);
        JerkTime[FORK1] = TIME;
}
void SetFk2JerkTime(uint16_t TIME)//
{
        InvParameterWriteAccess (JERKTIME, ID_INV5, (uint32_t)((float)TIME * 10.f), WRITE_PARA_VLT_4BYTE);
        JerkTime[FORK2] = TIME;
}


void SetOperationMode(uint16_t MODE)//RHS190509
{
        InvParameterWriteAccess (OPERATION_MODE, ID_INV1, (uint32_t)((float)MODE), WRITE_PARA_VLT_4BYTE);
        JerkTime[TRAV1] = MODE;
}

void InitMdxRxPdo (void)
{    
    static int32_t  step = 0;   //hsh180703
    
    switch (step)
    {
        case    0 :
            flg_InvParaChg = 1;
            CANopenOperationMode(0);    // Pre-Operation Mode
            step = 1;
            break;
        
        case    1 :
            PdoWriteAccess(0x180101, 2, 0x40000282, 4);   
            PdoWriteAccess(0x180101, 3, 0x40000283, 4);
            PdoWriteAccess(0x180101, 4, 0x40000284, 4);
			PdoWriteAccess(0x180101, 5, 0x40000285, 4);		//RHS210328
            step = 2;
            break;
        
        case    2 :
            CANopenOperationMode(1);    // Operation Mode
            flg_InvParaChg = 0;
            flgInitMdxRxPdo = 0;
            step = 0;
            break;
    }
}


void SetMdxParameter (uint32_t INV, uint32_t ITEM)
{   
    switch (SetMdxParaStep)
    {
        case    0 :
            MCU_DO.bit.LIHB = 0;
            MCU_DO.bit.T1IHB = 0;
            MCU_DO.bit.T2IHB = 0;
            MCU_DO.bit.F1IHB = 0;
            MCU_DO.bit.F2IHB = 0;
		
            flg_InvParaChg = 1;
            SetMdxParaStep = 1;
            break;
        
        case    1 :
            if (ITEM == 0xFFFF)     // 전체 쓰기
            {
                switch (INV)
                {
                    case    0 :     // LIFT
                        for (int32_t i = 1; i <= 12 ; i++)
                        {
                            InvParameterWriteVerify(MDX_DATA_List[INV][i].Index, (ID_INV1 + INV), MDX_DATA_List[INV][i].Value, WRITE_PARA + ((MDX_DATA_List[INV][i].DataLength - 1) << 4));
							TEMP_[8] = 6;
                        }
                        // 13번 JerkTime 2 제외
                        for (int32_t i = 14; i <= 20 ; i++)
                        {
                            InvParameterWriteVerify(MDX_DATA_List[INV][i].Index, (ID_INV1 + INV), MDX_DATA_List[INV][i].Value, WRITE_PARA + ((MDX_DATA_List[INV][i].DataLength - 1) << 4));
							TEMP_[8] = 7;
                        }                        
                        // LIFT REFERENCE OFFSET
                        if (*pCtrlType[LIFT] == 0)
                        {
                            InvParameterWriteVerify(MDX_DATA_List[LIFT][MDX_ITEM_REFERENCE_OFFSET].Index, ID_INV1, MDX_DATA_List[LIFT][MDX_ITEM_REFERENCE_OFFSET].Value, WRITE_PARA + ((MDX_DATA_List[LIFT][MDX_ITEM_REFERENCE_OFFSET].DataLength - 1) << 4));
							TEMP_[8] = 8;
                        }
                        break;
                    case    1 :     // TRAV1
                        for (int32_t i = 1; i <= 12 ; i++)
                        {
                            InvParameterWriteVerify(MDX_DATA_List[INV][i].Index, (ID_INV1 + INV), MDX_DATA_List[INV][i].Value, WRITE_PARA + ((MDX_DATA_List[INV][i].DataLength - 1) << 4));
							TEMP_[8] = 9;
                        }
                        // 13번 JerkTime 2 제외
                        for (int32_t i = 14; i <= 20 ; i++)
                        {
                            InvParameterWriteVerify(MDX_DATA_List[INV][i].Index, (ID_INV1 + INV), MDX_DATA_List[INV][i].Value, WRITE_PARA + ((MDX_DATA_List[INV][i].DataLength - 1) << 4));
							TEMP_[8] = 10;
                        }
#ifdef  __USE_MDX_FK                        
                        /*RHS210610	for (int32_t i = 21; i <= 26 ; i++)
                        {
                            InvParameterWriteVerify(MDX_DATA_List[TRAV1][i].Index, (ID_INV2), MDX_DATA_List[TRAV1][i].Value, WRITE_PARA + ((MDX_DATA_List[TRAV1][i].DataLength - 1) << 4));
                        }*/
#endif                        
                        break;
                    case    0xF :   // LIFT + TRAV1
                        for (int32_t i = 1; i <= 12 ; i++)
                        {
                            InvParameterWriteVerify(MDX_DATA_List[LIFT][i].Index, (ID_INV1), MDX_DATA_List[LIFT][i].Value, WRITE_PARA + ((MDX_DATA_List[LIFT][i].DataLength - 1) << 4));
							TEMP_[8] = 11;
                            InvParameterWriteVerify(MDX_DATA_List[TRAV1][i].Index, (ID_INV2), MDX_DATA_List[TRAV1][i].Value, WRITE_PARA + ((MDX_DATA_List[TRAV1][i].DataLength - 1) << 4));
							TEMP_[8] = 12;
                        }
                        for (int32_t i = 14; i <= 20 ; i++)
                        {
                            InvParameterWriteVerify(MDX_DATA_List[LIFT][i].Index, (ID_INV1), MDX_DATA_List[LIFT][i].Value, WRITE_PARA + ((MDX_DATA_List[LIFT][i].DataLength - 1) << 4));
							TEMP_[8] = 13;
                            InvParameterWriteVerify(MDX_DATA_List[TRAV1][i].Index, (ID_INV2), MDX_DATA_List[TRAV1][i].Value, WRITE_PARA + ((MDX_DATA_List[TRAV1][i].DataLength - 1) << 4));
							TEMP_[8] = 14;
                        }
#ifdef  __USE_MDX_FK                        
                        /*RHS210610 for (int32_t i = 21; i <= 26 ; i++)
                        {
                            InvParameterWriteVerify(MDX_DATA_List[TRAV1][i].Index, (ID_INV2), MDX_DATA_List[TRAV1][i].Value, WRITE_PARA + ((MDX_DATA_List[TRAV1][i].DataLength - 1) << 4));
                        }*/
#endif
                        // LIFT REFERENCE OFFSET
                        if (*pCtrlType[LIFT] == 0)
                        {
                            InvParameterWriteVerify(MDX_DATA_List[LIFT][MDX_ITEM_REFERENCE_OFFSET].Index, ID_INV1, MDX_DATA_List[LIFT][MDX_ITEM_REFERENCE_OFFSET].Value, WRITE_PARA + ((MDX_DATA_List[LIFT][MDX_ITEM_REFERENCE_OFFSET].DataLength - 1) << 4));
							TEMP_[8] = 15;
                        }
                        break;
                }
            }
            else        // 선택 쓰기
            {
                switch (ITEM)
                {
                    
                    case    MDX_ITEM_RAMP_T11_DOWN_CW :
                    case    MDX_ITEM_RAMP_T11_DOWN_CCW :
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_RAMP_T11_DOWN_CW].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_RAMP_T11_DOWN_CW].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_RAMP_T11_DOWN_CW].DataLength - 1) << 4));
						TEMP_[8] = 16;
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_RAMP_T11_DOWN_CCW].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_RAMP_T11_DOWN_CCW].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_RAMP_T11_DOWN_CCW].DataLength - 1) << 4));
						TEMP_[8] = 17;
                        break;
                    case    MDX_ITEM_STOP_RAMP_T13 :
                    case    MDX_ITEM_EMG_RAMP_T14 :
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_STOP_RAMP_T13].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_STOP_RAMP_T13].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_STOP_RAMP_T13].DataLength - 1) << 4));
						TEMP_[8] = 18;
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_EMG_RAMP_T14].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_EMG_RAMP_T14].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_EMG_RAMP_T14].DataLength - 1) << 4));
						TEMP_[8] = 19;
                        break;
                    case    MDX_ITEM_BIN_DI04 :
                    case    MDX_ITEM_BIN_DI05 :
/*//                        InvParameterWriteVerify(MDX_DATA_List[LIFT][MDX_ITEM_BIN_DI04].Index, (ID_INV1), MDX_DATA_List[LIFT][MDX_ITEM_BIN_DI04].Value, WRITE_PARA + ((MDX_DATA_List[LIFT][MDX_ITEM_BIN_DI04].DataLength - 1) << 4));
                        InvParameterWriteVerify(MDX_DATA_List[LIFT][MDX_ITEM_BIN_DI05].Index, (ID_INV1), MDX_DATA_List[LIFT][MDX_ITEM_BIN_DI05].Value, WRITE_PARA + ((MDX_DATA_List[LIFT][MDX_ITEM_BIN_DI05].DataLength - 1) << 4));
						TEMP_[8] = 20;
 //                       InvParameterWriteVerify(MDX_DATA_List[TRAV1][MDX_ITEM_BIN_DI04].Index, (ID_INV2), MDX_DATA_List[TRAV1][MDX_ITEM_BIN_DI04].Value, WRITE_PARA + ((MDX_DATA_List[TRAV1][MDX_ITEM_BIN_DI04].DataLength - 1) << 4));
                        InvParameterWriteVerify(MDX_DATA_List[TRAV1][MDX_ITEM_BIN_DI05].Index, (ID_INV2), MDX_DATA_List[TRAV1][MDX_ITEM_BIN_DI05].Value, WRITE_PARA + ((MDX_DATA_List[TRAV1][MDX_ITEM_BIN_DI05].DataLength - 1) << 4));
						TEMP_[8] = 21;RHS221213*/
                        break;
                    /*case    MDX_ITEM_RAMP_T21_UP_CW :
                    case    MDX_ITEM_RAMP_T21_UP_CCW :
                    case    MDX_ITEM_RAMP_T22_UPDOWN :
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_RAMP_T21_UP_CW].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_RAMP_T21_UP_CW].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_RAMP_T21_UP_CW].DataLength - 1) << 4));
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_RAMP_T21_UP_CCW].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_RAMP_T21_UP_CCW].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_RAMP_T21_UP_CCW].DataLength - 1) << 4));
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_RAMP_T22_UPDOWN].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_RAMP_T22_UPDOWN].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_RAMP_T22_UPDOWN].DataLength - 1) << 4));
                        break;
                    case    MDX_ITEM_RAMP_T21_DOWN_CW :
                    case    MDX_ITEM_RAMP_T21_DOWN_CCW :
                    case    MDX_ITEM_STOP_RAMP_T23 :
                    case    MDX_ITEM_EMG_RAMP_T24 :                        
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_RAMP_T21_DOWN_CW].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_RAMP_T21_DOWN_CW].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_RAMP_T21_DOWN_CW].DataLength - 1) << 4));
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_RAMP_T21_DOWN_CCW].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_RAMP_T21_DOWN_CCW].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_RAMP_T21_DOWN_CCW].DataLength - 1) << 4));
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_STOP_RAMP_T23].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_STOP_RAMP_T23].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_STOP_RAMP_T23].DataLength - 1) << 4));
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_EMG_RAMP_T24].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_EMG_RAMP_T24].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_EMG_RAMP_T24].DataLength - 1) << 4));
                        break;
                    case    MDX_ITEM_SETPOINT_N11 :
                    case    MDX_ITEM_SETPOINT_N21 :
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N11].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N11].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N11].DataLength - 1) << 4));
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N21].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N21].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N21].DataLength - 1) << 4));
                        break;
                    case    MDX_ITEM_SETPOINT_N12 :
                    case    MDX_ITEM_SETPOINT_N22 :
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N12].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N12].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N12].DataLength - 1) << 4));
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N22].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N22].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N22].DataLength - 1) << 4));
                        break;
                    case    MDX_ITEM_SETPOINT_N13 :
                    case    MDX_ITEM_SETPOINT_N23 :
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N13].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N13].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N13].DataLength - 1) << 4));
                        InvParameterWriteVerify(MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N23].Index, (ID_INV1 + INV), MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N23].Value, WRITE_PARA + ((MDX_DATA_List[INV][MDX_ITEM_SETPOINT_N23].DataLength - 1) << 4));
                        break;RHS210610*/

                    default :
                        if(INV == FORK1)
						{
							InvParameterWriteVerify(MDX_DATA_List[INV][ITEM].Index, (ID_INV1 + FORK1), MDX_DATA_List[INV][ITEM].Value, WRITE_PARA + ((MDX_DATA_List[INV][ITEM].DataLength - 1) << 4));
							InvParameterWriteVerify(MDX_DATA_List[INV][ITEM].Index, (ID_INV1 + FORK2), MDX_DATA_List[INV][ITEM].Value, WRITE_PARA + ((MDX_DATA_List[INV][ITEM].DataLength - 1) << 4));
						}
						else
						{							
							InvParameterWriteVerify(MDX_DATA_List[INV][ITEM].Index, (ID_INV1 + INV), MDX_DATA_List[INV][ITEM].Value, WRITE_PARA + ((MDX_DATA_List[INV][ITEM].DataLength - 1) << 4));
						}					
					
						TEMP_[8] = 22;
                        break;
                }
            }
            SetMdxParaStep = 2;
            break;
        
        case    2 :    
            MCU_DO.bit.LIHB = 1;
            MCU_DO.bit.T1IHB = 1;
            MCU_DO.bit.T2IHB = 1;
			MCU_DO.bit.F1IHB = 1;	//RHS210328
			MCU_DO.bit.F2IHB = 1;
            flg_InvParaChg = 0;
            SetMdxParaItem = 0;
            SetMdxParaStep = 0;
            break;
    }
}


void InvParameterWriteVerify (uint32_t index, uint32_t ID, uint32_t data, uint32_t service)
{
    int32_t VerifyData;
    
    InvParameterWriteAccess(index, ID, data, service);      // Write parameter
    VerifyData = InvParameterReadAccess(index, ID, ((service & 0xF0) + 0x01));
    
    if ((VerifyData - data) != 0)
    {
        if (ID == ID_INV2)
            FaultRaise (93, 2);     // FLT93-2
        else
            FaultRaise (94, 2);     // FLT94-2
    }
    
    flg_InvParaChg = 0;
}


#endif
