#ifndef	_MKY43_H_
#define	_MKY43_H_

#include    "base.h"

#define MKY43_RESET()   GPIOG->ODR &= ~GPIO_Pin_8;  Delay(1);   GPIOG->ODR |= GPIO_Pin_8;  // MKY43 RESET

#define SA_STS1         (18)
#define SA_STS2         (19)
#define SA_STS3         (20)
#define SA_STS4         (21)
#define SA_LTINV        (10)    // 10~13
#define SA_TRINV1       (14)    // 14~17
#define SA_STMC         (21)    // 21,22
#define SA_STMC_WA      (8)     // 8,9 (Write Access)
#define SA_LTINV_WA     (2)     // 2,3,4
#define SA_TRINV1_WA    (5)     // 5,6,7


// 포크 홈복귀 센서 확인
#define fST_GWL         (!(fST_SEN->bit.X02))
#define fST_GWR         (!(fST_SEN->bit.X03))
#define fST_FEL         (fST_SEN->bit.X08)
#define fST_FER         (fST_SEN->bit.X09)
#define fST_FCL         (fST_SEN->bit.X10)
#define fST_FCR         (fST_SEN->bit.X11)
#define fST_FOKL        (!(fST_SEN->bit.X12))
#define fST_FOKR        (!(fST_SEN->bit.X13))


#define ST_FORCED       (ST0L.bit.D00)

// 8BIT 인터록 센서 출력 //
#define ST_CVNO1        (ST0L.bit.D24)
#define ST_CVNO2   	    (ST0L.bit.D25)
#define ST_CVNO3		(ST0L.bit.D26)
#define ST_CVNO4		(ST0L.bit.D27)
#define ST_CVNO5		(ST0L.bit.D28)
#define ST_CVNO6		(ST0L.bit.D29)
#define ST_CVNO7		(ST0L.bit.D30)
#define ST_CVNO8		(ST0L.bit.D31)

#define ST_MCTM         (ST1L.bit.D16)
#define ST_MCUB         (ST1L.bit.D17)			// Up Bk
#define ST_MCFM         (ST1L.bit.D18)
#define ST_MCFB         (ST1L.bit.D19)
#define ST_T1FSPC       (ST1L.bit.D20)          // T1 Fixed Setpoint changeover (FORK DIR)
#define ST_T1SPO        (ST1L.bit.D21)          // T1 Spare Output

#define ST_MCLM         (ST1L.bit.D24)
#define ST_MCFM2        (ST1L.bit.D26)
#define ST_MCFB2        (ST1L.bit.D27)
#define ST_LFSPC        (ST1L.bit.D28)          // L Fixed Setpoint changeover (FORK DIR)
#define ST_LSPO         (ST1L.bit.D29)          // L Spare Output

// STIFB1-1
#define	ST_GOX1			(ST18.bit.X00)						
#define ST_GOXH1        (ST18.bit.X01)							
#define	ST_GWL1			(!ST18.bit.X02)						
#define	ST_GWR1			(!ST18.bit.X03)		//D		1
#define ST_GDHFL1       (!ST18.bit.X04)						
#define ST_GDHFR1       (!ST18.bit.X05)						
#define ST_GDHRL1       (!ST18.bit.X06)						
#define ST_GDHRR1       (!ST18.bit.X07)			//0		0

// STIFB1-2
#define	ST_FEL1			(ST18.bit.X08)						
#define	ST_FER1			(ST18.bit.X09)						
#define	ST_FCL1			(ST18.bit.X10)						
#define	ST_FCR1			(ST18.bit.X11)			//c		1
#define ST_FOKL1        (ST18.bit.X12)							
#define ST_FOKR1        (ST18.bit.X13)							
#define	ST_DSTL1		(!ST18.bit.X14)						
#define	ST_DSTR1		(!ST18.bit.X15)			//0		0

