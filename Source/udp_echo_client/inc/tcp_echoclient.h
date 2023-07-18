/**
  ******************************************************************************
  * @file    LwIP/LwIP_TCP_Echo_Client/Inc/tcp_echoclient.h
  * @author  MCD Application Team
  * @brief   Header file for tcp_echoclient.c
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __TCP_ECHOCLIENT_H__
#define __TCP_ECHOCLIENT_H__

/* Includes ------------------------------------------------------------------*/
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
void tcp_echoclient_connect(unsigned int dest_Port);
void tcp_echoclient_connection_close(void);
void tcp_mbSendData(void *arg, u16_t len);

extern struct tcp_pcb *echoclient_pcb;
extern struct tcp_pcb *touchclient_pcb;

extern u16_t n_trSeq;
extern u16_t n_curLen;
extern u16_t n_recvDelay;
extern BOOL b_Connected;
extern BOOL b_SentComplete;

void tcp_touchclient_connect(unsigned int dest_Port);
void tcp_touchclient_connection_close(void);

extern u16_t n_tsSeq;										// Send Sequence Num
extern u16_t n_TouchRecvDelay;							// Recv Delay Count (200ms)
extern BOOL b_TouchConnected;			// Coonection Flag
extern BOOL b_TouchSentComplete; // Send Recieve Sequence Callback »Æ¿Œ Ω√ true
void tcp_touchSendData(u16_t len);

extern unsigned int flgSocketMake,StepTcpConn;
#endif /* __TCP_ECHOCLIENT_H__ */
