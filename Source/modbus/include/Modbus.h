/*======================================================================
	File name		:	Modbus.h                    
                    
	Originator	:	Hyundai Elevator Co., Ltd.

	Target			:	TMS320F28335 DSP

	Version			:	1.00
======================================================================*/

/*======================================================================
	History		:
		2012-12-13,		Version 1.00
======================================================================*/
#include "string.h"
#include "stdint.h"

#include "stdbool.h"
//#include "core_cm4.h"
#include "stm32f4xx_usart.h"

#ifndef	_MODBUS_H_
#define	_MODBUS_H_


/* ----------------------- Defines ------------------------------------------*/
// #define FALSE		0
// #define TRUE			!FALSE

// #define	CPUCLK									( 150000000L )
// #define	LSPCLK									( CPUCLK/4 )
#define MB_ADDRESS_BROADCAST    ( 0 )   				// Modbus broadcast address
#define MB_ADDRESS_MIN          ( 1 )   				// Smallest possible slave address
#define MB_ADDRESS_MAX          ( 247 ) 				// Biggest possible slave address

#define U0_CHAR                 ( 0x10 )        // Data 0:7-bits / 1:8-bits

#define SMCLK                   ( 4000000UL )
#define ACLK                    ( 1875000. )

// Timer ticks are counted in multiples of 50us. Therefore 20000 ticks are one second.
#define MB_TIMER_TICKS          ( 20000. )

#define REG_INPUT_START					( 1000 )
#define REG_INPUT_NREGS					( 4 )
#define REG_HOLDING_START				( 0 )
#define REG_HOLDING_NREGS				( 130 )



#define MB_PDU_FUNC_READ_ADDR_OFF               ( MB_PDU_DATA_OFF + 0)
#define MB_PDU_FUNC_READ_REGCNT_OFF             ( MB_PDU_DATA_OFF + 2 )
#define MB_PDU_FUNC_READ_SIZE                   ( 4 )
#define MB_PDU_FUNC_READ_REGCNT_MAX             ( 0x007D )

#define MB_PDU_FUNC_WRITE_ADDR_OFF              ( MB_PDU_DATA_OFF + 0)
#define MB_PDU_FUNC_WRITE_VALUE_OFF             ( MB_PDU_DATA_OFF + 2 )
#define MB_PDU_FUNC_WRITE_SIZE                  ( 4 )

#define MB_PDU_FUNC_WRITE_MUL_ADDR_OFF          ( MB_PDU_DATA_OFF + 0 )
#define MB_PDU_FUNC_WRITE_MUL_REGCNT_OFF        ( MB_PDU_DATA_OFF + 2 )
#define MB_PDU_FUNC_WRITE_MUL_BYTECNT_OFF       ( MB_PDU_DATA_OFF + 4 )
#define MB_PDU_FUNC_WRITE_MUL_VALUES_OFF        ( MB_PDU_DATA_OFF + 5 )
#define MB_PDU_FUNC_WRITE_MUL_SIZE_MIN          ( 5 )
#define MB_PDU_FUNC_WRITE_MUL_REGCNT_MAX        ( 0x0078 )

#define MB_PDU_FUNC_READWRITE_READ_ADDR_OFF     ( MB_PDU_DATA_OFF + 0 )
#define MB_PDU_FUNC_READWRITE_READ_REGCNT_OFF   ( MB_PDU_DATA_OFF + 2 )
#define MB_PDU_FUNC_READWRITE_WRITE_ADDR_OFF    ( MB_PDU_DATA_OFF + 4 )
#define MB_PDU_FUNC_READWRITE_WRITE_REGCNT_OFF  ( MB_PDU_DATA_OFF + 6 )
#define MB_PDU_FUNC_READWRITE_BYTECNT_OFF       ( MB_PDU_DATA_OFF + 8 )
#define MB_PDU_FUNC_READWRITE_WRITE_VALUES_OFF  ( MB_PDU_DATA_OFF + 9 )
#define MB_PDU_FUNC_READWRITE_SIZE_MIN          ( 9 )

