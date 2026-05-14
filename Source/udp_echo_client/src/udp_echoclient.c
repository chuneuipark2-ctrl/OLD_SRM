#include "main.h"
#include "base.h"
#include "lwip/pbuf.h"
#include "lwip/udp.h"
#include "lwip/tcp.h"
#include <string.h>
#include <stdio.h>
#include "udp_main.h"
#include "lwip/sys.h"

// 지상반 UDP 통신-----------------------------------------

struct  udp_pcb *ETH_upcb;
struct  pbuf    *ETH_pbuf;

void udp_receive_callback(void *arg, struct udp_pcb *upcb, struct pbuf *p, struct ip_addr *addr, u16_t port);
uint16_t    udpReceivePort;


// Control Program Udp Connect -----------------------------

struct  udp_pcb *control_upcb;
struct  pbuf    *control_pbuf;

void udp_control_callback(void *arg, struct udp_pcb *cpcb, struct pbuf *p, struct ip_addr *addr, u16_t port);



struct pbuf testpbuf;   //  임시
char testdata[10];   // 임시
char    testchar[100];   // 임시
char    *ptestchar;     // 임시
uint16_t    testport;


ETH_DATA*    ETH_TxData[2];
ETH_DATA    ETH_RxData[2];
ETH_DATA2   ETH_Data2;

uint32_t    LAA;
uint8_t MsgTxNum_old;
uint8_t MsgRxNum_old;


uint8_t IP_ADDR0, IP_ADDR1, IP_ADDR2, IP_ADDR3;                         // 10.168.3.30
uint8_t NETMASK_ADDR0, NETMASK_ADDR1, NETMASK_ADDR2, NETMASK_ADDR3;     // 255.255.255.0
uint8_t GW_ADDR0, GW_ADDR1, GW_ADDR2, GW_ADDR3;                         // 10.168.3.254
uint8_t DEST_IP_ADDR0, DEST_IP_ADDR1, DEST_IP_ADDR2, DEST_IP_ADDR3;			// 192.168.0.201 - GCP IP Address						
uint8_t DRIVE_IP_ADDR0, DRIVE_IP_ADDR1, DRIVE_IP_ADDR2, DRIVE_IP_ADDR3;			// 192.168.0.200 - Drive IP Address
uint8_t TOUCH_IP_ADDR0, TOUCH_IP_ADDR1, TOUCH_IP_ADDR2, TOUCH_IP_ADDR3;			// 192.168.0.202 - Touch IP Address

uint8_t HOST_IP_ADDR[4];
uint8_t GMB_IP_ADDR[4];


//uint8_t DEST_IP_ADDR0[2] = {10,     10};
//uint8_t DEST_IP_ADDR1[2] = {168,    168};
//uint8_t DEST_IP_ADDR2[2] = {3,      3};
//uint8_t DEST_IP_ADDR3[2] = {60,     98};

//uint16_t UDP_SERVER_PORT[2] = {7,   7};   /* define the UDP local connection port */
//uint16_t UDP_CLIENT_PORT[2] = {7,   7};   /* define the UDP remote connection port */


u8_t   data[100];



/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Connect to UDP echo server
  * @param  None
  * @retval None
  */


