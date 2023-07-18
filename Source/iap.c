#ifdef  __USE_IAP

#include    "base.h"
                         

uint32_t IapData[0x400] __attribute__ ((section("EXTSRAM_IAP_SEC")));
struct  udp_pcb  *Iap_upcb;
struct  pbuf   *mmi_pbuf; 
uint8_t     ETH_MmiData[21];
uint8_t     MmiTxBuf[21];
uint32_t    flg_NVIC_SystemReset;
uint32_t    ResetCnt;
uint32_t    flgIAPModeReset;

void udp_mmi_connect(void)
{
    struct ip_addr DestIPaddr;
    err_t err;
    uint32_t    port;
    

    IP4_ADDR( &DestIPaddr, 192, 168, 0, 90);
    port = 60000;

    udp_disconnect(Iap_upcb);
      
    if (Iap_upcb == NULL)
    {
        Iap_upcb = udp_new();      
        Iap_upcb->local_port = port;
    }   
        
    if (Iap_upcb != NULL)
    {
        //err = udp_connect(Iap_upcb, &DestIPaddr, port);
        err = udp_connect(Iap_upcb, IP_ADDR_ANY, port);
        
        if (err == ERR_OK)
            udp_recv(Iap_upcb, udp_mmi_receive_callback, NULL);
        else
            udp_remove(Iap_upcb);
    }
    else 
    {
        udp_remove(Iap_upcb);
    } 
}    