#define MB_PDU_FUNC_READ_COILCNT_OFF        		( MB_PDU_DATA_OFF + 2 )
#define MB_PDU_FUNC_READ_COILCNT_MAX        		( 0x07D0 )

#define MB_PDU_FUNC_WRITE_MUL_COILCNT_OFF   		( MB_PDU_DATA_OFF + 2 )
#define MB_PDU_FUNC_WRITE_MUL_VALUES_OFF    		( MB_PDU_DATA_OFF + 5 )
#define MB_PDU_FUNC_WRITE_MUL_COILCNT_MAX   		( 0x07B0 )

#define MB_PDU_FUNC_READ_DISCCNT_OFF        		( MB_PDU_DATA_OFF + 2 )
#define MB_PDU_FUNC_READ_DISCCNT_MAX        		( 0x07D0 )

/*!
 * Constants which defines the format of a modbus frame. The example is
 * shown for a Modbus RTU/ASCII frame. Note that the Modbus PDU is not
 * dependent on the underlying transport.
 *
 * <code>
 * <------------------------ MODBUS SERIAL LINE PDU (1) ------------------->
 *              <----------- MODBUS PDU (1') ---------------->
 *  +-----------+---------------+----------------------------+-------------+
 *  | Address   | Function Code | Data                       | CRC/LRC     |
 *  +-----------+---------------+----------------------------+-------------+
 *  |           |               |                                   |
 * (2)        (3/2')           (3')                                (4)
 *
 * (1)  ... MB_SER_PDU_SIZE_MAX = 256
 * (2)  ... MB_SER_PDU_ADDR_OFF = 0
 * (3)  ... MB_SER_PDU_PDU_OFF  = 1
 * (4)  ... MB_SER_PDU_SIZE_CRC = 2
 *
 * (1') ... MB_PDU_SIZE_MAX     = 253
 * (2') ... MB_PDU_FUNC_OFF     = 0
 * (3') ... MB_PDU_DATA_OFF     = 1
 * </code>
 */

/* ----------------------- Defines ------------------------------------------*/
#define MB_PDU_SIZE_MAX     		( 253 )			// Maximum size of a PDU
#define MB_PDU_SIZE_MIN     		( 1 )				// Function Code
#define MB_PDU_FUNC_OFF     		( 0 )				// Offset of function code in PDU
#define MB_PDU_DATA_OFF     		( 1 )				// Offset for response data in PDU


#define MB_SER_PDU_SIZE_MIN     ( 4 )       // Minimum size of a Modbus RTU frame
#define MB_SER_PDU_SIZE_MAX     ( 256 )     // Maximum size of a Modbus RTU frame
#define MB_SER_PDU_SIZE_CRC     ( 2 )       // Size of CRC field in PDU
#define MB_SER_PDU_ADDR_OFF     ( 0 )       // Offset of slave address in Ser-PDU
#define MB_SER_PDU_PDU_OFF      ( 1 )       // Offset of Modbus-PDU in Ser-PDU


#define MB_ADDRESS_BROADCAST    ( 0 )   		// Modbus broadcast address
#define MB_ADDRESS_MIN          ( 1 )   		// Smallest possible slave address
#define MB_ADDRESS_MAX          ( 247 ) 		// Biggest possible slave address


#define MB_FUNC_NONE                        												  (  0 )
#define MB_FUNC_READ_COILS                										    (  1 )
#define MB_FUNC_READ_DISCRETE_INPUTS       				    (  2 )
#define MB_FUNC_WRITE_SINGLE_COIL             							(  5 )
#define MB_FUNC_WRITE_MULTIPLE_COILS        					  ( 15 )
#define MB_FUNC_READ_HOLDING_REGISTER                (  3 )
#define MB_FUNC_READ_INPUT_REGISTER                     (  4 )
#define MB_FUNC_WRITE_REGISTER                              	(  6 )
#define MB_FUNC_WRITE_MULTIPLE_REGISTERS           ( 16 )
#define MB_FUNC_READWRITE_MULTIPLE_REGISTERS  ( 23 )
#define MB_FUNC_DIAG_READ_EXCEPTION                     (  7 )
#define MB_FUNC_DIAG_DIAGNOSTIC                              (  8 )
#define MB_FUNC_DIAG_GET_COM_EVENT_CNT             ( 11 )
#define MB_FUNC_DIAG_GET_COM_EVENT_LOG             ( 12 )
#define MB_FUNC_OTHER_REPORT_SLAVEID                  ( 17 )
#define MB_FUNC_ERROR                                               ( 128 )


