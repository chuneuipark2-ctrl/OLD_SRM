
/* ----------------------- Platform includes --------------------------------*/
#include "port.h"

/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mbport.h"

/* ----------------------- Static variables ---------------------------------*/
UCHAR           ucGIEWasEnabled = FALSE;
UCHAR           ucCriticalNesting = 0x00;
int16_t test1, test2;
/* ----------------------- Start implementation -----------------------------*/
void
vMBPortSerialEnable( BOOL xRxEnable, BOOL xTxEnable )
{
 //   ENTER_CRITICAL_SECTION(  );
    if( xRxEnable )
    {
        USART_ITConfig(UART5, USART_IT_RXNE, ENABLE);
    }
    else
    {
       USART_ITConfig(UART5, USART_IT_RXNE, DISABLE);
    }
    if( xTxEnable )
    {
       USART_ITConfig(UART5, USART_IT_TXE, ENABLE);
			
#ifdef RTS_ENABLE
        RTS_HIGH;
#endif
    }
    else
    {
       USART_ITConfig(UART5, USART_IT_TXE, DISABLE);
    }
 //   EXIT_CRITICAL_SECTION(  );
}

BOOL
xMBPortSerialInit(UCHAR ucPORT, ULONG ulBaudRate, UCHAR ucDataBits, eMBParity eParity)
{
    NVIC_InitTypeDef        NVIC_InitStructure;
    GPIO_InitTypeDef        GPIO_InitStructure;
    USART_InitTypeDef       USART_InitStructure;
    USART_ClockInitTypeDef  USART_ClockInitStructure;

    (void)ucPORT;

    RCC_APB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE);
    RCC_APB1PeriphClockCmd(RCC_AHB1Periph_GPIOD,ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_APB1Periph_UART5,ENABLE);
    
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource12 ,GPIO_AF_UART5);
	GPIO_PinAFConfig(GPIOD, GPIO_PinSource2 ,GPIO_AF_UART5);

    GPIO_StructInit(&GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    USART_DeInit(UART5);

    USART_ClockStructInit(&USART_ClockInitStructure);

    USART_ClockInit(UART5,&USART_ClockInitStructure);

    USART_InitStructure.USART_BaudRate=(uint32_t)ulBaudRate;

    if(ucDataBits==9)
        USART_InitStructure.USART_WordLength=USART_WordLength_9b;
    else
        USART_InitStructure.USART_WordLength=USART_WordLength_8b;

    USART_InitStructure.USART_StopBits=USART_StopBits_1;

    switch(eParity)
    {
    case MB_PAR_NONE:
        USART_InitStructure.USART_Parity=USART_Parity_No;
        break;
    case MB_PAR_ODD:
        USART_InitStructure.USART_Parity=USART_Parity_Odd;
        break;
    case MB_PAR_EVEN:
        USART_InitStructure.USART_Parity=USART_Parity_Even;
        break;
    default:
        USART_InitStructure.USART_Parity=USART_Parity_No;
        break;
    };

    USART_InitStructure.USART_Mode=USART_Mode_Rx|USART_Mode_Tx;
    USART_InitStructure.USART_HardwareFlowControl=USART_HardwareFlowControl_None;

    USART_Init(UART5,&USART_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel=UART5_IRQn;           /* Ã¤³Î */
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0;   /* ¿ì¼±¼øÀ§ */
    NVIC_InitStructure.NVIC_IRQChannelSubPriority=0;          /* ¼ö¼±¼øÀ§ ÇÏÀ§±×·ì */
    NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;             /* Ã¤³ÎÆ÷ÇÔ */
    NVIC_Init(&NVIC_InitStructure);                             /* ÃÊ±âÈ­ */

    USART_Cmd(UART5,ENABLE);

    vMBPortSerialEnable(TRUE,TRUE);

    return TRUE;
}

// BOOL
// xMBPortSerialInit( UCHAR ucPort, ULONG ulBaudRate, UCHAR ucDataBits, eMBParity eParity )
// {
// BOOL                                                 bInitialized = TRUE;
// GPIO_InitTypeDef                               GPIO_InitStruct; 
// USART_InitTypeDef                            USART_InitStructure;

// 	RCC_AHB1PeriphClockCmd(RCC_APB1Periph_UART4 | RCC_AHB1Periph_GPIOC | RCC_AHB1Periph_GPIOG, ENABLE);
// 	
// 	GPIO_PinAFConfig(GPIOC, GPIO_PinSource10 ,GPIO_AF_UART4);
//   GPIO_PinAFConfig(GPIOC, GPIO_PinSource11 ,GPIO_AF_UART4);
// 	
// 	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;
// 	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10;
// 	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
// 	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
// 	GPIO_Init(GPIOC,&GPIO_InitStruct);

// 	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;
// 	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;
// 	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
// 	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
// 	GPIO_Init(GPIOC,&GPIO_InitStruct);

// 	USART_InitStructure.USART_BaudRate = ulBaudRate;
// 	switch ( eParity )
// 	{
// 	case MB_PAR_NONE:
// 		USART_InitStructure.USART_Parity = USART_Parity_No;
// 		break;
// 	case MB_PAR_ODD:
// 		USART_InitStructure.USART_Parity = USART_Parity_Odd;
// 		break;
// 	case MB_PAR_EVEN:
// 		USART_InitStructure.USART_Parity = USART_Parity_Even;
// 		break;
// 	}
// 	switch ( ucDataBits )
// 	{
// 	case 8:
// 		if(eParity==MB_PAR_NONE)
// 		USART_InitStructure.USART_WordLength = USART_WordLength_8b;
// 		else
// 		USART_InitStructure.USART_WordLength = USART_WordLength_9b;
// 		break;
// 	case 7:
// 		break;
// 	default:
// 		bInitialized = FALSE;
// 	}
// 	if( bInitialized )
// 	{
// 		ENTER_CRITICAL_SECTION(  );
// 		USART_InitStructure.USART_StopBits = USART_StopBits_1;
// 		USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
// 		USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
// 		USART_Init(UART4, &USART_InitStructure);
// 		USART_Cmd(UART4, ENABLE);
// 		EXIT_CRITICAL_SECTION(  );
// 	}
// 	return bInitialized;
// }

// BOOL
// xMBPortSerialPutByte( CHAR ucByte )
// {
// 	USART_SendData(UART4, ucByte);
// 	while(USART_GetFlagStatus(UART4, USART_FLAG_TXE) == 0);  
//     return TRUE;
// }

BOOL
xMBPortSerialPutByte(CHAR ucByte)
{
    USART_SendData(UART5,(uint16_t)ucByte);
    return TRUE;
}

BOOL
xMBPortSerialGetByte(CHAR*pucByte)
{
    *pucByte=(CHAR)USART_ReceiveData(UART5);
    return TRUE;
}

// BOOL
// xMBPortSerialGetByte( CHAR * pucByte )
// {
// 	USART_ClearFlag(UART4, USART_IT_RXNE) ;				 
// //	while(USART_GetFlagStatus(USART1, USART_IT_RXNE) == 0);  //µÈ´ý½ÓÊÕ±êÖ¾	
//     *pucByte = (u8)USART_ReceiveData(UART4);	//»ñÈ¡½ÓÊÕBUFFERµÄÊý¾Ý
//     return TRUE;
// }

void UART5_IRQHandler(void)
{
    if(USART_GetITStatus(UART5,USART_IT_RXNE)!=RESET)
    {
			test1++;
        USART_ClearITPendingBit(UART5,USART_IT_RXNE);
        pxMBFrameCBByteReceived();

    }
    if(USART_GetITStatus(UART5,USART_IT_TXE)!=RESET)
    {
			test2++;
        USART_ClearITPendingBit(UART5,USART_IT_TXE);
        pxMBFrameCBTransmitterEmpty();
    }
}

// {

// 	if(USART_GetITStatus(UART4,USART_IT_TXE))
// 	{
// 	    pxMBFrameCBTransmitterEmpty(  );
// 	}
// 	else if(USART_GetITStatus(UART4,USART_IT_RXNE))
// 	{
// 		pxMBFrameCBByteReceived(  );
// 	}
// }

void
EnterCriticalSection( void )
{
  __disable_irq();
}

void
ExitCriticalSection( void )
{
  __enable_irq();
}
