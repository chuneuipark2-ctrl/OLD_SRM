#include    "base.h"
#include    "lwip/udp.h"
#include    <stdlib.h>
#include    "math.h"
#include "lwip/tcp.h"
//#pragma arm section  rwdata = "foo", rodata ="bar"

uint32_t  tcpReConnCount = 0;
uint32_t  tsReConnCount = 0;
uint32_t  testTimeCnt = 0;

uint32_t    HBcnt;
uint32_t cnt_timer_2ms;
uint32_t cnt_timer_10ms;
uint32_t cnt_timer_50ms;
uint32_t cnt_timer_200ms;
int32_t flg4Sec;
uint32_t cnt_T50ms;
int32_t flg_boot;
uint16_t CVOK[8];
uint16_t CVNO[8];

uint32_t LtHomeStep;     //  승강 원점 확인 동작 step
uint32_t TrHomeStep; 

uint32_t LtCalibStep;  
uint32_t TrCalibStep;

int32_t PosCtlType[2];
uint16_t flg_LUPos;
uint16_t flg_LDPos = 1;
uint16_t flg_TPos = 1;
uint16_t flg_LStn,flg_Lstn2;
uint16_t flg_TStn;
uint16_t flg_LRack,flg_LRack_level;
uint16_t flg_TRack;
uint16_t StnNum[18];
uint16_t flg_TStn_Stop; //RHS190809
uint16_t flg_LStn_Stop; //RHS190809
uint16_t flg_Stn_Part,flg_LRack_Part;  //RHS200220
uint16_t flg_LUPos2;
uint16_t flg_LDPos2;
uint16_t flg_TPos2;

uint16_t flg_FkHome;
uint16_t flg_ForcedMode;
uint16_t ForceModeStep;

int32_t flgLDT;
int32_t CntLdt;

int32_t NoChkHnetFlt;

MCUDI_TypeDef MCU_DI;
MCUDO_TypeDef MCU_DO;

uint32_t    KeyCmd;

uint16_t    BZcnt;
uint32_t    flgPDT;		// POSITION DATA TRANSFER

TSDATA_TypeDef    TsData;
uint32_t    TsRxCnt;
uint32_t    GcpRxCnt = 0xFFFF;
uint32_t    GcpCon;
uint32_t    GcpConCnt;
uint16_t		Cnt_GOOD1,Cnt_GOOD2,Cnt_GOOD3,Cnt_GOOD4;
int32_t     flgOutTestMode;

int32_t*    pScId               = &MENU_10X_List[ITEM_100].Value;       // SC ID
int32_t*    pChk_ModemFlt       = &MENU_10X_List[ITEM_101].Value;       // 광모뎀 에러 사용 유무 (0 = 미사용, 1 = 사용)
int32_t*    pChk_HnetFlt        = &MENU_10X_List[ITEM_102].Value;       // H-NET 에러 사용 유무 (0 = 미사용, 1 = 사용)
int32_t*    pChk_DecFlt         = &MENU_10X_List[ITEM_105].Value;       // 감속센서 에러 사용 유무 (0 = 미사용, 1 = 사용)
int32_t*    pCalibCmd[2]        = {&MENU_10X_List[ITEM_106].Value, &MENU_10X_List[ITEM_107].Value};
int32_t*    pFkDlyCnt1          = &MENU_10X_List[ITEM_108].Value;
int32_t*    pFkDlyCnt2          = &MENU_10X_List[ITEM_109].Value;
int32_t*    pFkDlyCnt3          = &MENU_10X_List[ITEM_146].Value;
int32_t*    pcnt_ErrBzOff       = &MENU_10X_List[ITEM_110].Value;       // 에러 발생시 부져 동작 시간
int32_t*    pflg_REQUEST        = &MENU_35X_List[ITEM_350].Value;
int32_t*    pLift_UpPosMm       = &MENU_10X_List[ITEM_116].Value;
int32_t*    pLift_DnPosMm       = &MENU_10X_List[ITEM_117].Value;

int32_t*    pLift_StnUpPosMm    = &MENU_9XX_List[ITEM_959].Value;		//RHS220329
int32_t*    pLift_StnDnPosMm    = &MENU_9XX_List[ITEM_960].Value;

int32_t*    pPosDogChk          = &MENU_10X_List[ITEM_119].Value;       // 정위치 도그 확인 사용 유무 (절대위치센서 사용할 경우)
int32_t*    pBayNumOffset       = &MENU_10X_List[ITEM_120].Value;       // BAY NUM OFFSET
int32_t*    pLevNumOffset       = &MENU_10X_List[ITEM_121].Value;       // LEV NUM OFFSET
int32_t*    pLsudType           = &MENU_10X_List[ITEM_122].Value;       // LSU/LSD TYPE
int32_t*    pGroupNum           = &MENU_10X_List[ITEM_123].Value;       // GROUP NUM
int32_t*    pProjNum            = &MENU_10X_List[ITEM_126].Value;       // PROJ NUM
int32_t*    pLmtSwFlt           = &MENU_10X_List[ITEM_127].Value;       // LIMIT SW FAULT
int32_t*    pCtrlType[2]        = {&MENU_10X_List[ITEM_124].Value, &MENU_10X_List[ITEM_125].Value};
int32_t*    pFk1HomeStopCnt     = &MENU_10X_List[ITEM_128].Value;       // FK1 HOME STOP CNT
int32_t*    pFk2HomeStopCnt     = &MENU_10X_List[ITEM_129].Value;       // FK2 HOME STOP CNT
int32_t*    pFoklrType          = &MENU_10X_List[ITEM_130].Value;       // FOKL/FOKR TYPE
int32_t*    pStnItlType         = &MENU_10X_List[ITEM_133].Value;       // STN INTERLOCK TYPE
int32_t*    pStnDstlrFlt        = &MENU_10X_List[ITEM_134].Value;       // STN DSTL/R FAULT
int32_t*    pHomeRtnFlt         = &MENU_10X_List[ITEM_135].Value;       // HOME RETURN FAULT
int32_t*	pLtCreepStopDly		= &MENU_10X_List[ITEM_136].Value;       // LT CRP STOP DLY AUTO
int32_t*	pLtCreepStopDly2	= &MENU_10X_List[ITEM_137].Value;       // LT CRP STOP DLY JOG
int32_t*	pLtHysteresis		= &MENU_10X_List[ITEM_138].Value;       // LT Hysteresis band	//RHS171007
int32_t*	pTrHysteresis		= &MENU_10X_List[ITEM_139].Value;       // TR Hysteresis band	//RHS171007
//int32_t*		pFkDelayCnt					= &MENU_10X_List[ITEM_140].Value;       // FK Delay time 			//RHS171015
int32_t*	pUBkOpCnt			= &MENU_10X_List[ITEM_140].Value;       // UP BK OPERATION CNT	//RHS171015
int32_t*	pUBkOnTimeCnt		= &MENU_10X_List[ITEM_141].Value;       // UP BK ON-TIME CNT	//RHS171015
int32_t*	pUBkOffTimeCnt		= &MENU_10X_List[ITEM_142].Value;       // UP BK OFF-TIME CNT	//RHS171015
int32_t*    pLift_UpPosMm_VRT   = &MENU_10X_List[ITEM_145].Value;    	// RHS200108
int32_t*	pChk_UpMTSENFlt		= &MENU_10X_List[ITEM_147].Value;       // UP MOTOR 	//RHS171015



int32_t*    pSwLmt_HP[2]        = {&MENU_20X_List[ITEM_232].Value, &MENU_25X_List[ITEM_282].Value};
int32_t*    pSwLmt_OP[2]        = {&MENU_20X_List[ITEM_233].Value, &MENU_25X_List[ITEM_283].Value};
int32_t*    pPosiTolerance[3]   = {&MENU_20X_List[ITEM_234].Value, &MENU_25X_List[ITEM_284].Value,&MENU_30X_List[ITEM_333].Value};
int32_t*    pPosiOffset[2]      = {&MENU_20X_List[ITEM_243].Value, &MENU_25X_List[ITEM_293].Value};
int32_t*    pCreepSpd[2]        = {&MENU_20X_List[ITEM_244].Value, &MENU_25X_List[ITEM_294].Value};
int32_t*    pCreepDec[2]        = {&MENU_20X_List[ITEM_245].Value, &MENU_25X_List[ITEM_295].Value};
int32_t*    pCreepMm[2]         = {&MENU_20X_List[ITEM_246].Value, &MENU_25X_List[ITEM_296].Value};
int32_t*    pAddLoadMm[2]       = {&MENU_20X_List[ITEM_247].Value, &MENU_25X_List[ITEM_297].Value};
int32_t*    pRpmMpm[2]          = {&MENU_20X_List[ITEM_248].Value, &MENU_25X_List[ITEM_298].Value};
int32_t*    pPosiNumMax[2]      = {&MENU_4XX_List[ITEM_400].Value, &MENU_5XX_List[ITEM_500].Value};

int32_t*	_cntRTFR_			= &MENU_9XX_List[ITEM_949].Value;		//로프텐션 
int32_t*	_cntGWLR_			= &MENU_9XX_List[ITEM_950].Value;		//GWLR타이머 
int32_t*	_cntGDHFR_			= &MENU_9XX_List[ITEM_951].Value;		//GDHFR타이머 
int32_t*	_cntFOKLR_			= &MENU_9XX_List[ITEM_952].Value;		//FOKLR타이머 
int32_t*		pPositionGain[3] = {&MENU_20X_List[ITEM_249].Value, &MENU_25X_List[ITEM_299].Value, &MENU_30X_List[ITEM_349].Value};		//RHS221209


int32_t*    pSTN_MAX            = &MENU_60X_List[ITEM_600].Value;
int32_t*    pINHRACK_MAX	= &MENU_7XX_List[ITEM_700].Value;
int32_t*    pSRACK_MAX		= &MENU_8XX_List[ITEM_800].Value;
int32_t*    pflg_UsePRU		= &MENU_9XX_List[ITEM_902].Value;			//RHS210331
int32_t*    pflg_SetupMode	= &MENU_9XX_List[ITEM_903].Value;
int32_t*    pflg_FkType         	= &MENU_9XX_List[ITEM_905].Value;       // FORK TYPE (0 = SINGLE, 1 = TWIN, 2 = DD SINGLE, 3 = DD TWIN, 4 = DD 3POS SINGLE, 5 = DD 3POS TWIN)
int32_t*    pGcpCommType	= &MENU_9XX_List[ITEM_907].Value;       // GCP COMM. TYPE
int32_t*    pflg_ETHERNET		= &MENU_9XX_List[ITEM_908].Value;       // ETHERNET
int32_t*    pTsEnb              	= &MENU_9XX_List[ITEM_909].Value;       // 터치스크린 ENABLE 버튼 사용 유무
int32_t*    pMcage              	= &MENU_9XX_List[ITEM_910].Value;
int32_t*    pUseTrav2           	= &MENU_9XX_List[ITEM_914].Value;       // TRAV2
int32_t*    pIPAddr             	= &MENU_9XX_List[ITEM_915].Value;       // IP ADDRESS
int32_t*    pNMAddr             	= &MENU_9XX_List[ITEM_916].Value;       // NETMASK ADDRESS
int32_t*    pGWAddr             	= &MENU_9XX_List[ITEM_917].Value;       // GATEWAY ADDRESS
int32_t*    pEthPort            	= &MENU_9XX_List[ITEM_918].Value;       // ETHERNET PORT
int32_t*    pDestIPAddr    		= &MENU_9XX_List[ITEM_919].Value;       // DEST IP ADDRESS
int32_t*	pflgAbnormalInit    = &MENU_9XX_List[ITEM_939].Value;       // 비정상 INIT 체크
int32_t*    pSelfFkHPCheck      = &MENU_9XX_List[ITEM_956].Value;       // 자동 포크 홈 체크
int32_t*    pDriveIPAddr        = &MENU_9XX_List[ITEM_920].Value;       // DRIVE IP ADDRESS
int32_t*    pTouchIPAddr        = &MENU_9XX_List[ITEM_921].Value;       // TOUCH IP ADDRESS

int32_t*		pUseGcpConn			= &MENU_9XX_List[ITEM_970].Value;		// 지상반 연결 옵션

int32_t*	pEmcyStopType		= &MENU_9XX_List[ITEM_972].Value;		// 지상반 비상정지 종류
int32_t*    pSelfTestMode       = &MENU_9XX_List[ITEM_973].Value;       // SELF TEST MODE
int32_t*	pSelfTestCnt			= &MENU_9XX_List[ITEM_974].Value;		// SELF TEST CNT

int32_t*    PassINIT            	= &MENU_9XX_List[ITEM_998].Value;
int32_t*    pChk_AT_FK_DIR	= &MENU_9XX_List[ITEM_999].Value;       // MENAM 요청 : SD 좌3,우4  DD 좌 1 3 우 4 6 3POS 123 456  //RHS200218

int32_t     POSI_MM[2][99 + 1];
int32_t     PosiNumMin[2] = {1, 1};

int32_t     PosiHysteresis[2] = {1, 13};
int32_t     PosiTolerance2[2];

int32_t    Lift_MaxMm;
int32_t    Lift_MinMm;
int32_t    Trav_MaxMm;
int32_t    Trav_MinMm;

uint32_t    flg_RXCom;

int32_t    LevNum;
int32_t    BayNum;

int32_t     flgSetupMode;
uint16_t	Fork1Dir = 0;
uint16_t    Fork2Dir = 0;
uint16_t    ForkSel = 0;
uint16_t    FkManCmdStop;
uint16_t    ForkSpd;

uint32_t    PosChk[2];
uint32_t    HpChk[2];
uint32_t    HpChkFk;

uint32_t    HomeRtnFltCode;

uint32_t    flgMailData[2] = {0,0};

STN_TypeDef     STN_INFO[18+1];
SPD_TypeDef     SpdSet[5][11];
SPD_TypeDef     SpdData[5];	//RHS210329

uint8_t    LtInvHeartbeat = 0xFF;
uint8_t    TrInvHeartbeat = 0xFF;

uint32_t    ConstVelMinMM[2][2];    // 테스트
float       ConstVelt1[2][2];
float       ConstVelt3[2][2];
float       ConstVels1[2][2];
float       ConstVels3[2][2];

float       fLtJerkTime = 0.3f;
float       fTrJerkTime = 0.5f;
uint16_t     uLtJerkTime1;
uint16_t     uLtJerkTime2;
uint16_t     uTrJerkTime;

uint32_t    SC_STATE;
uint32_t    ST_FCLR12;
uint32_t    ST_GOX12;

uint32_t    flgInitPosNum;

Byte_TypeDef     StatLED;
Byte_TypeDef     ModeDIPSW;

uint32_t    TestNum;   // 내구성 시험 

int32_t     Invdummy;
uint32_t    flg_PosiBackup;
uint16_t    Old_STMC_DO;

int32_t     InitLtInvFlt;
int32_t     InitTr1InvFlt;
int32_t     InitTr2InvFlt;

uint32_t    flgStartEthComm;
uint32_t    flgEthInt;

// J-LINK 디버깅 용
int32_t JScope_LT_POS_M1;
int32_t JScope_LT_SPD_M1;
                            
int32_t     LTINV_PositionOffset;
//RHS210328
int32_t     POS_STATE[5];	
int32_t     POS_CONTROL[5];
//RHS210328
int32_t     InvConStop[5];
int32_t     InvConStopStart[5];

int32_t     InvLiftLSUD;
int32_t     InvLiftSTN;

int32_t     flgFltTest;
int32_t			UBkStep;	//RHS171015
uint32_t    TEMP_[10];
uint16_t     Stn_Pos_Num;    //RHS190809
uint16_t    _INV_TRAV1_MTTN_ = 0;       //RHS190829
//uint16_t    _INV_LIFT_MTTN_ = 0;       //RHS190829
uint16_t     RetryLtInvRst = 3;     //RHS200110
uint16_t    CntRetryLtFlt = 0, CntRetryTrFlt = 0, flg_Errorpass = 0, CntRetryTr2Flt = 0,CntRetryFk1Flt = 0;
uint32_t ERROR_MAIN,ERROR_SUB;
uint16_t GcpManuSelOld = 0,CheckDiffcnt = 0;
volatile  char sram_cnt __attribute__ ((section("EXTSRAM_SEC"))) ;
extern int16_t     CntMdxFltRst; //약 1초
uint16_t CntHnetFlt[3];		//0.8s
uint16_t cntGWL1, cntGWR1, cntGWL1e, cntGWR1e,cntRTF,cntRTR,cntFOKL1,cntFOKR1;
uint16_t Cnt_GOOD1,Cnt_GOOD2,Cnt_GOOD3,Cnt_GOOD4,Cnt_GOOD5,Cnt_GOOD6;
uint16_t flgCycleStop;		//RHS221216
uint16_t ForkRefStep;
float invPosiGain[3];
uint16_t invPosiTolerance[3];
uint16_t initMon;
void STN_Create(void)
{
    int32_t * ptemp[19];
    
    ptemp[1]  = &MENU_61X_List[ITEM_610].Value;
    ptemp[2]  = &MENU_61Y_List[ITEM_615].Value;
    ptemp[3]  = &MENU_62X_List[ITEM_620].Value;
    ptemp[4]  = &MENU_62Y_List[ITEM_625].Value;
    ptemp[5]  = &MENU_63X_List[ITEM_630].Value;
    ptemp[6]  = &MENU_63Y_List[ITEM_635].Value;
    ptemp[7]  = &MENU_64X_List[ITEM_640].Value;
    ptemp[8]  = &MENU_64Y_List[ITEM_645].Value;
    ptemp[9]  = &MENU_65X_List[ITEM_650].Value;
    ptemp[10] = &MENU_65Y_List[ITEM_655].Value;
    ptemp[11] = &MENU_66X_List[ITEM_660].Value;
    ptemp[12] = &MENU_66Y_List[ITEM_665].Value;
    ptemp[13] = &MENU_67X_List[ITEM_670].Value;
    ptemp[14] = &MENU_67Y_List[ITEM_675].Value;
    ptemp[15] = &MENU_68X_List[ITEM_680].Value;
    ptemp[16] = &MENU_68Y_List[ITEM_685].Value;
    ptemp[17] = &MENU_69X_List[ITEM_690].Value;
    ptemp[18] = &MENU_69Y_List[ITEM_695].Value;
    
    for (uint16_t i = 1 ; i < 19 ; i++)
    {
        STN_INFO[i].TYPE = *(ptemp[i]);
        STN_INFO[i].ROW = *(ptemp[i] + 6);
        if ((*(ptemp[i] + 12) >= 1) && (*(ptemp[i] + 12) <= 8))
        {
            STN_INFO[i].LIFT_MM = MENU_60X_List[ITEM_601 + *(ptemp[i] + 12)].Value;
        }
        else
        {
            STN_INFO[i].LIFT_MM = *(ptemp[i] + 12);
        }
        if ((*(ptemp[i] + 18) >= 1) && (*(ptemp[i] + 18) <= 99))
        {
            STN_INFO[i].TRAV_MM = MENU_5XX_List[ITEM_500 + *(ptemp[i] + 18)].Value;
        }
        else
        {
            STN_INFO[i].TRAV_MM = *(ptemp[i] + 18);
        }
        STN_INFO[i].INTERLOCK = *(ptemp[i] + 24);
    }
}


void RACK_Create(void)
{
    uint16_t i;

	for (i = 1 ; i <= *pPosiNumMax[LIFT] ; i++)             POSI_MM[LIFT][i] = MENU_4XX_List[i].Value;
    for (i = (*pPosiNumMax[LIFT] + 1) ; i <= 99 ; i++)      POSI_MM[LIFT][i] = 0;  
    for (i = 1 ; i <= *pPosiNumMax[TRAV1] ; i++)            POSI_MM[TRAV1][i] = MENU_5XX_List[i].Value;
    for (i = (*pPosiNumMax[TRAV1] + 1) ; i <= 99 ; i++)     POSI_MM[TRAV1][i] = 0;    
}


void ChkRackData (void)
{
    uint32_t i;
    
    if (*pPosiNumMax[LIFT] < 3)                         FaultRaise (93, 13);    // FLT93-13
    if (*pPosiNumMax[TRAV1] < 3)                        FaultRaise (93, 14);    // FLT93-14
    for (i = 1 ; i < *pPosiNumMax[LIFT] ; i++)
    {
        if (POSI_MM[LIFT][i] >= POSI_MM[LIFT][i+1])     FaultRaise (93, 1);     // FLT93-1
    }
    for (i = 1 ; i < *pPosiNumMax[TRAV1] ; i++)
    {
        if (POSI_MM[TRAV1][i] >= POSI_MM[TRAV1][i+1])   FaultRaise (93, 2);     // FLT93-2
    }     
}


void mcu_ready_clear(void)
{
    *pflg_REQUEST = 0;
    LCD_SaveSprom(MENU_35X, ITEM_350, *pflg_REQUEST);
}


void mcu_ready_set(void)
{
    *pflg_REQUEST = 1;
    LCD_SaveSprom(MENU_35X, ITEM_350, *pflg_REQUEST); 
}


/*----------------------------------------------------------------------------
  Timer_2ms()
 *----------------------------------------------------------------------------*/
void timer_2ms (void)
{
    cnt_timer_2ms++;
    
    UpdateBDI();            // BDI(Main Bd Input) 업데이트
    UpdateSTSDI();          // H-NET Slave Input 업데이트
/*
#ifdef __USE_HIMC
    UpdateSTM();            // H-NET Master Data (HIMC) 업데이트
    ForkProc();
#endif
    
#ifdef __USE_MDX_FK
    MdxFkProc();
#endif*/
	if(!*pFK_ENC_CTRL)		//RHS230102  ITEM_340(HHT:FORK DATA 41) -> 0 = 엔코더 타입  1 = DOG STOP
		ForkProc_Mdx();
	else if(*pFK_ENC_CTRL == 1)     //도크 타입
		MdxFkProc();
    if ((ModeDIPSW.bit.D02) && (ModeDIPSW.bit.D03))
    {    
		ST_MCFB = 1;	ST_MCFB2 = 1;
	}
	
/*    if (*pFK_ENC_CTRL == 1)
    {
        UpdateFkEnc();
    }*/

    if (*pflg_FkType & 0x1)
    {
        ST_FCLR12 = (ST_FCL1 && ST_FCR1 && ST_FCL2 && ST_FCR2);             // 포크센터 확인
        ST_GOX12 = ST_GOX1 | (ST_GOX2 << 1);
    }
    else
    {
        ST_FCLR12 = (ST_FCL1 && ST_FCR1);                                                     // 포크센터 확인
        ST_GOX12 = ST_GOX1;
    }
/*     
    switch (SC_STATE)
    {
        case HOME_MODE :     // 원점확인모드
            if (*pCtrlType[LIFT] && !(*pflg_SetupMode))
                HomeOperation_Lift_PosSenType();
            else                        
                HomeOperation_Lift_DogType();
			
            if (*pCtrlType[TRAV1] && !(*pflg_SetupMode))
                HomeOperation_Trav_PosSenType();
            else
                HomeOperation_Trav_DogType();
            break;
    }
  */  
    if ((SC_STATE != INIT) && (SC_STATE != PRE_MANUAL) && (SC_STATE != FAULT))   // 초기화, 에러 상태가 아닐 경우
    {
        if (SC_STATE & (PRE_ONLINE | ONLINE))
        {
			UpdateGcpCon();         // 지상반 통신 연결 상태 확인
			if(*pUseGcpConn)
			{
			//	if (!RHS2.bit.EMS && GcpCon)			{FaultRaise( 3, 1);}                // 지상반 비상정지    // FLT3-1      
			//	else if (!RHS2.bit.SPON && GcpCon)		{FaultRaise( 6, 1);}                // 안전플러그 		// FLT6-1
				
				//RHS221216
				if (!RHS2.bit.EMS && GcpCon){
					flgCycleStop = 3;						// 지상반 비상정지    // FLT3-1      
				}
				else if (!RHS2.bit.SPON && GcpCon){
					flgCycleStop = 6;						// 지상반 안전플러그    // FLT6-1      
				}		
				
				if(flgCycleStop)
				{				
					if(*pEmcyStopType == 1)//한사이클 끝나고 비상정지
					{
						if(ProcStep == IDLE && *pflg_REQUEST)
						{
							{FaultRaise( flgCycleStop, 1);}                // 지상반 비상정지    // FLT3-1      FLT6-1
						}
					}
					else if(*pEmcyStopType == 2)//포크가 센터면 비상정지
					{
						if(FK_STATE == FK_IDLE)
						{
							{FaultRaise( flgCycleStop, 1);}                // 지상반 비상정지    // FLT3-1      FLT6-1
						}
					}
					else
					{
						{FaultRaise( flgCycleStop, 1);}                // 지상반 비상정지    // FLT3-1      FLT6-1
					}
				}
				
				if(SC_STATE == IDLE)
				{
					if (!RHS2.bit.EMS && GcpCon)			{FaultRaise( 3, 1);}                // 지상반 비상정지    // FLT3-1      
					else if (!RHS2.bit.SPON && GcpCon)		{FaultRaise( 6, 1);}                // 안전플러그 		// FLT6-1
				}
			}
			
			
		}
         //RHS190813 PRU 에러 신호 일 때
        if(*pflg_UsePRU && MCU_DI.bit.TS_ENB)   //MX3 : TS_ENB와 겸용
        {
            FaultRaise (42, 1); //FLT42-1  
        }
        
        if (!flg_ForcedMode)    // 강제모드 일때 미적용 에러
        {
            if (ST_RTF1)
			{
				if(cntRTF++ >= *_cntRTFR_)		{FaultRaise(10, 1);}                // 로프텐션 에러      // FLT10-1
			}
			else	cntRTF = 0;
            if (ST_RTR1)
			{
				if(cntRTR++ >= *_cntRTFR_)		{FaultRaise(10, 2);}                                      // FLT10-2
			}
			else	cntRTR = 0;
            
            

            if ((*pLmtSwFlt) & 0x1)    // LIFT
            {
 //               if (_INV_LIFT_LMTSW_)               {FaultRaise(13, 1);}        // FLT13-1
                    if(!MCU_DI.bit.LST)                   {FaultRaise(26, 1);}        // FLT26-1
                    //26-1로 변경
           }
            
            if ((*pLmtSwFlt) & 0x2)    // TRAV
            {
 //               if (_INV_TRAV1_LMTSW_)              {FaultRaise(14, 1);}        // FLT14-1
                    if(!MCU_DI.bit.TST)                   {FaultRaise(26, 2);}        // FLT26-2
                    //14-1이 26-2로 변경
            }                        

#ifdef  __USE_MDX        
            if (MDX61B.CONTROL1[LIFT].bit.START || MDX61B.CONTROL1[TRAV1].bit.START || _INV_FORK1_STOP_ || _INV_FORK2_STOP_)       // S/C 이동 중 일때 확인
#else
            if (_INV_LIFT_STOP_ || _INV_TRAV1_STOP_ || HIMC[LIFT].CONTROL3.bit.FK_STOP || HIMC[TRAV1].CONTROL3.bit.FK_STOP)    // 홈복귀 (JOG모드)에서도 동작하도록 수정
#endif        
            {
                if (ST_GDHFL1){                    
					if(Cnt_GOOD1++ > *_cntGDHFR_)	   				{FaultRaise(21, 1);}    //FLT21-1//RHS171011 CJ제일제당 요구사항(화물높이 이탈 0.5s 딜레이) - 표찰 날라다니기 때문
				}
				else Cnt_GOOD1 = 0;
				if (ST_GDHFR1){
					if(Cnt_GOOD2++ > *_cntGDHFR_)					{FaultRaise(21, 2);}    //FLT21-2//RHS171011 CJ제일제당 요구사항(화물높이 이탈 0.5s 딜레이) - 표찰 날라다니기 때문
				}
				else Cnt_GOOD2 = 0;
				if (ST_GDHRL1){                    
					if(Cnt_GOOD3++ > *_cntGDHFR_)	   	    		{FaultRaise(21, 3);}    //FLT21-3
				}
				else	Cnt_GOOD3 = 0;
				if (ST_GDHRR1){                    
					if(Cnt_GOOD4++ > *_cntGDHFR_)	   	    		{FaultRaise(21, 4);}    //FLT21-4
				}
				else	Cnt_GOOD4 = 0;
				if (ST_GDHL1){
					if(Cnt_GOOD5++ > *_cntGDHFR_)					{FaultRaise(21, 5);}    //FLT21-5
				}
				else	Cnt_GOOD5 = 0;
                if (ST_GDHR1){
					if(Cnt_GOOD6++ > *_cntGDHFR_)					{FaultRaise(21, 6);}    //FLT21-6
				}
                else	Cnt_GOOD6 = 0;
                
                if (*pflg_FkType & 0x1)
                {
                    if (ST_GDHFL2)                          {FaultRaise(21, 11);}    //FLT21-11
                    if (ST_GDHFR2)                          {FaultRaise(21, 12);}    //FLT21-12
                    if (ST_GDHRL2)                          {FaultRaise(21, 13);}    //FLT21-13
                    if (ST_GDHRR2)                          {FaultRaise(21, 14);}    //FLT21-14
                }
                //if ((!_FK1_MT_TN_) || (!ST_FCLR12))
                if ((!((SC_STATE == ONLINE) && ((ProcStep == FK_LIFT) || (ProcStep == FK_IN) || (ProcStep == FK_OUT))))                     // Online 상태의 FK-LIFT 아닐 때
                   &&!((SC_STATE == MANUAL) && (FK_STATE != FK_IDLE)))
                {
                    if (((*pFoklrType == 1) && ST_FCLR12) || (*pFoklrType == 0))
                    {
                        if (ST_GWL1)
						{
							if(cntGWL1++ >= *_cntGWLR_)		{FaultRaise(20, 1);}		//FLT20-1
						}
						else	cntGWL1 = 0;
                        if (ST_GWR1)
						{
							if(cntGWR1++ >= *_cntGWLR_)		{FaultRaise(20, 2);}		//FLT20-2
						}
						else	cntGWR1 = 0;
						
						if ((ST_FOKL1) && (MENU_15X_List[ITEM_156].Value == 0))		//RHS230313
						{
							if(cntFOKL1++ >= *_cntFOKLR_)		{FaultRaise(20, 13);}		//FLT20-13
						}
						else	cntFOKL1 = 0;
																						// 0 : ON 
                        if ((ST_FOKR1) && (MENU_15X_List[ITEM_157].Value == 0))
						{
							if(cntFOKR1++ >= *_cntFOKLR_)		{FaultRaise(20, 14);}		//FLT20-14
						}						
						else	cntFOKR1 = 0;
                        if (ST_GWL1e)
						{                           
							if(cntGWL1e++ >= *_cntGWLR_)	{FaultRaise(20, 3);}	//FLT20-3
						}
						else	cntGWL1e = 0;
                        if (ST_GWR1e)
						{
							if(cntGWR1e++ >= *_cntGWLR_) 	{FaultRaise(20, 4);}		//FLT20-4
						}
						else	cntGWR1e = 0;

                        if (*pflg_FkType & 0x1)
                        {
                            //if (!_FK2_MT_TN_)
                            {
                                if (ST_GWL2)                     {FaultRaise(20, 11);}		//FLT20-11
                                if (ST_GWR2)                     {FaultRaise(20, 12);}		//FLT20-12
                            }
                        }
                    }
                }
            }
        }
      
        ChkDecSensor();     //FLT53,54
        
		if ((!MCU_DI.bit.T1FLT) || _INV_TRAV1_ERR_)
            FaultRaise(46, 0);      // FLT46

		if ((!MCU_DI.bit.F1FLT) || _INV_FORK1_ERR_/*_INV_FORK1_ERR_*/)                   	
            {FaultRaise(48, 1);}    // FLT48-1
		else if (_INV_FORK2_ERR_)				{FaultRaise(48, 2);}    // FLT48-2
        if (*pUseTrav2)
        {
            if (!_INV_TRAV2_ERR_)                   {FaultRaise(49, 1);}    // FLT49-1
        }      

#ifdef  __USE_MDX        
        if ((!MCU_DI.bit.LFLT) || _INV_LIFT_ERR_)
		{
			FaultRaise(47, 0);      // FLT47
		}
#else            
        if (/*(!MCU_DI.bit.LFLT)||*/(_INV_LIFT_ERR_))
        {
            if (HIMC[LIFT].STATE1.bit.INV_STATE1 == 6) // 인버터에러
            {
                FaultRaise(47, HIMC[LIFT].STATE1.bit.INV_STATE2);      // FLT47
            }
            else
            {
                FaultRaise(92, HIMC[LIFT].STATE1.bit.INV_STATE1);      // FLT92
            }  
        }
#endif
 
//        if (!MCU_DI.bit.F1FLT)                   {FaultRaise(48, 1);}    // FLT48-1
 
		
		/*if (*pflg_FkType & 0x1)
        {
            if (!STMC_DI.bit.FK2_ALM)                   {FaultRaise(48, 2);}    // FLT48-2
        }*/

        if (/*(FK_STATE == FK_IDLE) &&*/ (ChkHnetFlt()))   
		{
			if(CntHnetFlt[0]++	> 100)
				FaultRaise (88, 1);         // FLT88-1  
		}
		else 
		{
			CntHnetFlt[0] = 0;
			flg_ST_LNG = 0;
            cnt_ST_LNG = 0;
		}
		
        if (SC_STATE != INIT)       //hsh180704
        {
            if (/*(FK_STATE == FK_IDLE) &&*/ (ChkHnetStat()) && (*pChk_HnetFlt))
			{
				if(CntHnetFlt[2]++	> 100)
					FaultRaise (88, 3);     // FLT88-3
			}
			else 
			{
				CntHnetFlt[2] = 0;
	            flg_ST_LNG = 0;
				cnt_ST_LNG = 0;
			}
        }
                
        // LOAD LIMTER 
        if (!flgLDT)
        {
#ifdef	__USE_MDX			
			if (MCU_DI.bit.LDT && MDX61B.STATE1[LIFT].bit.BK_OP)                    // 브레이크 열림
#else
            if (MCU_DI.bit.LDT && HIMC[LIFT].STATE3.bit.RUN)    //hsh170124
#endif		
            {
                if (CntLdt++ > 250)     //0.5초
                {
                    flgLDT = 1;
                    FaultRaise (9, 1);      // FLT9-1
                }
            }
            else
                CntLdt = 0;
        }
        else
        {
            if (!MCU_DI.bit.LDT)
            {
                if (CntLdt-- < 0)
                    flgLDT = 0;
            }
            else
                CntLdt = 250;
        }
        
        if (!MCU_DI.bit.EST)  FaultRaise (98, 1);     // FLT98-1
		//if (MCU_DI.bit.EST2)  FaultRaise (98, 2);     // FLT98-2
		
		if (*pMcage)
        {
#ifdef  __USE_MDX_FK
            if (!ST_M_EST)                  {FaultRaise(98, 3);}    // FLT98-3
#else            
            if (!MCU_DI.bit.M_EST)          {FaultRaise(98, 3);}    // FLT98-3
#endif            
        }
      
    }

    /*
    if(((float)(fabs)(_INV_LIFT_STESPD1_) * fRpmMpm[LIFT]) < 10)
        _INV_LIFT_MTTN_ = 0;
    else
        _INV_LIFT_MTTN_ = 1;*/
    if(((float)(fabs)(_INV_TRAV1_STESPD1_) * fRpmMpm[TRAV1]) < 10)      //10rpm 이하
        _INV_TRAV1_MTTN_ = 0;
    else
        _INV_TRAV1_MTTN_ = 1;
    
    if(*pflg_UsePRU)
	{
		//크레인이 움직이면 PRU는 항시 동작해야 함.
		if(_INV_LIFT_MTTN_ || _INV_LIFT_STOP_ || _INV_TRAV1_MTTN_ || _INV_TRAV1_STOP_ )//RHS201021
			MCU_DO.bit.PRURUN = 1;
		else
			MCU_DO.bit.PRURUN = 0;
	}
    
    // J-Scope 용 변수 업데이트
    //JScope_LT_POS_M1 = HIMC[LIFT].STATE3.part.POS_M1;
    //JScope_LT_SPD_M1 = HIMC[LIFT].STATE3.part.SPD_M1;
}

