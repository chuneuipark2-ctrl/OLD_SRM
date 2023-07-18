/**
  ******************************************************************************
  * @file    LwIP/LwIP_TCP_Echo_Client/Src/tcp_echoclient.c
  * @author  MCD Application Team
  * @brief   tcp echoclient application using LwIP RAW API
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "base.h"
#include "lwip/debug.h"
#include "lwip/stats.h"
#include "lwip/tcp.h"
#include "lwip/memp.h"
#include <stdio.h>
#include <string.h>

#if LWIP_TCP
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

struct tcp_pcb *echoclient_pcb;
struct tcp_pcb *touchclient_pcb;


extern uint8_t DRIVE_IP_ADDR0, DRIVE_IP_ADDR1, DRIVE_IP_ADDR2, DRIVE_IP_ADDR3;		// Default (192.168.0.201)
extern uint8_t TOUCH_IP_ADDR0, TOUCH_IP_ADDR1, TOUCH_IP_ADDR2, TOUCH_IP_ADDR3;		// Default (192.168.0.202)

uint16_t DEST_PORT;			// Modbus Port Default 502


/* Use protocol Variables */

u16_t n_trSeq = 0;										// Modbus Send Sequence Num
u16_t n_curSeq = 0;									// Compare to trSeq 
u16_t n_curLen = 0;									// Current Send Packet Length  for Debug
u16_t n_recvDelay = 0;							// Recv Delay Count (200ms)
u16_t n_closeConnectCnt = 0;	// Connection Retry Count
BOOL b_Connected = false;			// Coonection Flag
BOOL b_SentComplete = false; // Send Recieve Sequence Callback 확인 시 true

u16_t nWritten = 0;					// Send 완료 및 재전송 체크를 위함 (현재 미사용 - 향후 데이터량 길어져서 한번에 전송안되는 경우 발생 시 사용필요)
u16_t recvLen = 0;
err_t curErr = 0;					// 현재 에러코드 확인 용

enum echoclient_states			// 현재 미사용
{
  ES_NOT_CONNECTED = 0,
  ES_CONNECTED,
  ES_RECEIVED,
  ES_CLOSING,
};


/* Private function prototypes -----------------------------------------------*/
static err_t tcp_echoclient_recv(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err);
static err_t tcp_echoclient_poll(void *arg, struct tcp_pcb *tpcb);
static err_t tcp_echoclient_sent(void *arg, struct tcp_pcb *tpcb, u16_t len);
static err_t tcp_echoclient_connected(void *arg, struct tcp_pcb *tpcb, err_t err);

//--------------------Modbus Touch Definition-------------------------
u16_t n_tsSeq = 0;										// Send Sequence Num
u16_t n_TouchRecvDelay = 0;							// Recv Delay Count (200ms)
BOOL b_TouchConnected = false;			// Coonection Flag
BOOL b_TouchSentComplete = false; // Send Recieve Sequence Callback 확인 시 true
static err_t tcp_touchclient_recv(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err);
static err_t tcp_touchclient_poll(void *arg, struct tcp_pcb *tpcb);
static err_t tcp_touchclient_connected(void *arg, struct tcp_pcb *tpcb, err_t err);

/* Private functions ---------------------------------------------------------*/