/*! \brief Maximum number of Modbus functions codes the protocol stack
 *    should support.
 *
 * The maximum number of supported Modbus functions must be greater than
 * the sum of all enabled functions in this file and custom function
 * handlers. If set to small adding more functions will fail.
 */
#define MB_FUNC_HANDLERS_MAX                    ( 16 )

/*! \brief Number of bytes which should be allocated for the <em>Report Slave ID
 *    </em>command.
 *
 * This number limits the maximum size of the additional segment in the
 * report slave id function. See eMBSetSlaveID(  ) for more information on
 * how to set this value. It is only used if MB_FUNC_OTHER_REP_SLAVEID_ENABLED
 * is set to <code>1</code>.
 */
#define MB_FUNC_OTHER_REP_SLAVEID_BUF           ( 32 )

#define MB_FUNC_OTHER_REP_SLAVEID_ENABLED       (  1 )	// Report Slave ID
#define MB_FUNC_READ_INPUT_ENABLED              (  1 )	// Read Input Registers
#define MB_FUNC_READ_HOLDING_ENABLED            (  1 )	// Read Holding Registers
#define MB_FUNC_WRITE_HOLDING_ENABLED           (  1 )	// Write Single Register
#define MB_FUNC_WRITE_MULTIPLE_HOLDING_ENABLED  (  1 )	// Write Multiple registers
#define MB_FUNC_READ_COILS_ENABLED              (  1 )	// Read Coils
#define MB_FUNC_WRITE_COIL_ENABLED              (  1 )	// Write Coils
#define MB_FUNC_WRITE_MULTIPLE_COILS_ENABLED    (  1 )	// Write Multiple Coils
#define MB_FUNC_READ_DISCRETE_INPUTS_ENABLED    (  1 )	// Read Discrete Inputs
#define MB_FUNC_READWRITE_HOLDING_ENABLED       (  1 )	// Read/Write Multiple Register


/* Counter (TIMx_CNT) 131220 KJM*/
#define TIM_CNT(tim_base)		MMIO32(tim_base + 0x24)
#define TIM1_CNT			TIM_CNT(TIM1)
#define TIM2_CNT			TIM_CNT(TIM2)
#define TIM3_CNT			TIM_CNT(TIM3)
#define TIM4_CNT			TIM_CNT(TIM4)
#define TIM5_CNT			TIM_CNT(TIM5)
#define TIM6_CNT			TIM_CNT(TIM6)
#define TIM7_CNT			TIM_CNT(TIM7)
#define TIM8_CNT			TIM_CNT(TIM8)
 /* Generic memory-mapped I/O accessor functions 131220 KJM*/   
 #define MMIO8(addr)             (*(volatile uint8_t *)(addr))   
 #define MMIO16(addr)            (*(volatile uint16_t *)(addr))   
 #define MMIO32(addr)            (*(volatile uint32_t *)(addr))   
 #define MMIO64(addr)            (*(volatile uint64_t *)(addr))

typedef unsigned char 	UCHAR;
typedef char    				CHAR;
typedef unsigned short 	USHORT;
typedef short   				SHORT;
typedef unsigned long 	ULONG;

typedef enum
{
    STATE_RX_INIT,				// Receiver is in initial state.
    STATE_RX_IDLE,				// Receiver is in idle state.
    STATE_RX_RCV,					// Frame is beeing received.
    STATE_RX_ERROR				// If the frame is invalid.
} eMBRcvState;