/*----------------------------------------------------------------------------
  timer_10ms()
 *----------------------------------------------------------------------------*/
void timer_10ms (void)
{
    cnt_timer_10ms++;

    if (SC_STATE != INIT)//RHS171010
    {
        UpdateStopPos();        // 승강/주행 정위치 상태 업데이트    
    }
	
    
#ifdef  __USE_MDX
    if (*pCtrlType[LIFT] == 0)      // DOG TYPE     //hsh180706
    {
        if (_INV_LIFT_MODESEL_ == LIFT_AUTO_MODE)    LtMdxDogProc();
    }
	
	
	/*	RHS221212
    if(MENU_9XX_List[ITEM_971].Value)
		CanopenTest();      // CANopen  테스트용 함수
    else
	{*/
		if (flg4Sec)    UpdateInvControl(); // SEW 인버터 지령 정보 업데이트
    //}
	
	
	
//	if(_INV_TRAV1_MTSEL_ == 1/*(McRdy[TRAV1] == 1*/)
        UpdateUpBrake();		//RHS171015
#endif    
    
#ifdef  __USE_STMC    
    Mky44Proc();                                // STMC 
#endif   
    
    if (*pflg_ETHERNET && flgStartEthComm && 1)
    {
        /* check if any packet received */
        if (ETH_CheckFrameReceived())
        { 
            /* process received ethernet packet */
            LwIP_Pkt_Handle();
        }
    }
    
    UpdateBDO();                                // BDO (Main Bd Output) 업데이트
    UpdateSTSDO();                              // ST통신 Slave Output 업데이트
    Update8BITInterlock();                      // 8bit 인터록센서 정보 업데이트
//#ifdef  __USE_MDX_FK    
//    UpdateMC();       //RHS191213
//#endif
    switch (SC_STATE)
    {
        case INIT :    // 초기화
            break;
        
        case PRE_MANUAL :    // 원점 확인 전
            break;
        
        case MANUAL :    // 수동
            if (HpChk[LIFT])
                _INV_LIFT_MODESEL_ = LIFT_AUTO_MODE;                       // MDX : 자동모드, HIMC : 위치제어모드
            else
            {
#ifdef  __USE_MDX
                if (_INV_LIFT_MODESEL_ != LIFT_REF_MODE)
                    _INV_LIFT_MODESEL_ = LIFT_JOG_MODE;
#else
                _INV_LIFT_MODESEL_ = JOG_MODE;
#endif                
            }
            if (HpChk[TRAV1])
                _INV_TRAV1_MODESEL_ = TRAV1_AUTO_MODE;                      // MDX : 자동모드, HIMC : 위치제어모드
            else
                _INV_TRAV1_MODESEL_ = TRAV1_JOG_MODE;
            
            ManualHandler();            // 수동조작버튼 정보처리

            //RHS210610 if (_INV_LIFT_MTSEL_ == 1)      //hsh180706
            {            
                if (HpChk[LIFT])
                {
#ifdef  __USE_MDX             
                    if (*pCtrlType[LIFT] == 0)                          // 위치제어 도그타입
                        LtManualOperation_MdxDog1();
                    else                                                          // 위치제어 센서타입
                        LtManualOperation();
#else
                    LtManualOperation();
#endif           
                }                
                else
#ifdef  __USE_MDX
                {			
                    if (*pCtrlType[LIFT] == 0)
                        LtManualOperation_MdxDog2();
                    else
                        LtManualOperation2();
#else
                    LtManualOperation2();
#endif			
                }
            }
            //RHS210610if (_INV_TRAV1_MTSEL_ == 1)      //hsh180706
            {
                if (HpChk[TRAV1])
                    TrManualOperation();
                else
                    TrManualOperation2();
            }

            FkManualOperation();        // 포크 수동 동작  		
            break;
        
        case ONLINE :    // 자동
            if (flg_RXCom && (*pflg_REQUEST))
            {
                mcu_ready_clear();
                CommandSave();
                uint16_t InhRackErrCode = CommandExecute();
                
                if (InhRackErrCode) // 금지랙 발생 확인
                {
                    if (*pHomeRtnFlt)
                    {
                        HomeRtnFltCode = 66 | (InhRackErrCode << 16);    // FLT65-3
                        ChkHomeCmd();
                    }
                    else
                        FaultRaise (66, InhRackErrCode);    //FLT66
                    
                }
                flg_RXCom = 0;
            }
            AutoProc();
            break;
        
        case FAULT :    // 이상   
			/*switch(FltCode)
			{
				case 46 :
//					break;
				case 47 :
//					break;
				case 48 :
					if(FltSubCode == 0)	LCD_ErrorUpdate = 0;
					break;
			}*/
            break;
        
        case HOME_MODE :     // 원점확인모드
            if (*pCtrlType[LIFT] && !(*pflg_SetupMode))
                HomeOperation_Lift_PosSenType();
            else                        
                HomeOperation_Lift_DogType();
			
            if (*pCtrlType[TRAV1] && !(*pflg_SetupMode))
                HomeOperation_Trav_PosSenType();
            else
                HomeOperation_Trav_DogType();
    
			if (TsData.TsFuncKey.bit.RESET || RHS2.bit.RESET || RDC.bit.RESET)
            {
                RDC.bit.RESET = 0;
                RHS2.bit.RESET = 0;
                TsData.TsFuncKey.bit.RESET = 0;
                // LIFT
                LtHomeStep = 0;
                SpdData[LIFT].SPEED = 0;
                _INV_LIFT_RPDSTOP_ = 0;
                _INV_LIFT_STOP_ = 0;
                _INV_LIFT_JOGN_ = 0;
                _INV_LIFT_START_ = 0;
                // TRAV
                TrHomeStep = 0;
                SpdData[TRAV1].SPEED = 0;
                _INV_TRAV1_RPDSTOP_ = 0;
                _INV_TRAV1_STOP_ = 0;
                _INV_TRAV1_JOGN_ = 0;
                _INV_TRAV1_START_ = 0;       

				SpdData[FORK1].SPEED = 0;
				_INV_FORK1_RPDSTOP_ = 0;
				_INV_FORK1_STOP_ = 0;
				_INV_FORK1_JOGN_ = 0;
				_INV_FORK1_START_ = 0;   

				SpdData[FORK2].SPEED = 0;
				_INV_FORK2_RPDSTOP_ = 0;
				_INV_FORK2_STOP_ = 0;
				_INV_FORK2_JOGN_ = 0;
				_INV_FORK2_START_ = 0;   
				
            }
            
            if ((LtHomeStep == 0) && (TrHomeStep == 0))
            {
                _INV_LIFT_HOME_ = 0;
                _INV_TRAV1_HOME_ = 0;
                if (HomeRtnFltCode)
                {
                    FaultRaise (HomeRtnFltCode & 0xFFFF, (HomeRtnFltCode >> 16) & 0xFFFF);      // FLT
                    break;
                }
                else
                    SC_STATE = INIT;
            }  		
            break;
        
        case SETUP_MODE :     // 주행, 승강 SET-UP 모드
            ManualHandler();                // 수동조작버튼 정보처리
        
            if (*pflg_SetupMode == 2)
            {
                //RHS210610	if (_INV_LIFT_MTSEL_ == 1)      //hsh180706
                {                    
                    if (*pCtrlType[LIFT] == 1)          // Pos Sen Type
                    {
                        _INV_LIFT_MODESEL_ = LIFT_AUTO_MODE;
                        LtManualOperation3();
                    }
                    else
                    {
#ifdef  __USE_MDX             
                        if (*pCalibCmd[LIFT] == 2)  // CALIBRAITON 완료
                        {
                            _INV_LIFT_MODESEL_ = LIFT_AUTO_MODE;
                            LtManualOperation_MdxDog1();
                        }
                        else
                        {
                            _INV_LIFT_MODESEL_ = LIFT_JOG_MODE;
                            LtManualOperation_MdxDog2();
                        }
#else                
                        _INV_LIFT_MODESEL_ = LIFT_JOG_MODE;
                        LtManualOperation2();                
#endif                                  
                    }
                }
                
                //RHS210610	if (_INV_TRAV1_MTSEL_ == 1)      //hsh180706
                {
                    if (*pCtrlType[TRAV1] == 1)
                    {
                        _INV_TRAV1_MODESEL_ = TRAV1_AUTO_MODE;
                        TrManualOperation3();
                    }
                    else
                    {
                        _INV_TRAV1_MODESEL_ = TRAV1_JOG_MODE;
                        TrManualOperation2();
                    }
                }
   
            }
            else    // SETUP MODE 1
            {
                _INV_LIFT_MODESEL_ = LIFT_JOG_MODE;
                _INV_TRAV1_MODESEL_ = TRAV1_JOG_MODE;
                
                if (*pCtrlType[LIFT] == 1)
                    LtManualOperation2();
                else
                    LtManualOperation_MdxDog2();
                TrManualOperation2();
            }
			FkManualOperation();            // 포크 수동 동작  		
            break;
        
        case CALIBRATION :
#ifdef  __USE_MDX
            CalibOperation_Mdx();
#else        
            CalibOperation_Himc();       
#endif        
            break;
    } 
}

/*----------------------------------------------------------------------------
  Timer_50ms()
 *----------------------------------------------------------------------------*/
void timer_50ms (void)
{
    cnt_timer_50ms++;
	cnt_T50ms++;
    
    UpdateHHT();  
    eMBPoll();                  // TOUCH SCREEN 데이터 업데이트
    
    
    // Modbus Tcp Connect----------------------------------------------------
    /*if(flgStartEthComm){
        if(!b_Connected ){
            tcpReConnCount ++;   // 1sec
            if(tcpReConnCount > 60){
                tcpReConnCount = 0;
                tcp_echoclient_connect(502);		//RHS220424	
            }
        }
        else{
            if(!b_SentComplete){			// 220919 _ 전송 후 recv 대기 타이밍 설정
                n_recvDelay ++;   //  count to sec
                
                testTimeCnt ++;
                if(testTimeCnt == 20){
                    //paraTypeArray[FORK1][2].wParaVal = 4321;
                    //paraTypeArray[FORK1][2].flgParaReq = 2;
                    //paraTypeArray[FORK1][2].retryCnt = 5;
                    testTimeCnt = 0;
                    //rhs221223			ForcedMode(0);      // 종복 커맨드 센드 에러 테스트
                }
                if(n_recvDelay > 3){  // 200ms
                    n_recvDelay = 0;
                    tcp_echoclient_connection_close();
                    FaultRaise(93, 30);     // FLT93-30          Connection Timeout - 1s
                    //ModbusSendProc();      // 재전송
                }
            }
            else{
                    //ModbusSendProc(0,0);      // Modbus Poll Test
                    //n_recvDelay = 0;
            }
        } 
    } */
    
    //----------------------------------------------------------------------------
    
    //if (!((SC_STATE == INIT) || (SC_STATE == SETUP_MODE)))
    //if (!((SC_STATE == INIT) || (*pflg_SetupMode == 1)))    // SETUPMODE1
	if (!((SC_STATE & (INIT | CALIBRATION))|| (*pflg_SetupMode == 1)))    // hsh180222
    {
        UpdatePosNum();             // 현위치 NUM 업데이트
    }
    
    switch (SC_STATE)
    {
        case INIT :    // 초기화
            break;
        
        case PRE_MANUAL :    // 원점 확인 전
         
            if ((TsData.TsFuncKey.bit.FKGOHOME) && (FkHomeStep == 0))
            {
                FkHomeStep = 1;
                FK_STATE = FK_HOME;
            } 
       
            TsData.STAT1.bit.OnLine = 0;
            TsData.STAT1.bit.RdyOnline = 0;
            break;
        
        case MANUAL :    // 수동
            TsData.STAT1.bit.OnLine = 0;
            
/* //hsh180313 timer_10ms로 이동             
			if (HpChk[LIFT])
                _INV_LIFT_MODESEL_ = LIFT_AUTO_MODE;                       // MDX : 자동모드, HIMC : 위치제어모드
            else
            {
#ifdef  __USE_MDX
                if (_INV_LIFT_MODESEL_ != LIFT_REF_MODE)
                    _INV_LIFT_MODESEL_ = LIFT_JOG_MODE;
#else
                _INV_LIFT_MODESEL_ = LIFT_JOG_MODE;
#endif                
            }
            if (HpChk[TRAV1])
                _INV_TRAV1_MODESEL_ = TRAV1_AUTO_MODE;                      // MDX : 자동모드, HIMC : 위치제어모드
            else
                _INV_TRAV1_MODESEL_ = TRAV1_JOG_MODE;
            
            ManualHandler();            // 수동조작버튼 정보처리

            if (HpChk[LIFT])
            {
#ifdef  __USE_MDX             
                if (*pCtrlType[LIFT] == 0)
                    LtManualOperation_MdxDog1();
                else            
                    LtManualOperation();
#else
                LtManualOperation();
#endif           
            }                
            else
#ifdef  __USE_MDX
			{			
				if (*pCtrlType[LIFT] == 0)
					LtManualOperation_MdxDog2();
				else
					LtManualOperation2();
#else
				LtManualOperation2();
#endif			
            }
            if (HpChk[TRAV1])
                TrManualOperation();
            else
                TrManualOperation2();

            FkManualOperation();        // 포크 수동 동작
*/
        
            if ((TsData.TsCmd.bit.FORCED != flg_ForcedMode) || ForceModeStep)  ForcedMode(TsData.TsCmd.bit.FORCED);   // 강제모드 설정


            // 포크 원점 확인 동작
            if ((TsData.TsFuncKey.bit.FKGOHOME || RDC.bit.FkGoHOME) && (FkHomeStep == 0))
            {
                SC_STATE = PRE_MANUAL;
                FkHomeStep = 1;
                FK_STATE = FK_HOME;
            }
            RDC.bit.FkGoHOME = 0;
            RDC.bit.GoHOME = 0;
            HomeRtnFltCode = 0;
            break;
        
        case PRE_ONLINE :     // Pre_Online
            if (flg_ForcedMode)     // hsh180711
            {
                ForcedMode(0);      // 강제모드 해제
                break;
            }
            ChkHomeCmd();
        
            if (HpChk[LIFT] && HpChk[TRAV1] && HpChkFk) TsData.STAT1.bit.RdyOnline = 1;
        
            if (ST_FCLR12 && (TsData.STAT1.bit.RdyOnline) && ((TsData.TsFuncKey.bit.START && (MCU_DI.bit.TS_ENB || !(*pTsEnb))) || RDC.bit.START))
            //if ((SC_STATE == PRE_ONLINE) && ST_FCLR12 && (TsData.STAT1.bit.HP) && ((TsData.TsFuncKey.bit.START && (MCU_DI.bit.TS_ENB || !(*pTsEnb))) || RDC.bit.START))
            {
                RDC.bit.START = 0;
				
                if (!(*pCtrlType[LIFT] && *pCtrlType[TRAV1]))    // 승강, 주행 중 도그타입인 경우 홈위치에서만 자동 가능
                {
                    if (!TsData.STAT1.bit.HP)   break;
                }
				if((Proc[0].FKNUM == 0) && (Proc[1].FKNUM == 0) && (Proc[2].FKNUM == 0) && (Proc[3].FKNUM == 0))
				{
					RxInstructionClear(3);
					ProcClear(3);
					mcu_ready_set();
				}
			
                //if (ChkPosiDataChksum())                    // 승강/주행 정위치 데이터 체크썸 확인
                {
					UpdateFkDlycnt();//hsh171015
                    _INV_LIFT_MODESEL_ = LIFT_AUTO_MODE;                       // MDX : 자동모드, HIMC : 위치제어모드
                    _INV_TRAV1_MODESEL_ = TRAV1_AUTO_MODE;                      // MDX : 자동모드, HIMC : 위치제어모드
					_INV_FORK1_MODESEL_ = FORK1_AUTO_MODE;              //RHS191212                    
					_INV_FORK1_JOGP_ = 0;       //RHS201130
					_INV_FORK1_JOGN_ = 0;  
                    ProcStep = IDLE;
                    SC_STATE = ONLINE;
                }
            }   
			            // 포크 원점 확인 동작
            if ((TsData.TsFuncKey.bit.FKGOHOME || RDC.bit.FkGoHOME) && (FkHomeStep == 0))
            {
                SC_STATE = PRE_MANUAL;
                FkHomeStep = 1;
                FK_STATE = FK_HOME;
            }
            RDC.bit.FkGoHOME = 0;

			if (ST_FCLR12 /*&& (!TsData.STAT1.bit.RdyOnline)*/ && ((TsData.TsFuncKey.bit.START && (MCU_DI.bit.TS_ENB || !(*pTsEnb))) || RDC.bit.START))
            {    
                if(!HpChk[LIFT])    
                    FaultRaise(89, 1);      //FLT89-1(LT NOT READY)
                else if(!HpChk[TRAV1])    
                    FaultRaise(89, 2);      //FLT89-2(TR NOT READY)
                else if((!HpChkFk) && (*pFK_ENC_CTRL != 1))    
                    FaultRaise(89, 3);      //FLT89-3(FK NOT READY) 
				if(*pFK_ENC_CTRL != 1)
				{
					if(*pflg_FkType & 0x1)//트윈
					{
						if((!MDX61B.STATE1[FORK1].bit.IPOS_RF) ||(!MDX61B.STATE1[FORK2].bit.IPOS_RF))
						{
							FaultRaise(89, 3);      //FLT89-3(FK NOT READY) 
						}	
					}
					else
					{
						if(!MDX61B.STATE1[FORK1].bit.IPOS_RF) 
						{
							FaultRaise(89, 3);      //FLT89-3(FK NOT READY) 
						}	
					}
				}
            }
            break;
        
        case ONLINE :     // Online
            TsData.STAT1.bit.OnLine = 1;
            if ((_INV_LIFT_START_ == 0) && (_INV_TRAV1_START_ == 0))
            {
                //RHS171012
                if(((ProcStep == IDLE)	|| (HomeRtnFltCode)/*|| (ProcStep == PRE_FK_OUT)*/))
                {
                    ChkHomeCmd();
                }
                else	
                {	
                    if((Proc[0].FKNUM == 0)&&(Proc[0].STN == 0)&&(Proc[0].ROW == 0)&&(Proc[0].BAY == 0)&&(Proc[0].LEV == 0)&&(Proc[0].LOAD == 0))
                        ChkHomeCmd();										
                }			
         //       ChkHomeCmd();
            }
            break;
        
        case FAULT :    // 이상
            TsData.STAT1.bit.OnLine = 0;
            if ((TsData.TsCmd.bit.FORCED != flg_ForcedMode) || ForceModeStep)  ForcedMode(TsData.TsCmd.bit.FORCED);   // 강제모드 설정
            break;
        
        case HOME_MODE :     // 원점확인 모드
            TsData.STAT1.bit.OnLine = 0;//RHS171014
				
/*	//hsh180313            
			if (*pCtrlType[LIFT] && !(*pflg_SetupMode))
                HomeOperation_Lift_PosSenType();
            else                        
                HomeOperation_Lift_DogType();
			
            if (*pCtrlType[TRAV1] && !(*pflg_SetupMode))
                HomeOperation_Trav_PosSenType();
            else
                HomeOperation_Trav_DogType();
    
			if (TsData.TsFuncKey.bit.RESET || RHS2.bit.RESET || RDC.bit.RESET)
            {
                RDC.bit.RESET = 0;
                RHS2.bit.RESET = 0;
                TsData.TsFuncKey.bit.RESET = 0;
                // LIFT
                LtHomeStep = 0;
                SpdData[LIFT].SPEED = 0;
                _INV_LIFT_RPDSTOP_ = 0;
                _INV_LIFT_STOP_ = 0;
                _INV_LIFT_JOGN_ = 0;
                _INV_LIFT_START_ = 0;
                // TRAV
                TrHomeStep = 0;
                SpdData[TRAV1].SPEED = 0;
                _INV_TRAV1_RPDSTOP_ = 0;
                _INV_TRAV1_STOP_ = 0;
                _INV_TRAV1_JOGN_ = 0;
                _INV_TRAV1_START_ = 0;             
            }
            
            if ((LtHomeStep == 0) && (TrHomeStep == 0))
            {
                _INV_LIFT_HOME_ = 0;
                _INV_TRAV1_HOME_ = 0;
                if (HomeRtnFltCode)
                {
                    FaultRaise (HomeRtnFltCode & 0xFFFF, (HomeRtnFltCode >> 16) & 0xFFFF);      // FLT
                    break;
                }
                else
                    SC_STATE = INIT;
            }
*/
            break;
        
        case SETUP_MODE :     // SET-UP 모드        
        

            
            if ((TsData.TsCmd.bit.FORCED != flg_ForcedMode) || ForceModeStep)  ForcedMode(TsData.TsCmd.bit.FORCED);   // 강제모드 설정
            
/*  //hsh180313			
			ManualHandler();                // 수동조작버튼 정보처리
			
			if (*pflg_SetupMode == 2)
            {
                if (*pCtrlType[LIFT] == 1)
                {
                    _INV_LIFT_MODESEL_ = AUTO_MODE;
                    LtManualOperation3();
                      
                }
                else
                {
#ifdef  __USE_MDX             
                    _INV_LIFT_MODESEL_ = AUTO_MODE;
                    LtManualOperation_MdxDog1();
#else                
                    _INV_LIFT_MODESEL_ = JOG_MODE;
                    LtManualOperation2();                
#endif                                  
                }
                
                if (*pCtrlType[TRAV1] == 1)
                {
                    _INV_TRAV1_MODESEL_ = AUTO_MODE;
                    TrManualOperation3();
                }
                else
                {
                    _INV_TRAV1_MODESEL_ = JOG_MODE;
                    TrManualOperation2();
                }
                
                

                
            }
            else
            {
                _INV_LIFT_MODESEL_ = JOG_MODE;
                _INV_TRAV1_MODESEL_ = JOG_MODE;
                
                LtManualOperation2();
                TrManualOperation2();
            }
            
            
			FkManualOperation();            // 포크 수동 동작
*/
            ChkHomeCmd();
        

            // 포크 원점 확인 동작
            if ((TsData.TsFuncKey.bit.FKGOHOME) && (FkHomeStep == 0))
            {
                FkHomeStep = 1;
                FK_STATE = FK_HOME;
            }

  
            if ((*pCalibCmd[LIFT] == 1) || (*pCalibCmd[TRAV1] == 1) || TsData.TunningCmd.bit.LTTUNNING || TsData.TunningCmd.bit.TRTUNNING)
            {
                SC_STATE = CALIBRATION;
                LtCalibStep = 0;
                TrCalibStep = 0;
                TsData.STAT3.bit.L_INI = 0;
                TsData.STAT3.bit.T_INI = 0;
            }
#ifdef  __USE_HIMC                              
            switch (flgPDT)
            {
                case    1 :
                    TxMailPosiData(LIFT);
                    flgPDT = 0;
                    break;
                
                case    2 :     // MCU <- LT INV
                    if (RxMailPosiData(LIFT))
                        flgPDT = 0;
                    break;
                    
                case    3 :
                    TxMailPosiData(TRAV1);
                    flgPDT = 0;
                    break;
                
                case    4 :     // MCU <- TR INV
                    if (RxMailPosiData(TRAV1))
                        flgPDT = 0;
                    break;
                    
                default :
                    flgPDT = 0;
                    break;
            }
#endif            
            break;
        
        case CALIBRATION :
/*      //hsh180313
#ifdef  __USE_MDX
            CalibOperation_Mdx();
#else        
            CalibOperation_Himc();       
#endif        
*/
            break;
    }
#ifdef  __USE_MDX        
		//if (SetMdxParaItem && ((SC_STATE == IDLE) || (!_INV_LIFT_MTTN_ && !_INV_TRAV1_MTTN_ && !_INV_FORK1_MTTN_ &&!_INV_FORK2_MTTN_	)))  SetModbusParameter (SetMdxParaInv, SetMdxParaItem);				// Communication Transfer from CAN to Modbus
    //if (SetMdxParaItem)  SetMdxParameter (SetMdxParaInv, SetMdxParaItem);
    if (flgInitMdxRxPdo) InitMdxRxPdo();        //hsh180703
#endif
    UpdateLP();     // LAMP, BUZZER 업데이트
    
    if (flgGcpRx)   CommGcpProc();      // 지상반 통신데이터 확인
		
		if (flgContRx){
			//CommContProc();      // GUI Control 통신데이터 확인
		}
    
    if (TsData.TsFuncKey.bit.RESET || RHS2.bit.RESET || RDC.bit.RESET || FltRstStep)
    {
        if (flg_FAULT)  FaultReset();
        else
        {
            RDC.bit.RESET = 0;
            RHS2.bit.RESET = 0;
            TsData.TsFuncKey.bit.RESET = 0;
            FltRstStep = 0;
        }
    }
       

    
#ifdef  __USE_STMC
    if (!flg_ResetLPC_PPC)   STMC_DI.all = UpdateSTMC_DI();     //BIT0-3 FK1, BIT4-7 : FK2
    UpdateSTMC_DO(STMC_DO.all);                                 //BIT0-3 FK1, BIT4-7 : FK2
    UpdateSTMC_LPC();
#endif

#ifdef  __USE_HIMC
    HIMC[LIFT].CONTROL1.bit.HPCHK = HpChk[LIFT];
    HIMC[TRAV1].CONTROL1.bit.HPCHK = HpChk[TRAV1];
#endif
    
    if (*pflg_ETHERNET && flgStartEthComm && 1)
    {
        /* handle periodic timers for LwIP */
        LwIP_Periodic_Handle(GetTickCount()); 
        
        if (flgEthInt)
        {
            Eth_Link_ITHandler(DP83848_PHY_ADDRESS);
            flgEthInt = 0;
        }
    }
}