// STIFB1-3
#define ST_GDHHL1       (!ST18.bit.X16)
#define ST_GDHHR1       (!ST18.bit.X17)
#define	ST_GWL1e		(!ST18.bit.X18)
#define	ST_GWR1e		(!ST18.bit.X19)			//0
#define	ST_RTF1			(!ST18.bit.X20)
#define	ST_RTR1			(!ST18.bit.X21)
#define	ST_DSTL1e		(!ST18.bit.X22)
#define	ST_DSTR1e		(!ST18.bit.X23)			//3

// STIFB1-4
#define	ST_LSU			(ST18.bit.X24)   // 센서 신호 확인 필요
#define	ST_LSD			(ST18.bit.X25)
#define	ST_LDU			(!ST18.bit.X26)
#define	ST_LDD			(!ST18.bit.X27)			//5
#define 	ST_LHP          	(!ST18.bit.X28)  // SEW MDX61일 경우 인버터에서 직접 받음
//사용하지 않음 RHS211125
#define	ST_SSU			0//(ST18.bit.X29)
#define	ST_SSD			0//(ST18.bit.X30)
//현대엘리베이터 CP . SSU와 SSD 사용앙함.
#define	ST_DSTL2e		(!ST18.bit.X29)
#define	ST_DSTR2e		(!ST18.bit.X30)

#define	ST_GOXM1		(ST18.bit.X31)   //RHS190509

// STIFB2-1
#define ST_TSF			(ST19.bit.X00)
#define ST_TSR			(ST19.bit.X01)
#define ST_TDF			(!ST19.bit.X02)
#define ST_TDR			(!ST19.bit.X03)
#define ST_THP			(!ST19.bit.X04)

// 8BIT 인터록 INPUT
#define ST_CVOK1        (ST19.bit.X08)
#define ST_CVOK2   	    (ST19.bit.X09)
#define ST_CVOK3		(ST19.bit.X10)
#define ST_CVOK4		(ST19.bit.X11)
#define ST_CVOK5		(ST19.bit.X12)
#define ST_CVOK6		(ST19.bit.X13)
#define ST_CVOK7		(ST19.bit.X14)
#define ST_CVOK8		(ST19.bit.X15)

// STIFB3-1
#define	ST_GOX2			(ST20.bit.X00)
#define ST_GOXH2        (ST20.bit.X01)
#define	ST_GWL2			(!ST20.bit.X02)
#define	ST_GWR2			(!ST20.bit.X03)
#define ST_GDHFL2       (!ST20.bit.X04)
#define ST_GDHFR2       (!ST20.bit.X05)
#define ST_GDHRL2       (!ST20.bit.X06)
#define ST_GDHRR2       (!ST20.bit.X07)

// STIFB3-2
#define	ST_FEL2			(ST20.bit.X08)
#define	ST_FER2			(ST20.bit.X09)
#define	ST_FCL2			(ST20.bit.X10)
#define	ST_FCR2			(ST20.bit.X11)
#define ST_FOKL2        (ST20.bit.X12)
#define ST_FOKR2        (ST20.bit.X13)
#define	ST_DSTL2		(!ST20.bit.X14)
#define	ST_DSTR2		(!ST20.bit.X15)

// STIFB3-3
#define	ST_FHL1			(ST20.bit.X16)
#define	ST_FHR1			(ST20.bit.X17)
#define	ST_FML1			(ST20.bit.X18)
#define	ST_FMR1			(ST20.bit.X19)
#define	ST_DSTLR1		(!ST20.bit.X20)
#define	ST_DSTRR1		(!ST20.bit.X21)
#define ST_ODSTL1       (!ST20.bit.X22)
#define ST_ODSTR1       (!ST20.bit.X23)

// STIFB3-4
#define	ST_FHL2			(ST20.bit.X24)
#define	ST_FHR2			(ST20.bit.X25)
#define	ST_FML2			(ST20.bit.X26)
#define	ST_FMR2			(ST20.bit.X27)
#define	ST_DSTLR2		(!ST20.bit.X28)
#define	ST_DSTRR2		(!ST20.bit.X29)
#define ST_ODSTL2       (!ST20.bit.X30)
#define ST_ODSTR2       (!ST20.bit.X31)