typedef enum
{
    STATE_TX_IDLE,				// Transmitter is in idle state.
    STATE_TX_XMIT					// Transmitter is in transfer state.
} eMBSndState;

//static enum	//HSH TEST
static enum
{
    STATE_ENABLED,
    STATE_DISABLED,
    STATE_NOT_INITIALIZED
} eMBState = STATE_NOT_INITIALIZED;

typedef enum
{
    MB_PAR_NONE,					// No parity
    MB_PAR_ODD,						// Odd parity
    MB_PAR_EVEN						// Even parity
} eMBParity;

typedef enum
{
    EV_READY,							// Startup finished
    EV_FRAME_RECEIVED,		// Frame received
    EV_EXECUTE,						// Execute function
    EV_FRAME_SENT					// Frame sent
} eMBEventType;

typedef enum
{
    MB_EX_NONE = 0x00,
    MB_EX_ILLEGAL_FUNCTION = 0x01,
    MB_EX_ILLEGAL_DATA_ADDRESS = 0x02,
    MB_EX_ILLEGAL_DATA_VALUE = 0x03,
    MB_EX_SLAVE_DEVICE_FAILURE = 0x04,
    MB_EX_ACKNOWLEDGE = 0x05,
    MB_EX_SLAVE_BUSY = 0x06,
    MB_EX_MEMORY_PARITY_ERROR = 0x08,
    MB_EX_GATEWAY_PATH_FAILED = 0x0A,
    MB_EX_GATEWAY_TGT_FAILED = 0x0B
} eMBException;

typedef enum
{
    MB_REG_READ,					// Read register values and pass to protocol stack
    MB_REG_WRITE					// Update register values
} eMBRegisterMode;

typedef enum
{
    MB_ENOERR,						// no error
    MB_ENOREG,						// illegal register address
    MB_EINVAL,						// illegal argument
    MB_EPORTERR,					// porting layer error
    MB_ENORES, 						// insufficient resources
    MB_EIO,								// I/O error
    MB_EILLSTATE,					// protocol stack in illegal state
    MB_ETIMEDOUT					// timeout error occurred
} eMBErrorCode;

typedef eMBException		(*pxMBFunctionHandler) (UCHAR * pucFrame, USHORT * pusLength);

typedef struct
{
    UCHAR           			ucFunctionCode;
    pxMBFunctionHandler		pxHandler;
} xMBFunctionHandler;

static const UCHAR aucCRCHi[] = {
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40
};

static const UCHAR aucCRCLo[] = {
    0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06, 0x07, 0xC7,
    0x05, 0xC5, 0xC4, 0x04, 0xCC, 0x0C, 0x0D, 0xCD, 0x0F, 0xCF, 0xCE, 0x0E,
    0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09, 0x08, 0xC8, 0xD8, 0x18, 0x19, 0xD9,
    0x1B, 0xDB, 0xDA, 0x1A, 0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC,
    0x14, 0xD4, 0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3,
    0x11, 0xD1, 0xD0, 0x10, 0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3, 0xF2, 0x32,
    0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4, 0x3C, 0xFC, 0xFD, 0x3D,
    0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A, 0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38, 
    0x28, 0xE8, 0xE9, 0x29, 0xEB, 0x2B, 0x2A, 0xEA, 0xEE, 0x2E, 0x2F, 0xEF,
    0x2D, 0xED, 0xEC, 0x2C, 0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26,
    0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0, 0xA0, 0x60, 0x61, 0xA1,
    0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67, 0xA5, 0x65, 0x64, 0xA4,
    0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F, 0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 
    0x69, 0xA9, 0xA8, 0x68, 0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA,
    0xBE, 0x7E, 0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C, 0xB4, 0x74, 0x75, 0xB5,
    0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71, 0x70, 0xB0,
    0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92, 0x96, 0x56, 0x57, 0x97,
    0x55, 0x95, 0x94, 0x54, 0x9C, 0x5C, 0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E,
    0x5A, 0x9A, 0x9B, 0x5B, 0x99, 0x59, 0x58, 0x98, 0x88, 0x48, 0x49, 0x89,
    0x4B, 0x8B, 0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
    0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42, 0x43, 0x83,
    0x41, 0x81, 0x80, 0x40
};