/*----------------------------------------------------------------------------
  timer_200ms()
 *----------------------------------------------------------------------------*/
void timer_200ms (void)
{
	cnt_timer_200ms++;
    static int32_t cntInitInvFlt = 0;
 //   ST_MCFB = 1;//TEST RHS191213
    if (flgFltTest)
    {
        FaultRaise (99, 1);
    }
    
    if (cnt_timer_200ms > 20){
        flg4Sec = 1;
	}
		
    if(!b_TouchConnected){
        tsReConnCount ++;   // 1sec
        if(tsReConnCount > 10){
            tsReConnCount = 0;
            tcp_touchclient_connect(502);		//RHS220424	
        }
    }
    else{
        if(touchclient_pcb->state == CLOSED){
            b_TouchConnected = false;
            b_TouchSentComplete = false;
        }
        else{
            if(!b_TouchSentComplete && touchclient_pcb->state == ESTABLISHED){			// 220919 _ 전송 후 recv 대기 타이밍 설정
                n_TouchRecvDelay ++;   //  count to sec
                if(n_TouchRecvDelay == 10){
                    //n_TouchRecvDelay = 0;
                    //tcp_touchclient_connection_close();
                }
            }
            else if(touchclient_pcb->state == CLOSE_WAIT){
                tcp_touchclient_connection_close();
            }
        }
    }
    
    // Modbus Tcp Connect
    if(!b_Connected){
        tcpReConnCount ++;   // 1sec
        if(tcpReConnCount > 10){
            tcpReConnCount = 0;
            tcp_echoclient_connect(502);		//RHS220424	
        }
    }
    else{
        if(echoclient_pcb->state == CLOSED){
            //n_closeConnectCnt += 1;
            b_Connected = false;
            b_SentComplete = false;
        }
        else{
            if(!b_SentComplete && echoclient_pcb->state == ESTABLISHED){
                n_recvDelay ++;   //  count to sec
                if(n_recvDelay == 2){  // 400ms
                    //n_recvDelay = 0;
                    //tcp_echoclient_connection_close();
                    //FaultRaise(93, 30);     // FLT93-30          Connection Timeout - 1s  shk 240621 제거
                    //ModbusSendProc();      // 재전송
                }
            }
            else if(echoclient_pcb->state == CLOSE_WAIT){
                tcp_echoclient_connection_close();
            }
        }
// 				if(!b_SentComplete){			// 220919 _ 전송 후 recv 대기 타이밍 설정
// 					n_recvDelay ++;   //  count to sec
// 					
// 					testTimeCnt ++;
// 					if(testTimeCnt == 20){
// 					}
// 					if(n_recvDelay > 2){  // 400ms
// 						n_recvDelay = 0;
//                         ModbusParseProc();
// 						tcp_echoclient_connection_close();
//                         FaultRaise(93, 30);     // FLT93-00          Connection Timeout - 1s
// 						//ModbusSendProc();      // 재전송
// 					}
// 				}
// 				else{
// 						//ModbusSendProc(0,0);      // Modbus Poll Test
// 						//n_recvDelay = 0;
// 				}
    }	
    
    // 터치스크린 연결해제시
#ifndef __BD_TEST_
    if (TsRxCnt++ >= 10) 
    {
        TsData.TsCmd.all = 0;
        TsRxCnt = 10;
    }
#endif
    
    ST1L.data8[0]++;        // MCU H-NET HEARTBEAT
        
//    UpdateGcpCon();         // 지상반 통신 연결 상태 확인

    UpdateTsdata();         // 터치, 지상반 통신 데이터 업데이트
#ifdef  __USE_HIMC
    ChkMailInvRqst();       // 인버터 메일 요청 확인
#endif    
    USBH_Process(&USB_OTG_Core, &USB_Host);
    
    if (*pflg_ETHERNET && !flgStartEthComm)
    {
        ETH_Create();
        flgStartEthComm = 1;
    }
    
    if (SC_STATE != HOME_MODE)
    {
        if (POS_STATE[LIFT] == 0)   PosChk[LIFT] = 0;
        if (POS_STATE[TRAV1] == 0)  PosChk[TRAV1] = 0;
    }
    
    // 강제 위치 확인
    if (ModeDIPSW.bit.D07)
    {
        PosChk[LIFT] = 1;
        PosChk[TRAV1] = 1;
    }
        
    if (PosChk[LIFT])    _LT_POSI_BACKUP_ =  POS_STATE[LIFT];
    if (PosChk[TRAV1])    _TR_POSI_BACKUP_ =  POS_STATE[TRAV1];
    
    switch (SC_STATE)
    {
        case INIT :    // 초기화
            UpdateSensorMask();
		    //RHS220724	패드로 조작하는 경우가 있어서 추가함.
			MCU_DO.bit.LIHB = 1;
            MCU_DO.bit.T1IHB = 1;
            MCU_DO.bit.T2IHB = 1;
			MCU_DO.bit.F1IHB = 1;
			MCU_DO.bit.F2IHB = 1;
			initMon = 1;
            MCU_DO.bit.INCLSTR = 1;//기울기센서 초기화 ON   //RHS190828
			MCU_DO.bit.ALLRST = 1;
			if(!*PassINIT)
			{
#ifdef  __USE_MDX            
				// MDX DRIVE 초기 전원 투입 시 외부엔코더(BPS307i) 에러 발생
				// MDX DRIVE 초기 전원 투입 시 외부엔코더(BPS307i) 에러 발생
				/*
				if((_INV_LIFT_ERR_ || _INV_TRAV1_ERR_ ) && (!InitLtInvFlt))
				{
					if ((MdxFltRst(LIFT)) == 0xFF)
					{
					   InitLtInvFlt = 1; 
					}
					if((FltRstStep != 0xFF) || (FltRstStep != 0x00) || (InitLtInvFlt != 1))
					{
						break;
					}
				}
				if(!_INV_LIFT_ERR_ && !_INV_TRAV1_ERR_)	FltRstStep = 0;
 				   

				if(InitLtInvFlt)
				{
					if(CntRetryLtFlt++ >  RetryLtInvRst)      
					{                    
						flg_Errorpass = 1;
						CntRetryLtFlt = 0;
					}
				}
				*/
	#endif			
				initMon = 2;
				FltRstStep = 0;
				CntMdxFltRst = 0;
				InitLtInvFlt = 0;
				InitTr1InvFlt = 0;
				InitTr2InvFlt = 0;
	
				if(cntInitInvFlt++ >= 75)// 로딩 대기 15초
					flg_Errorpass = 1;
				else
					flg_Errorpass = 0;						   
			}

			if ((!(*pflg_SetupMode)) && !flg_Errorpass)
            {
                if (_INV_LIFT_STEPOS1_ == 0)
                {
                    if (*pCtrlType[LIFT])           // POS SEN TYPE[LIFT]
                    {
                        break;
                    }
                    else                            // DOG TYPE[LIFT]
                    {
                        HpChk[LIFT] = 0;
                    }
                }

                if (_INV_TRAV1_STEPOS1_ == 0)
                {
                    if (*pCtrlType[TRAV1])          // POS SEN TYPE[TRAV]
                    {
                        break;
                    }

                    else
                    {
                        HpChk[TRAV1] = 0;
                    }
                }
				initMon = 3;
            }    
            if (((_INV_LIFT_INVRD_ && _INV_TRAV1_INVRD_ && _INV_FORK1_INVRD_ /*&& _INV_FORK2_INVRD_ */&& !flg_FAULT) 
				|| ((*pflg_FkType & 0x1) && _INV_LIFT_INVRD_ && _INV_TRAV1_INVRD_ && _INV_FORK1_INVRD_ && _INV_FORK2_INVRD_ && !flg_FAULT))  || (*PassINIT || flg_Errorpass))        //RHS200110      
            {              
                flg_Errorpass = 0;CntRetryLtFlt = 0;CntRetryTrFlt = 0;CntRetryTr2Flt = 0;CntRetryFk1Flt = 0;
				LtIntFltRstStep = 0, TrIntFltRstStep = 0;
				initMon = 4;
                if ((ChkHnetStat()) && (*pChk_HnetFlt))      //hsh180704
                {
					if(CntHnetFlt[1]++ > 1)
					{
						FaultRaise (88, 2);     // FLT88-2		에러발생시 HNET LGR설정 을 꼭 확인하도록!!	RHS220819 검색 참조
						break;
					}
                }
				else
				{					
					CntHnetFlt[1] = 0;
					flg_ST_LNG = 0;
					cnt_ST_LNG = 0;
				}               
#ifdef  __USE_MDX                
                // 인버터 데이터 확인
                InitMdxData(); 
                //if (ChkMdxData())   break;
								//if (ChkMdxModbusData())   break;

#else
                if (!flgMailData[LIFT] || !flgMailData[TRAV1])    break;    // H-NET MAIL DATA 확인
#endif                

#ifdef  __USE_MDX
				initMon = 5;
                _INV_LIFT_INHB_ = 0;
                _INV_TRAV1_INHB_ = 0;
                MCU_DO.bit.LIHB = 1;
                
                MCU_DO.bit.T1IHB = 1;
    #ifndef  __USE_MDX_FK
//				MCU_DO.bit.LEN = 1;                             
                MCU_DO.bit.T1EN = 1;
    #endif
                MCU_DO.bit.T2IHB = 1;
				MCU_DO.bit.F1IHB = 1;
				MCU_DO.bit.F2IHB = 1;
//                MCU_DO.bit.T2EN = 1;
#endif                
#ifdef __USE_HIMC              
                _INV_LIFT_INHB_ = 1;
                _INV_TRAV1_INHB_ = 1;
                MCU_DO.bit.LIHB = 1;
//                MCU_DO.bit.LEN = 1;
                MCU_DO.bit.T1IHB = 1;
                MCU_DO.bit.T1EN = 1;
                MCU_DO.bit.T2IHB = 1;
				

//                MCU_DO.bit.T2EN = 1;
#endif                
                
				
				_INV_LIFT_MTSEL_ = 1;
				_INV_TRAV1_MTSEL_ = 1;

                if (((_LT_POSI_BACKUP_ + 100 >= POS_STATE[LIFT]) && ((int32_t)_LT_POSI_BACKUP_ - 100) <= POS_STATE[LIFT]) && POS_STATE[LIFT] != 0)
                    PosChk[LIFT] = 1;
                if (((_TR_POSI_BACKUP_ + 100 >= POS_STATE[TRAV1]) && ((int32_t)_TR_POSI_BACKUP_ - 100) <= POS_STATE[TRAV1]) && POS_STATE[TRAV1] != 0)
                    PosChk[TRAV1] = 1;
				initMon = 6;
                init_PosNum();
				initMon = 7;
                CommandLoad();
				initMon = 8;
                CommandExecute();
				initMon = 9;
				TEMP_[9] = 27;
				if(flg_boot && (Proc[ProcNum].FKNUM != 0))
				{
					flg_ReAutoProc = 1;
				}
				flg_boot = 0;				
				initMon = 10;

				_INV_LIFT_RESET_ = 0;
                _INV_TRAV1_RESET_ = 0;
                _INV_FORK1_RESET_ = 0;
                _INV_FORK2_RESET_ = 0;
                _INV_LIFT_RPDSTOP_ = 1;
                _INV_TRAV1_RPDSTOP_ = 1;
                _INV_FORK1_RPDSTOP_ = 1;
                _INV_FORK2_RPDSTOP_ = 1;
				MCU_DO.bit.ALLRST = 1;
				initMon = 11;
#ifdef  __USE_HIMC
                HIMC[LIFT].CONTROL3.bit.FK_RPD_STOP = 1;
                HIMC[TRAV1].CONTROL3.bit.FK_RPD_STOP = 1;
#elif   __USE_MDX_FK
                MdxFkControl[LIFT].bit.FK_RPD_STOP = 1;
                MdxFkControl[TRAV1].bit.FK_RPD_STOP = 1;
#endif                
				//if ((*pflg_FkType & 0x6) ) 
				//	TsData.TsCmd.bit.FKMODE_F = 1;
                flgSetupMode = 0;
				TEMP_[9] = 28;
				MCU_DO.bit.ALLRST = 0;
				initMon = 12;
                if (*pflg_SetupMode)
				{
					SC_STATE = SETUP_MODE;
					flgSetupMode = 1;
                    MCU_DO.bit.INCLSTR = 0;//기울기센서 초기화 OFF
					initMon = 13;
				}
                else
                {
                    ChkRackData();
					ForkRefStep = 0;
                    SC_STATE = PRE_MANUAL;

                    MCU_DO.bit.INCLSTR = 0;//기울기센서 초기화 OFF
					TEMP_[9] = 29;
					initMon = 14;
                }
                
            }
            break;
        
        case PRE_MANUAL :    // 원점 확인 전
            _INV_LIFT_RPDSTOP_ = 0;
            _INV_TRAV1_RPDSTOP_ = 0;    
            _INV_LIFT_STOP_ = 0;
            _INV_TRAV1_STOP_ = 0;
            _INV_FORK1_STOP_ = 0;
            _INV_FORK2_STOP_ = 0;
            _INV_LIFT_START_ = 0;
            _INV_TRAV1_START_ = 0;
            _INV_FORK1_START_ = 0;
            _INV_FORK2_START_ = 0;
            MDX61B.CONTROL1[FORK1].bit.STOP = 0;
			MDX61B.CONTROL1[FORK2].bit.STOP = 0;
			
			_INV_LIFT_JOGP_ = 0;
            _INV_LIFT_JOGN_ = 0;
            _INV_TRAV1_JOGP_ = 0;
            _INV_TRAV1_JOGN_ = 0;
			_INV_FORK1_JOGP_ = 0;
            _INV_FORK1_JOGN_ = 0;
            _INV_FORK2_JOGP_ = 0;
            _INV_FORK2_JOGN_ = 0;
			MCU_DO.bit.ALLRST = 0;
#ifdef  __USE_MDX
            if (*pCtrlType[LIFT] == 0)
                LtMdxDogProcStart = 0;
#endif        
        
            if (_INV_LIFT_MTTN_ || _INV_TRAV1_MTTN_)
                break;
            
            UpdateHpChk();
        
            if (*pCtrlType[LIFT])       // POS SEN TYPE[LIFT]
            {
                PosChk[LIFT] = 1;
            }
            if (*pCtrlType[TRAV1])      // POS SEN TYPE[TRAV1]
            {
                PosChk[TRAV1] = 1;
            }     
                                    
            SpdData[LIFT] = SpdSet[LIFT][SS_MA_M];   
            SpdData[TRAV1] = SpdSet[TRAV1][SS_MA_M];
            
            // 포크원점 확인 관련 수정 필요
            //if (ST_FCLR12 && (FkHomeStep == 0))    // Reset 후 포크 중앙 상태면 수동상태로 이동
            _INV_LIFT_RPDSTOP_ = 1;
            _INV_TRAV1_RPDSTOP_ = 1;    
            
			if(HpChkFk && *pSelfFkHPCheck){ForkAxisReference();}		//RHS221227
			
			if((ForkRefStep == 0) || (ForkRefStep == 9))
				SC_STATE = MANUAL;

			TEMP_[9] = 30;
            break;
        
        case MANUAL :    // 수동
            MCU_DO.bit.LP_BZ = 0;   // 자동 구동 시작후 바로 수동전환시 부저 계속 울릴 경우 방지
            if (ST_FCLR12)
            {
                CVNO[0] = 0;
                CVNO[1] = 0;
                CVNO[2] = 0;
                CVNO[3] = 0;
                CVNO[4] = 0;
                CVNO[5] = 0;
                CVNO[6] = 0;
                CVNO[7] = 0;
            }
            else
            {
				if(flg_ForcedMode)
				{
					if (StnNum[0] != 0)
					{
						for (uint32_t i = 0; i < *pSTN_MAX ; i++)
						{
							if (StnNum[i] != 0)
							{
								CVNO[STN_INFO[StnNum[i]].INTERLOCK] = 1;
							}
						}
					}
				}
				else
				{
					//베리언트 타입의 경우 포크 진출 감지 존재, 스테이션 위치에서만 체크(나머지 타입은 포크 진출 감지가 없는 경우 많음.
					if((*pflg_FkType & 6) && *pLift_UpPosMm_VRT && flg_Stn_Part && flg_TStn)		
					{	//DD_SINGLE, DD_3POS
						for (uint16_t i = 1 ; i <= *pSTN_MAX ; i++)
						{
							if ((((STN_INFO[i].TRAV_MM + PosiTolerance2[TRAV1]) >= POS_STATE[TRAV1])
							 && ((STN_INFO[i].TRAV_MM - PosiTolerance2[TRAV1]) <= POS_STATE[TRAV1])))
							{
								if (((STN_INFO[i].LIFT_MM + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
								 && ((STN_INFO[i].LIFT_MM + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
								{
									switch(*pflg_FkType)
									{
										case 2 : 		//DD_SINGLE
											if(ST_FOKL1 || ST_GWL1)
											{
												if((STN_INFO[i].ROW == 1) || (STN_INFO[i].ROW == 2))
												{
													CVNO[STN_INFO[StnNum[i]].INTERLOCK] = CVOK[STN_INFO[i].INTERLOCK];
												}
											}
											else if(ST_FOKR1 || ST_GWR1)
											{
												if((STN_INFO[i].ROW == 3) || (STN_INFO[i].ROW == 4))
												{
													CVNO[STN_INFO[StnNum[i]].INTERLOCK] = CVOK[STN_INFO[i].INTERLOCK];
												}
											}	
											break;
	/*									
											if((ST_FOKL1 || ST_GWL1) && (STN_INFO[i].ROW == 1)){ // 포크 왼쪽
												CVNO[STN_INFO[StnNum[i]].INTERLOCK] = CVOK[STN_INFO[i].INTERLOCK];
											}
											if((ST_FOKR1 || ST_GWR1) && (STN_INFO[i].ROW == 2)){ // 포크 오른쪽
												CVNO[STN_INFO[StnNum[i]].INTERLOCK] = CVOK[STN_INFO[i].INTERLOCK];
											}*/
											break;
										case 3 :		//DD_TWIN
											break;
										case 4 :		//3POS_SINGLE
											if(ST_FOKL1 || ST_GWL1)//좌측 진출
											{
												if((STN_INFO[i].ROW == 1) || (STN_INFO[i].ROW == 2)|| (STN_INFO[i].ROW == 3))
												{
													CVNO[STN_INFO[StnNum[i]].INTERLOCK] = CVOK[STN_INFO[i].INTERLOCK];
												}
											}
											else if(ST_FOKR1 || ST_GWR1)	//우측 진출
											{
												if((STN_INFO[i].ROW == 4) || (STN_INFO[i].ROW == 5)||(STN_INFO[i].ROW == 6))
												{
													CVNO[STN_INFO[StnNum[i]].INTERLOCK] = CVOK[STN_INFO[i].INTERLOCK];
												}
											}	
											break;
											break;
										case 5 :		//3POS_TWIN
											break;
									}	
								}
							}
						}
					}
				}					
            }
            UpdateHpChk();
						
            break;
        
        case PRE_ONLINE :
            UpdateHpChk();
            break;
        
        case ONLINE :    // 자동
            if ((ProcStep != 0) && (BZcnt!=0))
            {
                MCU_DO.bit.LP_BZ = 1;
                BZcnt--;
            }
            else
            {
                MCU_DO.bit.LP_BZ = 0;
                if (ProcStep == 0) BZcnt = MENU_10X_List[ITEM_115].Value;
            }
            
            //hsh171207
            if ((ProcStep == IDLE) && !_INV_LIFT_MTTN_ && ST_LHP && ST_LDD && ST_LSU && !ST_LSD)
            {
                if ((labs(MdxDogPosiOffset[LIFT]) > 300) || (HpChk[LIFT] == 0))
                {
                    HpChk[LIFT] = 0;
                    MdxDogPosiOffset[LIFT] = 0;
                    POS_CONTROL[LIFT] = Lift_MinMm + *pLift_DnPosMm;
                    _INV_LIFT_MODESEL_ = LIFT_REF_MODE;
                    _INV_LIFT_START_ = 1;
                
                    if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]  <= POS_CONTROL[LIFT]) && (POS_STATE[LIFT] + *pPosiTolerance[LIFT]  >= POS_CONTROL[LIFT]))
                    {
                        _INV_LIFT_MODESEL_ = LIFT_AUTO_MODE;
                        _INV_LIFT_START_ = 0;
                        HpChk[LIFT] = 1;
                    }                    
                }
            }            
            break;
        
        case FAULT :
            break;
        
        case HOME_MODE :
            break;
        
        case SETUP_MODE :     // 주행, 승강 SET-UP 모드
            if (!(*pflg_SetupMode))  SC_STATE = INIT;
            break;
        
    }
    
    WD_TOGGLE();    // MCU BD WD 점멸
    
    if (flg_FAULT)  ERR_ON();       // ERR LED 업데이트
    else            ERR_OFF();
    

    
#ifdef  __USE_STMC                
    if (!HpChkFk && (FK_STATE == FK_IDLE) && ST_FCLR12 && (Fk1LPC == 0) && (Fk2LPC == 0))    HpChkFk = 1;
    
    if (HpChkFk)
    {
        if ((Fk1LPC == 0) && (!ST_FCL1 || !ST_FCR1))  {FaultRaise(52, 5);}      // FLT52-5
        if (*pflg_FkType & 0x1)    // TWIN FORK
        {
            if ((Fk2LPC == 0) && (!ST_FCL2 || !ST_FCR2))  {FaultRaise(52, 6);}      // FLT52-6
        }
    }
#elif  __USE_MDX_FK
    /*if (*pFK_ENC_CTRL == 1)
    {
        if (!HpChkFk && (FK_STATE == FK_IDLE) && ST_FCL1 && ST_FCR1 && (Fk1EncPos & 3))
            HpChkFk = 1;  // comment
        
        if (HpChkFk && (FK_STATE == FK_IDLE))
        {
            if ((Fk1EncPos & 3) && (!ST_FCL1 || !ST_FCR1))
            {
                FaultRaise(52, 5);      // FLT52-5
            }
        }    
    }
    else*///RHS210409	엔코더 전용
	if(*pflg_FkType & 0x1)		//TWIN FORK
	{
		if (!HpChkFk && (FK_STATE == FK_IDLE) && (SC_STATE != INIT) && ST_FCL1 && ST_FCR1 && ST_FCL2 && ST_FCR2 && (Fk1EncPos & 1) &&  (Fk2EncPos & 1))
            HpChkFk = 1;
	}
	else
	{
        if (!HpChkFk && (FK_STATE == FK_IDLE) && (SC_STATE != INIT) && ST_FCL1 && ST_FCR1 && (Fk1EncPos & 1))
            HpChkFk = 1;
	}
	if(ModeDIPSW.bit.D04 || (*pFK_ENC_CTRL == 1)) 	HpChkFk = 1;
    
    if(!*pFK_ENC_CTRL)	{if(!_INV_FORK1_IPOSRF_)	HpChkFk = 0;}
    else    HpChkFk = 1;
#else
   D HpChkFk = 1;		
#endif

#ifdef  __USE_HIMC
    if (!flg_FAULT)
	{
		ChkMailData();
	}
#endif
    UpdataFnddata();    
   
    ModeDIPSW.all = IOE16_I2C_ReadDeviceRegister((IOE_DIPSW_ADDR << 1), 0);     // DIP S/W 입력 업데이트
    IOE16_I2C_WriteDeviceRegister((IOE_FND_ADDR << 1), 1, FndOut());            // FND 출력 업데이트
    
#ifdef  __USE_HIMC
    if (SC_STATE != INIT)   // 승강/주행 인버터 통신 상태 모니터링 (HEARTBEAT 확인)
    {
        if (HIMC[LIFT].STATE2.bit.INV_HEARTBEAT == LtInvHeartbeat)      FaultRaise (95, 5);     //FLT95-5
        if (HIMC[TRAV1].STATE2.bit.INV_HEARTBEAT == TrInvHeartbeat)     FaultRaise (95, 6);     //FLT95-6
        LtInvHeartbeat = HIMC[LIFT].STATE2.bit.INV_HEARTBEAT;
        TrInvHeartbeat = HIMC[TRAV1].STATE2.bit.INV_HEARTBEAT;
    }
#endif

    // 승강/주행 인버터 INH, EN 신호를 MAIN BD의 딥스위치로 ON/OFF
    if (ModeDIPSW.bit.D06)
    {
        if (ModeDIPSW.bit.D07)
        {
            MCU_DO.bit.LIHB = 0;
			
            MCU_DO.bit.T1IHB = 0;
#ifndef __USE_MDX_FK            
//            MCU_DO.bit.LEN = 0;
            MCU_DO.bit.T1EN = 0;
#endif            
            MCU_DO.bit.T2IHB = 0;
//            MCU_DO.bit.T2EN = 0; 
        }
        else
        {
            MCU_DO.bit.LIHB = 1;
            MCU_DO.bit.T1IHB = 1;
            MCU_DO.bit.T2IHB = 1;
			MCU_DO.bit.F1IHB = 1;
			MCU_DO.bit.F2IHB = 1;
#ifndef __USE_MDX_FK            
//            MCU_DO.bit.LEN = 1;	
            MCU_DO.bit.T1EN = 1;
#endif            
            MCU_DO.bit.T2IHB = 1;
//            MCU_DO.bit.T2EN = 1;
        }
    }

   
    if (MCU_DI.bit.KEY_AUTO && !MCU_DI.bit.KEY_INSP)    // 자동
    {
        TsData.STAT3.bit.Auto_mode = 1;
        if(GcpManuSelOld != !RHS1.bit.ManuSel)		//RHS200917
			CheckDiffcnt ++;
		else
			CheckDiffcnt = 0;
		
//		if(CheckDiffcnt > 5)
		{
//			CheckDiffcnt = 0;
			if (!RHS1.bit.ManuSel)      // 지상반 KEY MANU 아닐 경우
			{
				if (SC_STATE == MANUAL)         // 크레인 원점 확인은  Pre_Online -> Online일때 확인
				{
					SC_STATE = PRE_ONLINE;
					RDC.bit.START = 0;          // Key 자동으로 전환 후 바로 Online으로 전환되는것 방지
				}
			}
			else                        // 지상반 KEY MANU 일 경우
			{
				if (SC_STATE & (ONLINE | PRE_ONLINE))
				{
									if( ProcStep != IDLE)
											flg_ReAutoProc = 1;		//HSH171016
					SC_STATE = PRE_MANUAL;		// PRE_MANUAL ??
				}
				else if ((SC_STATE == HOME_MODE) && !flgSetupMode)
				{
					SC_STATE = PRE_MANUAL;
					LtHomeStep = 0;
					TrHomeStep = 0;
				}
			}						
			GcpManuSelOld = RHS1.bit.ManuSel;	
		}
		
    }
    else if (!MCU_DI.bit.KEY_AUTO && MCU_DI.bit.KEY_INSP)    // 수동
    {
        TsData.STAT3.bit.Auto_mode = 0;
        if (SC_STATE & (ONLINE | PRE_ONLINE/* | HOME_MODE)*/))   //hsh161206
        {
						if ((SC_STATE == ONLINE) && (Proc[0].FKNUM != 0))	//HSH170815
								flg_ReAutoProc = 1;

						SC_STATE = PRE_MANUAL;
        }
        else if ((SC_STATE == HOME_MODE) && !flgSetupMode)
        {
            SC_STATE = PRE_MANUAL;
            LtHomeStep = 0;
            TrHomeStep = 0;
        }
    }
    else
    {
        TsData.STAT3.bit.Auto_mode = 0;
        if (SC_STATE & (ONLINE | PRE_ONLINE))
        {
						if (ProcStep != IDLE)		//HSH171016
								flg_ReAutoProc = 1;
            SC_STATE = PRE_MANUAL;		// PRE_MANUAL ??
        }
        else if ((SC_STATE == HOME_MODE) && !flgSetupMode)
        {
            SC_STATE = PRE_MANUAL;
            LtHomeStep = 0;
            TrHomeStep = 0;
        }
    }
    
    
    // 내구성 시험 명령
    if (*pflg_REQUEST && DurabilityTest)
    {
        RxInstruction[0] = TestInstruction[TestNum][0];
        RxInstruction[1] = TestInstruction[TestNum][1];
        RxInstruction[2] = TestInstruction[TestNum][2];
        RxInstruction[3] = TestInstruction[TestNum++][3];
        CommandExecute();
        mcu_ready_clear();
        
        if (TestNum == MAX_TEST_NUM)
        {
            TestNum = 0;
            DurabilityTest--;
        }
    }
    
    if ((SC_STATE != INIT) && (SC_STATE != PRE_MANUAL) && (SC_STATE != FAULT))   // 초기화, 에러 상태가 아닐 경우
    {
/*        if(ST_MCTMF)
            MCU_DO.bit.T2EN = 1;
        else
            MCU_DO.bit.T2EN = 0;*/
        if (MCU_DI.bit.KEY_AUTO && !MCU_DI.bit.KEY_INSP)    // 자동
        {
            if (*pChk_ModemFlt)
            {
                if(*pflg_ETHERNET)
                {
                    if (!MCU_DI.bit.MX9)                 {FaultRaise(96, 1);}        //FLT96-1          //PNP타입(이더넷)
                }
                else
                {
                    if (!MCU_DI.bit.MD_ARM)                 {FaultRaise(96, 1);}        //FLT96-1 
                }
                // CJ제일제당 광모뎀 차단 신호 PNP 타입일경우  :    !MCU_DI.bit.MX9 //RHS180710
   //             if (!MCU_DI.bit.MX9)                 {FaultRaise(96, 1);}        //FLT96-1          //PNP타입(이더넷)
   //             if (!MCU_DI.bit.MD_ARM)                 {FaultRaise(96, 1);}        //FLT96-1 
            }
        } 
        
        if (*pChk_UpMTSENFlt == 1)       //RHS190828
        {
            if (!MCU_DI.bit.INCLFLT)                {FaultRaise(37, 1);}        //FLT37-1       기울기센서 에러
// RHS210407           if (!MCU_DI.bit.INCLREF)                {FaultRaise(37, 2);}        //FLT37-2       기울기센서 원점 설정 에러  
        }
        else if (*pChk_UpMTSENFlt == 2)       //RHS190828
        {
            if (!MCU_DI.bit.INCLFLT)                {FaultRaise(27, 1);}        //FLT27-1       거버너 에러
// RHS210407           if (!MCU_DI.bit.INCLREF)                {FaultRaise(37, 2);}        //FLT37-2       기울기센서 원점 설정 에러  
        }
    }
    
#ifdef  __USE_IAP
    if (*pflg_ETHERNET && flgStartEthComm)
    {
        UpdateIAP();
    }
#endif
}


void init_PosNum (void)
{
    int32_t    i;
    int32_t    tempLevNum;
    int32_t    tempBayNum;
    
    PosiNumMin[LIFT] = 1;
    if (*pflg_FkType & 0x1)      
    {        
        PosiNumMin[TRAV1] = 2;  // TWIN
        for (i = 1 ; i <= *pSTN_MAX ; i++)
        {
            if (POSI_MM[TRAV1][1] >= STN_INFO[i].TRAV_MM)
            {
                PosiNumMin[TRAV1] = 1;
                break;
            }
        }
    }
    else
        PosiNumMin[TRAV1] = 1;  // SINGLE
    
    // 승강 위치 확인
    if (POS_STATE[LIFT] <= ((POSI_MM[LIFT][PosiNumMin[LIFT]] + POSI_MM[LIFT][PosiNumMin[LIFT] + 1]) >> 1))
    {
        tempLevNum = PosiNumMin[LIFT];
    }
    else if (POS_STATE[LIFT] > ((POSI_MM[LIFT][*pPosiNumMax[LIFT]-1] + POSI_MM[LIFT][*pPosiNumMax[LIFT]]) >> 1))
    {
        tempLevNum = *pPosiNumMax[LIFT];
    }
    else    // LEV 2 ~ LEV (마지막 -1)
    {            
        for (i = PosiNumMin[LIFT] + 1; i < *pPosiNumMax[LIFT] ; i++)
        {
            if ((POS_STATE[LIFT] > ((POSI_MM[LIFT][i] + POSI_MM[LIFT][i-1]) >> 1))
                && (POS_STATE[LIFT] <= ((POSI_MM[LIFT][i+1] + POSI_MM[LIFT][i]) >> 1)))
            {
                tempLevNum = i ;
            }
        }
    }
    
    // 주행 위치 확인
    if (POS_STATE[TRAV1] <= ((POSI_MM[TRAV1][PosiNumMin[TRAV1]] + POSI_MM[TRAV1][PosiNumMin[TRAV1] + 1]) >> 1))
    {
        tempBayNum = PosiNumMin[TRAV1];
    }
    else if (POS_STATE[TRAV1] > ((POSI_MM[TRAV1][*pPosiNumMax[TRAV1]-1] + POSI_MM[TRAV1][*pPosiNumMax[TRAV1]]) >> 1))
    {
        tempBayNum = *pPosiNumMax[TRAV1];
    }
    else    // LEV 2 ~ LEV (마지막 -1)
    {            
        for (i = PosiNumMin[TRAV1] + 1 ; i < *pPosiNumMax[TRAV1] ; i++)
        {
            if ((POS_STATE[TRAV1] > ((POSI_MM[TRAV1][i] + POSI_MM[TRAV1][i-1]) >> 1))
                && (POS_STATE[TRAV1] <= ((POSI_MM[TRAV1][i+1] + POSI_MM[TRAV1][i]) >> 1)))
            {
                tempBayNum = i ;
            }
        }
    }
    
    // 승강, 주행  End/Home 위치의 MM 확인
    Lift_MaxMm = POSI_MM[LIFT][*pPosiNumMax[LIFT]];
    Lift_MinMm = POSI_MM[LIFT][PosiNumMin[LIFT]];
    Trav_MaxMm = POSI_MM[TRAV1][*pPosiNumMax[TRAV1]];
    Trav_MinMm = POSI_MM[TRAV1][PosiNumMin[TRAV1]];

    for (i = 1 ; i <= *pSTN_MAX ; i++)
    {
        if (Lift_MaxMm < STN_INFO[i].LIFT_MM)
        {
            if (POS_STATE[LIFT] > ((Lift_MaxMm + STN_INFO[i].LIFT_MM) >> 1))
            {
                tempLevNum = *pPosiNumMax[LIFT] + 1;
            }
            Lift_MaxMm = STN_INFO[i].LIFT_MM;
        }
        if (Lift_MinMm > STN_INFO[i].LIFT_MM)
        {
            if (POS_STATE[LIFT] <= ((Lift_MinMm + STN_INFO[i].LIFT_MM) >> 1))
            {
                tempLevNum = PosiNumMin[LIFT] - 1;
            }
            Lift_MinMm = STN_INFO[i].LIFT_MM;
        }
        if (Trav_MaxMm < STN_INFO[i].TRAV_MM)
        {
            if (POS_STATE[TRAV1] > ((Trav_MaxMm + STN_INFO[i].TRAV_MM) >> 1))
            {
                tempBayNum = *pPosiNumMax[TRAV1] + 1;
            }
            Trav_MaxMm = STN_INFO[i].TRAV_MM;
        }
        if (Trav_MinMm > STN_INFO[i].TRAV_MM)
        {
            if (POS_STATE[TRAV1] <= ((Trav_MinMm + STN_INFO[i].TRAV_MM) >> 1))
            {
                tempBayNum = PosiNumMin[TRAV1] - 1;
            }
            Trav_MinMm = STN_INFO[i].TRAV_MM;
        }
    }
    
    LevNum = tempLevNum;
    BayNum = tempBayNum;

    if ((*pSwLmt_HP[LIFT] != 0) && (Lift_MinMm < *pSwLmt_HP[LIFT]))     FaultRaise(93, 5);      // FLT93-5
    if ((*pSwLmt_OP[LIFT] != 0) && (Lift_MaxMm > *pSwLmt_OP[LIFT]))     FaultRaise(93, 6);      // FLT93-6
    if ((*pSwLmt_HP[TRAV1] != 0) && (Trav_MinMm < *pSwLmt_HP[TRAV1]))   FaultRaise(93, 7);      // FLT93-7
    if ((*pSwLmt_OP[TRAV1] != 0) && (Trav_MaxMm > *pSwLmt_OP[TRAV1]))   FaultRaise(93, 8);      // FLT93-8

    MENU_20X_List[ITEM_236].Value = (int32_t) Lift_MinMm + *pLift_DnPosMm;                                      // LT MIN MM
    //MENU_20X_List[ITEM_237].Value = (int32_t) Lift_MaxMm + *pLift_UpPosMm;                                      // LT MAX MM
    MENU_20X_List[ITEM_237].Value = (int32_t) Lift_MaxMm + *pLift_UpPosMm + *pLift_UpPosMm_VRT;
	MENU_20X_List[ITEM_238].Value = (int32_t) MENU_20X_List[ITEM_237].Value - MENU_20X_List[ITEM_236].Value;    // LT TOTAL MM
    MENU_25X_List[ITEM_286].Value = (int32_t) Trav_MinMm;                                                       // TR HOME MM
    MENU_25X_List[ITEM_287].Value = (int32_t) Trav_MaxMm;                                                       // TR END MM
    MENU_25X_List[ITEM_288].Value = (int32_t) (Trav_MaxMm - Trav_MinMm);                                        // TR TOTAL MM
    
    POS_CONTROL[LIFT] = Lift_MinMm + *pLift_DnPosMm;
    POS_CONTROL[TRAV1] = Trav_MinMm;
    
    flgInitPosNum = 1;
}


void UpdateStopPos (void)
{
    uint16_t    i, j = 0;
    uint16_t    temp = 0x0000;
    
    
    flg_LStn = 0;
	flg_Lstn2 = 0;
    flg_TStn = 0;
    flg_LRack = 0;
    flg_TRack = 0;
	flg_LRack_level = 0;
    flg_TStn_Stop = 0;  //RHS190809
    flg_LStn_Stop = 0;
    flg_Stn_Part = 0;   
    flg_LRack_Part = 0;
    if (flg_LDPos || flg_LUPos)
        PosiTolerance2[LIFT] = *pPosiTolerance[LIFT] + *pLtHysteresis/*PosiHysteresis[LIFT]*/;//RHS171007
    else
        PosiTolerance2[LIFT] = *pPosiTolerance[LIFT];
    
    if (flg_TPos)
        PosiTolerance2[TRAV1] = *pPosiTolerance[TRAV1] + *pTrHysteresis/*PosiHysteresis[TRAV1]*/;//RHS171007
    else
        PosiTolerance2[TRAV1] = *pPosiTolerance[TRAV1];
    
    for (i = 0;  i < *pSTN_MAX ; i++)
    {
        StnNum[i] = 0;
    }
    
    // 승강 정위치 확인
    if (((POSI_MM[LIFT][LevNum] + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
     && ((POSI_MM[LIFT][LevNum] + *pLift_UpPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
    {
        temp = 0x0004;
        flg_LRack = 1;
        flg_LRack_level = 1;
    }
    else if (((POSI_MM[LIFT][LevNum] + *pLift_DnPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
          && ((POSI_MM[LIFT][LevNum] + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
    {   
        temp = 0x0002;
        flg_LRack = 1;
        flg_LRack_level = 1;
    }
    if(*pLift_UpPosMm_VRT)
	{	
		// 승강 정위치 확인 - Variant TYPE
		if (((POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
		 && ((POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + *pLift_UpPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
		{
			temp = 0x0004;
			flg_LRack = 1;
			flg_LRack_level = 2;
		}
		else if (((POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + *pLift_DnPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
			  && ((POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
		{   
			temp = 0x0002;
			flg_LRack = 1;
			flg_LRack_level = 2;
		}
	}
	
    // 주행 정위치 확인 함수 
    if (((POSI_MM[TRAV1][BayNum] + PosiTolerance2[TRAV1]) >= POS_STATE[TRAV1])
     && ((POSI_MM[TRAV1][BayNum] - PosiTolerance2[TRAV1]) <= POS_STATE[TRAV1]))
    {
        temp |= 0x0001;
        flg_TRack = 1;
    }
	else if((Proc[ProcNum].STN != 0) && (Proc[ProcNum].FKNUM == FK2))
	{
		if (((POS_CONTROL[TRAV1] + PosiTolerance2[TRAV1]) >= POS_STATE[TRAV1])
		&& ((POS_CONTROL[TRAV1] - PosiTolerance2[TRAV1]) <= POS_STATE[TRAV1]))
		{
			temp |= 0x0001;
			flg_TRack = 1;
		}
	}	
	if (((POSI_MM[LIFT][LevNum] + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
          && ((POSI_MM[LIFT][LevNum] + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
    {   
        flg_LRack_Part = 1;
    }
	
    for (i = 1 ; i <= *pSTN_MAX ; i++)
    {
        if ((((STN_INFO[i].TRAV_MM + PosiTolerance2[TRAV1]) >= POS_STATE[TRAV1])
         && ((STN_INFO[i].TRAV_MM - PosiTolerance2[TRAV1]) <= POS_STATE[TRAV1]))
		||(((Proc[ProcNum].FKNUM == FK2) && (Proc[ProcNum].STN != 0)) && (((STN_INFO[i].TRAV_MM + *pFk1toFk2Mm + PosiTolerance2[TRAV1]) >= POS_STATE[TRAV1])
         && ((STN_INFO[i].TRAV_MM + *pFk1toFk2Mm - PosiTolerance2[TRAV1]) <= POS_STATE[TRAV1]))))
		
		
		
        {
            temp |= 0x0001;
            flg_TStn = 1;
        
            if (((STN_INFO[i].LIFT_MM + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
             && ((STN_INFO[i].LIFT_MM + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
            {
                StnNum[j++] = i;
				
                if (((STN_INFO[i].LIFT_MM + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
                 && ((STN_INFO[i].LIFT_MM + *pLift_UpPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
                {
                    temp |= 0x0004;
                    flg_LStn = 1;
										flg_Lstn2 = 2;
                }
                else if (((STN_INFO[i].LIFT_MM + *pLift_DnPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
                      && ((STN_INFO[i].LIFT_MM + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
                {
                    temp |= 0x0002;
                    flg_LStn = 1;
										flg_Lstn2 = 1;
                }
				
                //RHS200221
                if(((STN_INFO[i].LIFT_MM + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
                 && ((STN_INFO[i].LIFT_MM + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
                {
                    flg_Stn_Part = 1;
                }
            }
			if((*pLift_StnUpPosMm  !=0) && (*pLift_StnDnPosMm  !=0))
			{
				//스테이션 레벨을 변경하는 경우
				if (((STN_INFO[i].LIFT_MM + *pLift_StnUpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
				 && ((STN_INFO[i].LIFT_MM + *pLift_StnDnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
				{
					StnNum[j] = i;
					
					if (((STN_INFO[i].LIFT_MM + *pLift_StnUpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
					 && ((STN_INFO[i].LIFT_MM + *pLift_StnUpPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
					{
						temp |= 0x0004;
						flg_LStn = 1;
					}
					if (((STN_INFO[i].LIFT_MM + *pLift_StnDnPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
					 && ((STN_INFO[i].LIFT_MM + *pLift_StnDnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
					{
						temp |= 0x0002;
						flg_LStn = 1;
						flg_Lstn2 = 1;
					}
					//RHS200221
					if(((STN_INFO[i].LIFT_MM + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
					 && ((STN_INFO[i].LIFT_MM + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
					{
						flg_Stn_Part = 1;
					}
				}
			}
        }
    }
	j = 0;
	/////////////////////////////////////////////////////////////////////////////////
	if((Proc[ProcNum].FKNUM == FK2) && (Proc[ProcNum].STN != 0))
	{		
		for (i = 1 ; i <= *pSTN_MAX ; i++)
		{
			if (((STN_INFO[i].TRAV_MM + *pFk1toFk2Mm+ PosiTolerance2[TRAV1]) >= POS_STATE[TRAV1])
			 && ((STN_INFO[i].TRAV_MM + *pFk1toFk2Mm - PosiTolerance2[TRAV1]) <= POS_STATE[TRAV1]))
			{
				temp |= 0x0001;
				flg_TStn = 1;
			
				if (((STN_INFO[i].LIFT_MM + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
				 && ((STN_INFO[i].LIFT_MM + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
				{
					StnNum[j++] = i;
					
					if (((STN_INFO[i].LIFT_MM + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
					 && ((STN_INFO[i].LIFT_MM + *pLift_UpPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
					{
						temp |= 0x0004;
						flg_LStn = 1;
						flg_Lstn2 = 2;
					}
					else if (((STN_INFO[i].LIFT_MM + *pLift_DnPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
						  && ((STN_INFO[i].LIFT_MM + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
					{
						temp |= 0x0002;
						flg_LStn = 1;
						flg_Lstn2 = 1;
					}
					
					//RHS200221
					if(((STN_INFO[i].LIFT_MM + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
					 && ((STN_INFO[i].LIFT_MM + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
					{
						flg_Stn_Part = 1;
					}
				}
				if((*pLift_StnUpPosMm  !=0) && (*pLift_StnDnPosMm  !=0))
				{
					//스테이션 레벨을 변경하는 경우
					if (((STN_INFO[i].LIFT_MM + *pLift_StnUpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
					 && ((STN_INFO[i].LIFT_MM + *pLift_StnDnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
					{
						StnNum[j] = i;
						
						if (((STN_INFO[i].LIFT_MM + *pLift_StnUpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
						 && ((STN_INFO[i].LIFT_MM + *pLift_StnUpPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
						{
							temp |= 0x0004;
							flg_LStn = 1;
						}
						if (((STN_INFO[i].LIFT_MM + *pLift_StnDnPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
						 && ((STN_INFO[i].LIFT_MM + *pLift_StnDnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
						{
							temp |= 0x0002;
							flg_LStn = 1;
							flg_Lstn2 = 1;
						}
						//RHS200221
						if(((STN_INFO[i].LIFT_MM + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
						 && ((STN_INFO[i].LIFT_MM + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
						{
							flg_Stn_Part = 1;
						}
					}
				}
			}
		}
	}
	
	
	//////////////////////////////////////////////////////////////////////////////////
    
        //RHS190809
    if(!_INV_LIFT_MTTN_ && !_INV_TRAV1_MTTN_)
    {    
        for (i = 1 ; i <= *pSTN_MAX ; i++)
        {
            if (((STN_INFO[i].TRAV_MM + PosiTolerance2[TRAV1]) >= POS_STATE[TRAV1])
             && ((STN_INFO[i].TRAV_MM - PosiTolerance2[TRAV1]) <= POS_STATE[TRAV1]))
            {
  //              temp |= 0x0001;
                flg_TStn_Stop = 1;
                if (((STN_INFO[i].LIFT_MM + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
                 && ((STN_INFO[i].LIFT_MM + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
                {
  //                  StnNum[j++] = i;
                    flg_LStn_Stop = 1;
                    Stn_Pos_Num = i;
                }
            }
        }
    }
    
    if((!_INV_LIFT_MTTN_ && !_INV_TRAV1_MTTN_) && (!flg_TStn_Stop && !flg_LStn_Stop))  Stn_Pos_Num = 0;
    //
    
    flg_TPos = temp & 0x0001;
    flg_LDPos = (temp >> 1) & 0x0001;
    flg_LUPos = (temp >> 2) & 0x0001;
    
    if (*pCtrlType[LIFT] == 0)      // DOG TYPE
    {
        if ((ST_LSU && !ST_LSD) || (ST_SSU && !ST_SSD)) flg_LDPos = 1;
        else                                            flg_LDPos = 0;
        if ((ST_LSD && !ST_LSU) || (ST_SSD && !ST_SSU)) flg_LUPos = 1;
        else                                            flg_LUPos = 0;
        
        if ((ST_LSU && ! ST_LSD) || (ST_LSD && !ST_LSU))    flg_LRack = 1;
        else                                                flg_LRack = 0;

    }
    
    if (*pCtrlType[TRAV1] == 0)     // DOG TYPE
    {
        if (ST_TSF && ST_TSR)   flg_TPos = 1;
        else                    flg_TPos = 0;
    }
    
    if (ST_TSF && ST_TSR)   flg_TPos2 = 1;
    else                    flg_TPos2 = 0;
    if ((ST_LSU && !ST_LSD) || (ST_SSU && !ST_SSD)) flg_LDPos2 = 1;
    else                                            flg_LDPos2 = 0;
    if ((ST_LSD && !ST_LSU) || (ST_SSD && !ST_SSU)) flg_LUPos2 = 1;
    else                                            flg_LUPos2 = 0;

    if(flg_LStn && flg_TStn)//RHS181102
        TsData.STAT0.bit.STNP = 1;
    
    else    
        TsData.STAT0.bit.STNP = 0;
}   


void UpdatePosNum (void)
{
    if (LevNum == PosiNumMin[LIFT])
    {
        if (POS_STATE[LIFT] > ((POSI_MM[LIFT][LevNum] + POSI_MM[LIFT][LevNum+1]) >> 1))
        {
            LevNum++;
        }
        else if (Lift_MinMm != POSI_MM[LIFT][LevNum])
        {   
            if (POS_STATE[LIFT] <= ((Lift_MinMm + POSI_MM[LIFT][LevNum]) >> 1))
            {
                LevNum--;
            } 
        }
    }
    else if (LevNum == *pPosiNumMax[LIFT])
    {
        if (POS_STATE[LIFT] <= ((POSI_MM[LIFT][LevNum] + POSI_MM[LIFT][LevNum-1]) >> 1))
        {
            LevNum--;
        }
        else if (Lift_MaxMm != POSI_MM[LIFT][LevNum])
        {
            if (POS_STATE[LIFT] > ((Lift_MaxMm + POSI_MM[LIFT][LevNum]) >> 1))
            {
                LevNum++;
            }
        }
    }
    else if (LevNum < PosiNumMin[LIFT])
    {
        if (POS_STATE[LIFT] > ((Lift_MinMm + POSI_MM[LIFT][LevNum+1]) >> 1))
        {
            LevNum++;
        }        
    }
    else if (LevNum > *pPosiNumMax[LIFT])
    {
        if (POS_STATE[LIFT] <= ((Lift_MaxMm + POSI_MM[LIFT][LevNum-1]) >> 1))
        {
            LevNum--;
        }
    }
    else
    {
        if (POS_STATE[LIFT] > ((POSI_MM[LIFT][LevNum] + POSI_MM[LIFT][LevNum+1]) >> 1))
        {
            LevNum++;
        }
        else if (POS_STATE[LIFT] <= ((POSI_MM[LIFT][LevNum] + POSI_MM[LIFT][LevNum-1]) >> 1))
        {
            LevNum--;
        }
    }

    if (BayNum == PosiNumMin[TRAV1])
    {
        if (POS_STATE[TRAV1] > ((POSI_MM[TRAV1][BayNum] + POSI_MM[TRAV1][BayNum+1]) >> 1))
        {
            BayNum ++;
        }
        else if (Trav_MinMm != POSI_MM[TRAV1][BayNum])
        {   
            if (POS_STATE[TRAV1] <= ((Trav_MinMm + POSI_MM[TRAV1][BayNum]) >> 1))
            {
                BayNum--;
            } 
        }
    }
    else if (BayNum == *pPosiNumMax[TRAV1])
    {        
        if (POS_STATE[TRAV1] <= ((POSI_MM[TRAV1][BayNum] + POSI_MM[TRAV1][BayNum-1]) >> 1))
        {
            BayNum--;
        }
        else if (Trav_MaxMm != POSI_MM[TRAV1][BayNum])
        {
            if (POS_STATE[TRAV1] > ((Trav_MaxMm + POSI_MM[TRAV1][BayNum]) >> 1))
            {
                BayNum++;
            }
        }
    }
    else if (BayNum < PosiNumMin[TRAV1])
    {
        if (POS_STATE[TRAV1] > ((Trav_MinMm + POSI_MM[TRAV1][BayNum+1]) >> 1))
        {
            BayNum++;
        }        
    }
    else if (BayNum > *pPosiNumMax[TRAV1])
    {
        if (POS_STATE[TRAV1] <= ((Trav_MaxMm + POSI_MM[TRAV1][BayNum-1]) >> 1))
        {
            BayNum--;
        }
    }
    else
    {
        if (POS_STATE[TRAV1] > ((POSI_MM[TRAV1][BayNum] + POSI_MM[TRAV1][BayNum+1]) >> 1))
        {
            BayNum ++;
        }
        else if (POS_STATE[TRAV1] <= ((POSI_MM[TRAV1][BayNum] + POSI_MM[TRAV1][BayNum-1]) >> 1))
        {
            BayNum --;
        }
    }     
}


void UpdateBDI(void)
{
    uint16_t  temp;
    
    temp = (GPIOE->IDR & (BIT02_SET | BIT03_SET | BIT04_SET | BIT05_SET | BIT06_SET)) >> 2;
    temp |= ((GPIOI->IDR & BIT08_SET) >> 8) << 5;
    temp |= ((GPIOC->IDR & BIT13_SET) >> 13) << 6;
    temp |= ((GPIOI->IDR & (BIT10_SET | BIT11_SET)) >> 10) << 7;
    temp |= ((GPIOF->IDR & (BIT09_SET | BIT10_SET)) >> 9) << 9;
    temp |= ((GPIOC->IDR & (BIT02_SET | BIT03_SET)) >> 2) << 11;
    temp |= (GPIOB->IDR & (BIT00_SET | BIT01_SET)) <<13;
    temp |= ((GPIOF->IDR & BIT11_SET) >> 11) << 15;
    MCU_DI.all = ~temp;     
}


void UpdateBDO(void)
{
    if (!(MCU_DO.all & 0x0001))     GPIOH->ODR |= GPIO_Pin_8;    else    GPIOH->ODR &= ~GPIO_Pin_8;
    if (!(MCU_DO.all & 0x0002))     GPIOH->ODR |= GPIO_Pin_9;    else    GPIOH->ODR &= ~GPIO_Pin_9;
    if (!(MCU_DO.all & 0x0004))     GPIOH->ODR |= GPIO_Pin_11;   else    GPIOH->ODR &= ~GPIO_Pin_11;
    if (!(MCU_DO.all & 0x0008))     GPIOH->ODR |= GPIO_Pin_12;   else    GPIOH->ODR &= ~GPIO_Pin_12;
    if (!(MCU_DO.all & 0x0010))     GPIOB->ODR |= GPIO_Pin_14;   else    GPIOB->ODR &= ~GPIO_Pin_14;
    if (!(MCU_DO.all & 0x0020))     GPIOB->ODR |= GPIO_Pin_15;   else    GPIOB->ODR &= ~GPIO_Pin_15;
    if (!(MCU_DO.all & 0x0040))     GPIOC->ODR |= GPIO_Pin_8;    else    GPIOC->ODR &= ~GPIO_Pin_8;
    if (!(MCU_DO.all & 0x0080))     GPIOC->ODR |= GPIO_Pin_9;    else    GPIOC->ODR &= ~GPIO_Pin_9;
    if (!(MCU_DO.all & 0x0100))     GPIOA->ODR |= GPIO_Pin_8;    else    GPIOA->ODR &= ~GPIO_Pin_8;
    if (!(MCU_DO.all & 0x0200))     GPIOH->ODR |= GPIO_Pin_14;   else    GPIOH->ODR &= ~GPIO_Pin_14;
    if (!(MCU_DO.all & 0x0400))     GPIOH->ODR |= GPIO_Pin_15;   else    GPIOH->ODR &= ~GPIO_Pin_15;
    if (!(MCU_DO.all & 0x0800))     GPIOI->ODR |= GPIO_Pin_0;    else    GPIOI->ODR &= ~GPIO_Pin_0;
    if (!(MCU_DO.all & 0x1000))     GPIOI->ODR |= GPIO_Pin_4;    else    GPIOI->ODR &= ~GPIO_Pin_4;
    if (!(MCU_DO.all & 0x2000))     GPIOI->ODR |= GPIO_Pin_5;    else    GPIOI->ODR &= ~GPIO_Pin_5;
    if (!(MCU_DO.all & 0x4000))     GPIOI->ODR |= GPIO_Pin_6;    else    GPIOI->ODR &= ~GPIO_Pin_6;
    if (!(MCU_DO.all & 0x8000))     GPIOI->ODR |= GPIO_Pin_7;    else    GPIOI->ODR &= ~GPIO_Pin_7;     
}


void ForcedMode (uint16_t mode)  // 1: 강제모드, 0: 일반모드
{   
    switch (ForceModeStep)
    {
        case 0 :
            MCU_DO.bit.LIHB = 0;
            MCU_DO.bit.T1IHB = 0;
            MCU_DO.bit.T2IHB = 0;
						MCU_DO.bit.F1IHB = 0;
						MCU_DO.bit.F2IHB = 0;
            flg_InvParaChg = 1;
            ForceModeStep = 1;
            break;
        
        case 1 :
#ifdef  __USE_MDX       			// 파라미터 배열 플래그 ON 후 OFF 대기
            				
				ForceModeStep = 2;					
#else
            if (mode)   
            {
                ST_FORCED = 1;
                TsData.TsCmd.bit.FORCED = 1; 		//hsh171013
            }
            else
            {
                ST_FORCED = 0;
                TsData.TsCmd.bit.FORCED = 0; 		//hsh171013
            }
            ForceModeStep = 3;              
#endif            
            break;
				case 2 :
					if (mode)   
					{
						//if(!paraDef[0].flgParaReq && !paraDef[1].flgParaReq)
						{
							TsData.TsCmd.bit.FORCED = 1; 		//hsh180711
							ForceModeStep = 3;    
						}
					}
					else{
						//if(!paraDef[0].flgParaReq && !paraDef[1].flgParaReq)
						{
							TsData.TsCmd.bit.FORCED = 0; 		//hsh180711
							ForceModeStep = 3;    
						}
					}
					break;
        case 3 :
            MCU_DO.bit.LIHB = 1;
            MCU_DO.bit.T1IHB = 1;
            MCU_DO.bit.T2IHB = 1;
						MCU_DO.bit.F1IHB = 1;
						MCU_DO.bit.F2IHB = 1;
            flg_ForcedMode = mode;
            flg_InvParaChg = 0;
            ForceModeStep = 0;
            break;
    }
if (mode)
	{			
		_INT_LIFT_LMTOFF_ = 1;		//RHS221212
		_INT_TRAV1_LMTOFF_ = 1;
	}
	else
	{						
		_INT_LIFT_LMTOFF_ = 0;		//RHS221212
		_INT_TRAV1_LMTOFF_ = 0;
	}
	
    
}


void UpdateTsdata (void)
{
	int32_t tempHp[2] = {0,0};
		 
    if ((BayNum - *pBayNumOffset) >= 0)     TsData.BAY = BayNum - *pBayNumOffset;
    else                                    TsData.BAY = 0;
	//RHS200901
	if ((LevNum - *pLevNumOffset) >= 0)     TsData.LEV = LevNum - *pLevNumOffset;
    else           
//    TsData.BAY = BayNum;                    // 현재 BAY 값
//    TsData.LEV = LevNum;                    // 현재 LEV 값
    TsData.STAT1.bit.FK1GOX = ST_GOX1;
    TsData.STAT1.bit.FK1W = 0;
    TsData.STAT1.bit.FK2GOX = ST_GOX2;
    TsData.STAT1.bit.FK2W = 0;
    
    if (((FltCode >= 60) && (FltCode <=66)) || (FltCode == 82))     TsData.STAT1.bit.RecErr = 1;
    else                                                            TsData.STAT1.bit.RecErr = 0;
     
    if (*pCtrlType[LIFT])       // POS SEN TYPE [LIFT]
    {
        if (((Lift_MinMm + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT])
         && ((Lift_MinMm + *pLift_DnPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT]))
        {
            tempHp[LIFT] = 1;
        }
    }
    else                        // DOG TYPE [LIFT]
    {
        if (ST_LHP && ST_LDD && ST_LSU && !ST_LSD)
        {
            tempHp[LIFT] = 1;
        }
    }
    if (*pCtrlType[TRAV1])      // POS SEN TYPE [TRAV1]
    {
        if (((Trav_MinMm - PosiTolerance2[TRAV1]) <= POS_STATE[TRAV1])
         && ((Trav_MinMm + PosiTolerance2[TRAV1]) >= POS_STATE[TRAV1]))
        {
            tempHp[TRAV1] = 1;
        }
    }
    else                        // DOG TYPE [TRAV1]
    {
        if (ST_THP && ST_TDR && ST_TSF && ST_TSR)
        {
            tempHp[TRAV1] = 1;
        }    
    }
    
    if (tempHp[LIFT] && tempHp[TRAV1])
        TsData.STAT1.bit.HP = 1;
    else
        TsData.STAT1.bit.HP = 0;
	
    TsData.STAT0.bit.LIFTRACKLV = flg_LRack_level;       // 승강 하위치 LAMP
    TsData.STAT2.bit.TRC = flg_TPos;        // 주행 정위치 LAMP
    TsData.STAT2.bit.LSD = flg_LDPos;       // 승강 하위치 LAMP
    TsData.STAT2.bit.LSU = flg_LUPos;       // 승강 상위치 LAMP
    
#ifdef  __USE_STMC   
    if ((Fk1LPC == 0) && ST_FCL1 && ST_FCR1)    TsData.STAT2.bit.Fk1C = 1;      // 포크1 중앙 LAMP
    else if (Fk1LPC == FK1STRK_L_P)             TsData.STAT2.bit.Fk1L = 1;      // 포크1 좌 LAMP
    else if (Fk1LPC == -FK1STRK_R_P)            TsData.STAT2.bit.Fk1R = 1;      // 포크1 우 LAMP
    else
    {
        TsData.STAT2.bit.Fk1C = 0;
        TsData.STAT2.bit.Fk1L = 0;
        TsData.STAT2.bit.Fk1R = 0;
    }
    
    if ((Fk2LPC == 0) && ST_FCL2 && ST_FCR2)    TsData.STAT2.bit.Fk2C = 1;      // 포크2 중앙 LAMP
    else if (Fk2LPC == FK2STRK_L_P)             TsData.STAT2.bit.Fk2L = 1;      // 포크2 좌 LAMP
    else if (Fk2LPC == -FK2STRK_R_P)            TsData.STAT2.bit.Fk2R = 1;      // 포크2 우 LAMP
    else
    {
        TsData.STAT2.bit.Fk2C = 0;
        TsData.STAT2.bit.Fk2L = 0;
        TsData.STAT2.bit.Fk2R = 0;
    }
#else
    if (ST_FCL1 && ST_FCR1)             TsData.STAT2.bit.Fk1C = 1;      // 포크1 중앙 LAMP
    else                                TsData.STAT2.bit.Fk1C = 0;
    
		
    TsData.STAT2.bit.Fk1L = ST_FEL1;      // 포크1 좌 LAMP
    TsData.STAT1.bit.FK1L = ST_FEL1;
    TsData.STAT0.bit.FH1L = ST_FHL1;			//hsh171016
		
    TsData.STAT2.bit.Fk1R = ST_FER1;      // 포크1 우 LAMP
    TsData.STAT1.bit.FK1R = ST_FER1;
    TsData.STAT0.bit.FH1R = ST_FHR1;			//hsh171016
		
    if (ST_FCL2 && ST_FCR2)             TsData.STAT2.bit.Fk2C = 1;      // 포크2 중앙 LAMP
    else                                TsData.STAT2.bit.Fk2C = 0;
    
    TsData.STAT2.bit.Fk2L = ST_FEL2;      // 포크2 좌 LAMP
    TsData.STAT1.bit.FK2L = ST_FEL2;
    TsData.STAT0.bit.FH2L = ST_FHL2;			//hsh171016
		
    TsData.STAT2.bit.Fk2R = ST_FER2;      // 포크2 우 LAMP
    TsData.STAT1.bit.FK2R = ST_FER2;
    TsData.STAT0.bit.FH2R = ST_FHR2;			//hsh171016
#endif

#ifdef	__USE_MDX


// MDX용 추가

#else
    if ((HIMC[TRAV1].CONTROL1.bit.MT_SEL == 2) && (HIMC[TRAV1].STATE3.bit.RUN))     TsData.STAT2.bit.F1RUN = 1;
    else                                                                            TsData.STAT2.bit.F1RUN = 0;
    
    if ((HIMC[LIFT].CONTROL1.bit.MT_SEL == 2) && (HIMC[LIFT].STATE3.bit.RUN))       TsData.STAT2.bit.F2RUN = 1;
    else                                                                            TsData.STAT2.bit.F2RUN = 0;
    
    if ((HIMC[LIFT].CONTROL1.bit.MT_SEL == 1) && (HIMC[LIFT].STATE3.bit.RUN))       TsData.STAT2.bit.LtRUN = 1;
    else                                                                            TsData.STAT2.bit.LtRUN = 0;
    
    if ((HIMC[TRAV1].CONTROL1.bit.MT_SEL == 1) && (HIMC[TRAV1].STATE3.bit.RUN))     TsData.STAT2.bit.TrRUN = 1;
    else                                                                            TsData.STAT2.bit.TrRUN = 0;	
#endif

    if (flg_FAULT)
    {
        TsData.STAT3.bit.SCErr = 1;
        TsData.STAT3.bit.SCOnLine = 0;
        TsData.STAT3.bit.SCSauto = 0;
    }
    else
    {
        TsData.STAT3.bit.SCErr = 0;
        
        if (MCU_DI.bit.KEY_INSP)
        {
            TsData.STAT3.bit.SCOnLine = 0;
            TsData.STAT3.bit.SCSauto = 0;          
        }
        else if (MCU_DI.bit.KEY_AUTO)
        {
            if (RHS1.bit.ManuSel)
            {
                TsData.STAT3.bit.SCManu = 1;
                TsData.STAT3.bit.SCOnLine = 0;
                TsData.STAT3.bit.SCSauto = 0;          
            }
            else if ((RHS1.bit.OnLineSel) && (SC_STATE == ONLINE))// (RHS1.bit.SautoSel))
            {
                TsData.STAT3.bit.SCManu = 0;
                TsData.STAT3.bit.SCOnLine = 1;
                TsData.STAT3.bit.SCSauto = 0;                        
            }
            else if ((RHS1.bit.SautoSel) && (SC_STATE == ONLINE))
            {
                TsData.STAT3.bit.SCManu = 0;
                TsData.STAT3.bit.SCOnLine = 0;
                TsData.STAT3.bit.SCSauto = 1;    
            }
            else
            {
                TsData.STAT3.bit.SCManu = 0;
                TsData.STAT3.bit.SCOnLine = 0;
                TsData.STAT3.bit.SCSauto = 0;   
            }
        }
    }
    
    TsData.STAT3.bit.Forced_mode = flg_ForcedMode;
 
    
 
    

    
    TsData.STAT2.bit.TRCHKHOME = HpChk[TRAV1];
    TsData.STAT2.bit.LTCHKHOME = HpChk[LIFT];
    TsData.STAT2.bit.FKCHKHOME = HpChkFk;
    
    // 센서상태 LAMP 
    TsData.IOSTAT1.bit.GOX1 = ST_GOX1;
    TsData.IOSTAT1.bit.GOX2 = ST_GOX2;	
		//RHS200815	//RHS200904
	TsData.IOSTAT1.bit.GOXM1 = ST_GOXM1;
    TsData.IOSTAT1.bit.GOXH1 = ST_GOXH1;
    TsData.IOSTAT1.bit.GDHFL1 = ST_GDHFL1;
    TsData.IOSTAT1.bit.GDHFR1 = ST_GDHFR1;
    TsData.IOSTAT1.bit.GDHRL1 = ST_GDHRL1;
    TsData.IOSTAT1.bit.GDHRR1 = ST_GDHRR1;
    TsData.IOSTAT1.bit.LSU = ST_LSU;
    TsData.IOSTAT1.bit.LSD = ST_LSD;
    TsData.IOSTAT1.bit.SSU = ST_SSU;
    TsData.IOSTAT1.bit.SSD = ST_SSD;

#ifdef  __USE_MDX    
    TsData.IOSTAT1.bit.LST = MCU_DI.bit.LST;
    TsData.IOSTAT1.bit.TST = MCU_DI.bit.TST;
#else
    TsData.IOSTAT1.bit.LST = HIMC[LIFT].STATE3.bit.LMT_SW;
    TsData.IOSTAT1.bit.TST = HIMC[TRAV1].STATE3.bit.LMT_SW;
#endif    
    
    TsData.IOSTAT2.bit.TDF = ST_TDF;
    TsData.IOSTAT2.bit.TDR = ST_TDR;
    TsData.IOSTAT2.bit.LDU = ST_LDU;
    TsData.IOSTAT2.bit.LDD = ST_LDD;
    TsData.IOSTAT2.bit.TSF = ST_TSF;
    TsData.IOSTAT2.bit.TSR = ST_TSR;
    TsData.IOSTAT2.bit.THP1 = ST_THP;
    TsData.IOSTAT2.bit.LHP = ST_LHP;
    
    TsData.IOSTAT3.bit.DSTL1 = ST_DSTL1;
    TsData.IOSTAT3.bit.DSTR1 = ST_DSTR1;
    TsData.IOSTAT3.bit.DSTL2 = ST_DSTL2;
    TsData.IOSTAT3.bit.DSTR2 = ST_DSTR2;
    TsData.IOSTAT3.bit.FOKL1 = ST_FOKL1;
	TsData.IOSTAT3.bit.FOKR1 = ST_FOKR1;
    
    // 231116 ksh GDHHL GDHHR 추가
    TsData.IOSTAT3.bit.GDHL1 = ST_GDHL1;
    TsData.IOSTAT3.bit.GDHR1 = ST_GDHR1;
	
    TsData.STAT0.bit.GOXH1 = ST_GOXH1;
    
    TsData.IOSTAT4.bit.RTF1 = ST_RTF1;
    TsData.IOSTAT4.bit.RTR1 = ST_RTR1;
    
    TsData.IOSTAT4.bit.FEL1 = ST_FEL1;
    TsData.IOSTAT4.bit.FER1 = ST_FER1;
    TsData.IOSTAT4.bit.FCL1 = ST_FCL1;
    TsData.IOSTAT4.bit.FCR1 = ST_FCR1;
    TsData.IOSTAT4.bit.FEL2 = ST_FEL2;
    TsData.IOSTAT4.bit.FER2 = ST_FER2;
    TsData.IOSTAT4.bit.FCL2 = ST_FCL2;
    TsData.IOSTAT4.bit.FCR2 = ST_FCR2;
 
    TsData.IOSTAT5.bit.GWL2 = ST_GWL2;
    TsData.IOSTAT5.bit.GWR2 = ST_GWR2;
    
//RHS191231
    TsData.IOSTAT5.bit.FHL1 = ST_FHL1;
    TsData.IOSTAT5.bit.FHR1 = ST_FHR1;
    TsData.IOSTAT5.bit.FHL2 = ST_FHL2;
    TsData.IOSTAT5.bit.FHR2 = ST_FHR2;    
    TsData.IOSTAT5.bit.DSTL1e = ST_DSTL1e;
    TsData.IOSTAT5.bit.DSTR1e = ST_DSTR1e;   
    TsData.IOSTAT5.bit.ODSTL1 = ST_ODSTL1;	//RHS200904
	TsData.IOSTAT5.bit.ODSTR1 = ST_ODSTR1;
	
    TsData.IOSTAT6.bit.LAMP_RED = MCU_DO.bit.LP_RED;
    TsData.IOSTAT6.bit.LAMP_YELLOW = MCU_DO.bit.LP_YEL;
    TsData.IOSTAT6.bit.LAMP_GREEN = MCU_DO.bit.LP_GRN;
    TsData.IOSTAT6.bit.LAMP_BZ = MCU_DO.bit.LP_BZ;

    TsData.IOSTAT6.bit.GWL1 = ST_GWL1;
    TsData.IOSTAT6.bit.GWR1 = ST_GWR1;
    TsData.IOSTAT6.bit.DSTLR1 = ST_DSTLR1;	//RHS200904
	TsData.IOSTAT6.bit.DSTRR1 = ST_DSTRR1;

	//~RHS230406 추가
	TsData.STAT8BIT.bit.CVOK1 = ST_CVOK1;
	TsData.STAT8BIT.bit.CVOK2 = ST_CVOK2;
	TsData.STAT8BIT.bit.CVOK3 = ST_CVOK3;
	TsData.STAT8BIT.bit.CVOK4 = ST_CVOK4;
	TsData.STAT8BIT.bit.CVOK5 = ST_CVOK5;
	TsData.STAT8BIT.bit.CVOK6 = ST_CVOK6;
	TsData.STAT8BIT.bit.CVOK7 = ST_CVOK7;
	TsData.STAT8BIT.bit.CVOK8 = ST_CVOK8;

	TsData.STAT8BIT.bit.CVNO1 = ST_CVNO1;
	TsData.STAT8BIT.bit.CVNO2 = ST_CVNO2;
	TsData.STAT8BIT.bit.CVNO3 = ST_CVNO3;
	TsData.STAT8BIT.bit.CVNO4 = ST_CVNO4;
	TsData.STAT8BIT.bit.CVNO5 = ST_CVNO5;
	TsData.STAT8BIT.bit.CVNO6 = ST_CVNO6;
	TsData.STAT8BIT.bit.CVNO7 = ST_CVNO7;
	TsData.STAT8BIT.bit.CVNO8 = ST_CVNO8;

//RHS191231
    TsData.IOSTAT7.bit.SEN_CVOK1L = CVOK[0];
    TsData.IOSTAT7.bit.SEN_CVOK1R = CVOK[1];
    TsData.IOSTAT7.bit.SEN_CVOK2L = CVOK[2];
    TsData.IOSTAT7.bit.SEN_CVOK2R = CVOK[3];
    
    TsData.IOSTAT7.bit.SEN_CVOK3L = CVOK[4];
    TsData.IOSTAT7.bit.SEN_CVOK3R = CVOK[5];
    TsData.IOSTAT7.bit.SEN_CVOK4L = CVOK[6];
    TsData.IOSTAT7.bit.SEN_CVOK4R = CVOK[7];    

    TsData.IOSTAT7.bit.SEN_CVNO1L = CVNO[0];
    TsData.IOSTAT7.bit.SEN_CVNO1R = CVNO[1];
    TsData.IOSTAT7.bit.SEN_CVNO2L = CVNO[2];
    TsData.IOSTAT7.bit.SEN_CVNO2R = CVNO[3];
    
    TsData.IOSTAT7.bit.SEN_CVNO3L = CVNO[4];
    TsData.IOSTAT7.bit.SEN_CVNO3R = CVNO[5];
    TsData.IOSTAT7.bit.SEN_CVNO4L = CVNO[6];
    TsData.IOSTAT7.bit.SEN_CVNO4R = CVNO[7];    

    //RHS191231
    TsData.IOSTAT8.bit.FML1 = ST_FML1;
    TsData.IOSTAT8.bit.FMR1 = ST_FMR1;
    TsData.IOSTAT8.bit.FML2 = ST_FML2;
    TsData.IOSTAT8.bit.FMR2 = ST_FMR1;    

    TsData.IOSTAT8.bit.DSTLR1 = ST_DSTLR1;
    TsData.IOSTAT8.bit.DSTRR1 = ST_DSTRR1;
    TsData.IOSTAT8.bit.ODSTL1 = ST_ODSTL1;
    TsData.IOSTAT8.bit.ODSTR1 = ST_ODSTR1;    

    TsData.IOSTAT8.bit.DSTLR2 = ST_DSTLR2;
    TsData.IOSTAT8.bit.DSTRR2 = ST_DSTRR2;
    TsData.IOSTAT8.bit.ODSTL2 = ST_ODSTL2;
    TsData.IOSTAT8.bit.ODSTR2 = ST_ODSTR2;    
	//RHS210510
	TsData.IOSTAT8.bit.FORK1L = (ST_GWL1 || ST_FOKL1);
	TsData.IOSTAT8.bit.FORK1R = (ST_GWR1 || ST_FOKR1);
    
    //ksh 231117
	TsData.IOSTAT8.bit.FORK2L = (ST_GWL2 || ST_FOKL2);
	TsData.IOSTAT8.bit.FORK2R = (ST_GWR2 || ST_FOKR2);
    
    TsData.STAT1.bit.Error = flg_FAULT;
    TsData.ERRCODE = FltCode;

    TsData.STAT1.bit.Request = *pflg_REQUEST;
    
    // 명령표시 업데이트
    TsData.FR_FK1STN = 0;   TsData.FR_FK1ROW = 0;   TsData.FR_FK1BAY1 = 0;  TsData.FR_FK1LEV = 0;
    TsData.TO_FK1STN = 0;   TsData.TO_FK1ROW = 0;   TsData.TO_FK1BAY1 = 0;  TsData.TO_FK1LEV = 0;
    TsData.FR_FK2STN = 0;   TsData.FR_FK2ROW = 0;   TsData.FR_FK2BAY1 = 0;  TsData.FR_FK2LEV = 0;
    TsData.TO_FK2STN = 0;   TsData.TO_FK2ROW = 0;   TsData.TO_FK2BAY1 = 0;  TsData.TO_FK2LEV = 0;
    TsData.STAT1.bit.FK1W = 0;
    TsData.STAT1.bit.FK2W = 0;
    
    for (uint16_t i = 0; i < 4; i++)
    {
        if ((RxInstruction[i].FKNUM == FK1) && ((RxInstruction[i].LOAD == 1) || (RxInstruction[i].LOAD == 0)))
        {
            TsData.FR_FK1STN = RxInstruction[i].STN;
            TsData.FR_FK1ROW = RxInstruction[i].ROW;
            TsData.FR_FK1BAY1 = RxInstruction[i].BAY;
            TsData.FR_FK1LEV = RxInstruction[i].LEV;
            TsData.STAT1.bit.FK1W = 1;		
        }
        else if ((RxInstruction[i].FKNUM == FK1) && (RxInstruction[i].LOAD == 2))
        {
            TsData.TO_FK1STN = RxInstruction[i].STN;
            TsData.TO_FK1ROW = RxInstruction[i].ROW;
            TsData.TO_FK1BAY1 = RxInstruction[i].BAY;
            TsData.TO_FK1LEV = RxInstruction[i].LEV;
            TsData.STAT1.bit.FK1W = 1;
        }
        else if ((RxInstruction[i].FKNUM == FK2) && ((RxInstruction[i].LOAD == 1) || (RxInstruction[i].LOAD == 0)))
        {
            TsData.FR_FK2STN = RxInstruction[i].STN;
            TsData.FR_FK2ROW = RxInstruction[i].ROW;
            TsData.FR_FK2BAY1 = RxInstruction[i].BAY;
            TsData.FR_FK2LEV = RxInstruction[i].LEV;
            TsData.STAT1.bit.FK2W = 1;
        }
        else if ((RxInstruction[i].FKNUM == FK2) && (RxInstruction[i].LOAD == 2))
        {
            TsData.TO_FK2STN = RxInstruction[i].STN;
            TsData.TO_FK2ROW = RxInstruction[i].ROW;
            TsData.TO_FK2BAY1 = RxInstruction[i].BAY;
            TsData.TO_FK2LEV = RxInstruction[i].LEV;
            TsData.STAT1.bit.FK2W = 1;
        }
    }

    // MCU 시스템 시간 업데이트
    RTC_TimeTypeDef TsTime;
    RTC_DateTypeDef TsDate;
    
    RTC_GetTime(RTC_Format_BIN, &TsTime);
    RTC_GetDate(RTC_Format_BIN, &TsDate);
    
    TsData.MCU_YEAR_MON = (((uint16_t)TsDate.RTC_Year) << 8) + (TsDate.RTC_Month & 0xFF);
    TsData.MCU_DAY_HOUR = (((uint16_t)TsDate.RTC_Date) << 8) + (TsTime.RTC_Hours & 0xFF);
    TsData.MCU_MIN_SEC = (((uint16_t)TsTime.RTC_Minutes) << 8) + (TsTime.RTC_Seconds & 0xFF);
    
    // 현재에러 업데이트
    TsData.ERR_CODE = FltCode;
    TsData.ERR_SCODE = FltSubCode;
    if(TsData.ERR_SCODE > 100) TsData.ERR_SCODE = TsData.ERR_SCODE / 100;	//앞의 2자리까지만 표시되도록. 인버터 메인 에러코드만 자세한것은 HHT를 확인토록
    // 에러내역 업데이트
    for (uint16_t i = 0; i < 10; i++)
    {
        TsData.ERRHISTORY[i].data[0] = FaultState[i+1][0];      // FltCode
        if(FaultState[i+1][1] > 99)		//hsh171017
			TsData.ERRHISTORY[i].data[1] = FaultState[i+1][1] - 100;      // SubCode
		else
			TsData.ERRHISTORY[i].data[1] = FaultState[i+1][1];      // SubCode
		TsData.ERRHISTORY[i].data[4] = (FaultState[i+1][2] >> 8) & 0xFFFF;   //년, 월
        TsData.ERRHISTORY[i].data[3] = ((FaultState[i+1][2] & 0xFF) << 8) + ((FaultState[i+1][3] >> 16) & 0xFF);   // 일, 시
        TsData.ERRHISTORY[i].data[2] = FaultState[i+1][3] & 0xFFFF;          //분, 초
    }
	if(flg_FAULT)
	{
		ERROR_MAIN = FltCode / 16;
		ERROR_SUB = FltCode % 16;
	}
	else
	{
		ERROR_MAIN = 0;
		ERROR_SUB = 0;
		TsData.ERRSTAT1.all = 0;
		TsData.ERRSTAT2.all = 0;
		TsData.ERRSTAT3.all = 0;
		TsData.ERRSTAT4.all = 0;
		TsData.ERRSTAT5.all = 0;
		TsData.ERRSTAT6.all = 0;
		TsData.ERRSTAT7.all = 0;
/*		
		TsData.ERRHISTORY[8].data[0] = 0;
		TsData.ERRHISTORY[8].data[1] = 0;
		TsData.ERRHISTORY[8].data[2] = 0;
		TsData.ERRHISTORY[8].data[3] = 0;
		TsData.ERRHISTORY[8].data[4] = 0;
		TsData.ERRHISTORY[9].data[0] = 0;
		TsData.ERRHISTORY[9].data[2] = 0;
*/		
	}
	switch(ERROR_MAIN)
	{
		case 0 :
			TsData.ERRSTAT1.all = (1 << ERROR_SUB);
			TsData.ERRSTAT1.all &= 0xFFFE;
			break;
		case 1 :
			TsData.ERRSTAT2.all = (1 << ERROR_SUB);
			break;
		case 2 :
			TsData.ERRSTAT3.all = (1 << ERROR_SUB);
			break;
		case 3 :
			TsData.ERRSTAT4.all = (1 << ERROR_SUB);
			break;
		case 4 :
			TsData.ERRSTAT5.all = (1 << ERROR_SUB);
			break;
		case 5 :
			TsData.ERRSTAT6.all = (1 << ERROR_SUB);
			break;
		case 6 :
			TsData.ERRSTAT7.all = (1 << ERROR_SUB);
			break;
	}
}


void UpdateSpdset (void)
{
    float fDecMM[2][4];
    
    

#ifdef  __USE_MDX    

    fRpmMpm[LIFT] = (float)(*pRpmMpm[LIFT]) * 0.001f;
    fRpmMpm[TRAV1] = (float)(*pRpmMpm[TRAV1]) * 0.001f;
    fMpm3000[LIFT] = 3000.f / fRpmMpm[LIFT];
    fMpm3000[TRAV1] = 3000.f / fRpmMpm[TRAV1];
    
    // 승강 자동 화물無 속도, 가감속도 세팅
    SpdSet[LIFT][SS_AT_H].CODE = SS_AT_H;
    SpdSet[LIFT][SS_AT_H].SPEED = MENU_20X_List[ITEM_200].Value;                                                    //[mpm]
    SpdSet[LIFT][SS_AT_H].fACC = (float)MENU_20X_List[ITEM_201].Value / 100.f;                                      //[m/s2]
    SpdSet[LIFT][SS_AT_H].fDEC = (float)MENU_20X_List[ITEM_202].Value / 100.f;                                      //[m/s2]
    SpdSet[LIFT][SS_AT_H].ACC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_AT_H].fACC * 1000.f);      //[msec]
    SpdSet[LIFT][SS_AT_H].DEC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_AT_H].fDEC * 1000.f);      //[msec]
    SpdSet[LIFT][SS_AT_H].fJT = (float)MENU_20X_List[ITEM_203].Value / 100.f;
    
    // 승강 자동 화물有 속도, 가감속도 세팅
    SpdSet[LIFT][SS_AT_M].CODE = SS_AT_M;
    SpdSet[LIFT][SS_AT_M].SPEED = MENU_20X_List[ITEM_205].Value;                                                    //[mpm]
    SpdSet[LIFT][SS_AT_M].fACC = (float)MENU_20X_List[ITEM_206].Value / 100.f;                                      //[m/s2]
    SpdSet[LIFT][SS_AT_M].fDEC = (float)MENU_20X_List[ITEM_207].Value / 100.f;                                      //[m/s2]
    SpdSet[LIFT][SS_AT_M].ACC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_AT_M].fACC * 1000.f);      //[msec]
    SpdSet[LIFT][SS_AT_M].DEC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_AT_M].fDEC * 1000.f);      //[msec]
    SpdSet[LIFT][SS_AT_M].fJT = (float)MENU_20X_List[ITEM_203].Value / 100.f;
    
    // 승강 수동 중속, 가감속도 세팅
    SpdSet[LIFT][SS_MA_M].CODE = SS_MA_M;
    SpdSet[LIFT][SS_MA_M].SPEED = MENU_20X_List[ITEM_210].Value;                                          //[mpm]
    SpdSet[LIFT][SS_MA_M].fACC = (float)MENU_20X_List[ITEM_211].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_MA_M].fDEC = (float)MENU_20X_List[ITEM_212].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_MA_M].ACC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_MA_M].fACC * 1000.f);
    SpdSet[LIFT][SS_MA_M].DEC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_MA_M].fDEC * 1000.f);
    
    // 승강 수동 중속, 가감속도 세팅
    SpdSet[LIFT][SS_MA_L].CODE = SS_MA_L;
    SpdSet[LIFT][SS_MA_L].SPEED = MENU_20X_List[ITEM_215].Value;                                          //[mpm]
    SpdSet[LIFT][SS_MA_L].fACC = (float)MENU_20X_List[ITEM_216].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_MA_L].fDEC = (float)MENU_20X_List[ITEM_217].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_MA_L].ACC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_MA_L].fACC * 1000.f);
    SpdSet[LIFT][SS_MA_L].DEC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_MA_L].fDEC * 1000.f);
    
    // 승강 수동 강제모드
    SpdSet[LIFT][SS_FCD].CODE = SS_FCD;
    SpdSet[LIFT][SS_FCD].SPEED = MENU_20X_List[ITEM_220].Value;                                          //[mpm]
    SpdSet[LIFT][SS_FCD].fACC = (float)MENU_20X_List[ITEM_221].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_FCD].fDEC = (float)MENU_20X_List[ITEM_222].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_FCD].ACC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_FCD].fACC * 1000.f);
    SpdSet[LIFT][SS_FCD].DEC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_FCD].fDEC * 1000.f);
    
    // 승강 원점확인1
    SpdSet[LIFT][SS_HOME1].CODE = SS_HOME1;
    SpdSet[LIFT][SS_HOME1].SPEED = MENU_20X_List[ITEM_225].Value;                                          //[mpm]
    SpdSet[LIFT][SS_HOME1].fACC = (float)MENU_20X_List[ITEM_227].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_HOME1].fDEC = (float)MENU_20X_List[ITEM_228].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_HOME1].ACC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_HOME1].fACC * 1000.f);
    SpdSet[LIFT][SS_HOME1].DEC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_HOME1].fDEC * 1000.f);
    
    // 승강 원점확인2
    SpdSet[LIFT][SS_HOME2].CODE = SS_HOME2;
    SpdSet[LIFT][SS_HOME2].SPEED = MENU_20X_List[ITEM_226].Value;                                          //[mpm]
    SpdSet[LIFT][SS_HOME2].fACC = (float)MENU_20X_List[ITEM_227].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_HOME2].fDEC = (float)MENU_20X_List[ITEM_229].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_HOME2].ACC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_HOME2].fACC * 1000.f);
    SpdSet[LIFT][SS_HOME2].DEC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_HOME2].fDEC * 1000.f);
    
    // 승강 비상정지
    SpdSet[LIFT][SS_EMG].CODE = SS_EMG;
    SpdSet[LIFT][SS_EMG].fDEC = (float)MENU_20X_List[ITEM_230].Value / 100.f;   
    SpdSet[LIFT][SS_EMG].DEC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_EMG].fDEC * 1000.f);
    
    // 승강 CREEP
    SpdSet[LIFT][SS_CREEP].CODE = SS_CREEP;
    SpdSet[LIFT][SS_CREEP].SPEED = MENU_20X_List[ITEM_244].Value;                                          //[mpm]
    SpdSet[LIFT][SS_CREEP].fACC = (float)MENU_20X_List[ITEM_245].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_CREEP].fDEC = (float)MENU_20X_List[ITEM_245].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_CREEP].ACC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_CREEP].fACC * 1000.f);
    SpdSet[LIFT][SS_CREEP].DEC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_CREEP].fDEC * 1000.f);
    
    // 승강 HOME1-HOME2
    SpdSet[LIFT][SS_HOME12].CODE = SS_HOME12;
    SpdSet[LIFT][SS_HOME12].SPEED = MENU_20X_List[ITEM_226].Value;                                          //[mpm]
    SpdSet[LIFT][SS_HOME12].fACC = (float)MENU_20X_List[ITEM_227].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_HOME12].fDEC = (float)MENU_20X_List[ITEM_228].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_HOME12].ACC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_HOME12].fACC * 1000.f);
    SpdSet[LIFT][SS_HOME12].DEC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_HOME12].fDEC * 1000.f);
    
    // 승강 HOME2-CREEP
    SpdSet[LIFT][SS_HOME2C].CODE = SS_HOME2C;
    SpdSet[LIFT][SS_HOME2C].SPEED = MENU_20X_List[ITEM_244].Value;                                          //[mpm]
    SpdSet[LIFT][SS_HOME2C].fACC = (float)MENU_20X_List[ITEM_227].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_HOME2C].fDEC = (float)MENU_20X_List[ITEM_229].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_HOME2C].ACC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_HOME2C].fACC * 1000.f);
    SpdSet[LIFT][SS_HOME2C].DEC_MSEC = (uint32_t)(fMpm3000[LIFT] / 60.f / SpdSet[LIFT][SS_HOME2C].fDEC * 1000.f);
    
    // 승강 감속거리 계산
    fDecMM[LIFT][AT_H] = ((float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f) * (((float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f) / SpdSet[LIFT][SS_AT_H].fDEC + SpdSet[LIFT][SS_AT_H].fJT) * 0.5f;
    fDecMM[LIFT][AT_M] = ((float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f) * (((float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f) / SpdSet[LIFT][SS_AT_M].fDEC + SpdSet[LIFT][SS_AT_M].fJT) * 0.5f;
    fDecMM[LIFT][EMG_H] = ((float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f) * (((float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f) / SpdSet[LIFT][SS_EMG].fDEC) * 0.5f;
    fDecMM[LIFT][EMG_M] = ((float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f) * (((float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f) / SpdSet[LIFT][SS_EMG].fDEC) * 0.5f;
    
    // 승강 감속거리 HHT 표시
    MENU_20X_List[ITEM_239].Value = (int32_t)(fDecMM[LIFT][AT_H] * 1000.f + 0.5f);               // mm
    MENU_20X_List[ITEM_240].Value = (int32_t)(fDecMM[LIFT][EMG_H]* 1000.f + 0.5f);               // mm
    MENU_20X_List[ITEM_241].Value = (int32_t)(fDecMM[LIFT][AT_M] * 1000.f + 0.5f);               // mm
    MENU_20X_List[ITEM_242].Value = (int32_t)(fDecMM[LIFT][EMG_M] * 1000.f + 0.5f);               // mm
    
    // 주행 자동 화물無 속도, 가감속도 세팅
    SpdSet[TRAV1][SS_AT_H].CODE = SS_AT_H;
    SpdSet[TRAV1][SS_AT_H].SPEED = MENU_25X_List[ITEM_250].Value;                                         //[mpm]
    SpdSet[TRAV1][SS_AT_H].fACC = (float)MENU_25X_List[ITEM_251].Value / 100.f;                           //[m/s2]
    SpdSet[TRAV1][SS_AT_H].fDEC = (float)MENU_25X_List[ITEM_252].Value / 100.f;                           //[m/s2]
    SpdSet[TRAV1][SS_AT_H].ACC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_AT_H].fACC * 1000.f);
    SpdSet[TRAV1][SS_AT_H].DEC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_AT_H].fDEC * 1000.f);    
    SpdSet[TRAV1][SS_AT_H].fJT = (float)MENU_25X_List[ITEM_253].Value / 100.f;

    // 주행 자동 화물有 속도, 가감속도 세팅
    SpdSet[TRAV1][SS_AT_M].CODE = SS_AT_M;
    SpdSet[TRAV1][SS_AT_M].SPEED = MENU_25X_List[ITEM_255].Value;                                         //[mpm]
    SpdSet[TRAV1][SS_AT_M].fACC = (float)MENU_25X_List[ITEM_256].Value / 100.f;                           //[m/s2]
    SpdSet[TRAV1][SS_AT_M].fDEC = (float)MENU_25X_List[ITEM_257].Value / 100.f;                           //[m/s2]
    SpdSet[TRAV1][SS_AT_M].ACC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_AT_M].fACC * 1000.f);
    SpdSet[TRAV1][SS_AT_M].DEC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_AT_M].fDEC * 1000.f);
    SpdSet[TRAV1][SS_AT_M].fJT = (float)MENU_25X_List[ITEM_253].Value / 100.f;
    
    // 주행 수동 중속, 가감속도 세팅
    SpdSet[TRAV1][SS_MA_M].CODE = SS_MA_M;
    SpdSet[TRAV1][SS_MA_M].SPEED = MENU_25X_List[ITEM_260].Value;                                         //[mpm]
    SpdSet[TRAV1][SS_MA_M].fACC = (float)MENU_25X_List[ITEM_261].Value / 100.f;                           //[m/s2]
    SpdSet[TRAV1][SS_MA_M].fDEC = (float)MENU_25X_List[ITEM_262].Value / 100.f;                           //[m/s2]
    SpdSet[TRAV1][SS_MA_M].ACC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_MA_M].fACC * 1000.f);
    SpdSet[TRAV1][SS_MA_M].DEC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_MA_M].fDEC * 1000.f);
    
    // 주행 수동 저속, 가감속도 세팅
    SpdSet[TRAV1][SS_MA_L].CODE = SS_MA_L;
    SpdSet[TRAV1][SS_MA_L].SPEED = MENU_25X_List[ITEM_265].Value;                                         //[mpm]
    SpdSet[TRAV1][SS_MA_L].fACC = (float)MENU_25X_List[ITEM_266].Value / 100.f;                           //[m/s2]
    SpdSet[TRAV1][SS_MA_L].fDEC = (float)MENU_25X_List[ITEM_267].Value / 100.f;                           //[m/s2]
    SpdSet[TRAV1][SS_MA_L].ACC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_MA_L].fACC * 1000.f);
    SpdSet[TRAV1][SS_MA_L].DEC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_MA_L].fDEC * 1000.f);

    // 주행 수동 강제모드
    SpdSet[TRAV1][SS_FCD].CODE = SS_FCD;
    SpdSet[TRAV1][SS_FCD].SPEED = MENU_25X_List[ITEM_270].Value;                                         //[mpm]
    SpdSet[TRAV1][SS_FCD].fACC = (float)MENU_25X_List[ITEM_271].Value / 100.f;                           //[m/s2]
    SpdSet[TRAV1][SS_FCD].fDEC = (float)MENU_25X_List[ITEM_272].Value / 100.f;                           //[m/s2]
    SpdSet[TRAV1][SS_FCD].ACC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_FCD].fACC * 1000.f);
    SpdSet[TRAV1][SS_FCD].DEC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_FCD].fDEC * 1000.f);
    
    // 주행 원점확인1
    SpdSet[TRAV1][SS_HOME1].CODE = SS_HOME1;
    SpdSet[TRAV1][SS_HOME1].SPEED = MENU_25X_List[ITEM_275].Value;                                          //[mpm]
    SpdSet[TRAV1][SS_HOME1].fACC = (float)MENU_25X_List[ITEM_277].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_HOME1].fDEC = (float)MENU_25X_List[ITEM_278].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_HOME1].ACC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_HOME1].fACC * 1000.f);
    SpdSet[TRAV1][SS_HOME1].DEC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_HOME1].fDEC * 1000.f);
    
    // 주행 원점확인2
    SpdSet[TRAV1][SS_HOME2].CODE = SS_HOME2;
    SpdSet[TRAV1][SS_HOME2].SPEED = MENU_25X_List[ITEM_276].Value;                                          //[mpm]
    SpdSet[TRAV1][SS_HOME2].fACC = (float)MENU_25X_List[ITEM_277].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_HOME2].fDEC = (float)MENU_25X_List[ITEM_279].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_HOME2].ACC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_HOME2].fACC * 1000.f);
    SpdSet[TRAV1][SS_HOME2].DEC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_HOME2].fDEC * 1000.f);
    
    // 주행 비상정지
    SpdSet[TRAV1][SS_EMG].CODE = SS_EMG;
    SpdSet[TRAV1][SS_EMG].fDEC = (float)MENU_25X_List[ITEM_280].Value / 100.f;   
    SpdSet[TRAV1][SS_EMG].DEC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_EMG].fDEC * 1000.f);
    
    // 주행 CREEP
    SpdSet[TRAV1][SS_CREEP].CODE = SS_CREEP;
    SpdSet[TRAV1][SS_CREEP].SPEED = MENU_25X_List[ITEM_294].Value;                                          //[mpm]
    SpdSet[TRAV1][SS_CREEP].fACC = (float)MENU_25X_List[ITEM_295].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_CREEP].fDEC = (float)MENU_25X_List[ITEM_295].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_CREEP].ACC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_CREEP].fACC * 1000.f);
    SpdSet[TRAV1][SS_CREEP].DEC_MSEC = (uint32_t)(fMpm3000[TRAV1] / 60.f / SpdSet[TRAV1][SS_CREEP].fDEC * 1000.f);
    
    // 주행 감속거리 계산
    fDecMM[TRAV1][AT_H] = ((float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f) * (((float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f) / SpdSet[TRAV1][SS_AT_H].fDEC + SpdSet[TRAV1][SS_AT_H].fJT) * 0.5f;
    fDecMM[TRAV1][AT_M] = ((float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f) * (((float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f) / SpdSet[TRAV1][SS_AT_M].fDEC + SpdSet[TRAV1][SS_AT_M].fJT) * 0.5f;
    fDecMM[TRAV1][EMG_H] = ((float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f) * (((float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f) / SpdSet[TRAV1][SS_EMG].fDEC) * 0.5f;
    fDecMM[TRAV1][EMG_M] = ((float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f) * (((float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f) / SpdSet[TRAV1][SS_EMG].fDEC) * 0.5f;
    
    // 주행 감속거리 HHT 표시
    MENU_25X_List[ITEM_289].Value = (int32_t)(fDecMM[TRAV1][AT_H] * 1000.f + 0.5f);               // mm
    MENU_25X_List[ITEM_290].Value = (int32_t)(fDecMM[TRAV1][EMG_H] * 1000.f + 0.5f);               // mm
    MENU_25X_List[ITEM_291].Value = (int32_t)(fDecMM[TRAV1][AT_M] * 1000.f + 0.5f);               // mm
    MENU_25X_List[ITEM_292].Value = (int32_t)(fDecMM[TRAV1][EMG_M] * 1000.f + 0.5f);               // mm

    fLtJerkTime = (float)MENU_20X_List[ITEM_203].Value * 0.01f;
    fTrJerkTime = (float)MENU_25X_List[ITEM_253].Value * 0.01f;
    uLtJerkTime1 = (uint16_t)MENU_20X_List[ITEM_203].Value;
    uLtJerkTime2 = (uint16_t)MENU_20X_List[ITEM_204].Value;
    uTrJerkTime = (uint16_t)MENU_25X_List[ITEM_253].Value;
   
    // 테스트
    ConstVelMinMM[LIFT][SS_AT_H] = (uint32_t)(((1.f / SpdSet[LIFT][SS_AT_H].fACC) + (1.f / SpdSet[LIFT][SS_AT_H].fDEC)) * (float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f * (float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f * 500.f + 0.5f);
    ConstVelMinMM[LIFT][SS_AT_M] = (uint32_t)(((1.f / SpdSet[LIFT][SS_AT_M].fACC) + (1.f / SpdSet[LIFT][SS_AT_M].fDEC)) * (float)SpdSet[LIFT][SS_AT_M].SPEED /60.f * (float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f * 500.f + 0.5f);  
    ConstVelMinMM[TRAV1][SS_AT_H] = (uint32_t)(((1.f / SpdSet[TRAV1][SS_AT_H].fACC) + (1.f / SpdSet[TRAV1][SS_AT_H].fDEC)) * (float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f * (float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f * 500.f + 0.5f);   
    ConstVelMinMM[TRAV1][SS_AT_M] = (uint32_t)(((1.f / SpdSet[TRAV1][SS_AT_M].fACC) + (1.f / SpdSet[TRAV1][SS_AT_M].fDEC)) * (float)SpdSet[TRAV1][SS_AT_M].SPEED /60.f * (float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f * 500.f + 0.5f);
    
    ConstVelt1[LIFT][SS_AT_H] = (float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f / SpdSet[LIFT][SS_AT_H].fACC + fLtJerkTime;
    ConstVelt3[LIFT][SS_AT_H] = (float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f / SpdSet[LIFT][SS_AT_H].fDEC + fLtJerkTime;
    ConstVels1[LIFT][SS_AT_H] = (float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f * ConstVelt1[LIFT][SS_AT_H] * 500.f;
    ConstVels3[LIFT][SS_AT_H] = (float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f * ConstVelt3[LIFT][SS_AT_H] * 500.f;
    
    ConstVelt1[LIFT][SS_AT_M] = (float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f / SpdSet[LIFT][SS_AT_M].fACC + fLtJerkTime;
    ConstVelt3[LIFT][SS_AT_M] = (float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f / SpdSet[LIFT][SS_AT_M].fDEC + fLtJerkTime;
    ConstVels1[LIFT][SS_AT_M] = (float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f * ConstVelt1[LIFT][SS_AT_M] * 500.f;
    ConstVels3[LIFT][SS_AT_M] = (float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f * ConstVelt3[LIFT][SS_AT_M] * 500.f;
    
    ConstVelt1[TRAV1][SS_AT_H] = (float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f / SpdSet[TRAV1][SS_AT_H].fACC + fTrJerkTime;
    ConstVelt3[TRAV1][SS_AT_H] = (float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f / SpdSet[TRAV1][SS_AT_H].fDEC + fTrJerkTime;
    ConstVels1[TRAV1][SS_AT_H] = (float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f * ConstVelt1[TRAV1][SS_AT_H] * 500.f;
    ConstVels3[TRAV1][SS_AT_H] = (float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f * ConstVelt3[TRAV1][SS_AT_H] * 500.f;

    ConstVelt1[TRAV1][SS_AT_M] = (float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f / SpdSet[TRAV1][SS_AT_M].fACC + fTrJerkTime;
    ConstVelt3[TRAV1][SS_AT_M] = (float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f / SpdSet[TRAV1][SS_AT_M].fDEC + fTrJerkTime;
    ConstVels1[TRAV1][SS_AT_M] = (float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f * ConstVelt1[TRAV1][SS_AT_M] * 500.f;
    ConstVels3[TRAV1][SS_AT_M] = (float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f * ConstVelt3[TRAV1][SS_AT_M] * 500.f;    
#else
    
    // 승강 자동 화물無 속도, 가감속도 세팅
    SpdSet[LIFT][SS_AT_H].CODE = SS_AT_H;
    SpdSet[LIFT][SS_AT_H].SPEED = MENU_20X_List[ITEM_200].Value;                                          //[m/m]
    SpdSet[LIFT][SS_AT_H].ACC = MENU_20X_List[ITEM_201].Value;      
    SpdSet[LIFT][SS_AT_H].DEC = MENU_20X_List[ITEM_202].Value;
    SpdSet[LIFT][SS_AT_H].JTACC = MENU_20X_List[ITEM_203].Value;
    SpdSet[LIFT][SS_AT_H].JTDEC = MENU_20X_List[ITEM_203].Value;
    SpdSet[LIFT][SS_AT_H].fACC = (float)MENU_20X_List[ITEM_201].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_AT_H].fDEC = (float)MENU_20X_List[ITEM_202].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_AT_H].fJTACC = (float)MENU_20X_List[ITEM_203].Value / 100.f;
    SpdSet[LIFT][SS_AT_H].fJTDEC = (float)MENU_20X_List[ITEM_203].Value / 100.f;
    
    // 승강 자동 화물有 속도, 가감속도 세팅
    SpdSet[LIFT][SS_AT_M].CODE = SS_AT_M;
    SpdSet[LIFT][SS_AT_M].SPEED = MENU_20X_List[ITEM_205].Value;                                          //[m/m]
    SpdSet[LIFT][SS_AT_M].ACC = MENU_20X_List[ITEM_206].Value;      
    SpdSet[LIFT][SS_AT_M].DEC = MENU_20X_List[ITEM_207].Value;
    SpdSet[LIFT][SS_AT_M].JTACC = MENU_20X_List[ITEM_208].Value;
    SpdSet[LIFT][SS_AT_M].JTDEC = MENU_20X_List[ITEM_209].Value;
    SpdSet[LIFT][SS_AT_M].fACC = (float)MENU_20X_List[ITEM_206].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_AT_M].fDEC = (float)MENU_20X_List[ITEM_207].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_AT_M].fJTACC = (float)MENU_20X_List[ITEM_208].Value / 100.f;
    SpdSet[LIFT][SS_AT_M].fJTDEC = (float)MENU_20X_List[ITEM_209].Value / 100.f;
    
    // 승강 수동 중속, 가감속도 세팅
    SpdSet[LIFT][SS_MA_M].CODE = SS_MA_M;
    SpdSet[LIFT][SS_MA_M].SPEED = MENU_20X_List[ITEM_210].Value;                                          //[m/m]
    SpdSet[LIFT][SS_MA_M].ACC = MENU_20X_List[ITEM_211].Value;      
    SpdSet[LIFT][SS_MA_M].DEC = MENU_20X_List[ITEM_212].Value;
    SpdSet[LIFT][SS_MA_M].JTACC = MENU_20X_List[ITEM_213].Value;
    SpdSet[LIFT][SS_MA_M].JTDEC = MENU_20X_List[ITEM_214].Value;
    SpdSet[LIFT][SS_MA_M].fACC = (float)MENU_20X_List[ITEM_211].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_MA_M].fDEC = (float)MENU_20X_List[ITEM_212].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_MA_M].fJTACC = (float)MENU_20X_List[ITEM_213].Value / 100.f;
    SpdSet[LIFT][SS_MA_M].fJTDEC = (float)MENU_20X_List[ITEM_214].Value / 100.f;
    
    // 승강 수동 중속, 가감속도 세팅
    SpdSet[LIFT][SS_MA_L].CODE = SS_MA_L;
    SpdSet[LIFT][SS_MA_L].SPEED = MENU_20X_List[ITEM_215].Value;                                          //[m/m]
    SpdSet[LIFT][SS_MA_L].ACC = MENU_20X_List[ITEM_216].Value;      
    SpdSet[LIFT][SS_MA_L].DEC = MENU_20X_List[ITEM_217].Value;
    SpdSet[LIFT][SS_MA_L].JTACC = MENU_20X_List[ITEM_218].Value;
    SpdSet[LIFT][SS_MA_L].JTDEC = MENU_20X_List[ITEM_219].Value;
    SpdSet[LIFT][SS_MA_L].fACC = (float)MENU_20X_List[ITEM_216].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_MA_L].fDEC = (float)MENU_20X_List[ITEM_217].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_MA_L].fJTACC = (float)MENU_20X_List[ITEM_218].Value / 100.f;
    SpdSet[LIFT][SS_MA_L].fJTDEC = (float)MENU_20X_List[ITEM_219].Value / 100.f;
    
    // 승강 수동 강제모드
    SpdSet[LIFT][SS_FCD].CODE = SS_FCD;
    SpdSet[LIFT][SS_FCD].SPEED = MENU_20X_List[ITEM_220].Value;                                          //[m/m]
    SpdSet[LIFT][SS_FCD].ACC = MENU_20X_List[ITEM_221].Value;      
    SpdSet[LIFT][SS_FCD].DEC = MENU_20X_List[ITEM_222].Value;
    SpdSet[LIFT][SS_FCD].JTACC = MENU_20X_List[ITEM_223].Value;
    SpdSet[LIFT][SS_FCD].JTDEC = MENU_20X_List[ITEM_224].Value;
    SpdSet[LIFT][SS_FCD].fACC = (float)MENU_20X_List[ITEM_221].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_FCD].fDEC = (float)MENU_20X_List[ITEM_222].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_FCD].fJTACC = (float)MENU_20X_List[ITEM_223].Value / 100.f;
    SpdSet[LIFT][SS_FCD].fJTDEC = (float)MENU_20X_List[ITEM_224].Value / 100.f;     

    // 승강 원점확인1
    SpdSet[LIFT][SS_HOME1].CODE = SS_HOME1;
    SpdSet[LIFT][SS_HOME1].SPEED = MENU_20X_List[ITEM_225].Value;                                          //[m/m]
    SpdSet[LIFT][SS_HOME1].ACC = MENU_20X_List[ITEM_227].Value;      
    SpdSet[LIFT][SS_HOME1].DEC = MENU_20X_List[ITEM_228].Value;
    SpdSet[LIFT][SS_HOME1].JTACC = 1;
    SpdSet[LIFT][SS_HOME1].JTDEC = 1;
    SpdSet[LIFT][SS_HOME1].fACC = (float)MENU_20X_List[ITEM_227].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_HOME1].fDEC = (float)MENU_20X_List[ITEM_228].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_HOME1].fJTACC = 0.01f;
    SpdSet[LIFT][SS_HOME1].fJTDEC = 0.01f;
    
    // 승강 원점확인2
    SpdSet[LIFT][SS_HOME2].CODE = SS_HOME2;
    SpdSet[LIFT][SS_HOME2].SPEED = MENU_20X_List[ITEM_226].Value;                                          //[m/m]
    SpdSet[LIFT][SS_HOME2].ACC = MENU_20X_List[ITEM_227].Value;      
    SpdSet[LIFT][SS_HOME2].DEC = MENU_20X_List[ITEM_229].Value;
    SpdSet[LIFT][SS_HOME2].JTACC = 1;
    SpdSet[LIFT][SS_HOME2].JTDEC = 1;
    SpdSet[LIFT][SS_HOME2].fACC = (float)MENU_20X_List[ITEM_227].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_HOME2].fDEC = (float)MENU_20X_List[ITEM_229].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_HOME2].fJTACC = 0.01f;
    SpdSet[LIFT][SS_HOME2].fJTDEC = 0.01f;

    // 승강 비상정지
    SpdSet[LIFT][SS_EMG].CODE = SS_EMG;    
    SpdSet[LIFT][SS_EMG].DEC = MENU_20X_List[ITEM_230].Value;
    SpdSet[LIFT][SS_EMG].JTDEC = MENU_20X_List[ITEM_231].Value;
    SpdSet[LIFT][SS_EMG].fDEC = (float)MENU_20X_List[ITEM_230].Value / 100.f;                            //[m/s2]
    SpdSet[LIFT][SS_EMG].fJTDEC = (float)MENU_20X_List[ITEM_231].Value / 100.f;

    // 승강 감속거리 계산
    fDecMM[LIFT][AT_H] = ((float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f) * (((float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f) / SpdSet[LIFT][SS_AT_H].fDEC + SpdSet[LIFT][SS_AT_H].fJTDEC) * 0.5f;
    fDecMM[LIFT][AT_M] = ((float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f) * (((float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f) / SpdSet[LIFT][SS_AT_M].fDEC + SpdSet[LIFT][SS_AT_M].fJTDEC) * 0.5f;
    fDecMM[LIFT][EMG_H] = ((float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f) * (((float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f) / SpdSet[LIFT][SS_EMG].fDEC + SpdSet[LIFT][SS_EMG].fJTDEC) * 0.5f;
    fDecMM[LIFT][EMG_M] = ((float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f) * (((float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f) / SpdSet[LIFT][SS_EMG].fDEC + SpdSet[LIFT][SS_EMG].fJTDEC) * 0.5f;
    
    // 승강 감속거리 HHT 표시
    MENU_20X_List[ITEM_239].Value = (int32_t)(fDecMM[LIFT][AT_H] * 1000.f + 0.5f);               // mm
    MENU_20X_List[ITEM_240].Value = (int32_t)(fDecMM[LIFT][EMG_H]* 1000.f + 0.5f);               // mm
    MENU_20X_List[ITEM_241].Value = (int32_t)(fDecMM[LIFT][AT_M] * 1000.f + 0.5f);               // mm
    MENU_20X_List[ITEM_242].Value = (int32_t)(fDecMM[LIFT][EMG_M] * 1000.f + 0.5f);               // mm


    // 주행 자동 화물無 속도, 가감속도 세팅
    SpdSet[TRAV1][SS_AT_H].CODE = SS_AT_H; 
    SpdSet[TRAV1][SS_AT_H].SPEED = MENU_25X_List[ITEM_250].Value;                                          //[m/m]
    SpdSet[TRAV1][SS_AT_H].ACC = MENU_25X_List[ITEM_251].Value;      
    SpdSet[TRAV1][SS_AT_H].DEC = MENU_25X_List[ITEM_252].Value;
    SpdSet[TRAV1][SS_AT_H].JTACC = MENU_25X_List[ITEM_253].Value;
    SpdSet[TRAV1][SS_AT_H].JTDEC = MENU_25X_List[ITEM_254].Value;
    SpdSet[TRAV1][SS_AT_H].fACC = (float)MENU_25X_List[ITEM_251].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_AT_H].fDEC = (float)MENU_25X_List[ITEM_252].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_AT_H].fJTACC = (float)MENU_25X_List[ITEM_253].Value / 100.f;
    SpdSet[TRAV1][SS_AT_H].fJTDEC = (float)MENU_25X_List[ITEM_254].Value / 100.f;
    
    // 주행 자동 화물有 속도, 가감속도 세팅
    SpdSet[TRAV1][SS_AT_M].CODE = SS_AT_M; 
    SpdSet[TRAV1][SS_AT_M].SPEED = MENU_25X_List[ITEM_255].Value;                                          //[m/m]
    SpdSet[TRAV1][SS_AT_M].ACC = MENU_25X_List[ITEM_256].Value;      
    SpdSet[TRAV1][SS_AT_M].DEC = MENU_25X_List[ITEM_257].Value;
    SpdSet[TRAV1][SS_AT_M].JTACC = MENU_25X_List[ITEM_258].Value;
    SpdSet[TRAV1][SS_AT_M].JTDEC = MENU_25X_List[ITEM_259].Value;
    SpdSet[TRAV1][SS_AT_M].fACC = (float)MENU_25X_List[ITEM_256].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_AT_M].fDEC = (float)MENU_25X_List[ITEM_257].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_AT_M].fJTACC = (float)MENU_25X_List[ITEM_258].Value / 100.f;
    SpdSet[TRAV1][SS_AT_M].fJTDEC = (float)MENU_25X_List[ITEM_259].Value / 100.f;
    
    // 주행 수동 중속, 가감속도 세팅
    SpdSet[TRAV1][SS_MA_M].CODE = SS_MA_M; 
    SpdSet[TRAV1][SS_MA_M].SPEED = MENU_25X_List[ITEM_260].Value;                                          //[m/m]
    SpdSet[TRAV1][SS_MA_M].ACC = MENU_25X_List[ITEM_261].Value;      
    SpdSet[TRAV1][SS_MA_M].DEC = MENU_25X_List[ITEM_262].Value;
    SpdSet[TRAV1][SS_MA_M].JTACC = MENU_25X_List[ITEM_263].Value;
    SpdSet[TRAV1][SS_MA_M].JTDEC = MENU_25X_List[ITEM_264].Value;
    SpdSet[TRAV1][SS_MA_M].fACC = (float)MENU_25X_List[ITEM_261].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_MA_M].fDEC = (float)MENU_25X_List[ITEM_262].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_MA_M].fJTACC = (float)MENU_25X_List[ITEM_263].Value / 100.f;
    SpdSet[TRAV1][SS_MA_M].fJTDEC = (float)MENU_25X_List[ITEM_264].Value / 100.f;
    
    // 주행 수동 중속, 가감속도 세팅
    SpdSet[TRAV1][SS_MA_L].CODE = SS_MA_L; 
    SpdSet[TRAV1][SS_MA_L].SPEED = MENU_25X_List[ITEM_265].Value;                                          //[m/m]
    SpdSet[TRAV1][SS_MA_L].ACC = MENU_25X_List[ITEM_266].Value;      
    SpdSet[TRAV1][SS_MA_L].DEC = MENU_25X_List[ITEM_267].Value;
    SpdSet[TRAV1][SS_MA_L].JTACC = MENU_25X_List[ITEM_268].Value;
    SpdSet[TRAV1][SS_MA_L].JTDEC = MENU_25X_List[ITEM_269].Value;
    SpdSet[TRAV1][SS_MA_L].fACC = (float)MENU_25X_List[ITEM_266].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_MA_L].fDEC = (float)MENU_25X_List[ITEM_267].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_MA_L].fJTACC = (float)MENU_25X_List[ITEM_268].Value / 100.f;
    SpdSet[TRAV1][SS_MA_L].fJTDEC = (float)MENU_25X_List[ITEM_269].Value / 100.f;
    
    // 주행 수동 강제모드
    SpdSet[TRAV1][SS_FCD].CODE = SS_FCD; 
    SpdSet[TRAV1][SS_FCD].SPEED = MENU_25X_List[ITEM_270].Value;                                          //[m/m]
    SpdSet[TRAV1][SS_FCD].ACC = MENU_25X_List[ITEM_271].Value;      
    SpdSet[TRAV1][SS_FCD].DEC = MENU_25X_List[ITEM_272].Value;
    SpdSet[TRAV1][SS_FCD].JTACC = MENU_25X_List[ITEM_273].Value;
    SpdSet[TRAV1][SS_FCD].JTDEC = MENU_25X_List[ITEM_274].Value;
    SpdSet[TRAV1][SS_FCD].fACC = (float)MENU_25X_List[ITEM_271].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_FCD].fDEC = (float)MENU_25X_List[ITEM_272].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_FCD].fJTACC = (float)MENU_25X_List[ITEM_273].Value / 100.f;
    SpdSet[TRAV1][SS_FCD].fJTDEC = (float)MENU_25X_List[ITEM_274].Value / 100.f;     

    // 주행 원점확인 1
    SpdSet[TRAV1][SS_HOME1].CODE = SS_HOME1; 
    SpdSet[TRAV1][SS_HOME1].SPEED = MENU_25X_List[ITEM_275].Value;                                          //[m/m]
    SpdSet[TRAV1][SS_HOME1].ACC = MENU_25X_List[ITEM_277].Value;      
    SpdSet[TRAV1][SS_HOME1].DEC = MENU_25X_List[ITEM_278].Value;
    SpdSet[TRAV1][SS_HOME1].JTACC = 1;
    SpdSet[TRAV1][SS_HOME1].JTDEC = 1;
    SpdSet[TRAV1][SS_HOME1].fACC = (float)MENU_25X_List[ITEM_277].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_HOME1].fDEC = (float)MENU_25X_List[ITEM_278].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_HOME1].fJTACC = 0.01f;
    SpdSet[TRAV1][SS_HOME1].fJTDEC = 0.01f;
    
    // 주행 원점확인 2
    SpdSet[TRAV1][SS_HOME2].CODE = SS_HOME2; 
    SpdSet[TRAV1][SS_HOME2].SPEED = MENU_25X_List[ITEM_276].Value;                                          //[m/m]
    SpdSet[TRAV1][SS_HOME2].ACC = MENU_25X_List[ITEM_277].Value;      
    SpdSet[TRAV1][SS_HOME2].DEC = MENU_25X_List[ITEM_279].Value;
    SpdSet[TRAV1][SS_HOME2].JTACC = 1;
    SpdSet[TRAV1][SS_HOME2].JTDEC = 1;
    SpdSet[TRAV1][SS_HOME2].fACC = (float)MENU_25X_List[ITEM_277].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_HOME2].fDEC = (float)MENU_25X_List[ITEM_279].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_HOME2].fJTACC = 0.01f;
    SpdSet[TRAV1][SS_HOME2].fJTDEC = 0.01f;

    // 주행 비상정지  
    SpdSet[TRAV1][SS_EMG].CODE = SS_EMG; 
    SpdSet[TRAV1][SS_EMG].DEC = MENU_25X_List[ITEM_280].Value;
    SpdSet[TRAV1][SS_EMG].JTDEC = MENU_25X_List[ITEM_281].Value;
    SpdSet[TRAV1][SS_EMG].fDEC = (float)MENU_25X_List[ITEM_280].Value / 100.f;                            //[m/s2]
    SpdSet[TRAV1][SS_EMG].fJTDEC = (float)MENU_25X_List[ITEM_281].Value / 100.f;

    // 주행 감속거리 계산
    fDecMM[TRAV1][AT_H] = ((float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f) * (((float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f) / SpdSet[TRAV1][SS_AT_H].fDEC + SpdSet[TRAV1][SS_AT_H].fJTDEC) * 0.5f;
    fDecMM[TRAV1][AT_M] = ((float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f) * (((float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f) / SpdSet[TRAV1][SS_AT_M].fDEC + SpdSet[TRAV1][SS_AT_M].fJTDEC) * 0.5f;
    fDecMM[TRAV1][EMG_H] = ((float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f) * (((float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f) / SpdSet[TRAV1][SS_EMG].fDEC + SpdSet[TRAV1][SS_EMG].fJTDEC) * 0.5f;
    fDecMM[TRAV1][EMG_M] = ((float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f) * (((float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f) / SpdSet[TRAV1][SS_EMG].fDEC + SpdSet[TRAV1][SS_EMG].fJTDEC) * 0.5f;
    
    // 주행 감속거리 HHT 표시
    MENU_25X_List[ITEM_289].Value = (int32_t)(fDecMM[TRAV1][AT_H] * 1000.f + 0.5f);               // mm
    MENU_25X_List[ITEM_290].Value = (int32_t)(fDecMM[TRAV1][EMG_H] * 1000.f + 0.5f);               // mm
    MENU_25X_List[ITEM_291].Value = (int32_t)(fDecMM[TRAV1][AT_M] * 1000.f + 0.5f);               // mm
    MENU_25X_List[ITEM_292].Value = (int32_t)(fDecMM[TRAV1][EMG_M] * 1000.f + 0.5f);               // mm
    
    
    // 테스트
    ConstVelMinMM[LIFT][SS_AT_H] = (uint32_t)(((1.f / SpdSet[LIFT][SS_AT_H].fACC) + (1.f / SpdSet[LIFT][SS_AT_H].fDEC)) * (float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f * (float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f * 500.f + 0.5f);
    ConstVelMinMM[LIFT][SS_AT_M] = (uint32_t)(((1.f / SpdSet[LIFT][SS_AT_M].fACC) + (1.f / SpdSet[LIFT][SS_AT_M].fDEC)) * (float)SpdSet[LIFT][SS_AT_M].SPEED /60.f * (float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f * 500.f + 0.5f);  
    ConstVelMinMM[TRAV1][SS_AT_H] = (uint32_t)(((1.f / SpdSet[TRAV1][SS_AT_H].fACC) + (1.f / SpdSet[TRAV1][SS_AT_H].fDEC)) * (float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f * (float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f * 500.f + 0.5f);   
    ConstVelMinMM[TRAV1][SS_AT_M] = (uint32_t)(((1.f / SpdSet[TRAV1][SS_AT_M].fACC) + (1.f / SpdSet[TRAV1][SS_AT_M].fDEC)) * (float)SpdSet[TRAV1][SS_AT_M].SPEED /60.f * (float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f * 500.f + 0.5f);
    
    ConstVelt1[LIFT][SS_AT_H] = (float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f / SpdSet[LIFT][SS_AT_H].fACC + fLtJerkTime;
    ConstVelt3[LIFT][SS_AT_H] = (float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f / SpdSet[LIFT][SS_AT_H].fDEC + fLtJerkTime;
    ConstVels1[LIFT][SS_AT_H] = (float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f * ConstVelt1[LIFT][SS_AT_H] * 500.f;
    ConstVels3[LIFT][SS_AT_H] = (float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f * ConstVelt3[LIFT][SS_AT_H] * 500.f;
    
    ConstVelt1[LIFT][SS_AT_M] = (float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f / SpdSet[LIFT][SS_AT_M].fACC + fLtJerkTime;
    ConstVelt3[LIFT][SS_AT_M] = (float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f / SpdSet[LIFT][SS_AT_M].fDEC + fLtJerkTime;
    ConstVels1[LIFT][SS_AT_M] = (float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f * ConstVelt1[LIFT][SS_AT_M] * 500.f;
    ConstVels3[LIFT][SS_AT_M] = (float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f * ConstVelt3[LIFT][SS_AT_M] * 500.f;
    
    ConstVelt1[TRAV1][SS_AT_H] = (float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f / SpdSet[TRAV1][SS_AT_H].fACC + fTrJerkTime;
    ConstVelt3[TRAV1][SS_AT_H] = (float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f / SpdSet[TRAV1][SS_AT_H].fDEC + fTrJerkTime;
    ConstVels1[TRAV1][SS_AT_H] = (float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f * ConstVelt1[TRAV1][SS_AT_H] * 500.f;
    ConstVels3[TRAV1][SS_AT_H] = (float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f * ConstVelt3[TRAV1][SS_AT_H] * 500.f;

    ConstVelt1[TRAV1][SS_AT_M] = (float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f / SpdSet[TRAV1][SS_AT_M].fACC + fTrJerkTime;
    ConstVelt3[TRAV1][SS_AT_M] = (float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f / SpdSet[TRAV1][SS_AT_M].fDEC + fTrJerkTime;
    ConstVels1[TRAV1][SS_AT_M] = (float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f * ConstVelt1[TRAV1][SS_AT_M] * 500.f;
    ConstVels3[TRAV1][SS_AT_M] = (float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f * ConstVelt3[TRAV1][SS_AT_M] * 500.f; 
#endif
    

    fRpmMpm[FORK] = ((float)(*pRATE_FK_RPM) * 0.01f) * (float)(*pRATE_FK_MPM) ;
    fMpm3000[FORK] = 3000.f / ((float)(*pRATE_FK_RPM) * 0.01f) * (float)(*pRATE_FK_MPM);

	// 포크 자동 화물無 속도, 가감속도 세팅
    SpdSet[FORK1][SS_AT_H].CODE = SS_AT_H;
    SpdSet[FORK1][SS_AT_H].SPEED = MENU_30X_List[ITEM_300].Value;
    SpdSet[FORK1][SS_AT_H].fACC = (float)MENU_30X_List[ITEM_302].Value * 0.01f;
    SpdSet[FORK1][SS_AT_H].fDEC = (float)MENU_30X_List[ITEM_303].Value * 0.01f;
    SpdSet[FORK1][SS_AT_H].ACC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK1][SS_AT_H].fACC * 1000.f);      //[msec]
    SpdSet[FORK1][SS_AT_H].DEC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK1][SS_AT_H].fDEC * 1000.f);      //[msec]
    SpdSet[FORK1][SS_AT_H].fJT = (float)MENU_30X_List[ITEM_304].Value * 0.01f;

    // 포크 자동 화물有 속도, 가감속도 세팅
    SpdSet[FORK1][SS_AT_M].CODE = SS_AT_M;
    SpdSet[FORK1][SS_AT_M].SPEED = MENU_30X_List[ITEM_305].Value;
    SpdSet[FORK1][SS_AT_M].fACC = (float)MENU_30X_List[ITEM_302].Value * 0.01f;
    SpdSet[FORK1][SS_AT_M].fDEC = (float)MENU_30X_List[ITEM_303].Value * 0.01f;
    SpdSet[FORK1][SS_AT_M].ACC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK1][SS_AT_M].fACC * 1000.f);      //[msec]
    SpdSet[FORK1][SS_AT_M].DEC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK1][SS_AT_M].fDEC * 1000.f);      //[msec]
    SpdSet[FORK1][SS_AT_M].fJT = (float)MENU_30X_List[ITEM_304].Value * 0.01f;

    // 포크 수동 중속, 가감속도 세팅
	SpdSet[FORK1][SS_MA_M].CODE = SS_MA_M;
    SpdSet[FORK1][SS_MA_M].SPEED = MENU_30X_List[ITEM_305].Value;
    SpdSet[FORK1][SS_MA_M].fACC = (float)MENU_30X_List[ITEM_302].Value * 0.01f;
    SpdSet[FORK1][SS_MA_M].fDEC = (float)MENU_30X_List[ITEM_303].Value * 0.01f;
    SpdSet[FORK1][SS_MA_M].ACC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK1][SS_MA_M].fACC * 1000.f);      //[msec]
    SpdSet[FORK1][SS_MA_M].DEC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK1][SS_MA_M].fDEC * 1000.f);      //[msec]
    SpdSet[FORK1][SS_MA_M].fJT = (float)MENU_30X_List[ITEM_304].Value * 0.01f;
	
    // 포크 수동 저속, 가감속도 세팅 (포크 수동 중속과 같음)
	SpdSet[FORK1][SS_MA_L].CODE = SS_MA_L;
    SpdSet[FORK1][SS_MA_L].SPEED = MENU_30X_List[ITEM_305].Value;
    SpdSet[FORK1][SS_MA_L].fACC = (float)MENU_30X_List[ITEM_302].Value * 0.01f;
    SpdSet[FORK1][SS_MA_L].fDEC = (float)MENU_30X_List[ITEM_303].Value * 0.01f;
    SpdSet[FORK1][SS_MA_L].ACC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK1][SS_MA_L].fACC * 1000.f);      //[msec]
    SpdSet[FORK1][SS_MA_L].DEC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK1][SS_MA_L].fDEC * 1000.f);      //[msec]
    SpdSet[FORK1][SS_MA_L].fJT = (float)MENU_30X_List[ITEM_304].Value * 0.01f;
	
    // 포크 수동 강제모드
	SpdSet[FORK1][SS_FCD].CODE = SS_FCD;
    SpdSet[FORK1][SS_FCD].SPEED = MENU_30X_List[ITEM_301].Value;
    SpdSet[FORK1][SS_FCD].fACC = (float)MENU_30X_List[ITEM_302].Value * 0.01f;
    SpdSet[FORK1][SS_FCD].fDEC = (float)MENU_30X_List[ITEM_303].Value * 0.01f;
    SpdSet[FORK1][SS_FCD].ACC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK1][SS_FCD].fACC * 1000.f);      //[msec]
    SpdSet[FORK1][SS_FCD].DEC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK1][SS_FCD].fDEC * 1000.f);      //[msec]
    SpdSet[FORK1][SS_FCD].fJT = (float)MENU_30X_List[ITEM_304].Value * 0.01f;
	 
    // 포크 원점확인1
	SpdSet[FORK1][SS_HOME1].CODE = SS_HOME1;
    SpdSet[FORK1][SS_HOME1].SPEED = MENU_30X_List[ITEM_320].Value;
    SpdSet[FORK1][SS_HOME1].fACC = (float)MENU_30X_List[ITEM_302].Value * 0.01f;
    SpdSet[FORK1][SS_HOME1].fDEC = (float)MENU_30X_List[ITEM_303].Value * 0.01f;  // 1   240622 Shk
    SpdSet[FORK1][SS_HOME1].ACC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK1][SS_HOME1].fACC * 1000.f);      //[msec]
    SpdSet[FORK1][SS_HOME1].DEC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK1][SS_HOME1].fDEC * 1000.f);      //[msec]
    SpdSet[FORK1][SS_HOME1].fJT = (float)MENU_30X_List[ITEM_304].Value * 0.01f;   // 0.01f 240622 shk
    
    
    //SpdData[FORK1].fJT = (float)MENU_30X_List[ITEM_304].Value; // 240621 shk


//////////////////////

	// 포크 자동 화물無 속도, 가감속도 세팅
    SpdSet[FORK2][SS_AT_H].CODE = SS_AT_H;
    SpdSet[FORK2][SS_AT_H].SPEED = MENU_30X_List[ITEM_300].Value;
    SpdSet[FORK2][SS_AT_H].fACC = (float)MENU_30X_List[ITEM_302].Value * 0.01f;
    SpdSet[FORK2][SS_AT_H].fDEC = (float)MENU_30X_List[ITEM_303].Value * 0.01f;
    SpdSet[FORK2][SS_AT_H].ACC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK2][SS_AT_H].fACC * 1000.f);      //[msec]
    SpdSet[FORK2][SS_AT_H].DEC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK2][SS_AT_H].fDEC * 1000.f);      //[msec]
    SpdSet[FORK2][SS_AT_H].fJT = (float)MENU_30X_List[ITEM_304].Value * 0.01f;

    // 포크 자동 화물有 속도, 가감속도 세팅
    SpdSet[FORK2][SS_AT_M].CODE = SS_AT_M;
    SpdSet[FORK2][SS_AT_M].SPEED = MENU_30X_List[ITEM_305].Value;
    SpdSet[FORK2][SS_AT_M].fACC = (float)MENU_30X_List[ITEM_302].Value * 0.01f;
    SpdSet[FORK2][SS_AT_M].fDEC = (float)MENU_30X_List[ITEM_303].Value * 0.01f;
    SpdSet[FORK2][SS_AT_M].ACC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK2][SS_AT_M].fACC * 1000.f);      //[msec]
    SpdSet[FORK2][SS_AT_M].DEC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK2][SS_AT_M].fDEC * 1000.f);      //[msec]
    SpdSet[FORK2][SS_AT_M].fJT = (float)MENU_30X_List[ITEM_304].Value * 0.01f;

    // 포크 수동 중속, 가감속도 세팅
	SpdSet[FORK2][SS_MA_M].CODE = SS_MA_M;
    SpdSet[FORK2][SS_MA_M].SPEED = MENU_30X_List[ITEM_305].Value;
    SpdSet[FORK2][SS_MA_M].fACC = (float)MENU_30X_List[ITEM_302].Value * 0.01f;
    SpdSet[FORK2][SS_MA_M].fDEC = (float)MENU_30X_List[ITEM_303].Value * 0.01f;
    SpdSet[FORK2][SS_MA_M].ACC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK2][SS_MA_M].fACC * 1000.f);      //[msec]
    SpdSet[FORK2][SS_MA_M].DEC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK2][SS_MA_M].fDEC * 1000.f);      //[msec]
    SpdSet[FORK2][SS_MA_M].fJT = (float)MENU_30X_List[ITEM_304].Value * 0.01f;
	
    // 포크 수동 저속, 가감속도 세팅 (포크 수동 중속과 같음)
	SpdSet[FORK2][SS_MA_L].CODE = SS_MA_L;
    SpdSet[FORK2][SS_MA_L].SPEED = MENU_30X_List[ITEM_305].Value;
    SpdSet[FORK2][SS_MA_L].fACC = (float)MENU_30X_List[ITEM_302].Value * 0.01f;
    SpdSet[FORK2][SS_MA_L].fDEC = (float)MENU_30X_List[ITEM_303].Value * 0.01f;
    SpdSet[FORK2][SS_MA_L].ACC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK2][SS_MA_L].fACC * 1000.f);      //[msec]
    SpdSet[FORK2][SS_MA_L].DEC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK2][SS_MA_L].fDEC * 1000.f);      //[msec]
    SpdSet[FORK2][SS_MA_L].fJT = (float)MENU_30X_List[ITEM_304].Value * 0.01f;
	
    // 포크 수동 강제모드
	SpdSet[FORK2][SS_FCD].CODE = SS_FCD;
    SpdSet[FORK2][SS_FCD].SPEED = MENU_30X_List[ITEM_301].Value;
    SpdSet[FORK2][SS_FCD].fACC = (float)MENU_30X_List[ITEM_302].Value * 0.01f;
    SpdSet[FORK2][SS_FCD].fDEC = (float)MENU_30X_List[ITEM_303].Value * 0.01f;
    SpdSet[FORK2][SS_FCD].ACC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK2][SS_FCD].fACC * 1000.f);      //[msec]
    SpdSet[FORK2][SS_FCD].DEC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK2][SS_FCD].fDEC * 1000.f);      //[msec]
    SpdSet[FORK2][SS_FCD].fJT = (float)MENU_30X_List[ITEM_304].Value * 0.01f;
	 
    // 포크 원점확인1
	SpdSet[FORK2][SS_HOME1].CODE = SS_HOME1;
    SpdSet[FORK2][SS_HOME1].SPEED = MENU_30X_List[ITEM_320].Value;
    SpdSet[FORK2][SS_HOME1].fACC = (float)MENU_30X_List[ITEM_302].Value * 0.01f;
    SpdSet[FORK2][SS_HOME1].fDEC = 1;//(float)MENU_30X_List[ITEM_303].Value * 0.01f;
    SpdSet[FORK2][SS_HOME1].ACC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK2][SS_HOME1].fACC * 1000.f);      //[msec]
    SpdSet[FORK2][SS_HOME1].DEC_MSEC = (uint32_t)(fMpm3000[FORK] / 60.f / SpdSet[FORK2][SS_HOME1].fDEC * 1000.f);      //[msec]
    SpdSet[FORK2][SS_HOME1].fJT = 0.01;//(float)MENU_30X_List[ITEM_304].Value * 0.01f;

/*	if (MENU_30X_List[ITEM_324].Value > 0)
		SpdSet[FORK1][SS_HOME1].JT = (int32_t)(SpdSet[FORK1][SS_HOME1].fACC / SpdSet[FORK1][SS_HOME1].fJT * 60.f * fFkRpmMpm);
	else
		SpdSet[FORK1][SS_HOME1].JT = 2147483647;
*/

	
}


void Update8BITInterlock (void)
{
    // 8bit 인터록 업데이트
    if (flgOutTestMode != 1)
    {
        CVOK[0] = ST_CVOK1;     // 이재가능 FK1 (STN1, STN2)
        CVOK[1] = ST_CVOK2; 
        CVOK[2] = ST_CVOK3;
        CVOK[3] = ST_CVOK4;
        CVOK[4] = ST_CVOK5;     // 이재가능 FK2 (STN1, STN2)
        CVOK[5] = ST_CVOK6;
        CVOK[6] = ST_CVOK7;
        CVOK[7] = ST_CVOK8;
        

        ST_CVNO1 = CVNO[0];     // 구동금지 FK1 (STN1, STN2)
        ST_CVNO2 = CVNO[1];
        ST_CVNO3 = CVNO[2];
        ST_CVNO4 = CVNO[3];
        ST_CVNO5 = CVNO[4];     // 구동금지 FK2 (STN1, STN2)
        ST_CVNO6 = CVNO[5];
        ST_CVNO7 = CVNO[6];
        ST_CVNO8 = CVNO[7];
    }
    else
    {
        ST_CVNO1 = ST_CVOK1;
        ST_CVNO2 = ST_CVOK2;
        ST_CVNO3 = ST_CVOK3;
        ST_CVNO4 = ST_CVOK4;
        ST_CVNO5 = ST_CVOK5;
        ST_CVNO6 = ST_CVOK6;
        ST_CVNO7 = ST_CVOK7;
        ST_CVNO8 = ST_CVOK8;
        
        ST0L.bit.D16 = ST_CVOK1;
        ST0L.bit.D17 = ST_CVOK2;
        ST0L.bit.D18 = ST_CVOK3;
        ST0L.bit.D19 = ST_CVOK4;
        ST0L.bit.D20 = ST_CVOK5;
        ST0L.bit.D21 = ST_CVOK6;
        ST0L.bit.D22 = ST_CVOK7;
        ST0L.bit.D23 = ST_CVOK8;
    }
}

void UpdateSensorMask (void)
{
    ST18_MASK.all = 0x0;
    ST20_MASK.all = 0x0;
    
    
    if (MENU_15X_List[ITEM_150].Value & 1) ST18_MASK.bit.X02 = 1;      //GWL1
    if (MENU_15X_List[ITEM_151].Value & 1) ST18_MASK.bit.X03 = 1;      //GWR1
    if (MENU_15X_List[ITEM_152].Value & 1) ST18_MASK.bit.X04 = 1;      //GDHFL1
    if (MENU_15X_List[ITEM_153].Value & 1) ST18_MASK.bit.X05 = 1;      //GDHFR1
    if (MENU_15X_List[ITEM_154].Value & 1) ST18_MASK.bit.X06 = 1;      //GDHRL1
    if (MENU_15X_List[ITEM_155].Value & 1) ST18_MASK.bit.X07 = 1;      //GDHRR1
    if (MENU_15X_List[ITEM_156].Value & 1) ST18_MASK.bit.X12 = 1;      //FOKL1
    if (MENU_15X_List[ITEM_157].Value & 1) ST18_MASK.bit.X13 = 1;      //FOKR1
    if (MENU_15X_List[ITEM_158].Value & 1) ST18_MASK.bit.X14 = 1;      //DSTL1
    if (MENU_15X_List[ITEM_159].Value & 1) ST18_MASK.bit.X15 = 1;      //DSTR1
    if (MENU_15X_List[ITEM_160].Value & 1) ST18_MASK.bit.X16 = 1;      //GDHHL
    if (MENU_15X_List[ITEM_161].Value & 1) ST18_MASK.bit.X17 = 1;      //GDHHR
    if (MENU_15X_List[ITEM_162].Value & 1) ST18_MASK.bit.X20 = 1;      //RTF
    if (MENU_15X_List[ITEM_163].Value & 1) ST18_MASK.bit.X21 = 1;      //RTR
    if (MENU_15X_List[ITEM_164].Value & 1) ST18_MASK.bit.X18 = 1;      //GWL1e
    if (MENU_15X_List[ITEM_165].Value & 1) ST18_MASK.bit.X19 = 1;      //GWR1e
    if (MENU_15X_List[ITEM_166].Value & 1) ST18_MASK.bit.X22 = 1;      //DSTL1e
    if (MENU_15X_List[ITEM_167].Value & 1) ST18_MASK.bit.X23 = 1;      //DSTR1e
    if (MENU_15X_List[ITEM_168].Value & 1) ST20_MASK.bit.X20 = 1;      //DSTLR1
    if (MENU_15X_List[ITEM_169].Value & 1) ST20_MASK.bit.X21 = 1;      //DSTRR1
    if (MENU_15X_List[ITEM_170].Value & 1) ST20_MASK.bit.X22 = 1;      //ODSTL1
    if (MENU_15X_List[ITEM_171].Value & 1) ST20_MASK.bit.X23 = 1;      //ODSTR1
	//RHS211125
    if (MENU_15X_List[ITEM_172].Value & 1) ST18_MASK.bit.X29 = 1;      //DSTL2e
    if (MENU_15X_List[ITEM_173].Value & 1) ST18_MASK.bit.X30 = 1;      //DSTR2e
	
	
    if (MENU_15X_List[ITEM_150].Value & 2) ST20_MASK.bit.X02 = 1;      //GWL2
    if (MENU_15X_List[ITEM_151].Value & 2) ST20_MASK.bit.X03 = 1;      //GWR2
    if (MENU_15X_List[ITEM_152].Value & 2) ST20_MASK.bit.X04 = 1;      //GDHFL2
    if (MENU_15X_List[ITEM_153].Value & 2) ST20_MASK.bit.X05 = 1;      //GDHFR2
    if (MENU_15X_List[ITEM_154].Value & 2) ST20_MASK.bit.X06 = 1;      //GDHRL2
    if (MENU_15X_List[ITEM_155].Value & 2) ST20_MASK.bit.X07 = 1;      //GDHRR2
    if (MENU_15X_List[ITEM_156].Value & 2) ST20_MASK.bit.X12 = 1;      //FOKL2
    if (MENU_15X_List[ITEM_157].Value & 2) ST20_MASK.bit.X13 = 1;      //FOKR2
    if (MENU_15X_List[ITEM_158].Value & 2) ST20_MASK.bit.X14 = 1;      //DSTL2
    if (MENU_15X_List[ITEM_159].Value & 2) ST20_MASK.bit.X15 = 1;      //DSTR2
    if (MENU_15X_List[ITEM_168].Value & 2) ST20_MASK.bit.X28 = 1;      //DSTLR2
    if (MENU_15X_List[ITEM_169].Value & 2) ST20_MASK.bit.X29 = 1;      //DSTRR2
    if (MENU_15X_List[ITEM_170].Value & 2) ST20_MASK.bit.X30 = 1;      //ODSTL2
    if (MENU_15X_List[ITEM_171].Value & 2) ST20_MASK.bit.X31 = 1;      //ODSTR2


}


void UpdateLP (void)
{
    static uint16_t BSTOP = 0;
    static uint32_t cnt_BSTOP = 0;
    static uint32_t cnt_GRN = 0;
    
    if (flg_FAULT)
    {   // 에러상태
        MCU_DO.bit.LP_RED = 1;
        MCU_DO.bit.LP_YEL = 0;
        MCU_DO.bit.LP_GRN = 0;
        
        if ((TsData.TEMP[0] & 0x1) || RHS2.bit.BSTOP)   BSTOP = 1;
        if (cnt_BSTOP++ >= *pcnt_ErrBzOff)   BSTOP = 1;
        
        if (BSTOP)  MCU_DO.bit.LP_BZ = 0;
        else        MCU_DO.bit.LP_BZ = 1;
    }
    else
    {
        if (MCU_DI.bit.KEY_INSP)    // 기상반 수동
        {
            MCU_DO.bit.LP_YEL = 1;
            MCU_DO.bit.LP_GRN = 0;
        }
        else if (MCU_DI.bit.KEY_AUTO)
        {
            MCU_DO.bit.LP_YEL = 0;
            
            if (RHS1.bit.ManuSel)   // 지상반 수동 KEY 선택
            {
                MCU_DO.bit.LP_GRN = 0;
            }
            else if (RHS1.bit.OnLineSel || RHS1.bit.SautoSel)       // 지상반 Online 또는 반자동 KEY 선택
            {
                if (SC_STATE == ONLINE)
                {
                    if (ProcStep == IDLE)   
                    {
                        MCU_DO.bit.LP_GRN = 1;
                        cnt_GRN = 0;
                    }
                    else    // 운행중에 녹색 램프 깜박임
                    {
                        if (cnt_GRN++ == 10)
                        {
                            MCU_DO.bit.LP_GRN = ~MCU_DO.bit.LP_GRN;
                            cnt_GRN = 0;
                        }
                    }
                }
                else
                {
                    MCU_DO.bit.LP_GRN = 0;
                    cnt_GRN = 0;
                }
            }
        }
        
        MCU_DO.bit.LP_RED = 0;
        if (ProcStep == 0) MCU_DO.bit.LP_BZ = 0;
        BSTOP = 0;
        cnt_BSTOP = 0;
    }
}


void UpdateGcpCon (void)
{
    // 지상반 프로그램 시작시 지상반 비상정지 에러 방지 목적
    if (GcpRxCnt++ >= 25)        // 5초
    {
        GcpCon = 1;
        GcpConCnt = 0;
        GcpRxCnt = 25;
    }
    else if (GcpConCnt++ >= 20)  // 4초
    {
        GcpCon = 0;
        GcpConCnt = 20;
    }
}


     
void HomeOperation_Lift_DogType (void)
{

		
    switch (LtHomeStep)
    {
        case    1 :
            _INV_LIFT_MODESEL_ = LIFT_JOG_MODE;
            HpChk[LIFT] = 0;
            PosChk[LIFT] = 0;
            POS_CONTROL[LIFT] = Lift_MinMm + *pLift_DnPosMm;
            if (ST_LSU && !ST_LSD && ST_LHP && ST_LDD) // 원점위치
            {
                LtHomeStep = 4;
                break;
            }
        
            if (ST_FCLR12)
            {    
                //if (ST_LHP && ST_LDD)   SpdData[LIFT] = SpdSet[LIFT][SS_HOME2];
                if (ST_LHP)         
                    SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
                else if (ST_LDD)    
                    SpdData[LIFT] = SpdSet[LIFT][SS_HOME2];
                else                
                    SpdData[LIFT] = SpdSet[LIFT][SS_HOME1];
                
                _INV_LIFT_MTSEL_ = 1;
				cntLtCrpStop = 0;		
                LtHomeStep = 2;
            }
            else
            {
                LtHomeStep = 0;
                FaultRaise(33, 12);     // FLT33-12
            }
            break;

        case    2 :
            _INV_LIFT_JOGN_ = 1;
            _INV_LIFT_STOP_ = 1;
            
            //if (ST_LHP && ST_LDD) SpdData[LIFT] = SpdSet[LIFT][SS_HOME2];
            if (ST_LHP)
                SpdData[LIFT] = SpdSet[LIFT][SS_HOME2C];
            else if (ST_LDD)
                SpdData[LIFT] = SpdSet[LIFT][SS_HOME12];
            else
                SpdData[LIFT] = SpdSet[LIFT][SS_HOME1];
            
            if (ST_LSU && !ST_LSD && ST_LHP && ST_LDD)
            {
                SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
                
				if (cntLtCrpStop++ > *pLtCreepStopDly)//2)  //hsh180313
				{
					_INV_LIFT_JOGN_ = 0;
					_INV_LIFT_STOP_ = 0;
					cntLtCrpStop = 0;		
					LtHomeStep = 3;
				}				
            }
            break;
        
        case    3 :
            if (!_INV_LIFT_MTTN_)
            {
                _INV_LIFT_JOGN_ = 0;
                _INV_LIFT_STOP_ = 0;
                LtHomeStep = 4;
                TEMP_[0] = InvParameterReadAccess(POS_OFFSET, ID_INV1, READ_PARA_4BYTE);
            }
            break;
            
         case   4 :
            if (ST_LSU && !ST_LSD)
            {
                HpChk[LIFT] = 1;
                PosChk[LIFT] = 1;
                _INV_LIFT_HOME_ = 1;
#ifdef __USE_MDX                
                _INV_LIFT_MODESEL_ = LIFT_REF_MODE;
                _INV_LIFT_START_ = 1;
                
                if((*pCtrlType[LIFT] == 0) || (*pCtrlType[LIFT] == 2) || (*pCtrlType[LIFT] == 3))//RHS190502
                    MdxDogPosiOffset[LIFT] = 0;
#endif                
                LtHomeStep = 5;TEMP_[1] = InvParameterReadAccess(POS_OFFSET, ID_INV1, READ_PARA_4BYTE);
            }
            else
            {
                LtHomeStep = 0;
				FaultRaise (74, 9);     // FLT74-9
            }
            break;
        
        case    5 :
            POS_CONTROL[LIFT] = Lift_MinMm + *pLift_DnPosMm;                          
            TEMP_[2] = InvParameterReadAccess(POS_OFFSET, ID_INV1, READ_PARA_4BYTE);
            InvParameterWriteAccess (POS_OFFSET, ID_INV1, MDX_DATA_List[LIFT][MDX_ITEM_POS_OFFSET].Value, WRITE_PARA_VLT_4BYTE);//LIFT
        
            if (((POS_STATE[LIFT] - *pPosiTolerance[LIFT]  <= POS_CONTROL[LIFT]) && (POS_STATE[LIFT] + *pPosiTolerance[LIFT]  >= POS_CONTROL[LIFT]))
                || 0/**pflg_SetupMode*/)
            {
                _INV_LIFT_HOME_ = 0;
#ifdef __USE_MDX                
                _INV_LIFT_MODESEL_ = LIFT_JOG_MODE;
                _INV_LIFT_START_ = 0;
#endif                     
                
                if (*pCtrlType[LIFT] == 1)//RHS190502
                {    
                    TEMP_[3] = InvParameterReadAccess(POS_OFFSET, ID_INV1, READ_PARA_4BYTE);
                    InvParameterWriteAccess (POS_OFFSET, ID_INV1, MDX_DATA_List[LIFT][MDX_ITEM_POS_OFFSET].Value, WRITE_PARA_VLT_4BYTE);//LIFT
                    TEMP_[4] = InvParameterReadAccess(POS_OFFSET, ID_INV1, READ_PARA_4BYTE);
                    InvParameterWriteAccess (POS_OFFSET, ID_INV1, MDX_DATA_List[LIFT][MDX_ITEM_POS_OFFSET].Value, WRITE_PARA_VLT_4BYTE);//LIFT
                    TEMP_[5] = InvParameterReadAccess(POS_OFFSET, ID_INV1, READ_PARA_4BYTE);
                }
                
                LtHomeStep = 0;
            }
            else
            {
                // 시간초과 에러 추가
                
            }

            break;
    }
}
    
void HomeOperation_Trav_DogType (void)
{
	_INV_TRAV1_MODESEL_ = TRAV1_JOG_MODE;
	
    switch (TrHomeStep)
    {
        case    1 :
            HpChk[TRAV1] = 0;
            PosChk[TRAV1] = 0;
            POS_CONTROL[TRAV1] = Trav_MinMm;
            if (ST_TSF && ST_TSR && ST_THP && ST_TDR) // 원점위치
            {
                TrHomeStep = 4;
                break;
            }
            
            if (ST_FCLR12)
            {   
/*                
                if (ST_THP && ST_TDR)   SpdData[TRAV1] = SpdSet[TRAV1][SS_HOME2];
                else                    SpdData[TRAV1] = SpdSet[TRAV1][SS_HOME1];
*/
                if (ST_THP && ST_TDR)   SpdData[TRAV1] = SpdSet[TRAV1][SS_HOME2];
                else if(!(ST_THP && ST_TDR) && ((ST_THP && !ST_TDR) || (!ST_THP && ST_TDR)))  SpdData[TRAV1] = SpdSet[TRAV1][SS_HOME2];
                else                    SpdData[TRAV1] = SpdSet[TRAV1][SS_HOME1];
                
                _INV_TRAV1_MTSEL_ = 1;
                TrHomeStep = 2;           
            }
            else
            {
                TrHomeStep = 0;
                FaultRaise(33, 13);     // FLT33-13
            }
            break;

        case    2 :
     
            _INV_TRAV1_JOGN_ = 1;
            _INV_TRAV1_STOP_ = 1;
            
            if (ST_THP && ST_TDR) SpdData[TRAV1] = SpdSet[TRAV1][SS_HOME2];
            
            if (ST_TSF && ST_TSR && ST_THP && ST_TDR)
            {
//                SpdData[TRAV1] = SpdSet[TRAV1][SS_HOME2];
                SpdData[TRAV1] = SpdSet[TRAV1][SS_CREEP];   //RHS190729
                SpdData[TRAV1].SPEED = 0; 
                SetTrJerkTime(1);//RHS190425
                TrHomeStep = 3;
            }
            break;
        
        case    3 :
            if (!_INV_TRAV1_MTTN_)
            {
				_INV_TRAV1_JOGN_ = 0;
                _INV_TRAV1_STOP_ = 0;
                TrHomeStep = 4;
            }
            break;
            
         case   4 :
            if (ST_TSF && ST_TSR)
            {
                HpChk[TRAV1] = 1;
                PosChk[TRAV1] = 1;
                _INV_TRAV1_HOME_ = 1;
                POS_CONTROL[TRAV1] = Trav_MinMm;
                if ((POS_STATE[TRAV1] - *pPosiTolerance[TRAV1]  <= POS_CONTROL[TRAV1]) && (POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]  >= POS_CONTROL[TRAV1]))
                {
                    _INV_TRAV1_HOME_ = 0;
                    TrHomeStep = 0;
                    SetTrJerkTime(uTrJerkTime);//RHS190425
                }
            }
            else
            {
                TrHomeStep = 0;
				FaultRaise (75, 9);     // FLT75-9
            }
            break;
    }
}


void HomeOperation_Lift_PosSenType (void)
{
    _INV_LIFT_MODESEL_ = LIFT_AUTO_MODE;
    switch (LtHomeStep)
    {
        case    1 :
            if (((Lift_MinMm + *pLift_DnPosMm - *pPosiTolerance[LIFT]) <= POS_STATE[LIFT])
             && ((Lift_MinMm + *pLift_DnPosMm + *pPosiTolerance[LIFT]) >= POS_STATE[LIFT]))
            {
                LtHomeStep = 3;
                break;
            }
        
            if (ST_FCLR12)
            {    
                SpdData[LIFT] = SpdSet[LIFT][SS_MA_M];
                SpdData[LIFT].SPEED = SpdSet[LIFT][SS_HOME1].SPEED;
                _INV_LIFT_MTSEL_ = 1;
                POS_CONTROL[LIFT] = Lift_MinMm + *pLift_DnPosMm;
                _INV_LIFT_STOP_ = 1;
                _INV_LIFT_START_ = 1;
                LtHomeStep = 2;
            }
            else
            {
                LtHomeStep = 0;
                FaultRaise (33, 12);    // FLT33-12
            }
            break;

        case    2 :
            if (((Lift_MinMm + *pLift_DnPosMm - *pPosiTolerance[LIFT]) <= POS_STATE[LIFT])
             && ((Lift_MinMm + *pLift_DnPosMm + *pPosiTolerance[LIFT]) >= POS_STATE[LIFT]))
            {
                if (!_INV_LIFT_MTTN_)
                {
                    SpdData[LIFT].SPEED = 0;     
                    _INV_LIFT_START_ = 0;
                    _INV_LIFT_STOP_ = 0;                
                    LtHomeStep = 3;
                }
            }
            break;
            
         case   3 :
            if (((Lift_MinMm + *pLift_DnPosMm - *pPosiTolerance[LIFT]) <= POS_STATE[LIFT])
             && ((Lift_MinMm + *pLift_DnPosMm + *pPosiTolerance[LIFT]) >= POS_STATE[LIFT]))
            {
                HpChk[LIFT] = 1;
                PosChk[LIFT] = 1;
                LtHomeStep = 0;    
            }
            else
            {
                LtHomeStep = 0; 
                FaultRaise (74, 9);     // FLT74-9
            }

            break;
    }
}
    
void HomeOperation_Trav_PosSenType (void)
{
    _INV_TRAV1_MODESEL_ = TRAV1_AUTO_MODE;
	
    switch (TrHomeStep)
    {
        case    1 :
            if (((Trav_MinMm - *pPosiTolerance[TRAV1]) <= POS_STATE[TRAV1])
             && ((Trav_MinMm + *pPosiTolerance[TRAV1]) >= POS_STATE[TRAV1]))
            {
                TrHomeStep = 3;
                break;
            }
        
            if (ST_FCLR12)
            {    
                SpdData[TRAV1] = SpdSet[TRAV1][SS_MA_M];
                SpdData[TRAV1].SPEED = SpdSet[TRAV1][SS_HOME1].SPEED;
                _INV_TRAV1_MTSEL_ = 1;
                POS_CONTROL[TRAV1] = Trav_MinMm;
                
#ifdef  __USE_MDX_FK                
//RHS210608                if (McRdy[TRAV1] == 1)
                {
                    _INV_TRAV1_STOP_ = 1;                             // 주행INV BK OFF
                    _INV_TRAV1_START_ = 1;                            // 주행INV START
                    TrHomeStep = 2;
                }
#else
                _INV_TRAV1_STOP_ = 1;                             // 주행INV BK OFF
                _INV_TRAV1_START_ = 1;                            // 주행INV START
                TrHomeStep = 2;
#endif                    
            }
            else
            {
                TrHomeStep = 0;
                FaultRaise (33, 13);    // FLT33-13
            }
            break;

        case    2 :
            if (((Trav_MinMm - *pPosiTolerance[TRAV1]) <= POS_STATE[TRAV1])
             && ((Trav_MinMm + *pPosiTolerance[TRAV1]) >= POS_STATE[TRAV1]))
            {
                if (!_INV_TRAV1_MTTN_)
                {
                    SpdData[TRAV1].SPEED = 0;     
                    _INV_TRAV1_START_ = 0;
                    _INV_TRAV1_STOP_ = 0;
                    UpdateStopPos();
                    TrHomeStep = 3;
                }
            }
            break;
            
         case   3 :
            if (((Trav_MinMm - PosiTolerance2[TRAV1]) <= POS_STATE[TRAV1])
             && ((Trav_MinMm + PosiTolerance2[TRAV1]) >= POS_STATE[TRAV1]))
            {
				HpChk[TRAV1] = 1;
                PosChk[TRAV1] = 1;
                TrHomeStep = 0;    
            }
            else
            {
                TrHomeStep = 0;
                FaultRaise(75, 9);      // FLT75-9
            }

            break;
    }    
}


#ifdef  __USE_HIMC
uint32_t ChkPosiDataChksum(void)
{
    uint32_t    PosiDataChksum[2] = {0, 0};
    uint32_t    i;
    uint32_t    result = 1;

    for (i = 1 ; i <= 99 ; i++)
    {
        PosiDataChksum[LIFT] += POSI_MM[LIFT][i];
        PosiDataChksum[TRAV1] += POSI_MM[TRAV1][i];
    }
    
    PosiDataChksum[LIFT] &= 0xFFFF;
    PosiDataChksum[TRAV1] &= 0xFFFF;
    
    if (HIMC[LIFT].STATE2.bit.POSI_CHKSUM != PosiDataChksum[LIFT])
    {
        FaultRaise(95, 3);      //FLT95-3
        result = 0;
    }
    if (HIMC[TRAV1].STATE2.bit.POSI_CHKSUM != PosiDataChksum[TRAV1])
    {
        FaultRaise(95, 4);      //FLT95-4
        result = 0;
    }
    return result;
}
#endif


void ChkLtDecSenFlt (void)
{
#ifdef  __USE_MDX
    if (ST_LDU)
    {
        if ((_INV_LIFT_STESPD1_) > (int16_t)((float)SpdSet[LIFT][SS_AT_H].SPEED * 0.95f))
            FaultRaise(53,1);   //FLT53-1
    }
    if (ST_LDD)
    {
        if ((_INV_LIFT_STESPD1_) < (int16_t)(-(float)SpdSet[LIFT][SS_AT_H].SPEED * 0.95f))
            FaultRaise(53,2);   //FLT53-2
    }

#else
    if (ST_LDU)
    {
        if ((HIMC[LIFT].STATE3.part.SPD_M1) > (int16_t)((float)SpdSet[LIFT][SS_AT_H].SPEED * 0.98f))
            FaultRaise(53,1);   //FLT53-1
    }
    if (ST_LDD)
    {
        if ((HIMC[LIFT].STATE3.part.SPD_M1) < (int16_t)(-(float)SpdSet[LIFT][SS_AT_H].SPEED * 0.98f))
            FaultRaise(53,2);   //FLT53-2
    }
#endif          
}


void ChkTrDecSenFlt (void)
{
#ifdef  __USE_MDX
    if (ST_TDF)
    {
        if ((_INV_TRAV1_STESPD1_) > (int16_t)((float)SpdSet[TRAV1][SS_AT_H].SPEED * 0.95f))
            FaultRaise(54,1);   //FLT54-1
    }
    if (ST_TDR)
    {
        if ((_INV_TRAV1_STESPD1_) < (int16_t)(-(float)SpdSet[TRAV1][SS_AT_H].SPEED * 0.95f))
            FaultRaise(54,2);   //FLT54-2
    }

#else
    if (ST_TDF)
    {
        if ((HIMC[TRAV1].STATE3.part.SPD_M1) > (int16_t)((float)SpdSet[TRAV1][SS_AT_H].SPEED * 0.98f))
            FaultRaise(54,1);   //FLT54-1
    }
    if (ST_TDR)
    {
        if ((HIMC[TRAV1].STATE3.part.SPD_M1) < (int16_t)(-(float)SpdSet[TRAV1][SS_AT_H].SPEED * 0.98f))
            FaultRaise(54,2);   //FLT54-2
    } 
#endif     
    
}


void ChkLtDecSenDec (void)
{
    if (ST_LDU)
    {
        if ((_INV_LIFT_STESPD1_) > (int16_t)((float)SpdSet[LIFT][SS_AT_H].SPEED * 0.95f))
        {
            SpdData[LIFT].SPEED = SpdSet[LIFT][SS_HOME2].SPEED;
        }
    }
    if (ST_LDD)
    {
        if ((_INV_LIFT_STESPD1_) < (int16_t)(-(float)SpdSet[LIFT][SS_AT_H].SPEED * 0.95f))
        {
            SpdData[LIFT].SPEED = SpdSet[LIFT][SS_HOME2].SPEED;
        }
    }        
}


void ChkTrDecSenDec (void)
{
    if (ST_TDF)
    {
        if ((_INV_TRAV1_STESPD1_) > (int16_t)((float)SpdSet[TRAV1][SS_AT_H].SPEED * 0.95f))     // 전진 중 전진감속 센서가 감지 되었는데. 현재속도가 > 설정속도 * 0.95 보다 클 때  홈복귀 속도로 동작
        {
            SpdData[TRAV1].SPEED = SpdSet[TRAV1][SS_HOME2].SPEED;
        }
    }
    if (ST_TDR)
    {
        if ((_INV_TRAV1_STESPD1_) < (int16_t)(-(float)SpdSet[TRAV1][SS_AT_H].SPEED * 0.95f))    // 후진 중 후진감속 센서가 감지 되었는데. 현재속도가 > 설정속도 * 0.95 보다 클 때  홈복귀 속도로 동작
        {
            SpdData[TRAV1].SPEED = SpdSet[TRAV1][SS_HOME2].SPEED;
        }
    }        
}


void ChkDecSensor (void)
{
    if (SC_STATE == ONLINE)
    {
        switch (*pChk_DecFlt)
        {
            case    1 :     // LT FLT
                ChkLtDecSenFlt();         
                break;
            
            case    2 :     // TR FLT
                ChkTrDecSenFlt();                    
                break;
            
            case    3 :     // LT, TR FLT
                ChkLtDecSenFlt();
                ChkTrDecSenFlt();         
                break;
            
            case    4 :     // LT DECEL
                ChkLtDecSenDec();
                break;
            
            case    5 :     // TR DECEL
                ChkTrDecSenDec();
                break;
            
            case    6 :     // LT, TR DECEL
                ChkLtDecSenDec();
                ChkTrDecSenDec();
                break;
        }
    }
    
    if (!flg_ForcedMode)
    {
        switch (*pChk_DecFlt)
        {
            case    1 :
            case    4 :
                if (ST_LDU && ST_LDD)
                    FaultRaise(38, 1);      //FLT38-1
                break;
            
            case    2 :
            case    5 :
                if (ST_TDF && ST_TDR)
                    FaultRaise(39, 1);      //FLT39-1
                break;
            
            case    3 :
            case    6 :
                if (ST_LDU && ST_LDD)
                    FaultRaise(38, 1);      //FLT38-1
                if (ST_TDF && ST_TDR)
                    FaultRaise(39, 1);      //FLT39-1
                break;
        }
    }
}


void ChkHomeCmd (void)
{
    static uint32_t  cntHomeDly = 0;
    
    if ((TsData.TsFuncKey.bit.GOHOME && (MCU_DI.bit.TS_ENB || !(*pTsEnb))) || RDC.bit.GoHOME || HomeRtnFltCode)
    {
        if (SC_STATE == ONLINE)
        {
            if (cntHomeDly++ < 20)
                return;
        }
        
        cntHomeDly = 0;
        
        RDC.bit.GoHOME = 0;
        
        if (LtHomeStep == 0)
        { 
            LtHomeStep = 1;
            SC_STATE = HOME_MODE;
        }
      
        if (TrHomeStep == 0)
        {
            TrHomeStep = 1;
            SC_STATE = HOME_MODE;
        }
    }
}


void ChkSwLmt (void)
{
    if (flgInitPosNum)
    {
        if ((*pSwLmt_HP[LIFT] != 0) && (POS_CONTROL[LIFT] < *pSwLmt_HP[LIFT]))      FaultRaise(93, 9);      // FLT93-9
        if ((*pSwLmt_OP[LIFT] != 0) && (POS_CONTROL[LIFT] > *pSwLmt_OP[LIFT]))      FaultRaise(93, 10);     // FLT93-10
        if ((*pSwLmt_HP[TRAV1] != 0) && (POS_CONTROL[TRAV1] < *pSwLmt_HP[TRAV1]))   FaultRaise(93, 11);     // FLT93-11
        if ((*pSwLmt_OP[TRAV1] != 0) && (POS_CONTROL[TRAV1] > *pSwLmt_OP[TRAV1]))   FaultRaise(93, 12);     // FLT93-12
    }    
}


void UpdateHpChk (void)
{			
    if (*pCtrlType[LIFT])       // POS SEN TYPE[LIFT]
    {
        HpChk[LIFT] = 1;
    }
    else                        // DOG TYPE[LIFT]
    {
        if (!_INV_LIFT_MTTN_ && ST_LHP && ST_LDD && ST_LSU && !ST_LSD)
        {
            if (!HpChk[LIFT])
            {
                POS_CONTROL[LIFT] = Lift_MinMm + *pLift_DnPosMm;
#ifdef  __USE_MDX
                _INV_LIFT_MODESEL_ = LIFT_REF_MODE;
                _INV_LIFT_START_ = 1;
                MdxDogPosiOffset[LIFT] = 0;
                if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]  <= POS_CONTROL[LIFT]) && (POS_STATE[LIFT] + *pPosiTolerance[LIFT]  >= POS_CONTROL[LIFT]))
                {
                    _INV_LIFT_MODESEL_ = LIFT_AUTO_MODE;
                    _INV_LIFT_START_ = 0;
                    HpChk[LIFT] = 1;
                }
#else
                HpChk[LIFT] = 1;
#endif                    
            }
            else
            {
                
                if (!((POS_STATE[LIFT] - *pCreepMm[LIFT]  <= (Lift_MinMm + *pLift_DnPosMm)) && (POS_STATE[LIFT] + *pCreepMm[LIFT]  >= (Lift_MinMm + *pLift_DnPosMm))))
                {
                    FaultRaise (50, 1);     // FLT50-1
                }
                else
                {
                    if (!(((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) <= (Lift_MinMm + *pLift_DnPosMm)) && ((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) >= (Lift_MinMm + *pLift_DnPosMm))))
                        HpChk[LIFT] = 0;
                }
            }
        }
        
        if (!_INV_LIFT_MTTN_ && HpChk[LIFT])
        {
            if ((POS_STATE[LIFT] - PosiTolerance2[LIFT]  <= (Lift_MinMm + *pLift_DnPosMm)) && (POS_STATE[LIFT] + PosiTolerance2[LIFT]  >= (Lift_MinMm + *pLift_DnPosMm)))
            {
                if (!(ST_LHP && ST_LDD && ST_LSU && !ST_LSD))
                {
                    FaultRaise (50, 2);     // FLT50-2
                }
            }            
        }
    }
    
    if (*pCtrlType[TRAV1])      // POS SEN TYPE[TRAV1]
    {
        HpChk[TRAV1] = 1;
    }
    else                        // DOG TYPE[TRAV1]
    {
        if (!HpChk[TRAV1] && !_INV_TRAV1_MTTN_
            && ST_THP && ST_TDR && ST_TSF && ST_TSR)
        {
            POS_CONTROL[TRAV1] = Trav_MinMm;
            HpChk[TRAV1] = 1;
        }

    }      
}


void UpdateUpBrake(void)
{
	static int32_t OldTrBk = 0;
	static int32_t UBkOffCnt = 0;
	static int32_t UBkOnCnt = 0;
	static int32_t UBkOpCnt = 0;
	
	if (MDX61B.STATE1[TRAV1].bit.BK_OP)		//주행 브레이크 개발
	{
			ST_MCUB = 0;
			UBkStep = 0;
	}
	

	else
	{
			if ((OldTrBk == 1) || (UBkStep != 0))	//주행 브레이크 개방-> 잠김
			{
				//상부 브레이크 동작
					switch(UBkStep)
					{
							case 0: 
									if(*pUBkOpCnt > 0)
									{
											UBkStep = 1;
											ST_MCUB = 1;	//BK ON
											UBkOnCnt = 0;
											UBkOffCnt = 0;
											UBkOpCnt = 0;
									}							
									break;
									
							case 1:
									if(++UBkOnCnt > *pUBkOnTimeCnt)		//BK ON TIME CNT
									{
											UBkStep = 2;
											ST_MCUB = 0;	//BK OFF
											if(++UBkOpCnt >= *pUBkOpCnt)
											{
													UBkOnCnt = 0;
													UBkOffCnt = 0;
													UBkOpCnt = 0;
													UBkStep = 0;
											}
											else
											{
													UBkOnCnt = 0;
													UBkOffCnt = 0;
													UBkStep = 2;
											}
									}
									break;
									
							case 2:
									if(++UBkOffCnt > *pUBkOffTimeCnt)		//BK OFF TIME CNT
									{
											UBkOnCnt = 0;
											UBkOffCnt = 0;
											ST_MCUB = 1;
											UBkStep = 1;
									}
									break;
					}
			}
			else
			{
					ST_MCUB = 0;
					UBkStep = 0;
			}
	}
	OldTrBk = MDX61B.STATE1[TRAV1].bit.BK_OP;
}

