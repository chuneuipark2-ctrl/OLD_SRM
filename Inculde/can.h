#ifndef _CAN_H_
#define _CAN_H_

#include    "base.h"

#define	LIFT			0
#define	TRAV1		1
#define	TRAV2		2
#define	FORK1		3
#define	FORK2		4
#define	FORK		2

// MOVILINK management byte
#define     READ_PARA_4BYTE         0x31
#define     WRITE_PARA_VLT_4BYTE    0x33
#define     WRITE_PARA_4BYTE        0x32
#define     WRITE_PARA              0x02

#define     ID_INV1     2
#define     ID_INV2     3
#define     ID_INV3     4
#define     ID_INV4     5
#define     ID_INV5     6

// index
#define     BIN_DI04            0x209200
#define     BIN_DI05            0x209300
#define     SW_LIMIT_CW         0x21B900
#define     SW_LIMIT_CCW        0x21BA00
#define     POS_WINDOW          0x208B01  // 4.6.1 reference signal  in position dt1 - window width
#define     LAG_ERR             0x213D04        // Lag Error  FCB09 DT1
#define     POS_OFFSET          0x22BF00
#define     JERKTIME            0x22CA00
#define     RAMP_T11_DOWN_CW    0x211700
#define     RAMP_T11_DOWN_CCW   0x211900
#define     STOP_RAMP_T13       0x211C00
#define     EMG_RAMP_T14        0x211D00
#define     RAMP_T21_UP_CW      0x211E00
#define     RAMP_T21_DOWN_CW    0x211F00
#define     RAMP_T21_UP_CCW     0x212000
#define     RAMP_T21_DOWN_CCW   0x212100
#define     RAMP_T22_UPDOWN     0x212200
#define     STOP_RAMP_T23       0x212400
#define     EMG_RAMP_T24        0x212500
#define     SETPOINT_N11        0x212900
#define     SETPOINT_N12        0x212A00
#define     SETPOINT_N13        0x212B00
#define     SETPOINT_N21        0x212C00
#define     SETPOINT_N22        0x212D00
#define     SETPOINT_N23        0x212E00
#define     REFERENCE_OFFSET    0x21AF00
#define     OPERATION_MODE      0x217E00        //RHS190509
#define     VEL_PGAIN  0x20D404
#define     VEL_IGAIN  0x20D405    // Time constant
#define		TORQUE_BOOST	0x20D404
#define		D_INPUT0 0x208E10  // DI 0
#define		D_INPUT1 0x208E11

#define		D_INPUT2 0x208E12
#define		D_INPUT3 0x208E13
#define		D_INPUT4 0x208E14
#define		D_INPUT5 0x208E15
#define		D_INPUT6 0x208E16
#define		D_INPUT7 0x208E17
#define		D_OUTPUT0 0x208F10  // DI 1
#define		D_OUTPUT1 0x208F11
#define		D_OUTPUT2 0x208F12
#define		D_OUTPUT3 0x208F13
#define		D_OUTPUT4 0x208F14
#define		D_OUTPUT5 0x208F15
#define		D_OUTPUT6 0x208F16
#define		D_OUTPUT7 0x208F17


//RHS190509
#define     CFC              11       
#define     CFC_IPOS     13


typedef union
{
    uint64_t    all;
    uint8_t     data[8];
    struct
    {
        uint16_t    STATE;
        int32_t     POSITION;
    }   part;
    struct
    {
			// Byte 2
        uint16_t    MT_TN     	 :1;     		// (Bit 0) Moter Turning
        uint16_t    INV_RD      :1;     		// (Bit 1) Inverter Raady
        uint16_t    IPOS_RF    :1;     		// (Bit 2) IPOS reference
        uint16_t    TPR     			 :1;     		// (Bit 3) Target Position reached
        uint16_t    BK_OP  		 :1;     		// (Bit 4) Brake released
        uint16_t    ERR     			 :1;     		// (Bit 5) Error
        uint16_t    SYNC    	 	 :1;     		// (Bit 6) Tracking Sync   --- 구 Limit Switch CW
        uint16_t    HERATBIT  :1;     		// (Bit 7) Heart Bit Blink    --- 구 Limit Switch CCW

			// Byte 1
		uint16_t    INVST     	 :8;
			
        int32_t     POSITION;
    }   bit;
} state1;

typedef union
{
    uint64_t    all;
    uint8_t     data[8];
    struct
    {
        uint16_t     SPEED;                  //PO4
        int16_t     POSERROR;//CURRENT;            //PO5           //RHS190829
        int16_t    CURRENT;////UTILISATION;        //PO6           //RHS190829
		int32_t		PAR_READING;			//RHS221213
    }   part;
} state2;

typedef union
{
    uint64_t    all;
    uint8_t     data[8];
    struct
    {
        uint16_t     	MAIN_ERRCODE;                  //PI8
        uint16_t     	SUB_ERRCODE;					//PI9
        uint16_t		FB_ERRCODE;						//PI10
    }   part;
} state3;