void udp_mmi_receive_callback(void *arg, struct udp_pcb *upcb, struct pbuf *p, struct ip_addr *addr, u16_t port)
{
    uint32_t    rx_cnt;
    uint32_t    i;
    uint32_t    j;
    uint32_t    MmiRspCode;
    
    //if ((!DriveData2.START) && (!MCU_DI.bit.INV_RUN))
        
    {
    
        ETH_MmiData[0] = *(uint8_t*)(p->payload);
        
        for (rx_cnt = 1 ; rx_cnt < 19 ; rx_cnt ++)
        {
            ETH_MmiData[rx_cnt] = *((uint8_t*)(p->payload) + rx_cnt);
            
            if((ETH_MmiData[rx_cnt-1] == 0x0D) && (ETH_MmiData[rx_cnt] == 0x0A))
                break;
        }
        
        //HostRspCode = HOST_Nomal_Response;
        
        if (rx_cnt > 19)
        {
            //HostRspCode = HOST_Text_Over;
        }
        else if (ETH_MmiData[0] != 0x05)
        {
            //HostRspCode = HOST_Header_Err;
        }
        
    //    if (HostRspCode != HOST_Nomal_Response)
    //        return;
        
        // RESET
        if ((ETH_MmiData[1] == 0x52) && (ETH_MmiData[2] == 0x53))  //RS (RESET)
        {
            *(uint8_t*)(p->payload) = 0x06;
        
            udp_connect(upcb, addr, port);
            udp_send(upcb, p);
            udp_disconnect(upcb);
            flg_NVIC_SystemReset = 1;

        }
        
        // IAP MODE + RESET
        else if ((ETH_MmiData[1] == 0x49) && (ETH_MmiData[2] == 0x41))  // IA (IAP MODE)
        {
            flgIAPModeReset = 1;
            *(uint8_t*)(p->payload) = 0x06;
        
            udp_connect(upcb, addr, port);
            udp_send(upcb, p);
            udp_disconnect(upcb);
            flg_NVIC_SystemReset = 1;
        }
        
        // 시스템 파라메터 읽기
        else if ((ETH_MmiData[1] == 0x52) && (ETH_MmiData[2] == 0x44))  // RD (파라메터 읽기)
        {
            int32_t MmiParaMenuNum = (int32_t)((float)ASC2HEX(ETH_MmiData[3]) * 10.f) + ASC2HEX(ETH_MmiData[4]);
            int32_t MmiParaItemNum = (int32_t)((float)ASC2HEX(ETH_MmiData[5]) * 100.f)
                                   + (int32_t)((float)ASC2HEX(ETH_MmiData[6]) * 10.f) + ASC2HEX(ETH_MmiData[7]);
            int32_t MmiParaData;
            int32_t MmiParaData2;
            int32_t MmiParaCnt = 4;
            
            switch (MmiParaMenuNum)
            {
                case    1   : MmiParaData = MENU_10X_List[ITEM_100 + (MmiParaItemNum - 1)].Value;   break;  // CONTROL
                case    2   : MmiParaData = MENU_15X_List[ITEM_150 + (MmiParaItemNum - 1)].Value;   break;  // SENSOR
                case    3   : MmiParaData = MENU_20X_List[ITEM_200 + (MmiParaItemNum - 1)].Value;   break;  // TRAV DATA
                case    4   : MmiParaData = MENU_25X_List[ITEM_250 + (MmiParaItemNum - 1)].Value;   break;  // HOIST DATA
                case    5   : MmiParaData = MENU_30X_List[ITEM_300 + (MmiParaItemNum - 1)].Value;   break;  // TIMER
                case    6   : MmiParaData = MENU_35X_List[ITEM_350 + (MmiParaItemNum - 1)].Value;   break;  // COMMAND SET
                case    7   : MmiParaData = MENU_4XX_List[ITEM_400 + (MmiParaItemNum - 1)].Value;   break;  // POSI DATA
                case    8   : MmiParaData = MENU_5XX_List[ITEM_500 + (MmiParaItemNum - 1)].Value;   break;  // CODE CHG DATA
                case    9   : MmiParaData = MENU_7XX_List[ITEM_700 + (MmiParaItemNum - 1)].Value;   break;  // SLA DATA 01-10
                case    10  : MmiParaData = MENU_8XX_List[ITEM_800 + (MmiParaItemNum - 1)].Value;   break;  // SLA DATA 11-20
                case    11  : MmiParaData = MENU_9XX_List[ITEM_900 + (MmiParaItemNum - 1)].Value;   break;  // FACTORY
            }
            *(uint8_t*)(p->payload) = 0x06;
            
            if (MmiParaData >= 0)
                *((uint8_t*)(p->payload)+3)  = 0x2B; // +
            else
            {
                *((uint8_t*)(p->payload)+3)  = 0x2D; // -
                MmiParaData = abs(MmiParaData);
            }
            
            for (int32_t i = 10; i >= 0; i--)
            {
                MmiParaData2 = (int32_t)((int32_t)(MmiParaData / pow(10, i)) % 10);
                
                if ((MmiParaData2 != 0) || (MmiParaCnt != 4))
                {
                    *((uint8_t*)(p->payload) + MmiParaCnt) = HEX2ASC(MmiParaData2);
                    MmiParaCnt++;
                }
            }
            
            if (MmiParaCnt == 4)    // 데이터가 0
            {
                *((uint8_t*)(p->payload) + MmiParaCnt) = 0x30;
                MmiParaCnt++;
            }
            
            *((uint8_t*)(p->payload) + MmiParaCnt)  = 0x0D;
            MmiParaCnt++;
            *((uint8_t*)(p->payload) + MmiParaCnt)  = 0x0A;
            MmiParaCnt++;
            
            p->tot_len = MmiParaCnt;
            p->len = MmiParaCnt;

            udp_connect(upcb, addr, port);
            udp_send(upcb, p);
            udp_disconnect(upcb);
        }
        
        // 시스템 파라메터 쓰기
        else if ((ETH_MmiData[1] == 0x57) && (ETH_MmiData[2] == 0x52))  // WR (파라메터 쓰기)
        {
            int32_t MmiParaMenuNum = (int32_t)((float)ASC2HEX(ETH_MmiData[3]) * 10.f) + ASC2HEX(ETH_MmiData[4]);
            int32_t MmiParaItemNum = (int32_t)((float)ASC2HEX(ETH_MmiData[5]) * 100.f)
                                   + (int32_t)((float)ASC2HEX(ETH_MmiData[6]) * 10.f) + ASC2HEX(ETH_MmiData[7]);
            
            int32_t MmiParaDataCnt = rx_cnt - 2 - 9;
            int32_t MmiParaData = 0;
            int32_t MmiParaCnt = 9;
            
            MmiParaItemNum--;
            
            for (int32_t i = MmiParaDataCnt; i >= 0; i--)
            {
                MmiParaData += (int32_t)((float)ASC2HEX(ETH_MmiData[MmiParaCnt++]) * (float)pow(10.f, i));
            }
            
            if (ETH_MmiData[8] == 0x2D)     // 0x2D- , 0x2B: +
            {
                MmiParaData = ~(--MmiParaData);     // 부호 변환
            }
            
            switch (MmiParaMenuNum)
            {
                case    1   :   // CONTROL
                    MENU_10X_List[ITEM_100 + MmiParaItemNum].Value = MmiParaData;
                    LCD_SaveSprom(MENU_10X, ITEM_100 + MmiParaItemNum, MmiParaData);
                    break;  
                case    2   :   // SENSOR
                    MENU_15X_List[ITEM_150 + MmiParaItemNum].Value = MmiParaData;
                    LCD_SaveSprom(MENU_15X, ITEM_150 + MmiParaItemNum, MmiParaData);
                    break;
                case    3   :   // TRAV DATA
                    MENU_20X_List[ITEM_200 + MmiParaItemNum].Value = MmiParaData;
                    LCD_SaveSprom(MENU_20X, ITEM_200 + MmiParaItemNum, MmiParaData);
                    break;
                case    4   :   // HOIST DATA
                    MENU_25X_List[ITEM_250 + MmiParaItemNum].Value = MmiParaData;
                    LCD_SaveSprom(MENU_25X, ITEM_250 + MmiParaItemNum, MmiParaData);
                    break;
                case    5   :   // TIMER
                    MENU_30X_List[ITEM_300 + MmiParaItemNum].Value = MmiParaData;
                    LCD_SaveSprom(MENU_30X, ITEM_300 + MmiParaItemNum, MmiParaData);
                    break;
                case    6   :   // COMMAND SET
                    MENU_35X_List[ITEM_350 + MmiParaItemNum].Value = MmiParaData;
                    LCD_SaveSprom(MENU_35X, ITEM_350 + MmiParaItemNum, MmiParaData);
                    break;
                case    7   :   // POSI DATA
                    MENU_4XX_List[ITEM_400 + MmiParaItemNum].Value = MmiParaData;
                    LCD_SaveSprom(MENU_4XX, ITEM_400 + MmiParaItemNum, MmiParaData);
                    break;
                case    8   :   // CODE CHG DATA
                    MENU_5XX_List[ITEM_500 + MmiParaItemNum].Value = MmiParaData;
                    LCD_SaveSprom(MENU_5XX, ITEM_500 + MmiParaItemNum, MmiParaData);
                    break;
                case    9   :   // SLA DATA 01-10
                    MENU_7XX_List[ITEM_700 + MmiParaItemNum].Value = MmiParaData;
                    LCD_SaveSprom(MENU_7XX, ITEM_700 + MmiParaItemNum, MmiParaData);
                    break;
                case    10  :   // SLA DATA 11-20
                    MENU_8XX_List[ITEM_800 + MmiParaItemNum].Value = MmiParaData;
                    LCD_SaveSprom(MENU_8XX, ITEM_800 + MmiParaItemNum, MmiParaData);
                    break;
                case    11  :   // FACTORY
                    MENU_9XX_List[ITEM_900 + MmiParaItemNum].Value = MmiParaData;
                    LCD_SaveSprom(MENU_9XX, ITEM_900 + MmiParaItemNum, MmiParaData);
                    break;
            }
            
            *(uint8_t*)(p->payload) = 0x06;
            *((uint8_t*)(p->payload) + 3)  = 0x0D;
            *((uint8_t*)(p->payload) + 4)  = 0x0A;
            MmiParaCnt++;
            
            p->tot_len = 5;
            p->len = 5;

            udp_connect(upcb, addr, port);
            udp_send(upcb, p);
            udp_disconnect(upcb);
        }
        
        for (rx_cnt = 0 ; rx_cnt < 19 ; rx_cnt ++)
        {
            ETH_MmiData[rx_cnt] = 0;
        }
    }
    pbuf_free(p);
}