/* ----------------------- Supporting functions -----------------------------*/

bool            xMBPortEventGet(  /*@out@ */ eMBEventType * eEvent );

/* ----------------------- Serial port functions ----------------------------*/

void            vMBPortClose( void );

void            xMBPortSerialClose( void );

/* ----------------------- Timers functions ---------------------------------*/

void            xMBPortTimersClose( void );

/* ----------------------- Callback for the protocol stack ------------------*/

/*!
 * \brief Callback function for the porting layer when a new byte is
 *   available.
 *
 * Depending upon the mode this callback function is used by the RTU or
 * ASCII transmission layers. In any case a call to xMBPortSerialGetByte()
 * must immediately return a new character.
 *
 * \return <code>TRUE</code> if a event was posted to the queue because
 *   a new byte was received. The port implementation should wake up the
 *   tasks which are currently blocked on the eventqueue.
 */


//  extern          bool( *pxMBFrameCBByteReceived ) ( void );

//  extern          bool( *pxMBFrameCBTransmitterEmpty ) ( void );
// extern          bool( *pxMBPortCBTimerExpired ) ( void );

/* ----------------------- TCP port functions -------------------------------*/
bool            xMBTCPPortInit( USHORT usTCPPort );

void            vMBTCPPortClose( void );

void            vMBTCPPortDisable( void );

bool            xMBTCPPortGetRequest( UCHAR **ppucMBTCPFrame, USHORT * usTCPLength );

bool            xMBTCPPortSendResponse( const UCHAR *pucMBTCPFrame, USHORT usTCPLength );

/* -----------------------------------------------------*/
void rcc_peripheral_enable_clock(volatile uint32_t *reg, uint32_t en);													//KJM 131219
// void usart_send(USART_TypeDef* USARTx, uint16_t data);																					//KJM 131219
// uint16_t usart_recv(USART_TypeDef* USARTx);																														//KJM 131219
void usart_set_baudrate(USART_TypeDef* USARTx, uint32_t USART_BaudRate);															//KJM 131219
void usart_set_stopbits(uint32_t usart, uint16_t USART_StopBits);						    								                                   //KJM 131219
void usart_set_mode(USART_TypeDef* USARTx, uint16_t USART_Mode);																										//KJM 131219
void usart_set_flow_control(USART_TypeDef* USARTx, uint16_t USART_HardwareFlowControl);																		//KJM 131219
// void usart_disable_rx_interrupt(USART_TypeDef* USARTx);																		//KJM 131219
// void usart_disable_tx_interrupt(USART_TypeDef* USARTx);																		//KJM 131219
// void usart_enable_rx_interrupt(USART_TypeDef* USARTx);																		//KJM 131219
// void usart_enable_tx_interrupt(USART_TypeDef* USARTx);																		//KJM 131219
// void usart_enable(USART_TypeDef* USARTx);																		//KJM 131219
void nvic_enable_irq(uint8_t irqn);																		//KJM 131219
void nvic_disable_irq(uint8_t irqn);																		//KJM 131219
uint8_t nvic_get_pending_irq(uint8_t irqn);																		//KJM 131219
void nvic_set_pending_irq(uint8_t irqn);																		//KJM 131219
void nvic_clear_pending_irq(uint8_t irqn);																		//KJM 131219
uint8_t nvic_get_irq_enabled(uint8_t irqn);																		//KJM 131219
void nvic_set_priority(uint8_t irqn, uint8_t priority);																		//KJM 131219
//void timer_enable_irq(TIM_TypeDef* TIMx, uint32_t irq);
//void timer_disable_irq(TIM_TypeDef* TIMx, uint32_t irq);
//void timer_enable_counter(TIM_TypeDef* TIMx);
//void timer_disable_counter(TIM_TypeDef* TIMx);
// bool timer_interrupt_source(TIM_TypeDef* TIMx, uint32_t flag);
// void timer_clear_flag(TIM_TypeDef* TIMx, uint32_t flag);
// bool timer_get_flag(TIM_TypeDef* TIMx, uint32_t flag);



