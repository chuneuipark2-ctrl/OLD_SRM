#ifndef _UART_H_
#define _UART_H_

#include    "base.h"


#define UART1_SEL       GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_5)    // 0 : RS-232,  1 : RS-422/485
#define UART5_SEL       GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_3)    // 0 : RS-232,  1 : RS-422/485

#define UART1_RE_ON()   GPIO_ResetBits(GPIOE, GPIO_Pin_0)    // /RE : Low Active
#define UART1_RE_OFF()  GPIO_SetBits(GPIOE, GPIO_Pin_0) 
#define UART1_DE_ON()   GPIO_SetBits(GPIOE, GPIO_Pin_1)      //  DE : High Active
#define UART1_DE_OFF()  GPIO_ResetBits(GPIOE, GPIO_Pin_1) 

#define UART5_RE_ON()   GPIO_ResetBits(GPIOD, GPIO_Pin_6)    // /RE : Low Active
#define UART5_RE_OFF()  GPIO_SetBits(GPIOD, GPIO_Pin_6) 
#define UART5_DE_ON()   GPIO_SetBits(GPIOG, GPIO_Pin_15)     //  DE : High Active
#define UART5_DE_OFF()  GPIO_ResetBits(GPIOG, GPIO_Pin_15) 

void    InitUART1 (void);
void    InitUART3 (void);
void    InitUART5 (void);
void    Uart1Enable(uint32_t UartRxEnable, uint32_t UartTxEnable);
void    uart1_msg_proc0(uint8_t rxd);
void    uart1_msg_proc1(uint8_t rxd);
void    USART1_RX(void);
void    USART1_TX(void);
void    UART1_GCP_TX_START (uint32_t TxCnt);


#endif