void tcp_echoclient_connect(unsigned int dest_Port)
//BOOL xMBTCPPortInit(unsigned int dest_Port)
{
    //return;
	err_t err;
	
	uint16_t cnt_Num;
	ip_addr_t DestIPaddr;
	DEST_PORT = dest_Port;		//RHS220418 내용 추가
	
    if (echoclient_pcb != NULL && echoclient_pcb->state == CLOSED)
   {
       memp_free(MEMP_TCP_PCB, echoclient_pcb);
       echoclient_pcb = NULL;
   }
    if (echoclient_pcb == NULL) //lack of memory
    {
        echoclient_pcb = tcp_new();
        if (echoclient_pcb == NULL) //lack of memory
        {
            //memp_free(MEMP_TCP_PCB, echoclient_pcb);
            //echoclient_pcb = NULL;
            return;
        }
    }
	
	//IP4_ADDR( &DestIPaddr, 192, 168, 0, 200 );
	IP4_ADDR( &DestIPaddr, DRIVE_IP_ADDR0, DRIVE_IP_ADDR1, DRIVE_IP_ADDR2, DRIVE_IP_ADDR3 );
	
	
	curErr = tcp_connect(echoclient_pcb,&DestIPaddr,DEST_PORT,tcp_echoclient_connected);
	if(curErr != ERR_OK) 
	{
        if(curErr == ERR_ISCONN){   //already connected
            //tcp_echoclient_connection_close();
            //tcp_mbSendData((void*)GcpTxBuf2, n_curLen);
			return;
		}
//         if(curErr == ERR_RTE){
//             if (echoclient_pcb->state == CLOSED) {         // 1회 연결 후 물리적 디스커넥션 
//                 return;
//             }
//             else{
//                 memp_free(MEMP_TCP_PCB, echoclient_pcb);
//             }
//         }
//         else{
//             memp_free(MEMP_TCP_PCB, echoclient_pcb);
//             //tcp_echoclient_connection_close();
//             echoclient_pcb = NULL;
//         }
	}
}


/**
  * @brief Function called when TCP connection established
  * @param tpcb: pointer on the connection control block
  * @param err: when connection correctly established err should be ERR_OK 
  * @retval err_t: returned error 
  */
static err_t tcp_echoclient_connected(void *arg, struct tcp_pcb *tpcb, err_t err)
{
	//struct echoclient *es = NULL;
	
	LWIP_UNUSED_ARG(arg);
	
	if (err != ERR_OK) //error when connect to the server
  {
    return err;
  }
	
	tcp_setprio(tpcb, TCP_PRIO_NORMAL); //set priority for the client pcb
	
	tcp_arg(tpcb, 0); //no argument is used
  tcp_sent(tpcb, tcp_echoclient_sent); //register send callback
  tcp_recv(tpcb, tcp_echoclient_recv);  //register receive callback
  tcp_poll(tpcb, tcp_echoclient_poll, 0); //register poll callback

	// Read Test
	//ModbusSendProc(0,0);
	
	ModbusSendProc(1,0);			// 통신 연결 시 바로 데이터 전송 timeout 방지
	
	b_Connected = true;
	
	return ERR_OK;
}
    
/**
  * @brief tcp_receiv callback
  * @param arg: argument to be passed to receive callback 
  * @param tpcb: tcp connection control block 
  * @param err: receive error code 
  * @retval err_t: returned error  
  */
static err_t tcp_echoclient_recv(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err)
{ 
	
	struct echoclient *es;
	err_t ret_err; 

	LWIP_ASSERT("arg != NULL",arg != NULL);

	es = (struct echoclient *)arg;
	
	
	if (p == NULL)
  {
		ret_err = ERR_OK;
	}
	else if (err != ERR_OK) //ERR_ABRT is returned when called tcp_abort
	{
		tcp_recved(tpcb, p->tot_len); //advertise window size

		pbuf_free(p); //free pbuf
		ret_err = err;
	}
	else
  {
		// 재접속 카운트 초기화
		// Seq Num add
    /* increment message count */
         
    /* Acknowledge data reception */
		n_recvDelay = 0;		// 리시브 들어온 것 확인 후 딜레이 카운트 초기화
		
		
    tcp_recved(tpcb, p->tot_len);  
    
		recvLen = p->len;
		memcpy(&GcpRxBuf2 , p->payload, p->len);
		//n_curSeq = ((uint16_t)GcpRxBuf2[0]<<8)+ GcpRxBuf2[1];
		
		b_SentComplete = true;
		
/*		if(n_curSeq == n_trSeq){			// 시퀀스 번호 확인 후 증가
			n_trSeq += 1;
			b_SentComplete = true;
		}
		*/
		
		ModbusParseProc();
		pbuf_free(p);
		

    ret_err = ERR_OK;
  }
  return ret_err;
	
	
}