#define ST_MCTMF        (ST21.bit.X00)
#define ST_MCFMF        (ST21.bit.X01)
#define ST_MCLMF        (ST21.bit.X02)
#define ST_MCFM2F       (ST21.bit.X03)
#define ST_T1PSF        (ST21.bit.X04)      // T1 Parameter Changeover fb
#define ST_T1OSO        (ST21.bit.X05)      // T1 Output State ON
#define ST_LPSF         (ST21.bit.X06)      // L Parameter Changeover fb
#define ST_LOSO         (ST21.bit.X07)      // L Output State ON
#define ST_M_EST        (ST21.bit.X08)
#define ST_M_KEYSW      (ST21.bit.X09)
#define ST_MI_FLT       (ST21.bit.X10)

struct Register {
    unsigned short   RFR[4];       //0x300-
    unsigned short   LFR[4];       //0x308-
    unsigned short   MFR[4];       //0x310-
    unsigned short   DRFR[4];      //0x318-
    unsigned short   LGR[4];       //0x320-
    unsigned short   MGR[4];       //0x328-
    unsigned short   DRCR[4];      //0x330-

    unsigned short   RHCR0;        //0x338-
    unsigned short   RHCR1;        //0x33A-
    unsigned short   WHCR0;        //0x33C-
    unsigned short   WHCR1;        //0x33E-
    
    unsigned short   MSLR;         //0x340-
    unsigned short   MSRR;         //0x342-
    unsigned short   MESR;         //0x344-
    unsigned short   MSCR;         //0x346-
    unsigned short   MR0CR;        //0x348-
    unsigned short   MR1CR;        //0x34A-

    unsigned short   CCTR;         //0x34C-
    unsigned short   UTCR;         //0x34E-
    unsigned short   QCR;          //0x350-
    unsigned short   NFSR;         //0x352-
    unsigned short   FSR;          //0x354-
    unsigned short   BCR;          //0x356-

    unsigned short   INT0CR;       //0x358-
    unsigned short   INT1CR;       //0x35A-
    unsigned short   IT0CR;        //0x35C-
    unsigned short   IT1CR;        //0x35E-
    unsigned short   INT0SR;       //0x360-
    unsigned short   INT1SR;       //0x362-

    unsigned short   SSR;          //0x364-
    unsigned short   SCR;          //0x366-
    unsigned short   CCR[4];       //0x368-

    unsigned short   RHPB0[4];     //0x370-
    unsigned short   RHPB1[4];     //0x378-
    unsigned short   WHPB0[4];     //0x380-
    unsigned short   WHPB1[4];     //0x388-
    unsigned short   dummy[56];    //0x390-0x3FF 56Word
};

struct cunet {
    unsigned short      GM[64][4];        	//0x000 Global
    unsigned short      MAIL_S[32][4];    	//0x200 Mail Send Buufer
    struct Register     REG;                //0x300 register
    unsigned short      MAIL_R0[32][4];   	//0x400 Mail Receive Buufer1
    unsigned short      MAIL_R1[32][4];   	//0x500 Mail Receive Buufer2
};


typedef union
{
    uint64_t    all;
    uint32_t    data[2];
    struct
    {
        uint16_t    CONTROL;
        int16_t     SPD_M1;
        int32_t     POS_M1;
    }   part;
    struct
    {
        uint16_t    CON_INHB    :1;
        uint16_t    RPD_STOP    :1;
        uint16_t    STOP        :1;
        uint16_t    RESET       :1;
        uint16_t    START       :1;
        uint16_t    JOG_P       :1;
        uint16_t    JOG_N       :1;
        uint16_t    HOME        :1;
        uint16_t    MODE_SEL    :3;
        uint16_t    MT_SEL      :2;
        uint16_t    LSUD        :1;     // 승강만 해당
        uint16_t    STN         :1;     // 승강만 해당
        uint16_t    HPCHK       :1;
        int16_t     SPD_M1;
        int32_t     POS_M1;
    }   bit;
} control1_ST;


