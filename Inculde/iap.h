
#ifdef  __USE_IAP

#ifndef     _IAP_H_
#define     _IAP_H_


#include    "base.h"

void udp_mmi_connect(void);
void udp_mmi_receive_callback(void *arg, struct udp_pcb *upcb, struct pbuf *p, struct ip_addr *addr, u16_t port);
void UpdateIAP (void);

extern  uint32_t IapData[0x400];

extern  struct  pbuf   *mmi_pbuf;
extern  uint8_t     MmiTxBuf[21];
extern  uint32_t    flg_NVIC_SystemReset;
extern  uint32_t    ResetCnt;
extern  uint32_t    flgIAPModeReset;

#endif      //_IAP_H_

#endif