eMBErrorCode eMBInit(UCHAR ucSlaveAddress, ULONG ulBaudRate, eMBParity eParity);
void eMBRTUInit( UCHAR ucSlaveAddress, ULONG ulBaudRate, eMBParity eParity );
void xMBPortSerialInit(ULONG ulBaudRate, UCHAR ucDataBits, eMBParity eParity );
void xMBPortTimersInit( USHORT usTim1Timeout50us );
void vMBPortTimersDisable( void );
void xMBPortEventPost( eMBEventType eEvent );
void eMBRTUStart( void );
void vMBPortSerialEnable( bool xRxEnable, bool xTxEnable );
void xMBPortSerialGetByte( CHAR * pucByte );
void vMBPortTimersEnable( void );
void eMBEnable( void );
void xMBPortSerialPutByte( CHAR ucByte );
void Scib_tx(void);
void xMBPortEventInit( void );
bool xMBPortEventGet( eMBEventType * eEvent );
USHORT usMBCRC16( UCHAR * pucFrame, USHORT usLen );
eMBErrorCode    eMBRegCoilsCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNCoils, eMBRegisterMode eMode );
eMBErrorCode    eMBRegDiscreteCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNDiscrete );
eMBErrorCode		eMBRegInputCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNRegs );
eMBErrorCode		eMBRegHoldingCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNRegs, eMBRegisterMode eMode );
eMBErrorCode		eMBRTUReceive( UCHAR * pucRcvAddress, UCHAR ** pucFrame, USHORT * pusLength );
eMBErrorCode		eMBRTUSend( UCHAR ucSlaveAddress, const UCHAR * pucFrame, USHORT usLength );


#if MB_FUNC_OTHER_REP_SLAVEID_BUF > 0
eMBException eMBFuncReportSlaveID( UCHAR * pucFrame, USHORT * usLen );
#endif

#if MB_FUNC_READ_INPUT_ENABLED > 0
eMBException    eMBFuncReadInputRegister( UCHAR * pucFrame, USHORT * usLen );
#endif

#if MB_FUNC_READ_HOLDING_ENABLED > 0
eMBException    eMBFuncReadHoldingRegister( UCHAR * pucFrame, USHORT * usLen );
#endif

#if MB_FUNC_WRITE_HOLDING_ENABLED > 0
eMBException    eMBFuncWriteHoldingRegister( UCHAR * pucFrame, USHORT * usLen );
#endif

#if MB_FUNC_WRITE_MULTIPLE_HOLDING_ENABLED > 0
eMBException    eMBFuncWriteMultipleHoldingRegister( UCHAR * pucFrame, USHORT * usLen );
#endif

#if MB_FUNC_READ_COILS_ENABLED > 0
eMBException    eMBFuncReadCoils( UCHAR * pucFrame, USHORT * usLen );
#endif

#if MB_FUNC_WRITE_COIL_ENABLED > 0
eMBException    eMBFuncWriteCoil( UCHAR * pucFrame, USHORT * usLen );
#endif

#if MB_FUNC_WRITE_MULTIPLE_COILS_ENABLED > 0
eMBException    eMBFuncWriteMultipleCoils( UCHAR * pucFrame, USHORT * usLen );
#endif

#if MB_FUNC_READ_DISCRETE_INPUTS_ENABLED > 0
eMBException    eMBFuncReadDiscreteInputs( UCHAR * pucFrame, USHORT * usLen );
#endif

#if MB_FUNC_READWRITE_HOLDING_ENABLED > 0
eMBException    eMBFuncReadWriteMultipleHoldingRegister( UCHAR * pucFrame, USHORT * usLen );


#endif
#endif	// _MODBUS_H_

/*======================================================================
	End of file.
======================================================================*/

