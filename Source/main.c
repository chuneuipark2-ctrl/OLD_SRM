#define BASE_MAIN


#include "main.h"
#include "base.h"

#include "usb_conf.h"
#include "usbh_usr.h"

#include "stm32f4x7_eth_bsp.h"
#include "stm32f4x7_eth.h"
#include "netconf.h"
#include "httpd.h"

static __IO uint32_t uwTimingDelay;
RCC_ClocksTypeDef RCC_Clocks;

// httpserver test //
__IO uint32_t LocalTime = 0; /* this variable is used to create a time reference incremented by 10ms */
uint32_t timingdelay;

static  uint32_t    Timer_2ms_TickCount;
static  uint32_t    Timer_10ms_TickCount;
static  uint32_t    Timer_50ms_TickCount;
static  uint32_t    Timer_200ms_TickCount;

__ALIGN_BEGIN USB_OTG_CORE_HANDLE      USB_OTG_Core __ALIGN_END;
__ALIGN_BEGIN USBH_HOST                USB_Host __ALIGN_END;


static void NVIC_Config(void)
{
  NVIC_InitTypeDef  NVIC_InitStructure;

  NVIC_InitStructure.NVIC_IRQChannel = CAN1_RX0_IRQn;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x0;
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x0;
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&NVIC_InitStructure);
    
  NVIC_InitStructure.NVIC_IRQChannel = CAN1_RX1_IRQn;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x0;
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x0;
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&NVIC_InitStructure);
}


void GPIO_Config (void)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
    
    // DIO
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA | RCC_AHB1Periph_GPIOB | RCC_AHB1Periph_GPIOC | RCC_AHB1Periph_GPIOE
                         | RCC_AHB1Periph_GPIOF | RCC_AHB1Periph_GPIOH | RCC_AHB1Periph_GPIOI, ENABLE);

    // DIGITAL INPUT
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_Init(GPIOB, &GPIO_InitStructure);      //GPIOB - DI13(PB0), DI14(PB1)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_2 | GPIO_Pin_3;
    GPIO_Init(GPIOC, &GPIO_InitStructure);      //GPIOC - DI6(PC13), DI11(PC2), DI12(PC3)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6;
    GPIO_Init(GPIOE, &GPIO_InitStructure);      //GPIOE - DI0(PE2), DI1(PE3), DI2(PE4), DI3(PE5), DI4(PE6)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11;
    GPIO_Init(GPIOF, &GPIO_InitStructure);     //GPIOF - DI9(PF9), DI10(PF10), DI15(PF11)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_10 | GPIO_Pin_11;
    GPIO_Init(GPIOI, &GPIO_InitStructure);     //GPIOI - DI5(PI8), DI7(PI10), DI8(PI11)

    // DIGITAL OUTPUT
    MCU_DO.all = 0;
    UpdateBDO();
    
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
    GPIO_Init(GPIOA, &GPIO_InitStructure);     //GPIOA - DO8(PA8)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOB, &GPIO_InitStructure);     //GPIOB - DO4(PB14), DO5(PB15)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9;
    GPIO_Init(GPIOC, &GPIO_InitStructure);     //GPIOC - DO6(PC8, DO7(PC9)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_11 | GPIO_Pin_12 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOH, &GPIO_InitStructure);     //GPIOH - DO0(PH8), DO1(PH9), DO2(PH11), DO3(PH12), DO9(PH14), DO10(PH15)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_Init(GPIOI, &GPIO_InitStructure);     //GPIOI - DO11(PI0), DO12(PI4), DO13(PI5), DO14(PI6), DO15(PI7)
    
    
    // UART SEL,DE,RE 기능 핀
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB | RCC_AHB1Periph_GPIOD | RCC_AHB1Periph_GPIOE | RCC_AHB1Periph_GPIOG, ENABLE);
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
    GPIO_Init(GPIOB, &GPIO_InitStructure);      //GPIOB - UART1_SEL(PB5)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
    GPIO_Init(GPIOD, &GPIO_InitStructure);      //GPIOD - UART5_SEL(PD3)
    
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_Init(GPIOE, &GPIO_InitStructure);     //GPIOE - UART1_/RE(PE0), UART1_DE(PE1)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
    GPIO_Init(GPIOD, &GPIO_InitStructure);     //GPIOD - UART5_/RE(PD6)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15;
    GPIO_Init(GPIOG, &GPIO_InitStructure);     //GPIOG - UART5_/DE(PG15)
    
    // H-net Reset
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOG, ENABLE);
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
    GPIO_Init(GPIOG, &GPIO_InitStructure);   
    
    // ERR, WD, RDY
    GPIOF->ODR |= GPIO_Pin_6;   // ERR LED OFF
    GPIOF->ODR |= GPIO_Pin_7;   // WD LED OFF
    GPIOF->ODR |= GPIO_Pin_8;   // RDY LED OFF
    
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_8;
    GPIO_Init(GPIOF, &GPIO_InitStructure);

}