typedef union
{
    uint64_t    all;
    uint8_t     data[8];
    struct
    {
        uint16_t    CONTROL;
        int32_t    POSITION;
    }   part;
    struct
    {		
			
			// Byte 하위
				uint16_t    CON_INHB 	:1;     			// (Bit 0) Contr. inhibit/enable
                uint16_t    RPD_STOP   :1;     			// (Bit 1) Enable/Rapid stop
				uint16_t    STOP        	:1;     			// (Bit 1) Enable/Stop
				//uint16_t    RPD_STOP	:1;     			// (Bit 2) Enable/Rapid stop
				uint16_t    RQST_READ  :1;				// (Bit 3) Parameter Reading
				uint16_t    RQST_WRITE:1;				// (Bit 4) Parameter Writing
				uint16_t    reserved3  	:1;				// (Bit 5)
				uint16_t    RESET        	:1;     			// (Bit 6) Reset Fault
				uint16_t    LIMIT_SWOFF:1;				// (Bit 7) Hardware Limit SW  0 : 활성화, 1: 비활성화
			
			// Byte 상위
				uint16_t    START      	:1;     			// (Bit 0) Start
				uint16_t    JOG_P      	:1;     			// (Bit 1) JOG+
				uint16_t    JOG_N      	:1;     			// (Bit 2) JOG-
				uint16_t    MODE_SEL	:2;     			// (Bit 3,4) Mode Select    <TRAV> 0= EmStop, 1=EmStop, 2=AppStop <LIFT> 1= JOG, 3= AUTO, 2= ZERO
				uint16_t    reserved5  	:1;				// (Bit 5) 
				uint16_t    reserved6   	:1;				// (Bit 6) 
				uint16_t    FORK_REACHED 	:1;		// (Bit 7)  포크 뻗어있을때 ON, 그외 off
				
				int32_t    POSITION;
    }   bit;
} control1;

typedef union
{
    uint64_t    all;
    uint8_t     data[8];
    struct
    {
        int16_t    	SPEED;
        int16_t    	ACC_MSEC;
        int16_t    	DEC_MSEC;
		int16_t		JK_TIME;
    }   part;
} control2;

struct invdata		//RHS210328
{
    control1    CONTROL1[5];
    control2    CONTROL2[5];
    state1      STATE1[5];
    state2      STATE2[5];
	state3      STATE3[5];
};  

#ifdef  __USE_MDX
extern struct invdata MDX61B;
#endif
extern  CanTxMsg TxMessage;
extern  uint32_t    CanopenMode;
extern  uint32_t    flg_InvParaChg;


extern uint32_t    flg_Trav1ParaChg,flg_Trav2ParaChg;
extern uint32_t    flg_LiftParaChg;
extern uint32_t    flg_Fork1ParaChg;
extern uint32_t    flg_Fork2ParaChg;

extern uint32_t    flg_Trav1ParaState;
extern uint32_t    flg_LiftParaState;
extern uint32_t    flg_Fork1ParaState;
extern uint32_t    flg_Fork2ParaState;

extern  int32_t SetMdxParaInv;
extern  int32_t SetMdxParaItem;
extern  int32_t flgInitMdxRxPdo;    //hsh180703


void InitCAN1 (void);
void InitCAN2 (void);
uint32_t PdoReadAccess(uint32_t index, uint32_t ID);
void PdoWriteAccess(uint32_t index, uint32_t ID, uint32_t data, uint32_t numbyte);
uint32_t InvParameterReadAccess(uint32_t index, uint32_t ID, uint32_t service);
void InvParameterWriteAccess(uint32_t index, uint32_t ID, uint32_t data, uint32_t service);
void WriteRXPDO1(uint32_t ID, uint32_t control, uint32_t position);
void WriteRXPDO2(uint32_t ID, uint32_t speed, uint32_t StartRamp, uint32_t StopRamp);
void SendSYNC(void);
void UpdateInvStatus(void);
void UpdateInvControl(void);
void WriteInvControl(void);
void CANopenOperationMode(uint16_t  mode);
uint32_t ChkCOMM (void);
void CanopenTest (void);
void    SetLtJerkTime(uint16_t TIME);
void SetTrJerkTime(uint16_t TIME);//RHS190425
void SetOperationMode(uint16_t MODE);//RHS190509
void InitMdxRxPdo (void);
void SetMdxParameter (uint32_t INV, uint32_t ITEM);
//void InvParameterWrite (uint16_t INVSEL, uint32_t PARA, uint16_t DATA);
void InvParameterWriteVlt4byte (uint32_t index, uint32_t ID, uint32_t data);
void InvParameterWriteVerify (uint32_t index, uint32_t ID, uint32_t data, uint32_t service);

#endif


