

/* ----------------------- Platform includes --------------------------------*/
#include "port.h"
#include "stm32f4xx_conf.h"
/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mbport.h"

/* ----------------------- Defines ------------------------------------------*/
/* Timer ticks are counted in multiples of 50us. Therefore 20000 ticks are
 * one second.
 */
#define MB_TIMER_TICKS          ( 20000L )

/* ----------------------- Start implementation -----------------------------*/
BOOL
xMBPortTimersInit( USHORT usTim1Timeout50us )
{  
	  NVIC_InitTypeDef NVIC_InitStructure;
    TIM_TimeBaseInitTypeDef  base_timer;

	/* -----------------------------------------------------------------------------------------
     TIM2 Configuration: for ADC Sampling rate
     TIM2CLK = 142 MHz, Prescaler = 37, TIM2 counter clock = 7200 Hz
     CC2 update rate = TIM2 counter clock / ((1000*usTim1Timeout50us)+1) = ?hz    f CK_PSC/(PSC[15:0] + 1)             
   ----------------------------------------------------------------------------------------- */
	
	
    /* TIM2 clock enable */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);  //TIMER2 Clock ¼ÂÆÃ
    /* Time base configuration */
//     TIM_TimeBaseStructure.TIM_Period = 1000*usTim1Timeout50us;    	//
//     TIM_TimeBaseStructure.TIM_Prescaler = 55;					    //
//     TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;		//
//     TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;	//
//     TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
	TIM_TimeBaseStructInit(&base_timer);

    base_timer.TIM_Prescaler = 4200 - 1;					    //
			
    base_timer.TIM_Period = ((uint32_t) usTim1Timeout50us) -1;   	//
    base_timer.TIM_ClockDivision = 0;		//
    base_timer.TIM_CounterMode = TIM_CounterMode_Up;	//
			TIM_TimeBaseInit(TIM2, &base_timer);
    
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
		
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
		
		NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		NVIC_Init( &NVIC_InitStructure);
		
		TIM_Cmd( TIM2, ENABLE);

    return TRUE;
}

void
vMBPortTimersEnable()
{
//    TIM_ClearFlag(TIM2, TIM_FLAG_Update); 
    TIM_SetCounter(TIM2, 0);			
 //   TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);
    TIM_Cmd(TIM2,ENABLE);

    //GPIO_SetBits(GPIOC, GPIO_Pin_0);
}

void
vMBPortTimersDisable()
{
//    TIM_ITConfig(TIM2,TIM_IT_Update,DISABLE);
    TIM_Cmd(TIM2,DISABLE);

    //GPIO_ResetBits(GPIOC, GPIO_Pin_0);
}

void
TIM2_IRQHandler( void )
{
    if(TIM_GetITStatus(TIM2,TIM_IT_Update)!=RESET)
    {
        TIM_ClearITPendingBit(TIM2,TIM_IT_Update);

        (void)pxMBPortCBTimerExpired();
    }
}

void prvvTIMERExpiredISR( void )
{
	( void )pxMBPortCBTimerExpired();
}
