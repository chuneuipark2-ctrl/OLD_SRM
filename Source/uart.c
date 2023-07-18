#include    "base.h"

uint32_t Uart1TxPos, Uart1TxSize;
uint32_t uart1_state;

void InitUART1(void)
{
    USART_InitTypeDef   USART_InitStructure;
	GPIO_InitTypeDef    GPIO_InitStructure;
	NVIC_InitTypeDef    NVIC_InitStructure;

	/* Now the USART_InitStruct is used to define the 	 * properties of USART1 	 */
	USART_InitStructure.USART_BaudRate = 19200;	                                    // the baudrate is set to the value we passed into this init function
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;	                    // we want the data frame size to be 8 bits (standard)
	USART_InitStructure.USART_StopBits = USART_StopBits_1;		                    // we want 1 stop bit (standard)
	USART_InitStructure.USART_Parity = USART_Parity_No;		
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None; // we don't want flow control (standard)
	USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;                 // we want to enable the transmitter and the receiver
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
	
	GPIO_PinAFConfig(GPIOB, GPIO_PinSource6, GPIO_AF_USART1);
	GPIO_PinAFConfig(GPIOB, GPIO_PinSource7, GPIO_AF_USART1);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;		    // we want to configure the USART1 interrupts
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;   // this sets the priority group of the USART1 interrupts
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;		    // this sets the subpriority inside the group
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			    // the USART1 interrupts are globally enabled
	NVIC_Init(&NVIC_InitStructure);						        // the properties are passed to the NVIC_Init function 
	
	USART_Init(USART1, &USART_InitStructure);					// again all the properties are passed to the USART_Init function
	USART_Cmd(USART1, ENABLE);                                  // finally this enables the complete USART1 peripheral	
}

void InitUART3 (void)
{
    USART_InitTypeDef   USART_InitStructure;
	GPIO_InitTypeDef    GPIO_InitStructure;
	//NVIC_InitTypeDef    NVIC_InitStructure;

	/* USARTx configured as follows:
		- BaudRate = 115200 baud  
		- Word Length = 8 Bits
		- One Stop Bit
		- No parity
		- Hardware flow control disabled (RTS and CTS signals)
		- Receive and transmit enabled
  */
	USART_StructInit (&USART_InitStructure); 
	USART_InitStructure.USART_BaudRate = 115200;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
   
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);						// Enable GPIO clock
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);					// Enable UART clock

    GPIO_PinAFConfig(GPIOB, GPIO_PinSource10, GPIO_AF_USART3);			// Connect PXx to USARTx_Tx
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource11, GPIO_AF_USART3);			// Connect PXx to USARTx_Rx
  
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
    
  
	USART_Init (USART3, &USART_InitStructure);       								// USART configuration
	//USART_ITConfig (USART3, USART_IT_RXNE, ENABLE); 							// Enable USARTy Receive and Transmit interrupts
	USART_Cmd (USART3, ENABLE);                      								// Enable USART
	//NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
    
    USART_DMACmd(USART3, USART_DMAReq_Rx, ENABLE);              // Enable USART3 DMA Receiver
  
/* 
   // Uart Buffer Reset
   m_pComPort[port]->rsRear = 0;
   m_pComPort[port]->rsFront = m_pComPort[port]->rsRear;

   // Enable the USART Interrupt
   NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
   NVIC_InitStructure.NVIC_IRQChannelCmd         = ENABLE;
   NVIC_Init (&NVIC_InitStructure);
   */
}


void InitUART5(void) 
{ 
    
    USART_InitTypeDef   USART_InitStructure;
	GPIO_InitTypeDef    GPIO_InitStructure;
   
    /* USARTx configured as follow: 
         - BaudRate = 19200 baud   
         - Word Length = 8 Bits 
         - One Stop Bit 
         - even parity 
         - Hardware flow control disabled (RTS and CTS signals) 
         - Receive and transmit enabled 
   */ 
    USART_StructInit (&USART_InitStructure); 
	USART_InitStructure.USART_BaudRate = 19200;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;    
    
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART5, ENABLE); 
	 
	GPIO_PinAFConfig(GPIOC, GPIO_PinSource12 ,GPIO_AF_UART5);
	GPIO_PinAFConfig(GPIOD, GPIO_PinSource2 ,GPIO_AF_UART5);

	 
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    GPIO_Init(GPIOD, &GPIO_InitStructure);
    
   /* Configure the USARTx */  
	 USART_Init(UART5, &USART_InitStructure);
   /* Enable the USARTx */ 
	 USART_Cmd(UART5, ENABLE);    
 } 

 
 void Uart1Enable(uint32_t UartRxEnable, uint32_t UartTxEnable)
{   
    if(UartRxEnable)
    {
        USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
    }
    else
    {
        USART_ITConfig(USART1, USART_IT_RXNE, DISABLE);
    }
    
    if(UartTxEnable)
    {
        USART_ClearITPendingBit(USART1,USART_IT_TC);
        USART_ITConfig(USART1, USART_IT_TC, ENABLE);
    }
    else
    {
        USART_ITConfig(USART1, USART_IT_TC, DISABLE);
    }
}


void USART1_IRQHandler(void)
{
    if(USART_GetITStatus(USART1,USART_IT_RXNE)!=RESET)
    {
        USART_ClearITPendingBit(USART1,USART_IT_RXNE);
        USART1_RX();
    }
    if(USART_GetITStatus(USART1,USART_IT_TC)!=RESET)
    {
        USART_ClearITPendingBit(USART1,USART_IT_TC);
		USART1_TX();
    }
}


void uart1_msg_proc0(uint8_t RXDATA)
{
    if (RXDATA == 0x02)     // STX
    {
        cntGcpRx = 0;
        GcpRxBuf[cntGcpRx++] = RXDATA;
        uart1_state = 1;
	}
}


void uart1_msg_proc1(uint8_t RXDATA)
{
    GcpRxBuf[cntGcpRx++] = RXDATA;
    
    if (cntGcpRx >= 256)
    {
        uart1_state = 0;
        cntGcpRx = 0;
        GcpRspCode = GCP_TEXT_OVER;
    }
    else
    {
        //if ((GcpRxBuf[cntGcpRx-2] == 0x0D) && (GcpRxBuf[cntGcpRx-1] == 0x0A))
        if (GcpRxBuf[cntGcpRx-2] == 0x03)   // ETX
        {
            // 수신완료
            cntGcpRx--;
            uart1_state = 0;
            flgGcpRx = 1;
        }
    }
}


void USART1_TX(void)
{
	if(Uart1TxPos != Uart1TxSize)
    {
        USART_SendData(USART1, GcpTxBuf[Uart1TxPos++]);
        
        if(Uart1TxPos >= GCPTXBUF_SIZE)
            Uart1TxPos = 0;
	}
	else
	{                              
        Uart1Enable(TRUE, FALSE);
	}
}


void USART1_RX(void)
{  
    uint8_t rxd;	
	Uart1Enable(TRUE, FALSE);
	rxd = (uint8_t)USART_ReceiveData(USART1);

	switch(uart1_state)
	{
		case 0	: uart1_msg_proc0(rxd);		break;
		case 1	: uart1_msg_proc1(rxd);		break;
		default : uart1_state = 0;          break;
	}
}


void UART1_GCP_TX_START (uint32_t TxCnt)
{
    Uart1TxSize = TxCnt;
	Uart1Enable(FALSE, TRUE);
    while(USART_GetFlagStatus(USART1, USART_FLAG_TXE)==RESET);
    Uart1TxPos = 0;
    USART_SendData(USART1, GcpTxBuf[Uart1TxPos++]);
}