void EXTILine9_5_Config(void)
{
    EXTI_InitTypeDef   EXTI_InitStructure;
    GPIO_InitTypeDef   GPIO_InitStructure;
    NVIC_InitTypeDef   NVIC_InitStructure;

    /* Enable GPIOG clock */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOG, ENABLE);
    /* Enable SYSCFG clock */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);
  
    /* Configure PG6 pin as input floating */
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
    GPIO_Init(GPIOG, &GPIO_InitStructure);

    /* Connect EXTI Line6 to PG6 pin */
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOG, EXTI_PinSource6);

    /* Configure EXTI Line6 */
    EXTI_InitStructure.EXTI_Line = EXTI_Line6;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;  
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    /* Enable and set EXTI Line0 Interrupt to the lowest priority */
    NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x0F;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x0F;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}


int main(void)
{
    /* SysTick end of count event each 1ms */
    RCC_GetClocksFreq(&RCC_Clocks);
    SysTick_Config(RCC_Clocks.HCLK_Frequency / 1000);

    InitUART1();            // 통신모뎀
    InitUART3();            // HHT
    InitUART5();            // 인버터
    InitCAN1();             // CANopen (SEW 드라이브)   
    InitCAN2();             // Spare (미사용)
    InitDMA();
    InitFSMC();             // MKY43, SRAM
    InitSPI2();             // FRAM
    InitSPI3();             // SSI
    InitRTC();
	
		InitParameteReference();		// Modbus Drive Parameter Init
		InitHparameterReference();	// HHT Request Parameter Init
        
    GPIO_Config();
    
    NVIC_EnableIRQ(SPI3_IRQn);
    EXTILine9_5_Config();   // ST통신 외부인터럽트
    NVIC_Config();
    
    LCD_Create();
    InitMKY43();            // ST통신(H-net) 
   
    IOE16_Config();         // I/O Expander (I2C)  
    
    Gcp_Create();          // GCP 통신
    
    eMBInit(MB_RTU, 0x0A, 0, 19200, MB_PAR_NONE);
    eMBEnable();
    
    RACK_Create();
    STN_Create();

    UpdateSpdset();     // 속도 가감속 설정 읽어들이기

    Uart1Enable(TRUE, FALSE);
    UART1_RE_ON();
    UART1_DE_ON();

    UART5_RE_ON();
    UART5_DE_ON();

#ifdef  __USE_STMC    
    STMC_DO.bit.FK1_EM = 1;
    STMC_DO.bit.FK2_EM = 1;
#endif    
    
    TsData.STAT3.bit.Auto_mode = 1;
    TsData.STAT3.bit.T_INI = 0;
    TsData.STAT3.bit.L_INI = 0;
    TsData.STAT3.bit.F_INI = 0;
   
    if (*pCalibCmd[TRAV1] == 2)     TsData.STAT3.bit.T_INIOK = 1;
    else                            TsData.STAT3.bit.T_INIOK = 0;
    if (*pCalibCmd[LIFT] == 2)      TsData.STAT3.bit.L_INIOK = 1;
    else                            TsData.STAT3.bit.L_INIOK = 0;
    
    TsData.STAT3.bit.F_INIOK = 1;

#ifndef  __USE_MDX
    HIMC[LIFT].CONTROL1.bit.RESET = 1;
    HIMC[TRAV1].CONTROL1.bit.RESET = 1;
#endif    

    if (_LT_POSI_BACKUP_ == 0)   _LT_POSI_BACKUP_ = 0xFFFFFFFF;
    if (_TR_POSI_BACKUP_ == 0)   _TR_POSI_BACKUP_ = 0xFFFFFFFF;
    
    USBH_Init(&USB_OTG_Core, USB_OTG_FS_CORE_ID, &USB_Host, &USBH_MSC_cb, &USR_cb);
    
	flg_boot = 1;
	
    while (1)
    {
        if (Elapsed(Timer_2ms_TickCount) >= 2)	
        {
            Timer_2ms_TickCount = GetTickCount();
            timer_2ms();    
        }
        
        if (Elapsed(Timer_10ms_TickCount) >= 10)
        {
            Timer_10ms_TickCount = GetTickCount();
            timer_10ms();
        }
        
        if (Elapsed(Timer_50ms_TickCount) >= 50)
        {
            Timer_50ms_TickCount = GetTickCount();
            timer_50ms();
        }

        if (Elapsed(Timer_200ms_TickCount) >= 200)
        {
            Timer_200ms_TickCount = GetTickCount();
            timer_200ms();
        }
    }
}


void Delay(__IO uint32_t nTime)
{ 
  uwTimingDelay = nTime;

  while(uwTimingDelay != 0);
}


void TimingDelay_Decrement(void)
{
  if (uwTimingDelay != 0x00)
  { 
    uwTimingDelay--;
  }
}


#ifdef  USE_FULL_ASSERT

/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t* file, uint32_t line)
{ 
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */

  /* Infinite loop */
  while (1)
  {
  }
}
#endif