/**
  * @brief  This function implements the tcp_poll callback function
  * @param  arg: pointer on argument passed to callback
  * @param  tpcb: tcp connection control block
  * @retval err_t: error code
  */

// TCP 통신 Poll 콜백 메소드 - 커넥션 여부 확인으로 사용가능할 듯
static err_t tcp_echoclient_poll(void *arg, struct tcp_pcb *tpcb)
{
	return ERR_OK;
}

/**
  * @brief  This function implements the tcp_sent LwIP callback (called when ACK
  *         is received from remote host for sent data) 
  * @param  arg: pointer on argument passed to callback
  * @param  tcp_pcb: tcp connection control block
  * @param  len: length of data sent 
  * @retval err_t: returned error code
  */
static err_t tcp_echoclient_sent(void *arg, struct tcp_pcb *tpcb, u16_t len)
{
	LWIP_UNUSED_ARG(arg);
  LWIP_UNUSED_ARG(tpcb);
  LWIP_UNUSED_ARG(len);

  nWritten += len;
	
	//b_SentComplete = true;

  if(nWritten < n_curLen) //need to flush remain data
  {
    tcp_output(echoclient_pcb); //flush
  }
  else if(nWritten > n_curLen) //invalid length of sent data
  {
    //tcp_echoclient_connection_close();
  }
  else
  {
		// Sent OK
  }
  return ERR_OK;
}

/**
  * @brief This function is used to close the tcp connection with server
  * @param tpcb: tcp connection control block
  * @param es: pointer on echoclient structure
  * @retval None
  */
void tcp_echoclient_connection_close(void)
{
	tcp_arg(echoclient_pcb, NULL);
    tcp_sent(echoclient_pcb, NULL);
    tcp_recv(echoclient_pcb, NULL);
    tcp_poll(echoclient_pcb, NULL, 0);

    err_t err = tcp_close(echoclient_pcb);    //close connection
}


// Modbus Tcp Send Data
void tcp_mbSendData(void *arg, u16_t len){

	if(echoclient_pcb->state == ESTABLISHED){
		
		n_curLen = len;		// 현재 전송 바이트 저장
		err_t err = tcp_write(echoclient_pcb, &GcpTxBuf2, len, 1);
        
		nWritten = 0;			// 실제 Send Byte 초기화
	}
	b_SentComplete = false;
}


//--------------------------------------Touch Screen  Modbus Connect-------------------------------

void tcp_touchclient_connect(unsigned int dest_Port)
{
	err_t err;
	
	uint16_t cnt_Num;
	ip_addr_t DestIPaddr;
	
    if (touchclient_pcb != NULL && touchclient_pcb->state == CLOSED)
   {
       memp_free(MEMP_TCP_PCB, touchclient_pcb);
       touchclient_pcb = NULL;
   }
    
	if (touchclient_pcb == NULL)
    {
        touchclient_pcb = tcp_new();
        if (touchclient_pcb == NULL) //lack of memory
        {
          //memp_free(MEMP_TCP_PCB, touchclient_pcb);
          //touchclient_pcb = NULL;
			return;
		}
	}
	
	IP4_ADDR( &DestIPaddr, TOUCH_IP_ADDR0, TOUCH_IP_ADDR1, TOUCH_IP_ADDR2, TOUCH_IP_ADDR3 );
	
	err = tcp_connect(touchclient_pcb, &DestIPaddr, dest_Port, tcp_touchclient_connected);
	if(err != ERR_OK) //already connected
	{
//         if(err == ERR_ISCONN || err == ERR_RTE){
// 			return;
// 		}
// 		//tcp_touchclient_connection_close();
// 		mem_free(touchclient_pcb);
// 		touchclient_pcb = NULL;
	}
}