void ETH_Create(void)
{
    if (((LAA = SPI_ReadBit32(MACADDR_START)) & 0xFF000000) != 0x69000000)
    {
        RCC_AHB2PeriphClockCmd(RCC_AHB2Periph_RNG, ENABLE);
        RNG_Cmd(ENABLE);
        while (RNG_GetFlagStatus(RNG_FLAG_DRDY) == RESET);
        LAA = (RNG_GetRandomNumber() & 0x00FFFFFF) | 0x69000000;
        SPI_WriteBit32(MACADDR_START, LAA);
        RNG_Cmd(DISABLE);
        RCC_AHB2PeriphClockCmd(RCC_AHB2Periph_RNG, DISABLE);
    }
    
		
		// MCU IP ADDRESS (Default 192.168.0.100)
    IP_ADDR0 = ((*pIPAddr) >> 24) & 0xFF;
    IP_ADDR1 = ((*pIPAddr) >> 16) & 0xFF;
    IP_ADDR2 = ((*pIPAddr) >> 8)  & 0xFF;
    IP_ADDR3 =  (*pIPAddr)        & 0xFF;

		// MCU NETMASK    (Default 255.255.255.0)
    NETMASK_ADDR0 = ((*pNMAddr) >> 24) & 0xFF;
    NETMASK_ADDR1 = ((*pNMAddr) >> 16) & 0xFF;
    NETMASK_ADDR2 = ((*pNMAddr) >> 8)  & 0xFF;
    NETMASK_ADDR3 =  (*pNMAddr)        & 0xFF;
    
		// MCU GW ADDRESS (Default 192.168.0.254)
    GW_ADDR0 = ((*pGWAddr) >> 24) & 0xFF;
    GW_ADDR1 = ((*pGWAddr) >> 16) & 0xFF;
    GW_ADDR2 = ((*pGWAddr) >> 8)  & 0xFF;
    GW_ADDR3 =  (*pGWAddr)        & 0xFF;
    
		
		// DEST IP ADDRESS (Default 192.168.0.200) ---------------------------------
    DEST_IP_ADDR0 = ((*pDestIPAddr) >> 24) & 0xFF;
    DEST_IP_ADDR1 = ((*pDestIPAddr) >> 16) & 0xFF;
    DEST_IP_ADDR2 = ((*pDestIPAddr) >> 8)  & 0xFF;
    DEST_IP_ADDR3 =  (*pDestIPAddr)        & 0xFF;        
 
    ETH_BSP_Config();               /* configure ethernet (GPIOs, clocks, MAC, DMA) */
    LwIP_Init();                    /* Initilaize the LwIP stack */
		
		// 지상반 UDP 통신 셋업
		//sys_thread_new("udp_echoclient_connect", udp_echoclient_connect, NULL, DEFAULT_THREAD_STACKSIZE, DEFAULT_THREAD_PRIO);
    udp_echoclient_connect();
    ETH_pbuf = pbuf_alloc(PBUF_TRANSPORT, 65, PBUF_POOL);        // GCP
    ETH_pbuf->payload = GcpTxBuf;
		
		// Control UDP 통신 셋업
		//sys_thread_new("udp_control_connect", udp_control_connect, NULL, DEFAULT_THREAD_STACKSIZE, DEFAULT_THREAD_PRIO);
		//udp_control_connect();
		//control_pbuf = pbuf_alloc(PBUF_TRANSPORT, 65, PBUF_POOL);
    //control_pbuf->payload = ContTxBuf;
		
    
#ifdef  __USE_IAP
    udp_mmi_connect();
    mmi_pbuf = pbuf_alloc(PBUF_TRANSPORT, 25, PBUF_POOL);
    mmi_pbuf->payload = MmiTxBuf;
#endif  

		// DRIVE IP ADDRESS (Default 192.168.0.201) ---------------------------------
    DRIVE_IP_ADDR0 = ((*pDriveIPAddr) >> 24) & 0xFF;
    DRIVE_IP_ADDR1 = ((*pDriveIPAddr) >> 16) & 0xFF;
    DRIVE_IP_ADDR2 = ((*pDriveIPAddr) >> 8)  & 0xFF;
    DRIVE_IP_ADDR3 =  (*pDriveIPAddr)        & 0xFF;   
		
		
		// TOUCH IP ADDRESS 2 (Default 192.168.0.202) ---------------------------------
    TOUCH_IP_ADDR0 = ((*pTouchIPAddr) >> 24) & 0xFF;
    TOUCH_IP_ADDR1 = ((*pTouchIPAddr) >> 16) & 0xFF;
    TOUCH_IP_ADDR2 = ((*pTouchIPAddr) >> 8)  & 0xFF;
    TOUCH_IP_ADDR3 =  (*pTouchIPAddr)        & 0xFF;   
		
		
		//tcp_echoclient_connect(502);
}


void udp_echoclient_connect(void)
{
    struct ip_addr DestIPaddr;
	struct ip_addr ipaddr;
    err_t err;
    
    udp_disconnect(ETH_upcb);
       
    /* Create a new UDP control block  */
    if (ETH_upcb == NULL)
    {
        ETH_upcb = udp_new();
				//*pEthPort = 6000; // test				
        //ETH_upcb->local_port = *pEthPort;
    }   
        
    if (ETH_upcb != NULL)
    {
				IP4_ADDR(&ipaddr, IP_ADDR0, IP_ADDR1, IP_ADDR2, IP_ADDR3);
				ETH_upcb->local_ip = ipaddr;
                IP4_ADDR(&DestIPaddr, DEST_IP_ADDR0, DEST_IP_ADDR1, DEST_IP_ADDR2, DEST_IP_ADDR3);
				ETH_upcb->remote_ip = DestIPaddr;
				//ETH_upcb->remote_port = *pEthPort;
				//err = udp_connect(ETH_upcb, &DestIPaddr, *pEthPort);
        //err = udp_bind(ETH_upcb, &DestIPaddr, *pEthPort);
				err = udp_bind(ETH_upcb, IP_ADDR_ANY, *pEthPort);
        
        if (err == ERR_OK)
        {
            udp_recv(ETH_upcb, udp_receive_callback, NULL);
        }
        else
        {
            udp_remove(ETH_upcb);
        }
    }
    else 
    {
        udp_remove(ETH_upcb);
    }    
}