void UpdateIAP (void)
{
    if(ModeDIPSW.bit.D00 || flgIAPModeReset )       //RHS180710
    {
        IapData[0] = 0x494150;  // flgIapMode
            
        IapData[1] = 2;                     // IAP_MAC_ADDR1
        IapData[2] = 0;                     // IAP_MAC_ADDR1
        IapData[3] = (LAA >> 24)& 0xFF;     // IAP_MAC_ADDR2
        IapData[4] = (LAA >> 16)& 0xFF;     // IAP_MAC_ADDR3
        IapData[5] = (LAA >> 8) & 0xFF;     // IAP_MAC_ADDR4
        IapData[6] = (LAA)      & 0xFF;     // IAP_MAC_ADDR5
                    
        IapData[7] = IP_ADDR0;              // IAP_IP_ADDR0
        IapData[8] = IP_ADDR1;              // IAP_IP_ADDR1
        IapData[9] = IP_ADDR2;              // IAP_IP_ADDR2
        IapData[10] = IP_ADDR3;             // IAP_IP_ADDR3
        
        IapData[11] = 255;                  // IAP_NETMASK_ADDR0
        IapData[12] = 255;                  // IAP_NETMASK_ADDR1
        IapData[13] = 255;                  // IAP_NETMASK_ADDR2
        IapData[14] = 0;                    // IAP_NETMASK_ADDR3
        
        IapData[15] = 192;                  //  IAP_GW_ADDR0
        IapData[16] = 168;                  //  IAP_GW_ADDR0
        IapData[17] = 0;                    //  IAP_GW_ADDR0
        IapData[18] = 254;                  //  IAP_GW_ADDR0         
    }
    else
    {
         IapData[0] = 0;
    }
    
        // 보드 리셋
    if (flg_NVIC_SystemReset)
    {
        if (ResetCnt++ > 5)
        {
            flg_NVIC_SystemReset = 0;
            flgIAPModeReset = 0;
            ResetCnt = 0;
            NVIC_SystemReset();
        }
    }
}
#endif
