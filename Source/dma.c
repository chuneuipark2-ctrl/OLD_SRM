#include    "base.h"

extern  uint32_t   RX_HHT_KEY;

void InitDMA (void)
{
    //NVIC_InitTypeDef NVIC_InitStructure;
    DMA_InitTypeDef  DMA_InitStructure;
    __IO uint32_t    Timeout;
    
    /* Enable DMA clock */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA1, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE);
  
    /* Reset DMA Stream registers (for debug purpose) */
    DMA_DeInit(DMA1_Stream1);

    /* Check if the DMA Stream is disabled before enabling it.
        Note that this step is useful when the same Stream is used multiple times:
        enabled, then disabled then re-enabled... In this case, the DMA Stream disable
        will be effective only at the end of the ongoing data transfer and it will 
        not be possible to re-configure it before making sure that the Enable bit 
        has been cleared by hardware. If the Stream is used only once, this step might 
        be bypassed. */
    while (DMA_GetCmdStatus(DMA1_Stream1) != DISABLE)
    {
    }
  
    /* Configure DMA Stream */
    DMA_InitStructure.DMA_Channel = DMA_Channel_4;  
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t) &(USART3->DR);
    DMA_InitStructure.DMA_Memory0BaseAddr = (uint32_t) &(RX_HHT_KEY);
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;
    DMA_InitStructure.DMA_BufferSize = 1;    //(uint32_t)BUFFER_SIZE;
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Disable;
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Word;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Word;
    DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;
    DMA_InitStructure.DMA_Priority = DMA_Priority_Low;
    DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;         
    DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_Full;
    DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;
    DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
    DMA_Init(DMA1_Stream1, &DMA_InitStructure);
    
    DMA_FlowControllerConfig(DMA1_Stream1, DMA_FlowCtrl_Peripheral);
    
    /* Enable DMA Stream Transfer Complete interrupt */
    //DMA_ITConfig(DMA1_Stream4, DMA_IT_TC, ENABLE);

    /* DMA Stream enable */
    DMA_Cmd(DMA1_Stream1, ENABLE);

    /* Check if the DMA Stream has been effectively enabled.
        The DMA Stream Enable bit is cleared immediately by hardware if there is an 
        error in the configuration parameters and the transfer is no started (ie. when
        wrong FIFO threshold is configured ...) */
    Timeout = 10000;    //TIMEOUT_MAX;
    while ((DMA_GetCmdStatus(DMA1_Stream1) != ENABLE) && (Timeout-- > 0))
    {
    }
   
    /* Check if a timeout condition occurred */
    if (Timeout == 0)
    {
        /* Manage the error: to simplify the code enter an infinite loop */
        while (1)
        {
        }
    }

    /* Enable the DMA Stream IRQ Channel */
    //NVIC_InitStructure.NVIC_IRQChannel = DMA_STREAM_IRQ;
    //NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    //NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    //NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    //NVIC_Init(&NVIC_InitStructure);   
}