void udp_receive_callback(void *arg, struct udp_pcb *upcb, struct pbuf *p, struct ip_addr *addr, u16_t port)
{   
		if(upcb != ETH_upcb){
			return;
		}
	
	
    GcpRxBuf[0] = *(uint8_t*)(p->payload);
    
//    if (!flgGcpRx)
//    {
        for (cntGcpRx = 1 ; cntGcpRx < 256 ; cntGcpRx++)
        {
            GcpRxBuf[cntGcpRx] = *((uint8_t*)(p->payload) + cntGcpRx);
            
            //if((GcpRxBuf[cntGcpRx-1] == 0x0D) && (GcpRxBuf[cntGcpRx] == 0x0A))
            if(GcpRxBuf[cntGcpRx-1] == 0x03)
            {
                break;
            }
        }
				
				CommGcpProc();  
				udp_connect(upcb, addr, port);
				udp_send(upcb, ETH_pbuf);
				udp_disconnect(upcb);
				//udpReceivePort  = port;
 //       flgGcpRx = 1;
 //   }
    pbuf_free(p);
}


void ETH_GCP_TX_START (uint32_t TxCnt)
{
    if (ETH_pbuf != NULL)
    {
        ETH_pbuf->tot_len = TxCnt;
        ETH_pbuf->len = TxCnt;
				//udp_connect(ETH_upcb, &ETH_upcb->remote_ip, udpReceivePort);
				//udp_sendto(ETH_upcb, ETH_pbuf, &ETH_upcb->remote_ip, udpReceivePort);
        //udp_send(ETH_upcb, ETH_pbuf);
        //udp_disconnect(ETH_upcb);
				//udp_sendto(ETH_upcb, ETH_pbuf, &ETH_upcb->remote_ip, ETH_upcb->remote_port);
        //udp_send(ETH_upcb, ETH_pbuf);
        //pbuf_header(ETH_pbuf, -(UDP_HLEN + IP_HLEN + ETH_HLEN));
    } 
}

//-------------------------------------------Control Udp Connect-------------------------------------------

void udp_control_connect(void)
{
		struct ip_addr DestIPaddr;
    err_t err;
    udp_disconnect(control_upcb);
	
		curContRx = 0;
       
    /* Create a new UDP control block  */
    if (control_upcb == NULL)
    {
        control_upcb = udp_new();
        control_upcb->local_port = 11000;
    }   
        
    if (control_upcb != NULL)
    {
			
				IP4_ADDR(&DestIPaddr, DEST_IP_ADDR0, DEST_IP_ADDR1, DEST_IP_ADDR2, DEST_IP_ADDR3);
        //err = udp_bind(control_upcb, &DestIPaddr, 11000);
        err = udp_bind(control_upcb, IP_ADDR_ANY, 11000);
        
        if (err == ERR_OK)
        {
            udp_recv(control_upcb, udp_control_callback, NULL);
        }
        else
        {
            udp_remove(control_upcb);
        }
    }
    else 
    {
        udp_remove(control_upcb);
    }    
}

void udp_control_callback(void *arg, struct udp_pcb *cpcb, struct pbuf *p, struct ip_addr *addr, u16_t port)
{
		if(cpcb != control_upcb){
			return;
		}
	
	
		uint8_t  stxBuf = *(uint8_t*)(p->payload);
		
		//if(curContRx ==0 && stxBuf != 0x16){
			udp_connect(cpcb, addr, port);
			//udp_sendto(cpcb, p, addr, port);
			udp_send(cpcb, p);
			udp_disconnect(cpcb);
			pbuf_free(p);
			return;
		//}
		
		
    //if (!flgContRx)
    //{
        for (cntContRx = 0 ; cntContRx < p->len ; cntContRx++)
        {
            ContRxBuf[cntContRx] = *((uint8_t*)(p->payload) + cntContRx);
        }
				
		if(ContRxBuf[cntContRx-1] == 0xF5) // Sequence Num, CRC 0xF5 Pass
		{
			curContRx = cntContRx-1;
			flgContRx = 1;
				//upcb->remote_ip = *addr;
				//upcb->remote_port = port;
			CommContProc();
		}
		else{
				curContRx = 0;
		}
        
    //}
    pbuf_free(p);
}

void udp_control_send(uint32_t TxCnt)
{
    if (control_pbuf != NULL)
    {
        control_pbuf->tot_len = TxCnt;
        control_pbuf->len = TxCnt;
        udp_send(control_upcb, control_pbuf);
        pbuf_header(control_pbuf, -(UDP_HLEN + IP_HLEN + ETH_HLEN));
    } 
}