typedef union
{
    uint64_t    all;
    uint32_t    data[2];
    struct
    {
        int16_t     ACC_M1;
        int16_t     DEC_M1;
        int16_t     JT_ACC_M1;
        int16_t     JT_DEC_M1;
    }   part;
    struct
    {
        int16_t     ACC_M1;
        int16_t     DEC_M1;
        int16_t     JT_ACC_M1;
        int16_t     JT_DEC_M1;
    }   bit;
} control2_ST;


typedef union
{
    uint64_t    all;
    uint32_t    data[2];
    struct
    {
        uint16_t     FK_CONTROL;
        uint16_t     spare1;
        uint16_t     spare2;
        uint16_t     spare3;
    }   part;
    struct
    {
        uint16_t    spare0          :1;
        uint16_t    FK_RPD_STOP     :1;
        uint16_t    FK_STOP         :1;
        uint16_t    spare1          :5;
        uint16_t    FK_SPD          :3;
        uint16_t    FK_DIR          :2;
        uint16_t    FK_STRK         :1;
        uint16_t    FK_MODE         :2;
        uint16_t    spare2;
        uint16_t    spare3;
        uint16_t    spare4;

    }   bit;
} control3_ST;


typedef union
{
    uint64_t    all;
    uint32_t    data[2];
    struct
    {
        uint16_t    INV_STATE;
        uint16_t    MAIL_CHKSUM;
        uint16_t    MX00_MX15;
        uint16_t    MY00_MY15;
    }   part;
    struct
    {
        uint16_t    INV_STATE1  :8;
        uint16_t    INV_STATE2  :8;
        uint16_t    MAIL_CHKSUM;
        uint16_t    MX00        :1;
        uint16_t    MX01        :1;
        uint16_t    MX02        :1;
        uint16_t    MX03        :1;
        uint16_t    MX04        :1;
        uint16_t    MX05        :1;
        uint16_t    MX06        :1;
        uint16_t    MX07        :1;
        uint16_t    MX08        :1;
        uint16_t    MX09        :1;
        uint16_t    MX10        :1;
        uint16_t    MX11        :1;
        uint16_t    MX12        :1;
        uint16_t    MX13        :1;
        uint16_t    MX14        :1;
        uint16_t    MX15        :1;
        uint16_t    MY00        :1;
        uint16_t    MY01        :1;
        uint16_t    MY02        :1;
        uint16_t    MY03        :1;
        uint16_t    MY04        :1;
        uint16_t    MY05        :1;
        uint16_t    MY06        :1;
        uint16_t    MY07        :1;
        uint16_t    MY08        :1;
        uint16_t    MY09        :1;
        uint16_t    MY10        :1;
        uint16_t    MY11        :1;
        uint16_t    MY12        :1;
        uint16_t    MY13        :1;
        uint16_t    MY14        :1;
        uint16_t    MY15        :1;        
    }   bit;
} state1_ST;

typedef union
{
    uint64_t    all;
    uint32_t    data[2];
    struct
    {
        uint16_t    spare1;
        uint16_t    POSI_CHKSUM;
        uint16_t    spare3;
        uint16_t    spare4;
    }   part;
    struct
    {
        uint8_t     INV_HEARTBEAT;
        uint8_t     spare1;
        uint16_t    POSI_CHKSUM;
        uint16_t    spare3;
        uint16_t    spare4;
    }   bit;
} state2_ST;


