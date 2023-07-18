#ifndef     _BASE_H_
#define     _BASE_H_

#include    <stdio.h>
#include    "stm32f4xx.h"
#include    "timer.h"
#include    "cp.h"
#include    "uart.h"
#include    "dma.h"
#include    "Device.h"
#include    "KeyMenu.h"
#include    "KeyData.h"
#include    "FlashRom.h"
#include    "can.h"
#include    "manual.h"
#include    "mb.h"
#include    "ts.h"
#include    "mky43.h"
#include    "Def_Mac.h"
#include    "ioe16.h"
#include    "fsmc.h"
#include    "spi.h"
#include    "rtc.h"
#include    "sci.h"
#include    "fault.h"
#include    "usbh_core.h"
#include    "usbh_usr.h"
#include    "usbh_msc_core.h"
#include    "stm32f4x7_eth_bsp.h"
#include    "stm32f4x7_eth.h"
#include    "udp_main.h"
#include    "udp_echoclient.h"
#include    "tcp_echoclient.h"
#include    "netconf.h"
#include    "fork.h"
#include    "online.h"
#include    "comm_gcp.h"
//#include    "httpserver.h"
#ifdef  __USE_IAP
#include    "iap.h"
#endif

#ifdef  __USE_STMC
#include    "stmc.h"
#endif

#ifdef	__USE_MDX
#include    "mdx.h"
#ifdef  __USE_MDX_FK
#include    "mdx_fk.h"
#endif

#elif   __USE_HIMC
#include    "himc.h"
#endif



#ifdef BASE_MAIN
	uint32_t	SysTick_cnt;
#else
	extern	uint32_t	SysTick_cnt;
#endif


#endif /* _BASE_H_ */