static err_t tcp_touchclient_connected(void *arg, struct tcp_pcb *tpcb, err_t err)
{
	
	LWIP_UNUSED_ARG(arg);
	
	if (err != ERR_OK) //error when connect to the server
  {
    return err;
  }
	
	tcp_setprio(tpcb, TCP_PRIO_NORMAL); //set priority for the client pcb
	
	tcp_arg(tpcb, 0); //no argument is used
    tcp_poll(tpcb, tcp_touchclient_poll, 0); //register poll callback
    tcp_recv(tpcb, tcp_touchclient_recv);  //register receive callback
	
	//ModbusSendProc(1,0);			// 통신 연결 시 바로 데이터 전송 timeout 방지	
    uint16_t txcnt = 0;
    n_tsSeq = 0;
    TsTxBuf[txcnt++] = n_tsSeq >> 8;			//0		// Transaction Identifier
    TsTxBuf[txcnt++] = n_tsSeq;				//1	
    
    TsTxBuf[txcnt++] = 0x00;					//2		// Protocol Identifier
    TsTxBuf[txcnt++] = 0x00;					//3

    TsTxBuf[txcnt++] = 0x00;  				//4	Length
    TsTxBuf[txcnt++] = 0x09;					//5
    
    TsTxBuf[txcnt++] = 0x01;					//6 Unit Identifier
    
    TsTxBuf[txcnt++] = 0x10;					//7 Function code
    
    TsTxBuf[txcnt++] = 0;  //8		// Write Reference Number
    TsTxBuf[txcnt++] = 0;		//9
    
    TsTxBuf[txcnt++] = 0;  //10		// Write Word Count
    TsTxBuf[txcnt++] = 1;		//11
    
    TsTxBuf[txcnt++] = 2;  //16		// Write Byte Count
    
    TsTxBuf[txcnt++] = 0;		//17
    TsTxBuf[txcnt++] = 7;		//18
  
     tcp_touchSendData(19);
  
    b_TouchConnected = true;
	
	return ERR_OK;
}
    
static err_t tcp_touchclient_recv(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err)
{ 
	err_t ret_err; 

	LWIP_ASSERT("arg != NULL",arg != NULL);
	
	if (p == NULL)
  {
		ret_err = ERR_OK;
	}
	else if (err != ERR_OK) //ERR_ABRT is returned when called tcp_abort
	{
		tcp_recved(tpcb, p->tot_len); //advertise window size

		pbuf_free(p); //free pbuf
		ret_err = err;
	}
	else
  {
		// 재접속 카운트 초기화
		// Seq Num add
    /* increment message count */
         
    /* Acknowledge data reception */
		
		n_TouchRecvDelay = 0;		// 리시브 들어온 것 확인 후 딜레이 카운트 초기화
		
        tcp_recved(tpcb, p->tot_len);  
		
		memcpy(&TsRxBuf , p->payload, p->len);
		b_TouchSentComplete = true;
		
      
	// Test ReadRegister 0x03
        
        tcp_touchSendData(19);
        
		//ModbusParseProc();
		pbuf_free(p);
		

    ret_err = ERR_OK;
  }
  return ret_err;
	
}

// TCP 통신 Poll 콜백 메소드 - 커넥션 여부 확인으로 사용가능할 듯
static err_t tcp_touchclient_poll(void *arg, struct tcp_pcb *tpcb)
{
	return ERR_OK;
}


void tcp_touchclient_connection_close(void)
{
	tcp_arg(touchclient_pcb, NULL);
    tcp_recv(touchclient_pcb, NULL);
    tcp_poll(touchclient_pcb, NULL, 0);
    tcp_close(touchclient_pcb);    //close connection
}

// Modbus Tcp Send Data
void tcp_touchSendData(u16_t len){

	if(touchclient_pcb->state == ESTABLISHED){
        n_tsSeq += 1;
        TsTxBuf[0] = n_tsSeq >> 8;			//0		// Transaction Identifier
        TsTxBuf[1] = n_tsSeq;				//1	
		tcp_write(touchclient_pcb, &TsTxBuf, len, 1);
	}
	b_TouchSentComplete = false;
}


#endif /* LWIP_TCP */
