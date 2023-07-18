/*----------------------------------------------------------------------------
 * Name:    Serial.c
 * Purpose: Low Level Serial Routines
 * Note(s): possible defines select the used communication interface:
 *            __DBG_ITM   - ITM SWO interface
 *                        - USART1 interface  (default)
 *----------------------------------------------------------------------------
 * This file is part of the uVision/ARM development tools.
 * This software may only be used under the terms of a valid, current,
 * end user licence from KEIL for a compatible version of KEIL software
 * development tools. Nothing else gives you the right to use this software.
 *
 * This software is supplied "AS IS" without warranties of any kind.
 *
 * Copyright (c) 2012 Keil - An ARM Company. All rights reserved.
 *----------------------------------------------------------------------------*/

#include <stm32f4xx.h>  

#ifdef __DBG_ITM
volatile int ITM_RxBuffer = ITM_RXBUFFER_EMPTY;  /*  CMSIS Debug Input        */
#endif


/*----------------------------------------------------------------------------
  Initialize UART pins, Baudrate
 *----------------------------------------------------------------------------*/
void SER_Init (void) {

  int i;

    RCC->AHB1ENR |= ( 1UL << 2);               /* GPIOC clock enable */
    RCC->APB1ENR |=  (  1UL <<  18);         /* USART3 clock enable */
    GPIOC->MODER  |= ( 2UL <<  10*2);      /* PC10 (TX) Alternate function mode */
    GPIOC->MODER  |= ( 2UL <<  11*2);      /* PC11 (RX) Alternate function mode */
    GPIOC->OTYPER &= ~( 1UL << 10);       /* PC10 (TX) output push-pull */
    GPIOC->OSPEEDR |= ( 3UL << 10*2);     /* PC10 (TX) output High speed */
    GPIOC->AFR[1] |= ( 7UL << 2*4);             /*PC10 (TX) Alternate function selection */
    GPIOC->AFR[1] |= ( 7UL << 3*4);             /*PC11 (RX) Alternate function selection */
    

    /* 38400 baud, 8 data bits, 1 stop bit, no flow control */
    USART3->CR1   |= USART_CR1_RE;                         /* enable RX             */
    USART3->CR1   |= USART_CR1_TE;                           /* enable TX */
    USART3->CR2   = 0x0000;
    USART3->CR3   = 0x0000;                       /* no flow control                 */
    USART3->BRR   = 0x0446;                         /* 42MHz, OVER8=0, 38.4Kbps */
    for (i = 0; i < 0x1000; i++) __NOP();             /* avoid unwanted output           */

    USART3->CR1  |= 0x2000;                    /* enable USART                   */

}


/*----------------------------------------------------------------------------
  Write character to Serial Port
 *----------------------------------------------------------------------------*/
int SER_PutChar (int c) {

#ifdef __DBG_ITM
    ITM_SendChar(c);
#else
  while (!(USART3->SR & USART_SR_TXE));
  USART3->DR = (c & 0x1FF);
#endif
  return (c);
}


/*----------------------------------------------------------------------------
  Read character from Serial Port   (blocking read)
 *----------------------------------------------------------------------------*/
int SER_GetChar (void) {

#ifdef __DBG_ITM
  while (ITM_CheckChar() != 1) __NOP();
  return (ITM_ReceiveChar());
#else
  while (!(USART3->SR & USART_SR_RXNE));
  return (USART3->DR & 0xFF);
#endif
}


/*----------------------------------------------------------------------------
  Check if a character is received
 *----------------------------------------------------------------------------*/
int SER_CheckChar (void) {

#ifdef __DBG_ITM
  return (ITM_CheckChar());
#else
  if (USART3->SR & USART_SR_RXNE)
    return (1);
  else
    return (0);
#endif
}