typedef union
{
    uint64_t    all;
    uint32_t    data[2];
    struct
    {
        uint16_t    STATE;
        int16_t     SPD_M1;
        int32_t     POS_M1;
    }   part;
    struct
    {
        uint16_t    MT_TN       :1;
        uint16_t    INV_RD      :1;
        uint16_t    TPR         :1;
        uint16_t    ERR         :1;
        uint16_t    RUN         :1;
        uint16_t    LMT_SW      :1;
        uint16_t    spare       :10;
        int16_t     SPEED_M1;
        int32_t     POS_M1;
    }   bit;
} state3_ST;


typedef union
{
    uint64_t    all;
    uint32_t    data[2];
    struct
    {
        int16_t     MT_RPM;
        uint16_t    FK_STATE;
        uint16_t    SPD_M2;
        uint16_t    spare1;
    }   part;
    struct
    {
        uint16_t    MT_RPM;
        uint16_t     FK_MT_TN    :1;
        uint16_t     FK_RD       :1;
        uint16_t     spare0      :14;
        uint16_t    SPD_M2;
        uint16_t    spare1;
    }   bit;
} state4_ST;



struct invdata_ST
{
    control1_ST    CONTROL1;
    control2_ST    CONTROL2;
    control3_ST    CONTROL3;
    state1_ST      STATE1;
    state2_ST      STATE2;
    state3_ST      STATE3;
    state4_ST      STATE4;
};  


//	SA0 (INV1)	/////////////////////////////////////////////////////////////////////////

typedef union
{
    uint32_t    all;
    uint16_t    data16[2];
    uint8_t     data8[4];
    struct
    {
        uint32_t    D00        :1;
        uint32_t    D01        :1;
        uint32_t    D02        :1;
        uint32_t    D03        :1;
        uint32_t    D04        :1;
        uint32_t    D05        :1;
        uint32_t    D06        :1;
        uint32_t    D07        :1;
        uint32_t    D08        :1;
        uint32_t    D09        :1;
        uint32_t    D10        :1;
        uint32_t    D11        :1;
        uint32_t    D12        :1;
        uint32_t    D13        :1;
        uint32_t    D14        :1;
        uint32_t    D15        :1;
        uint32_t    D16        :1;
        uint32_t    D17        :1;
        uint32_t    D18        :1;
        uint32_t    D19        :1;
        uint32_t    D20        :1;
        uint32_t    D21        :1;
        uint32_t    D22        :1;
        uint32_t    D23        :1;
        uint32_t    D24        :1;
        uint32_t    D25        :1;
        uint32_t    D26        :1;
        uint32_t    D27        :1;
        uint32_t    D28        :1;
        uint32_t    D29        :1;
        uint32_t    D30        :1;
        uint32_t    D31        :1;      
    }   bit;
} STM;


/*
typedef union
{
	uint16_t all;
	struct {
		uint16_t D16					:1;
		uint16_t D17					:1;
		uint16_t D18					:1;
		uint16_t D19					:1;
		uint16_t D20					:1;
		uint16_t D21					:1;
		uint16_t D22					:1;
		uint16_t D23					:1;
		uint16_t D24					:1;
		uint16_t D25					:1;
		uint16_t D26					:1;
		uint16_t D27					:1;
		uint16_t D28					:1;
		uint16_t D29					:1;
		uint16_t D30					:1;
		uint16_t D31					:1;
	} bit;
	struct {
		uint16_t reserved			    :8;
		uint16_t Interlock1		        :4;
		uint16_t Interlock2		        :4;
	} part;
} ST0_LH;
*/




