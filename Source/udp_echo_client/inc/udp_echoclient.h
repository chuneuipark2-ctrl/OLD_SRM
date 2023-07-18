/**
  ******************************************************************************
  * @file    udp_echoclient.h
  * @author  MCD Application Team
  * @version V1.1.0
  * @date    31-July-2013 
  * @brief   Header file for udp_echoclient.c
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2013 STMicroelectronics</center></h2>
  *
  * Licensed under MCD-ST Liberty SW License Agreement V2, (the "License");
  * You may not use this file except in compliance with the License.
  * You may obtain a copy of the License at:
  *
  *        http://www.st.com/software_license_agreement_liberty_v2
  *
  * Unless required by applicable law or agreed to in writing, software 
  * distributed under the License is distributed on an "AS IS" BASIS, 
  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/  
#ifndef __UDP_ECHOCLIENT_H__
#define __UDP_ECHOCLIENT_H__

#include "base.h"
#include "netif/etharp.h"
#include "lwip/udp.h"


#define     ETH_HLEN    SIZEOF_ETH_HDR

/* Includes ------------------------------------------------------------------*/
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
void ETH_Create(void);
void udp_echoclient_connect(void);
void udp_control_connect(void);
void ETH_GCP_TX_START (uint32_t TxCnt);
void udp_control_send(uint32_t TxCnt);


typedef struct
{
    uint32_t  BIT00 : 1;
    uint32_t  BIT01 : 1;
    uint32_t  BIT02 : 1;
    uint32_t  BIT03 : 1;
    uint32_t  BIT04 : 1;
    uint32_t  BIT05 : 1;
    uint32_t  BIT06 : 1;
    uint32_t  BIT07 : 1;
    uint32_t  BIT08 : 1;
    uint32_t  BIT09 : 1;
    uint32_t  BIT10 : 1;
    uint32_t  BIT11 : 1;
    uint32_t  BIT12 : 1;
    uint32_t  BIT13 : 1;
    uint32_t  BIT14 : 1;
    uint32_t  BIT15 : 1;
} BIT16_Type;


typedef union
{
    uint8_t     DATA[32];
    struct
    {
        int16_t     MSGID;
        int16_t     SEQNUM;
        int32_t     SN;
        int32_t     ST;
        int32_t     VN;
        int32_t     VT;
        int32_t     SD;
        int8_t      DIR;
        int8_t      SECNUM;
        int8_t      POSNUM;
        int8_t      SP[5];
    } part;
}  ETH_DATA;


typedef union
{
    uint8_t     DATA[32];
    struct
    {
        int16_t     MSGID;
        int16_t     SEQNUM;
        int8_t      MSGTXNUM;
        int16_t     MSGTXPRD;
        int8_t      MSGRXNUM;
        int16_t     MSGRXPRD;
        BIT16_Type     CONTROL;
        int16_t     INTERLOCK;
        int8_t      SP[18];
    } part;
}  ETH_DATA2;

/*
typedef union
{
    uint8_t     DATA[32];
    struct
    {
        int16_t     MSGID;
        int8_t      SP;
        int8_t      NOUSE[];
    } H1;
    struct
    {
        int16_t     MSGID;
        int32_t     DataNo;
        CmdDatatype CMDDATA[15];
    } H2;
    struct
}  ETH_DATA3;
*/
extern  uint8_t IP_ADDR0;
extern  uint8_t IP_ADDR1;
extern  uint8_t IP_ADDR2;
extern  uint8_t IP_ADDR3;

extern  uint8_t  NETMASK_ADDR0;
extern  uint8_t  NETMASK_ADDR1;
extern  uint8_t  NETMASK_ADDR2;
extern  uint8_t  NETMASK_ADDR3;

extern  uint8_t  GW_ADDR0;
extern  uint8_t  GW_ADDR1;
extern  uint8_t  GW_ADDR2;
extern  uint8_t  GW_ADDR3;

extern struct  udp_pcb *ETH_upcb;
extern struct  pbuf    *ETH_pbuf;
extern ETH_DATA*    ETH_TxData[2];
extern ETH_DATA    ETH_RxData[2];
extern ETH_DATA2    ETH_Data2;

extern uint32_t LAA;
extern uint8_t MsgTxNum_old;
extern uint8_t MsgRxNum_old;

#endif /* __UDP_ECHOCLIENT_H__ */


/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