typedef union
{
	uint32_t all;
    struct {
        uint32_t X00_X15                :16;
        uint32_t X16_X31                :16;
    } part;
	struct {
		uint32_t X00        			:1;
		uint32_t X01					:1;
		uint32_t X02					:1;
		uint32_t X03					:1;
		uint32_t X04					:1;
		uint32_t X05					:1;
		uint32_t X06					:1;
		uint32_t X07					:1;
		uint32_t X08					:1;
		uint32_t X09					:1;
		uint32_t X10					:1;
		uint32_t X11					:1;
		uint32_t X12					:1;
		uint32_t X13					:1;
		uint32_t X14					:1;
		uint32_t X15					:1;
        uint32_t X16        			:1;
		uint32_t X17					:1;
		uint32_t X18					:1;
		uint32_t X19					:1;
		uint32_t X20					:1;
		uint32_t X21					:1;
		uint32_t X22					:1;
		uint32_t X23					:1;
		uint32_t X24					:1;
		uint32_t X25					:1;
		uint32_t X26					:1;
		uint32_t X27					:1; 
		uint32_t X28					:1;
		uint32_t X29					:1;
		uint32_t X30					:1;
		uint32_t X31					:1;
	} bit;
} STSDI;


typedef union
{
	uint32_t all;
    struct {
        uint32_t X00_X15                :16;
        uint32_t Y00_Y15                :16;
    } part;
	struct {
		uint32_t X00        			:1;
		uint32_t X01					:1;
		uint32_t X02					:1;
		uint32_t X03					:1;
		uint32_t X04					:1;
		uint32_t X05					:1;
		uint32_t X06					:1;
		uint32_t X07					:1;
		uint32_t X08					:1;
		uint32_t X09					:1;
		uint32_t X10					:1;
		uint32_t X11					:1;
		uint32_t X12					:1;
		uint32_t X13					:1;
		uint32_t X14					:1;
		uint32_t X15					:1;
		uint32_t Y00        			:1;
		uint32_t Y01					:1;
		uint32_t Y02					:1;
		uint32_t Y03					:1;
		uint32_t Y04					:1;
		uint32_t Y05					:1;
		uint32_t Y06					:1;
		uint32_t Y07					:1;
		uint32_t Y08					:1;
		uint32_t Y09					:1;
		uint32_t Y10					:1;
		uint32_t Y11					:1;
		uint32_t Y12					:1;
		uint32_t Y13					:1;
		uint32_t Y14					:1;
		uint32_t Y15					:1;
	} bit;
} STSDIO;



extern volatile struct cunet MKY43;

#ifdef  __USE_HIMC
extern struct invdata_ST HIMC[2];
#endif

extern  STM     ST0L;
extern  STM     ST0H;
extern  STM     ST1L;
extern  STM     ST1H;
extern  STSDI   ST18;
extern  STSDIO	ST19;
extern  STSDI	ST20;
#ifdef __USE_MDX_FK
extern  STSDIO  ST21;
#endif

extern  STSDI	ST18_MASK;
extern  STSDI	ST20_MASK;


extern uint16_t flg_ST_LNG;
extern uint16_t cnt_ST_LNG;

extern uint16_t    MailChksum[2];
extern uint32_t MailPosStep[2];

void St_int0_isr(void);
void InitMKY43(void);
void InitST(void);
void UpdateSTSDI(void);
void UpdateSTSDO(void);
uint16_t read_ST (uint16_t SA, uint16_t HL);
void write_ST (uint16_t DATA, uint16_t SA, uint16_t HL);
void CuWriteBit16 (volatile unsigned short *Adr, uint16_t Dat);
void CuWriteBit32 (volatile unsigned short *Adr, uint32_t Dat);
uint16_t CuReadBit16 (volatile unsigned short *Adr);
uint32_t CuReadBit32 (volatile unsigned short *Adr);
uint64_t CuReadBit64 (volatile unsigned short *Adr);
void UpdateSTM(void);
uint16_t InitHnetMail (uint16_t FKNUM);
uint32_t ChkHnetStat (void);    //hsh180704
uint32_t ChkHnetFlt (void);
void TxMailInvData (uint16_t INV);
uint32_t RxMailPosiData (uint16_t INV);
void TxMailPosiData (uint16_t INV);
void TxMailSnData (uint16_t INV);
void ChkMailInvRqst (void);






#endif	// _MKY43_H_

/*==================================================================================================
	End of file.
===================================================================================================*/
