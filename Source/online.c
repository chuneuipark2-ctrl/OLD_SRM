#include    "base.h"
#include    <stdlib.h>
#include    "arm_math.h"

Proc_TypeDef    Proc[4];
Proc_TypeDef    RxInstruction[4];

uint32_t    InvBkOffCnt = 0;
uint32_t    TimeOverCnt;
int32_t     TimeDelayCnt;
uint32_t    ProcStep = 0;
uint32_t    ProcNum = 0;
int32_t     AddMM = 0;
int32_t		cntFLT33_11 = 0;

uint16_t    JerkTime[5];
uint32_t    flg_ReAutoProc;

int32_t    LiftDelayCnt;
int32_t			FkDlyCntd;		//hsh171015

int32_t*    _BKOFFCNT_ 		= &MENU_10X_List[ITEM_111].Value;       // BK OFF-TIME CNT
int32_t*    _STNTIMEOVERCNT_ = &MENU_10X_List[ITEM_112].Value;      // STN OVER-TIME CNT
int32_t*    _DSTTIMEOVERCNT_ = &MENU_10X_List[ITEM_113].Value;      // DST OVER_TIME CNT
int32_t*    _FKTIMEOVERCNT_ = &MENU_10X_List[ITEM_114].Value;       // FK OVER-TIME CNT
int32_t*    pFk1toFk2Mm 	= &MENU_10X_List[ITEM_118].Value;       // FK1-FK2 MM
int32_t*    pLtTrSeqc 		= &MENU_10X_List[ITEM_131].Value;       // LT/TR SEQC TYPE
int32_t*    pFkAtHomeCnt 	= &MENU_10X_List[ITEM_132].Value;       // FK AUTO HOME CNT
int32_t*	pFkOutGwlrFltCnt = &MENU_10X_List[ITEM_143].Value;		// FK OUT GWL/R FLT
int32_t*    pRvsSpcialRack 	= &MENU_10X_List[ITEM_144].Value;		// RVS SPECIAL RACK SETTING //RHS190123
int32_t*    _PROCOVERCNT_ 	= &MENU_10X_List[ITEM_148].Value;       // PROC CNT
int32_t*	pChgDSTLCode	= &MENU_9XX_List[ITEM_969].Value;   	// 이중입고 에러코드 변경 - 심양싸이룬, 캄보디아 전용 옵션 (RHS220114)
int32_t		cntFkOut;
uint32_t    oldProcStep = 0;    //hsh180117		//RHS200904
int32_t     cntProcStep = 0;    //hsh180117		//RHS200904

int32_t FkAutoHomeCnt;

int32_t FkDlyCnt;
uint32_t    flgDstl;
int32_t		cntDstlr;//RHS171010
uint16_t 	Cnt_Dstlr_chk;

int32_t     cntFlt95_15;
// 테스트 변수
uint32_t    cnt_FK_IN[4];
uint32_t    LiftMoveCnt[4];
uint32_t    TravMoveCnt[4];
int32_t    LiftMoveMm[4];
int32_t    TravMoveMm[4];

float        MoveTimeMm[2][3][4];    //[LIFT/TRAV1][TIME/MM/CNT][ACC/ /DEC/TOTAL]


uint32_t    AutoProcCnt;
uint32_t    AutoProcCntData[_AUTOPROCCNTMAX_][6];
uint32_t    AutoProcCntNum;
uint32_t	TEMP_SRType, TEMP_SBL, TEMP_SROW, TEMP_SVAL,TEMP_ROW,TEMP_BAY,TEMP_LEV;//RHs171006

int32_t TrOverrunCnt;
int32_t TrOverrunCnt2;
int16_t     flg_Dwork,flg_Dwork2;//RHS190327
// 내구성시험용 변수 //
//	FKNUM, STN, ROW, BAY, LEV, LOAD
uint32_t    DurabilityTest;
uint16_t    _SC_MOVE_CNT_ = 0;
extern int32_t     tempFk1PosiTolerance;
extern int32_t     tempFk2PosiTolerance;
extern uint32_t 	cnt_T50ms;
uint16_t	RxTempA,RxTempB,RxTempC,RxTempD;

uint16_t	SelfTestCnt;
uint16_t Stamp_FState[3];
uint16_t cnt10ms,flgNoGoxFlt,flgNoGoxFlt2;

//Proc_TypeDef    TestInstruction[10][4] = {  {1,0,2, 4, 1,1,   2,0,2, 3, 1,1,    1,0,1,31,10,2,    2,0,1,30,10,2},
//                                            {1,0,1,31,10,1,   2,0,1,30,10,1,    1,0,2, 4, 1,2,    2,0,2, 3, 1,2},

Proc_TypeDef    TestInstruction[MAX_TEST_NUM][4] = {  {1,0, 2, 1, 1, 1,   1, 0, 2, 1, 7, 2,    0,0,0,0,0,0,    0,0,0,0,0,0},
                                                      {1,0, 0, 1, 1, 0,   0, 0, 0, 0, 0, 0,        0,0,0,0,0,0,        0,0,0,0,0,0,},
                                                      {1,0, 2, 1, 7, 1,   1, 0, 2, 1, 1, 2,    0,0,0,0,0,0,    0,0,0,0,0,0}
                                                      };
/*  2공장 고속 S/C 내구성 시험용
Proc_TypeDef    TestInstruction[MAX_TEST_NUM][4] = {  {1,0,2, 4, 2,1,   2,0,2, 3, 2,1,    1,0,1,31,10,2,    2,0,1,30,10,2},
                                            {1,0,2, 4, 1,1,   2,0,2, 3, 1,1,    1,0,1,62,12,2,    2,0,1,61,12,2},
                                            {1,0,1,31,10,1,   2,0,1,30,10,1,    1,0,1,62, 7,2,    2,0,1, 3, 3,2},
                                            {1,0,1,62,12,1,   2,0,1,61,12,1,    1,0,1,31, 5,2,    2,0,1, 4, 3,2},
                                            {1,0,1,62, 7,1,   2,0,1,31, 5,1,    1,0,2, 4,12,2,    2,0,2, 3,12,2},
                                            {1,0,1, 4, 3,1,   2,0,1, 3, 3,1,    1,0,1,62,12,2,    2,0,1,61,12,2},
                                            {1,0,2, 4,12,1,   2,0,2, 3,12,1,    1,0,1,31,10,2,    2,0,1,31, 5,2},
                                            {1,0,1,62,12,1,   2,0,1,61,12,1,    1,0,1, 4, 2,2,    2,0,1, 3, 2,2},
                                            {1,0,1, 4, 2,1,   2,0,1, 3, 2,1,    1,0,2, 4, 2,2,    2,0,2, 3, 2,2},                                     
                                            {1,0,1,31,10,1,   2,0,1,31, 5,1,    1,0,1, 4, 2,2,    2,0,1, 3, 2,2},
                                            {1,0,2, 4, 2,1,   2,0,2, 3, 2,1,    1,0,2, 4, 3,2,    2,0,2, 3, 3,2},
                                            {1,0,1, 4, 2,1,   2,0,1, 3, 2,1,    1,0,2, 4, 2,2,    2,0,2, 3, 2,2},
                                            {1,0,2, 4, 3,1,   2,0,2, 3, 3,1,    1,0,2, 4, 1,2,    2,0,2, 3, 1,2}
                                        };
*/
/*Proc_TypeDef    TestInstruction[MAX_TEST_NUM][4] = {    {1,0,2, 2, 1,1,   2,0,2, 1, 1,1,    1,0,1,62,10,2,    2,0,1,61,10,2},
                                                        {1,0,1,63, 8,1,   2,0,1,31, 4,1,    1,0,2, 2, 1,2,    2,0,2, 1, 1,2},
                                                         {1,0,2, 2, 1,1,   2,0,2, 1, 1,1,    1,0,1,31,11,2,    2,0,1,30,11,2},
                                                        {1,0,1,61, 6,1,   2,0,1,31, 5,1,    1,0,2, 2, 1,2,    2,0,2, 1, 1,2},
                                                    };
                                                    */
/*Proc_TypeDef    TestInstruction[MAX_TEST_NUM][4] = {    {1,0,2, 2, 1,1,   2,0,2, 1, 1,1,    1,0,1,31,11,2,    2,0,1,30,11,2},
                                                        {1,0,1,32, 4,1,   2,0,1,30, 11,1,    1,0,2, 2, 5,2,    2,0,2, 1, 5,2},
                                                        };
*/
uint16_t makeRow(void)
{
	uint16_t tempRow;
	switch (*pflg_FkType & 0x6) //포크타입 플래그의 값이 0x06이면 ==> 
	{
		case    0 :     // SD FORK TYPE
		case	1:		//	SD SINGLE
			tempRow = (rand()% 2) +1;		//1 or 2				
			break;
		case    2 :     // DD FORK TYPE
		case    3 :     // DD FORK TYPE
			tempRow = (rand()% 4) +1;		//1 ~ 4				
			break;
		
		case    4 :     // DD 3POS FORK TYPE    
		case 	5 :	// TD FORK TYPE
			tempRow = (rand()% 6) +1;		//1 ~ 6				
			if((tempRow == 2) || (tempRow == 5))
				tempRow ++;
			break;
	}
	return tempRow;
}	

void makeTestJob(void)
{
	uint16_t  dd;
	uint16_t BMax = *pPosiNumMax[TRAV1];
	uint16_t LMax = *pPosiNumMax[LIFT];
	static int n,randomBay1,randomLev1,randomRow1,randomBay2,randomLev2,randomRow2;
	
	//랜덤 로딩 명령 만들기
	if(SelfTestCnt == 0)
	{
		do
		{
			srand(cnt_T50ms);
			randomBay1 = (rand()% BMax) +1;		
			randomLev1 = (rand()% LMax) +1;		
			randomRow1 = makeRow();			
			cnt_T50ms++;
		}
		while(ChkInhRack(randomRow1, randomBay1, randomLev1));
		
		Proc[0].FKNUM = 1;
		Proc[0].BAY = randomBay1;
		Proc[0].LEV = randomLev1;
		Proc[0].ROW = randomRow1;
		Proc[0].LOAD = 2;
		
		randomBay2 = randomBay1;
		randomLev2 = randomLev1;
		randomRow2 = randomRow1;
		
		if((randomBay1 == 0)|| (randomLev1 == 0)|| (randomRow1 == 0))
			FaultRaise(77,77);		//FLT77-77;
	}
	else		//이전에 만들어진 위치 값에서 로딩 
	{
		Proc[0].FKNUM = 1;
		Proc[0].BAY = randomBay2;		
		Proc[0].LEV = randomLev2;
		Proc[0].ROW = randomRow2;
		Proc[0].LOAD = 1;
		
		//랜덤 언로딩 명령 만들기
		do
		{
			srand(cnt_T50ms);
			randomBay2 = (rand()% BMax) +1;		
			randomLev2 = (rand()% LMax) +1;		
			randomRow2 = makeRow();			
			cnt_T50ms++;		
		}
		while(ChkInhRack(randomRow2, randomBay2, randomLev2));

		Proc[1].FKNUM = 1;
		Proc[1].BAY = randomBay2;		//랜덤 베이
		Proc[1].LEV = randomLev2;		//랜덤 레벨
		Proc[1].ROW = randomRow2;
		Proc[1].LOAD = 2;	

	}	
}
void AutoProc (void)
{
	AutoProcCnt++;      // 10msec
	
	if ((ProcStep != IDLE) && (oldProcStep == ProcStep))        //hsh180117
    {
        if(*_PROCOVERCNT_ == 0)
            *_PROCOVERCNT_ = 20000;
        if(*_PROCOVERCNT_ != 0)
        {
            if (cntProcStep++ > *_PROCOVERCNT_)      // 100초		//RHS200904
            {
                FaultRaise (80, ProcStep);      // FLT80
                return;
            }
        }
    }
    else
    {
        cntProcStep = 0;		//RHS200904
    }
	
    switch (ProcStep)
    {
        case    IDLE :  // 0
            //Proc의 FKNUM를 확인, 0이 아니면 SATRT, 일정시간동안 0이면 승강/주행 인버터 OFF
			
			TsData.STAT1.bit.FK1W = 0;
            TsData.STAT1.bit.FK2W = 0;  
            
			if ((Proc[ProcNum].FKNUM != 0) && (HpChk[LIFT] == 1))   //hsh171207
            {
                if (flg_ReAutoProc) ProcStep = ChkProcStep();          // 에러발생 후 재실시
                else
                {
                    if ((Proc[ProcNum].LOAD == 1) && ST_GOX12)      // 로드 작업시작 전 GOX감지 
//                    if ((Proc[ProcNum].LOAD) && ST_GOX12)     //RHS190925
                    {
                        FaultRaise (62, 1);     //FLT62-1
                        break;
                    }
                    else
                    {
						cntFLT33_11 = 0;
						TrOverrunCnt = 0;
                        TrOverrunCnt2 = 0;
						ProcStep = PRE_MOVE;
                    }
                }
                InvBkOffCnt = 0;
                TimeOverCnt = 0;
            }
            else
            {    
                if (InvBkOffCnt > *_BKOFFCNT_)  
                {
                    _INV_LIFT_STOP_ = 0;    // 승강 INV BK ON
                    _INV_TRAV1_STOP_ = 0;    // 주행 INV BK ON
                    
					if(*pSelfTestMode)
					{	
						if(*pSelfTestMode && (*pSelfTestCnt != 0))//RHS200414      Test line 구동시 적용			//RHS220216
						{
							Proc[0].FKNUM = MENU_9XX_List[ITEM_975].Value;
							Proc[0].ROW = MENU_9XX_List[ITEM_976].Value;
							Proc[0].BAY = MENU_9XX_List[ITEM_977].Value;
							Proc[0].LEV = MENU_9XX_List[ITEM_978].Value;
							Proc[0].LOAD = MENU_9XX_List[ITEM_979].Value;
							
							Proc[1].FKNUM = MENU_9XX_List[ITEM_980].Value;
							Proc[1].ROW = MENU_9XX_List[ITEM_981].Value;
							Proc[1].BAY = MENU_9XX_List[ITEM_982].Value;
							Proc[1].LEV = MENU_9XX_List[ITEM_983].Value;
							Proc[1].LOAD = MENU_9XX_List[ITEM_984].Value;
							
							Proc[2].FKNUM = MENU_9XX_List[ITEM_985].Value;
							Proc[2].ROW = MENU_9XX_List[ITEM_986].Value;
							Proc[2].BAY = MENU_9XX_List[ITEM_987].Value;
							Proc[2].LEV = MENU_9XX_List[ITEM_988].Value;
							Proc[2].LOAD = MENU_9XX_List[ITEM_989].Value;
							
							Proc[3].FKNUM = MENU_9XX_List[ITEM_990].Value;
							Proc[3].ROW = MENU_9XX_List[ITEM_991].Value;
							Proc[3].BAY = MENU_9XX_List[ITEM_992].Value;
							Proc[3].LEV = MENU_9XX_List[ITEM_993].Value;
							Proc[3].LOAD = MENU_9XX_List[ITEM_994].Value;						

							for(int16_t  j = 0; j < 4 ; j++)		//최소한의 안전장치. 사용자 오입력 방지
							{
								if(Proc[j].BAY > *pPosiNumMax[TRAV1]) Proc[j].BAY = *pPosiNumMax[TRAV1];
								else if(Proc[j].BAY == 0) Proc[j].BAY = 1;								
								if(Proc[j].LEV > *pPosiNumMax[LIFT]) Proc[j].LEV = *pPosiNumMax[LIFT];
								else if(Proc[j].LEV == 0) Proc[j].LEV = 1;								
							}
						}
						else if(*pSelfTestMode == 4)
						{
							makeTestJob();
						}
					}
					
                    if (FK_STATE == FK_IDLE)
                    {
						flg_Dwork = 0;flg_Dwork2 = 0;//RHS190327
                        //STMC_DO.bit.FK1_SON = 0;
                        //STMC_DO.bit.FK2_SON = 0;
						
						//_INV_FORK1_INHB_ = 0;
						//_INV_FORK2_INHB_ = 0;
						
                    }      
                }
                else InvBkOffCnt++;
            }
            break;
        
        case    PRE_MOVE :    // START ///////////////////////////////////////////////////////////////////
            // -. Load/Unload 동작 과 화물 유무를 확인하여 계속 진행 또는 END로 이동 (FKNUM도 확인해야함)
            // 1. 화물 유무 확인하여 속도 설정
            // 2. STN or BAY, LEV, Load/Unload로 목적위치 값 Update(인버터에도 Update)
            // 3. 목적위치와 현재위치가 다른 INV만 BK OFF 후 MOVE 
            /*
            // 주행/승강 이동시간 및 거리 측정 (테스트)
            for (uint32_t i = 0 ; i < 4 ; i++)
            {   
                LiftMoveCnt[i] = 0;
                TravMoveCnt[i] = 0;
                LiftMoveMm[i] = 0; 
                TravMoveMm[i] = 0;
            }
            */
            for (uint32_t i = 0 ; i < 6 ; i ++)
            {
                AutoProcCntData[AutoProcCntNum][i] = 0;
            }
            AutoProcCntData[AutoProcCntNum][0] = AutoProcCnt;     // 동작 시간 측정
			
//             if (!ST_FCLR12)
//             {
//                 FaultRaise (33, 3);         //FLT33-3
//                 break;
//             }
			if (!ST_FCLR12)
			{
				if (cntFLT33_11++ > 100)
				{
					cntFLT33_11 = 0;
					FaultRaise (33, 3);     //FLT33-3
				}
				break;
			}
			cntFLT33_11 = 0;
            
            // 1. 화물유무 확인하여 승강/주행 속도 설정
            if (ST_GOX12) // 위치 이동 검토 필요
            {
                SpdData[LIFT] = SpdSet[LIFT][SS_AT_M];     // 화물 유
                SpdData[TRAV1] = SpdSet[TRAV1][SS_AT_M];
            }
            else
            {
                SpdData[LIFT] = SpdSet[LIFT][SS_AT_H];     // 화물 무
                SpdData[TRAV1] = SpdSet[TRAV1][SS_AT_H];
            }
        
            // 승강 상/하위치 확인
            if (Proc[ProcNum].LOAD == 1)
            {
                AddMM = *pLift_DnPosMm;                     // LOAD 작업
				
				if(Proc[ProcNum].STN)		//스테이션의 로딩작업 
				{
					if(*pLift_StnDnPosMm)	AddMM = *pLift_StnDnPosMm;
					else					AddMM = *pLift_DnPosMm;
				}
				else						AddMM = *pLift_DnPosMm;

				/////////////////////
				if(Proc[ProcNum].STN == 0)	//랙	RHS221031
				{
					if(*pflg_FkType == 4)		//3POS
					{
						if(((Proc[ProcNum].ROW == 1) || (Proc[ProcNum].ROW == 2)|| (Proc[ProcNum].ROW == 5)|| (Proc[ProcNum].ROW == 6)) && (Proc[ProcNum].STN == 0))    //HIGH 작업
						{
							AddMM += *pLift_UpPosMm_VRT;
						}
					}
					else
					{					
						if((Proc[ProcNum].ROW == 1 || Proc[ProcNum].ROW == 4) && (Proc[ProcNum].STN == 0))    //HIGH 작업
						{
							AddMM += *pLift_UpPosMm_VRT;
						}
					}
				}
				else						//스테이션
				{
					//스테이션에선 높이를 더해서 세팅 안함
					
					
				}
				////기존
				/*if(*pflg_FkType == 4)		//3POS
				{
					if(((Proc[ProcNum].ROW == 1) || (Proc[ProcNum].ROW == 2)|| (Proc[ProcNum].ROW == 5)|| (Proc[ProcNum].ROW == 6)) && (Proc[ProcNum].STN == 0))    //HIGH 작업
					{
						AddMM += *pLift_UpPosMm_VRT;
					}
				}
				else
				{					
					if((Proc[ProcNum].ROW == 1 || Proc[ProcNum].ROW == 4) && (Proc[ProcNum].STN == 0))    //HIGH 작업
					{
						AddMM += *pLift_UpPosMm_VRT;
					}
				}*/				
				
				_INV_LIFT_LSUD_ = 0;                        // 하위치 (도그타입)
                if ((Proc[ProcNum].FKNUM & 1) && ST_GOX1)
                {
                    FaultRaise (63, 3);                     // FLT63-3
                    break;
                }
                if ((Proc[ProcNum].FKNUM & 2) && ST_GOX2)
                {
                    FaultRaise (63, 5);                     // FLT63-5                      
                    break;
                }
            }
            else if (Proc[ProcNum].LOAD == 2)
            {
//                AddMM = *pLift_UpPosMm;                     // UNLOAD 작업

				if(Proc[ProcNum].STN)		//스테이션의 언로딩작업 
				{
					if(*pLift_StnUpPosMm)	AddMM = *pLift_StnUpPosMm;
					else					AddMM = *pLift_UpPosMm;
				}
				else						AddMM = *pLift_UpPosMm;

	
				/////////////////////
				if(Proc[ProcNum].STN == 0)	//랙	RHS221031
				{
					if(*pflg_FkType == 4)		//3POS
					{
						if(((Proc[ProcNum].ROW == 1) || (Proc[ProcNum].ROW == 2)|| (Proc[ProcNum].ROW == 5)|| (Proc[ProcNum].ROW == 6)) && (Proc[ProcNum].STN == 0))    //HIGH 작업
						{
							AddMM += *pLift_UpPosMm_VRT;
						}
					}
					else
					{
						if((Proc[ProcNum].ROW == 1 || Proc[ProcNum].ROW == 4) && (Proc[ProcNum].STN == 0))    //HIGH 작업
						{
							AddMM += *pLift_UpPosMm_VRT;
						}
					}
				}
				else
				{
					
					
				}
				
                _INV_LIFT_LSUD_ = 1;                        // 상위치 (도그타입)
				
				Stamp_FState[0] = Proc[ProcNum].FKNUM;
				Stamp_FState[1] = Proc[ProcNum].ROW * 100000 + Proc[ProcNum].BAY * 1000 + Proc[ProcNum].LEV * 1;
				Stamp_FState[2] = ST_GOX1 * 100 + ST_GOX2;
                if ((Proc[ProcNum].FKNUM & 1) && !ST_GOX1)
                {
                    FaultRaise (63, 4);                     // FLT63-4
                    break;
                }
                if ((Proc[ProcNum].FKNUM & 2) && !ST_GOX2)
                {
                    FaultRaise (63, 6);                     // FLT63-6
                    break;
                }
                if (Proc[ProcNum].STN == 0)     // 스페셜랙 확인
                {
					if(*pSRACK_MAX != 0)	//RHS200814
					{
						/////////////////////CPF/////////////////////////////       //RHS190123
						/*if(*pRvsSpcialRack)//GOXH에 감지되는 화물이 일반화물(대다수의)인 경우
						{
							if ((Proc[ProcNum].FKNUM & FK1) && ST_GOXH1)
							{
								if (ChkSRack2(Proc[ProcNum].ROW, Proc[ProcNum].BAY, Proc[ProcNum].LEV))
								{
									FaultRaise (23, 1);      // FLT23-1
									break;
								}
							}
							
							else if ((Proc[ProcNum].FKNUM & FK1) && ST_GOXM1)
							{
								if (!ChkSRack2(Proc[ProcNum].ROW, Proc[ProcNum].BAY, Proc[ProcNum].LEV))
								{
									FaultRaise (23, 3);      // FLT23-3
									break;
								}
							}
							
							
							if ((Proc[ProcNum].FKNUM & FK2) && ST_GOXH2)
							{
								if (ChkSRack2(Proc[ProcNum].ROW, (Proc[ProcNum].BAY - 1), Proc[ProcNum].LEV))
								{
									FaultRaise (23, 2);      // FLT23-2
									break;
								}
							} 
						}    
						else*/
						{
							if ((Proc[ProcNum].FKNUM & FK1) && ST_GOXH1)
							{
								if (!ChkSRack2(Proc[ProcNum].ROW, Proc[ProcNum].BAY, Proc[ProcNum].LEV))
								{
									FaultRaise (23, 1);      // FLT23-1
									break;
								}
							}
							else if ((Proc[ProcNum].FKNUM & FK1) && ST_GOXM1)
							{
								if (!ChkSRack2(Proc[ProcNum].ROW, Proc[ProcNum].BAY, Proc[ProcNum].LEV))
								{
									FaultRaise (23, 3);      // FLT23-3
									break;
								}
							}
						   
							if ((Proc[ProcNum].FKNUM & FK2) && ST_GOXH2)
							{
								if (!ChkSRack2(Proc[ProcNum].ROW, (Proc[ProcNum].BAY - 1), Proc[ProcNum].LEV))
								{
									FaultRaise (23, 2);      // FLT23-2
									break;
								}
							} 
							/////////////////////////////////// GOXM2 추가 필요 ////////////////////////////////
													
							 //////////////////////////////////////////////////////////////////////////////////////                      
						}
					}
                }                                 
            }
            else                                            // 이동작업
            {
                if (ST_GOX12)
                {
                    AddMM = *pLift_UpPosMm;                 // 화물 유
                    _INV_LIFT_LSUD_ = 1;                    // 상위치 (도그타입)
                }
                else
                {
                    AddMM = *pLift_DnPosMm;                 // 화물 무
                    _INV_LIFT_LSUD_ = 0;                    // 하위치 (도그타입)
                }
            }
            
            // 스테이션, 랙 작업 확인
            if (Proc[ProcNum].STN != 0)   // 스테이션 작업
            {
                POS_CONTROL[LIFT] = STN_INFO[Proc[ProcNum].STN].LIFT_MM + AddMM;
				if(Proc[ProcNum].FKNUM == FK2)//포크2 단독 작업		//RHS220627
				{
					POS_CONTROL[TRAV1] = STN_INFO[Proc[ProcNum].STN].TRAV_MM + *pFk1toFk2Mm;   // FK2 작업일 경우
				}
				else
				{
					POS_CONTROL[TRAV1] = STN_INFO[Proc[ProcNum].STN].TRAV_MM;
				}
//                POS_CONTROL[TRAV1] = STN_INFO[Proc[ProcNum].STN].TRAV_MM;
                _INV_LIFT_STN_ = 1;                         // 스테이션 도그 확인 (도그타입)
            }
            else    // 렉 작업
            {
                POS_CONTROL[LIFT] = POSI_MM[LIFT][Proc[ProcNum].LEV] + AddMM;
                if (Proc[ProcNum].FKNUM != FK2)                                       
                    POS_CONTROL[TRAV1] = POSI_MM[TRAV1][Proc[ProcNum].BAY];              // FK1 작업 or FK1,2 동시 작업일 경우
                else
                    POS_CONTROL[TRAV1] = POSI_MM[TRAV1][Proc[ProcNum].BAY] + *pFk1toFk2Mm;   // FK2 작업일 경우
                _INV_LIFT_STN_ = 0;                         // 스테이션 도그 확인 (도그타입)
            }

            if (*pCtrlType[LIFT] == 0)       // DOG TYPE
            {
                if (labs(POS_CONTROL[LIFT] - POS_STATE[LIFT]) < ((*pLift_UpPosMm - *pLift_DnPosMm) + *pPosiTolerance[LIFT] + *pPosiTolerance[LIFT]))
                {
                    SpdData[LIFT].SPEED = *pCreepSpd[LIFT];
                }
            }
            
            /*
            // 승강 이동시간 및 거리 계산 (테스트)
            MoveTimeMm[LIFT][0][0] = ((float) SpdSet[LIFT][0].SPEED / 60.f) / SpdSet[LIFT][0].fACC;                      // 가속시간 (jerktiem 제외)
            MoveTimeMm[LIFT][1][0] = MoveTimeMm[LIFT][0][0] * ((float) SpdSet[LIFT][0].SPEED / 60.f) * 0.5f * 1000.f;       // 가속거리
            MoveTimeMm[LIFT][0][0] += 0.3f;                                                                              // 가속시간 (JerkTime 포함)
            MoveTimeMm[LIFT][2][0] = MoveTimeMm[LIFT][0][0] * 100.f;                                                     // 가속카운트
            
            MoveTimeMm[LIFT][0][2] = ((float) SpdSet[LIFT][0].SPEED / 60.f) / SpdSet[LIFT][0].fDEC;                      // 감속속시간 (jerktiem 제외)
            MoveTimeMm[LIFT][1][2] = MoveTimeMm[LIFT][0][2] * ((float) SpdSet[LIFT][0].SPEED / 60.f) * 0.5f * 1000.f;       // 가속거리
            MoveTimeMm[LIFT][0][2] += 0.3f;                                                                              // 가속시간 (JerkTime 포함)                                                                                                           
            MoveTimeMm[LIFT][2][2] = MoveTimeMm[LIFT][0][2] * 100.f;                                                     // 가속카운트
            
            MoveTimeMm[LIFT][1][1] = (float)(abs(*pPOS_CONTROL[TRAV1] - *pPOS_STATE[TRAV1])) - MoveTimeMm[LIFT][1][0] - MoveTimeMm[LIFT][1][2];
            MoveTimeMm[LIFT][0][1] = MoveTimeMm[LIFT][1][1] / ((float) SpdSet[LIFT][0].SPEED / 60.f);
            MoveTimeMm[LIFT][2][1] = MoveTimeMm[LIFT][0][1] * 100.f;
            
            MoveTimeMm[LIFT][0][3] = MoveTimeMm[LIFT][0][0] + MoveTimeMm[LIFT][0][1] + MoveTimeMm[LIFT][0][2];
            MoveTimeMm[LIFT][1][3] = MoveTimeMm[LIFT][1][0] + MoveTimeMm[LIFT][1][1] + MoveTimeMm[LIFT][1][2];
            MoveTimeMm[LIFT][2][3] = MoveTimeMm[LIFT][2][0] + MoveTimeMm[LIFT][2][1] + MoveTimeMm[LIFT][2][2];
            */
            
            // 승강 출발 딜레이 시간 확인
            
            if (*pLtTrSeqc)
            {
                LiftDelayCnt = ChkLiftDelay();
            }
            else
            {
                LiftDelayCnt = 0;
            }
        
/*            
            // 3. 함수
            if (!ChkTPR(LIFT))
            {
                _INV_LIFT_MTSEL_ = 1;
#ifdef __USE_MDX                
                if (*pCtrlType[LIFT])
                {
                    _INV_LIFT_STOP_ = 1;                              // 승강INV BK OFF
                    if (LiftDelayCnt-- == 0) _INV_LIFT_START_ = 1;    // 승강INV START                
                }
                else        // 도그타입
                {
                    LtMdxDogProcStart = 1;
                }
#elif  __USE_HIMC
                _INV_LIFT_STOP_ = 1;                              // 승강INV BK OFF
                if (LiftDelayCnt-- == 0) _INV_LIFT_START_ = 1;    // 승강INV START
#endif                
                
            }
            
            if (!ChkTPR(TRAV1))
            {
                _INV_TRAV1_MTSEL_ = 1;
#ifdef  __USE_MDX_FK                
                if (McRdy[TRAV1] == 1)
                {
                    _INV_TRAV1_STOP_ = 1;                             // 주행INV BK OFF
                    _INV_TRAV1_START_ = 1;                            // 주행INV START
                }
                else
                    break;
#else
                _INV_TRAV1_STOP_ = 1;                             // 주행INV BK OFF
                _INV_TRAV1_START_ = 1;                            // 주행INV START
#endif                
            }
            */
            

            if (!ChkTPR(LIFT))
            {
                _INV_LIFT_MTSEL_ = 1;
            }
            
            if (!ChkTPR(TRAV1))
            {
                _INV_TRAV1_MTSEL_ = 1;
            }
                        
#ifdef  __USE_STMC            
            switch (Proc[ProcNum].FKNUM)
            {
                case 1 : STMC_DO.bit.FK1_SON = 1;   break;
                case 2 : STMC_DO.bit.FK2_SON = 1;   break;
                case 3 : STMC_DO.bit.FK1_SON = 1;
                         STMC_DO.bit.FK2_SON = 1;   break;
            }
#endif            
            /*
            // 주행/승강 이동시간 및 거리 측정 (테스트)
            LiftMoveMm[ProcNum] = POS_CONTROL[LIFT] - POS_STATE[LIFT]; 
            TravMoveMm[ProcNum] = POS_CONTROL[TRAV1] - POS_STATE[TRAV1];
            */
            TimeOverCnt = 0;
            ProcStep = PRE_MOVE2;
        
            break;
        case    PRE_MOVE2 :
       //////////////////////////////////////////////////////
			//	포크1작업,							언로딩명령						화물1 있음
			//if((Proc[ProcNum].FKNUM == FK1) /*&& (Proc[ProcNum].LOAD == 2)*/ && ST_GOX1)
			/*{
					if (Proc[ProcNum].STN != 0)   // 스테이션 작업
				{
					POS_CONTROL[LIFT] = STN_INFO[Proc[ProcNum].STN].LIFT_MM + *pLift_UpPosMm;
				}
				else
				{
					POS_CONTROL[LIFT] = POSI_MM[LIFT][Proc[ProcNum].LEV] + *pLift_UpPosMm;
				}	
			}*/
		
            if (!ChkTPR(LIFT))
            {
#ifdef __USE_MDX                
                if (*pCtrlType[LIFT])
                {
                    _INV_LIFT_STOP_ = 1;                              // 승강INV BK OFF
                    if (LiftDelayCnt-- <= 0) _INV_LIFT_START_ = 1;    // 승강INV START                
                }
                else        // 도그타입
                {
                    LtMdxDogProcStart = 1;
                }
#elif  __USE_HIMC
                if (*pCtrlType[LIFT])
                {
                    _INV_LIFT_STOP_ = 1;                              // 승강INV BK OFF
                    if (LiftDelayCnt-- <= 0) _INV_LIFT_START_ = 1;    // 승강INV START
                }
#endif                            
            }
            
            if (!ChkTPR(TRAV1))
            {
#ifdef  __USE_MDX_FK                
//                if (McRdy[TRAV1] == 1)
                {
                    _INV_TRAV1_STOP_ = 1;                             // 주행INV BK OFF
                    _INV_TRAV1_START_ = 1;                            // 주행INV START
//                    MCU_DO.bit.T2EN = 1;
                }
//                else
//                    break;
#else
                _INV_TRAV1_STOP_ = 1;                             // 주행INV BK OFF
                _INV_TRAV1_START_ = 1;                            // 주행INV START
#endif                
            }
			
            //MCU_DO.bit.T2EN = 1;        //RHS200204
            TimeOverCnt = 0;
			TimeDelayCnt = 0;
            cntFlt95_15 = 0;
            ProcStep = MOVE;       
			if(ChkTPR(LIFT) && ChkTPR(TRAV1))		//RHS220916
			{	
				ProcStep = MOVE_STOP;
				break;
			}			
            break;
        
		case    MOVE :    // MOVE ///////////////////////////////////////////////////////////////////
            //승강인버터, 주행인버터가 목적위치에 도착하면 START OFF 후 FK_OUT
        
            if (ChkTPR(LIFT) && _INV_LIFT_TPR_ && !_INV_LIFT_MTTN_)
            {
                _INV_LIFT_START_ = 0;             // 승강INV START OFF
				
#ifdef  __USE_MDX
                if (*pCtrlType[LIFT] == 0)
                    LtMdxDogProcStart = 0;
#endif                
				if (*_BKOFFCNT_ == 0)
					_INV_LIFT_STOP_ = 0;              // 고속 서보제어에서는 사용안했음.
				//PosiTolerance2[LIFT] = *pPosiTolerance[LIFT] + *pLtHysteresis/*PosiHysteresis[LIFT]*/;//RH230404
            }
            else
            {
                LiftMoveCnt[ProcNum]++;     // 테스트중
                
                if (*pCtrlType[LIFT])
                {                
                    if (LiftDelayCnt-- <= 0) _INV_LIFT_START_ = 1;    // 승강INV START ON
                }
            }
        
            if (ChkTPR(TRAV1) && _INV_TRAV1_TPR_ && !_INV_TRAV1_MTTN_)
            {
                _INV_TRAV1_START_ = 0;            // 주행INV START OFF
                //MCU_DO.bit.T2EN = 0;
#ifdef  __USE_MDX_FK
                _INV_TRAV1_STOP_ = 0;
				//PosiTolerance2[TRAV1] = *pPosiTolerance[TRAV1] + *pTrHysteresis/*PosiHysteresis[LIFT]*/;//RHS171007
#else                
				if (*_BKOFFCNT_ == 0)
					_INV_TRAV1_STOP_ = 0;               // 서보제어 에서는 사용안했음.
				
#endif                
            }
            else    TravMoveCnt[ProcNum]++;                     // 테스트중
            Stamp_FState[0] = 1;
            if ((!_INV_LIFT_START_ && !_INV_TRAV1_START_ && ChkTPR(LIFT) && ChkTPR(TRAV1))  // 승강, 주행 정위치 도착
			|| (!_INV_LIFT_MTTN_ && !_INV_TRAV1_MTTN_ && ChkTPR(LIFT) && ChkTPR(TRAV1)))
            {	
				//RHS230405 if((MDX61B.STATE1[TRAV1].bit.BK_OP == 0) && (UBkStep == 0))	//RHS171015
				{
					AutoProcCntData[AutoProcCntNum][1] = AutoProcCnt;     // 동작 시간 측정
					_INV_LIFT_START_ = 0;	_INV_TRAV1_START_ = 0;
					TimeOverCnt = 0;
                    TimeDelayCnt = 0;
                    cntDstlr = 0;//RHS171010
					TrOverrunCnt2 = 0;
                    FkDlyCnt = *pFkDlyCnt1 + (int32_t)((float)(LevNum - 1)*(float)FkDlyCntd);
                    ProcStep = MOVE_STOP;
					_INV_LIFT_STOP_ = 0;
					_INV_TRAV1_STOP_ = 0;
                    _SC_MOVE_CNT_ = 0;
//                    MCU_DO.bit.T2EN = 0;
					break;
				}
            }
			Stamp_FState[0] = 2;
            if(_SC_MOVE_CNT_++ > 500)   //RHS20200204 (5초)
            {
				Stamp_FState[0] = 2;
                if (!_INV_LIFT_START_ && !_INV_TRAV1_START_)      // hsh171108
                {
/*                    if (cntFlt95_15++ > 500)
                    {
                        FaultRaise (77, 6);    //FLT77-6
                        break;
                    }
*/                
					Stamp_FState[0] = 3;
                    if (TimeDelayCnt++ > 500)   //5초대기    //hsh180409
                    {
                        //if (!ChkTPR(TRAV1))
                        {
							Stamp_FState[0] = 4;
                            if (!((POS_CONTROL[TRAV1] + *pPosiTolerance[TRAV1] >= POS_STATE[TRAV1])		//RHS221024
                              &&(POS_CONTROL[TRAV1] - *pPosiTolerance[TRAV1] <= POS_STATE[TRAV1])))		//RHS221024
                            {
                                ProcStep = PRE_MOVE;
                                if (TrOverrunCnt2++ >= 3)
                                {
                                    FaultRaise (77, 5);     // FLT77-5
                                }
                            }
                            /*else
                            {
                                FaultRaise (77, 4);  // FLT77-4
                            }*/
                            break;                                    
                        }
                    }			
                }
                else
                    cntFlt95_15 = 0;
            }    
            break;
			
		case    MOVE_STOP : //hsh180309
            
            if (TimeDelayCnt++ > FkDlyCnt)
            {
                TimeDelayCnt = 0;
                
                if (!ChkTPR(TRAV1))
                {
                    if ((POS_CONTROL[TRAV1] + 50 >= POS_STATE[TRAV1])
                      &&(POS_CONTROL[TRAV1] - 50 <= POS_STATE[TRAV1]))
                    {
                        ProcStep = PRE_MOVE;
                        if (TrOverrunCnt++ >= 3)        // 오버런 카운트
                        {
                            FaultRaise (77, 3);     //FLT77-3
                        }
                    }
                    else
                    {
                        FaultRaise (77, 2);  // FLT77-2
                    }
                    break;
                }
                TrOverrunCnt = 0;
//                MCU_DO.bit.T2EN = 0;
                if (Proc[ProcNum].LOAD == 0)
                    ProcStep = FIN;             // 이동 명령 -> 작업종료
                else
                    ProcStep = PRE_FK_OUT;      // 그외 명령
            }
            break;
        
        case    PRE_FK_OUT :    // PRE_FK_OUT ///////////////////////////////////////////////////////////////////
            // 1. FKNUM, 방향 확인하여 포크인버터 SON
            // 2. FKNUM와 ROW 확인하여 ST인터록, 이중입고 센서 확인 후 승강인버터 BK OFF 및 포크인버터 동작
			Cnt_Dstlr_chk = 0;//RHS171012
//            _INV_TRAV1_MTSEL_ = 2;
//            MCU_DO.bit.T2EN = 0;
        
            if (!ST_FCLR12)
            {
                FaultRaise (33, 4);     //FLT33-4
                break;
            }
			
            if (Proc[ProcNum].FKNUM & 1)
            {
                
#ifdef  __USE_MDX
                if (!(((POS_CONTROL[TRAV1] + ((*pPosiTolerance[TRAV1]) + *pTrHysteresis/*PosiHysteresis[TRAV1]*/)) >= POS_STATE[TRAV1])//RHS171007
                 && ((POS_CONTROL[TRAV1] - ((*pPosiTolerance[TRAV1]) + *pTrHysteresis/*PosiHysteresis[TRAV1]*/)) <= POS_STATE[TRAV1])))
#else 
                if (!flg_TPos)
#endif                
                {
                    FaultRaise (75, 1);     //FLT75-1
                    break;
                }
            }
            if (!_INV_LIFT_LSUD_ && !flg_LDPos)
			{
				FaultRaise (74, (flg_Lstn2+20));   //FLT74-1   --- FLT75-21(하위치)  FLT74-22(상위치)
				break;
			}
			if (_INV_LIFT_LSUD_ && !flg_LUPos)
			{
				FaultRaise (74, 2);   //FLT74-2
				break;
			}
            // 절대위치센서 적용시 도그 확인
            if ((*pPosDogChk & 2) && !flg_TPos2)
            {
                FaultRaise (75, 3);                //FLT75-3
                break;
            }
                 
            if (*pPosDogChk & 1)                                    // 정위치 도그 체크 사용 시  - HHT - CONTROL - 20  : POS DOG CHECK
			{
				if (!_INV_LIFT_LSUD_ && !flg_LDPos2)
				{
					FaultRaise (74, 5);   //FLT74-5
					break;
				}
				
                if (_INV_LIFT_LSUD_ && !flg_LUPos2)
				{
					FaultRaise (74, 6);   //FLT74-6
					break;
				}
			}
	
			/*if(*pLift_UpPosMm_VRT)
			{		
				if(Proc[ProcNum].STN == 0)//랙 작업
				{
					if((Proc[ProcNum].ROW == 1) || (Proc[ProcNum].ROW == 4))    //RHS190810
					{
						_INV_TRAV1_MTSEL_ = 4;
					}
					else if((Proc[ProcNum].ROW == 2) || (Proc[ProcNum].ROW == 3))
					{   
						_INV_TRAV1_MTSEL_ = 2;
					}
					else
					{
						//에러 처리
					}
				}
				else//스테이션 위치       //RHS200113
				{
					if((STN_INFO[Proc[ProcNum].STN].ROW == 1) || (STN_INFO[Proc[ProcNum].STN].ROW == 4))
						_INV_TRAV1_MTSEL_ = 4;
					else if((STN_INFO[Proc[ProcNum].STN].ROW == 2) || (STN_INFO[Proc[ProcNum].STN].ROW == 3))
						_INV_TRAV1_MTSEL_ = 2;    
					else
					{
						//에러 처리
					}
				}
			}		
			*/
            if ((Proc[ProcNum].STN == 0) || (CVOK[STN_INFO[Proc[ProcNum].STN].INTERLOCK]
                ) || (*pStnItlType == 1))//랙작업 or 스테이션 가능신호 or 스테이션
            {
                UpdateFkControl();

                if (Proc[ProcNum].STN != 0)      // 스테이션 작업
                {
                    CVNO[STN_INFO[Proc[ProcNum].STN].INTERLOCK] = 1;
                    
                    if (*pStnDstlrFlt)
                        flgDstl = ChkDSTL();
                    else
                        flgDstl = 0;
                }
                else                        // 렉작업
                {
                    flgDstl = ChkDSTL();    // UpdateFkControl 후 실행해야 함.
                }
            
                if (!flgDstl)//이중입고센서 감지안됨
                {
                    if (cntDstlr++ > 20)//RHS171010
					{
//						if (McRdy[TRAV1] == 2)
						{
							FK_STATE = FK_AUTO;
							FkAutoStep = 0;
							TimeOverCnt = 0;
							TimeDelayCnt = 0;
							cntFkOut = 0;
							ProcStep = FK_OUT;
							cntDstlr = 0;//
						}
					}
                }
                else//이중입고 센서 감지됨
                {
                    cntDstlr = 0;//RHS171010
									
                    if (TimeOverCnt++ > *_DSTTIMEOVERCNT_)
                    {                            
                        if ((flgDstl & 0xF0) == 0x10)
                        {
                            if (*pHomeRtnFlt)
                                HomeRtnFltCode = 60 | ((flgDstl & 0xF) << 16);      // FLT60
                            else
                                FaultRaise (60, (flgDstl & 0xF));                   // FLT60
                            break;
                        }
                        else
                        {
                            if (*pHomeRtnFlt)
                                HomeRtnFltCode = 61 | ((flgDstl & 0xF) << 16);      // FLT61
                            else
                                FaultRaise (61, (flgDstl & 0xF));                   // FLT61
                            break;
                        }
                    }				
                }
            }
            else
            {
                if (TimeOverCnt++ > *_STNTIMEOVERCNT_)
                {
                    if (*pHomeRtnFlt)
                        HomeRtnFltCode = 82 | (1 << 16);    // FLT82-1
                    else
                        FaultRaise(82, 1);                  // FLT82-1
                }
            }
            
            break;
        
        case    FK_OUT :    // FK_OUT  ///////////////////////////////////////////////////////////////////
			////RHS171012
            /* hsh171111
			Cnt_Dstlr_chk++;
			if(Cnt_Dstlr_chk <= 10)		//100ms
			{	
				if (Proc[ProcNum].STN == 0)      // 랙 작업
				{
						flgDstl = ChkDSTL();    //이중입고 센서 체크
				}
				if(flgDstl)
				{		
					if ((flgDstl & 0xF0) == 0x10)
					{
						FaultRaise (67, (flgDstl & 0xF));                   // FLT67
						break;
					}
					else
					{
						FaultRaise (68, (flgDstl & 0xF));                   // FLT68
						break;
					}
				}
			}*/
//            MCU_DO.bit.T2EN = 0;
            if (*pFkOutGwlrFltCnt != 0)
            {
                if (cntFkOut++ >= *pFkOutGwlrFltCnt)
                {
                    int32_t FkOutDir = 0;
                    int32_t FkLR = 0;
                    
                    switch (*pflg_FkType & 0x6)
                    {
                        case    0 :     // SD
                            FkLR = 1;
                            break;
                            
                        case    2 :     // DD
                            FkLR = 2;
                            break;
                            
                        case    4 :     // DD 3POS
                        case    6 :     // TD  
                            FkLR = 3;
                            break;
                    }
                    
                    if (Proc[ProcNum].STN != 0)		// STATION
                    {
                        if (STN_INFO[Proc[ProcNum].STN].ROW <= FkLR)
                            FkOutDir = 1;
                        else
                            FkOutDir = 2;
                    }
                    else                            // RACK
                    {    
                        if (Proc[ProcNum].ROW <= FkLR)
                            FkOutDir = 1;
                        else
                            FkOutDir = 2;
                    }                
                    
                    if (FkOutDir == 1)
                    {
                        if (!(MKY43.GM[SA_STS1][0] & 0x8))	// GWR1
                        {
                            FaultRaise (20, 6);     // FLT20-6
                            break;
                        }

                    }                                
                    else if (FkOutDir == 2)
                    {
                        if (!(MKY43.GM[SA_STS1][0] & 0x4))	// GWL1
                        {
                            FaultRaise (20, 5);     // FLT20-5
                            break;
                        }
                    }
                    cntFkOut = *pFkOutGwlrFltCnt;                    
                }                    
            }

            
			// 포크인버터 동작 완료 확인
#ifdef  __USE_MDX        
 //           if (JerkTime[LIFT] != uLtJerkTime2)    SetLtJerkTime(uLtJerkTime2);   // JERK TIME 변경
#endif           
            if (FK_STATE == FK_IDLE)             
            {                
                TimeOverCnt = 0;
                AutoProcCntData[AutoProcCntNum][2] = AutoProcCnt;     // 동작 시간 측정
                if(*pFkDlyCnt3 == 0)
                    *pFkDlyCnt3 = 25;
                if (TimeDelayCnt++ >= *pFkDlyCnt3)
                {
                    ProcStep = PRE_FK_LIFT;
                    TimeDelayCnt = 0;
                }
            }
            if (TimeOverCnt++ > *_FKTIMEOVERCNT_)   FaultRaise(81, 1);      // FLT81-1
            break;
        
        case    PRE_FK_LIFT :    // PRE_LIFT ///////////////////////////////////////////////////////////////////
            // LOAD/UNLOAD 확인후 승강 목적위치 변경 및 START
        
            if (Proc[ProcNum].FKNUM & 1)
            {
                if (!flg_TPos)
                {
                    FaultRaise (75, 5);     //FLT75-5
                    break;
                }
            }
			uint16_t changed_Fktype;
			
			if(*pChk_AT_FK_DIR)		//랙 순서 변경시	
				changed_Fktype = POS3_SINGLE;
			else 
				changed_Fktype = *pflg_FkType;
			
            switch (changed_Fktype & 0x6)
            {
                case    0 :     // SD
                    if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 1))
                      || (Proc[ProcNum].ROW == 1))                     
                    {
                        if ((ForkSel & FK1) && (!ST_FEL1))
                        {
                            FaultRaise (33, 5);  //FLT33-5
                            break;
                        }
                        if ((ForkSel & FK2) && (!ST_FEL2))
                        {
                            FaultRaise (33, 6);  //FLT33-6
                            break;
                        }
                    }
                    else if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 2))
                           || (Proc[ProcNum].ROW == 2))
                    {
                        if ((ForkSel & FK1) && (!ST_FER1))
                        {
                            FaultRaise (33, 7);  //FLT33-7
                            break;
                        }
                        if ((ForkSel & FK2) && (!ST_FER2))
                        {
                            FaultRaise (33, 8);  //FLT33-8
                            break;
                        }
                    }                    
                    break;
                    
                case    2 :     // DD
                    if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 1))
                      || (Proc[ProcNum].ROW == 1))
                    {
                        if ((ForkSel & FK1) && (!ST_FEL1))
                        {
                            FaultRaise (33, 5);  //FLT33-5
                            break;
                        }
                        if ((ForkSel & FK2) && (!ST_FEL2))
                        {
                            FaultRaise (33, 6);  //FLT33-6
                            break;
                        }
                    }
                    else if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 2))
                           || (Proc[ProcNum].ROW == 2))
                    {
                        if ((ForkSel & FK1) && (!ST_FHL1))
                        {
                            FaultRaise (33, 19);  //FLT33-19
                            break;
                        }
						if(*pLift_UpPosMm_VRT)
						{
							if ((ForkSel & FK2) && (!ST_FHL1))
							{
								FaultRaise (33, 19);  //FLT33-19
								break;
							}
						}
						else
						{
							if ((ForkSel & FK2) && (!ST_FHL2))
							{
								FaultRaise (33, 20);  //FLT33-20
								break;
							}
						}
                    }
                    else if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 3))
                           || (Proc[ProcNum].ROW == 3))
                    {
                        if ((ForkSel & FK1) && (!ST_FHR1))
                        {
                            FaultRaise (33, 21);  //FLT33-21
                            break;
                        }
						if(*pLift_UpPosMm_VRT)
						{
							if ((ForkSel & FK2) && (!ST_FHR1))
							{
								FaultRaise (33, 21);  //FLT33-21
								break;
							}
						}
						else
						{
							if ((ForkSel & FK2) && (!ST_FHR2))
							{
								FaultRaise (33, 22);  //FLT33-22
								break;
							}
						}
                    }                
                    else if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 4))
                           || (Proc[ProcNum].ROW == 4))
                    {
                        if ((ForkSel & FK1) && (!ST_FER1))
                        {
                            FaultRaise (33, 7);  //FLT33-7
                            break;
                        }
                        if ((ForkSel & FK2) && (!ST_FER2))
                        {
                            FaultRaise (33, 8);  //FLT33-8
                            break;
                        }
                    }                    
                    break;
                    
                case    4 :     // DD 3POS
                case    6 :     // TD
					if(*pChk_AT_FK_DIR)
					{
						switch(*pflg_FkType)
						{
							case    0 :     // SD
								if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 1))
								  || (Proc[ProcNum].ROW == 1))                     
								{
									if ((ForkSel & FK1) && (!ST_FEL1))
									{
										FaultRaise (33, 5);  //FLT33-5
										break;
									}
									if ((ForkSel & FK2) && (!ST_FEL2))
									{
										FaultRaise (33, 6);  //FLT33-6
										break;
									}
								}
								else if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 2))
									   || (Proc[ProcNum].ROW == 2))
								{
									if ((ForkSel & FK1) && (!ST_FER1))
									{
										FaultRaise (33, 7);  //FLT33-7
										break;
									}
									if ((ForkSel & FK2) && (!ST_FER2))
									{
										FaultRaise (33, 8);  //FLT33-8
										break;
									}
								}                    
								break;
								
							case    2 :     // DD
								if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 1))
								  || (Proc[ProcNum].ROW == 1))
								{
									if ((ForkSel & FK1) && (!ST_FEL1))
									{
										FaultRaise (33, 5);  //FLT33-5
										break;
									}
									if ((ForkSel & FK2) && (!ST_FEL2))
									{
										FaultRaise (33, 6);  //FLT33-6
										break;
									}
								}
								else if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 2))
									   || (Proc[ProcNum].ROW == 2))
								{
									if(*pLift_UpPosMm_VRT)
									{
										if ((ForkSel & FK2) && (!ST_FHL1))
										{
											FaultRaise (33, 19);  //FLT33-19
											break;
										}
									}
									else
									{
										if ((ForkSel & FK1) && (!ST_FHL1))
										{
											FaultRaise (33, 19);  //FLT33-19
											break;
										}
										if ((ForkSel & FK2) && (!ST_FHL2))
										{
											FaultRaise (33, 20);  //FLT33-20
											break;
										}
									}
								}
								else if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 3))
									   || (Proc[ProcNum].ROW == 3))
								{
									if(*pLift_UpPosMm_VRT)
									{
										if ((ForkSel & FK2) && (!ST_FHR1))
										{
											FaultRaise (33, 21);  //FLT33-21
											break;
										}
									}
									else
									{
										if ((ForkSel & FK1) && (!ST_FHR1))
										{
											FaultRaise (33, 21);  //FLT33-21
											break;
										}
										if ((ForkSel & FK2) && (!ST_FHR2))
										{
											FaultRaise (33, 22);  //FLT33-22
											break;
										}
									}
								}                
								else if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 4))
									   || (Proc[ProcNum].ROW == 4))
								{
									if ((ForkSel & FK1) && (!ST_FER1))
									{
										FaultRaise (33, 7);  //FLT33-7
										break;
									}
									if ((ForkSel & FK2) && (!ST_FER2))
									{
										FaultRaise (33, 8);  //FLT33-8
										break;
									}
								}                    
								break;
							case    4 :     // DD 3POS		추가 필요
							case	6 :		//
								break;
						}
					}
					else
					{
				
						if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 1))
						  || (Proc[ProcNum].ROW == 1))
						{
							if ((ForkSel & FK1) && (!ST_FEL1))
							{
								FaultRaise (33, 5);  //FLT33-5
								break;
							}

							if ((ForkSel & FK2) && (!ST_FEL2))
							{
								FaultRaise (33, 6);  //FLT33-6
								break;
							}

						}
						else if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 2))
							   || (Proc[ProcNum].ROW == 2))
						{
							if ((ForkSel & FK1) && (!ST_FML1))//RHS180709
							{
								FaultRaise (33, 19);  //FLT33-19    
								break;
							}
							if ((ForkSel & FK2) && (!ST_FML2))//RHS180709
							{
								FaultRaise (33, 20);  //FLT33-20
								break;
							}
						}
						else if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 3))
							   || (Proc[ProcNum].ROW == 3))
						{
							if ((ForkSel & FK1) && (!ST_FHL1))
							{
								FaultRaise (33, 23);  //FLT33-23
								break;
							}
							if(*pflg_FkType == 4)		//3POS
							{
								if ((ForkSel & FK2) && (!ST_FHL1))
								{
									FaultRaise (33, 24);  //FLT33-24
									break;
								}
							}
							else
							{
								if ((ForkSel & FK2) && (!ST_FHL2))
								{
									FaultRaise (33, 24);  //FLT33-24
									break;
								}
							}
						}                
						else if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 4))
							   || (Proc[ProcNum].ROW == 4))
						{
							if ((ForkSel & FK1) && (!ST_FHR1))//RHS180709
							{
								FaultRaise (33, 25);  //FLT33-25
								break;
							}
							if(*pflg_FkType == 4)		//3POS
							{
								if ((ForkSel & FK2) && (!ST_FHR1))//RHS180709
								{
									FaultRaise (33, 26);  //FLT33-26
									break;
								}
							}
							else
							{
								if ((ForkSel & FK2) && (!ST_FHR2))//RHS180709
								{
									FaultRaise (33, 26);  //FLT33-26
									break;
								}
							}
						}
						else if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 5))
							   || (Proc[ProcNum].ROW == 5))
						{
							if ((ForkSel & FK1) && (!ST_FMR1))//RHS180709
							{
								FaultRaise (33, 21);  //FLT33-21
								break;
							}
							if ((ForkSel & FK2) && (!ST_FMR2))//RHS180709
							{
								FaultRaise (33, 22);  //FLT33-22
								break;
							}
						}  
						else if (((Proc[ProcNum].STN != 0) && (STN_INFO[Proc[ProcNum].STN].ROW == 6))
							   || (Proc[ProcNum].ROW == 6))
						{
							if ((ForkSel & FK1) && (!ST_FER1))
							{
								FaultRaise (33, 7);  //FLT33-7
								break;
							}
							if ((ForkSel & FK2) && (!ST_FER2))
							{
								FaultRaise (33, 8);  //FLT33-8
								break;
							}
						}                      
					}
                    break;
            }
            
            if (Proc[ProcNum].LOAD == 1)
            {
                AddMM = *pLift_UpPosMm - *pLift_DnPosMm;    // LOAD 작업 - 하위치 작업 후 상위치로 이동
                _INV_LIFT_LSUD_ = 1;           // 상위치 (도그타입)
            }
            else if (Proc[ProcNum].LOAD == 2)
            {
                AddMM = *pLift_DnPosMm - *pLift_UpPosMm;    // UNLOAD 작업 - 상위치 작업 후 하위치로 이동
                _INV_LIFT_LSUD_ = 0;           // 하위치 (도그타입)
            }
            if (Proc[ProcNum].STN != 0)   // 스테이션 작업
            {
                _INV_LIFT_STN_ = 1;            // 스테이션 도그 확인 (도그타입)
				
				if((Proc[ProcNum].LOAD == 1) && *pLift_StnUpPosMm && *pLift_StnDnPosMm)
				{
					AddMM = *pLift_StnUpPosMm - *pLift_StnDnPosMm;    // LOAD 작업 - 하위치 작업 후 상위치로 이동
				}
				else if((Proc[ProcNum].LOAD == 1) && (*pLift_StnUpPosMm == 0) && *pLift_StnDnPosMm)
				{
					AddMM = *pLift_UpPosMm - *pLift_StnDnPosMm;    // LOAD 작업 - 하위치 작업 후 상위치로 이동
				}
				else if((Proc[ProcNum].LOAD == 2) && *pLift_StnDnPosMm && *pLift_StnUpPosMm)
				{
					AddMM = *pLift_StnDnPosMm - *pLift_StnUpPosMm;    // LOAD 작업 - 하위치 작업 후 상위치로 이동
				}
				else if((Proc[ProcNum].LOAD == 2) && (*pLift_StnDnPosMm == 0) && *pLift_StnUpPosMm)
				{
					AddMM = *pLift_DnPosMm - *pLift_StnUpPosMm;    // LOAD 작업 - 하위치 작업 후 상위치로 이동
				}
			}
            else                        // 랙 작업
            {
                _INV_LIFT_STN_ = 0;            // 스테이션 도그 확인 (도그타입)
                
            }
			if( (uint16_t)MENU_20X_List[ITEM_204].Value > 100)//RHS210318
				SpdData[LIFT].SPEED = 10;
			else
				SpdData[LIFT].SPEED = (uint16_t)MENU_20X_List[ITEM_204].Value;
			
            if (*pCtrlType[LIFT] == 0)       // DOG TYPE
            {
                SpdData[LIFT].SPEED = *pCreepSpd[LIFT];
            }
            
            POS_CONTROL[LIFT] = POS_CONTROL[LIFT] + AddMM;
            _INV_LIFT_MTSEL_ = 1;
            
#ifdef __USE_MDX                
            if (*pCtrlType[LIFT])
            {
                _INV_LIFT_STOP_ = 1; 
                _INV_LIFT_START_ = 1;
            }
            else        // 도그타입
            {
                LtMdxDogProcStart = 1;
            }
#elif  __USE_HIMC
            _INV_LIFT_STOP_ = 1;
            _INV_LIFT_START_ = 1;
#endif                            
            
            TimeOverCnt = 0;        
            ProcStep = FK_LIFT;

            break;
        
        case    FK_LIFT :    // LIFT /////////////////////////////////////////////////////////////////// 

            if (ChkTPR(LIFT) && !_INV_LIFT_MTTN_)          //승강인버터가 목적위치에 도착하면
            {
                AutoProcCntData[AutoProcCntNum][3] = AutoProcCnt;     // 동작 시간 측정
                _INV_LIFT_START_ = 0;    // 승강INV START OFF
#ifdef  __USE_MDX
                if (*pCtrlType[LIFT] == 0)
                    LtMdxDogProcStart = 0;
#endif                
				if (*_BKOFFCNT_ == 0)
					_INV_LIFT_STOP_ = 0;        // 서보제어 에서는 사용안했음.
                if(*pFkDlyCnt3 == 0)
                    *pFkDlyCnt3 = 25;
                if (TimeDelayCnt++ >= (*pFkDlyCnt3 + (*pFkDlyCnt3)*(bool)(*pflg_FkType & 0x6)))    //   SD 25, DD 50
                {
                    ProcStep = PRE_FK_IN;
                    TimeOverCnt = 0;
                    TimeDelayCnt = 0;
                }                
            }
            break;
        
        case    PRE_FK_IN :    // PRE_FK_IN ///////////////////////////////////////////////////////////////////
            
//            MCU_DO.bit.T2EN = 0;

            if (Proc[ProcNum].FKNUM & 1)
            {
                if (!flg_TPos)
                {
                    FaultRaise (75, 2);     //FLT75-2
                    break;
                }
            }

            switch(*pflg_FkType & 0x6)//RHS180709
            {
                case 0 : 
                    if ((ForkSel & FK1) && !ST_FEL1 && !ST_FER1 && !ST_FHL1 && !ST_FHR1)
                    {
                        FaultRaise (33, 9);       //FLT33-9
                        break;
                    }
                    if ((ForkSel & FK2) && !ST_FEL2 && !ST_FER2 && !ST_FHL2 && ! ST_FHR2)
                    {
                        FaultRaise (33, 10);      //FLT33-10
                        break;
                    }
                    break;
                case 2 :
                case 4 :
                case 6 : 
                    if ((ForkSel & FK1) && !ST_FEL1 && !ST_FER1 && !ST_FHL1 && !ST_FHR1 && !ST_FML1 && !ST_FMR1)
                    {
                        FaultRaise (33, 9);       //FLT33-9
                        break;
                    }
					if(*pLift_UpPosMm_VRT)
					{
						if ((ForkSel & FK1) && !ST_FEL1 && !ST_FER1 && !ST_FHL1 && ! ST_FHR1 && !ST_FML1 && !ST_FMR1)
						{
							FaultRaise (33, 10);      //FLT33-10
							break;
						}						
					}
					else
					{
						if ((ForkSel & FK2) && !ST_FEL2 && !ST_FER2 && !ST_FHL2 && ! ST_FHR2 && !ST_FML2 && !ST_FMR2)
						{
							FaultRaise (33, 10);      //FLT33-10
							break;
						}
					}
                    break;
            
            }
/*RHS220329            if (!_INV_LIFT_LSUD_ && !flg_LDPos)
			{
				FaultRaise (74, 3);   //FLT74-3
				break;
			}
            if (_INV_LIFT_LSUD_ && !flg_LUPos)
			{
				FaultRaise (74, 4);   //FLT74-4
				break;
			}
            if ((*pPosDogChk & 2) && !flg_TPos2)
            {
                FaultRaise (75, 4);     //FLT75-4
                break;
            }*/
            /*
            if (*pPosDogChk & 1)
            {
                if (!_INV_LIFT_LSUD_ && !flg_LDPos2)  FaultRaise (74, 7);   //FLT74-7
                if (_INV_LIFT_LSUD_ && !flg_LUPos2)   FaultRaise (74, 8);   //FLT74-8
            }*/
            ForkSel = 0;
            ForkSpd = 3 - Proc[ProcNum].LOAD;   // 1 : 고속, 2 : 저속 
			FkAutoStep = 0;
            FK_STATE = FK_AUTO;

            if (Proc[ProcNum].FKNUM & FK1)          /* FK1 작업 */          
            {         
				Fork1Dir = 0;                       // 포크방향 설정 (중앙)
				
				if(*pLift_UpPosMm_VRT)
				{
					switch (*pflg_FkType & 0x6)
					{
						case 2 :		// DD
							if((Proc[ProcNum].ROW == 1) || (Proc[ProcNum].ROW == 4))    //RHS190810
							{
								_INV_TRAV1_MTSEL_ = 4;
							}
							else if((Proc[ProcNum].ROW == 2) || (Proc[ProcNum].ROW == 3))
							{   
								_INV_TRAV1_MTSEL_ = 2; 
							}
							ForkSel += FK1;                       // 포크1인버터 선택
							break;
						case 4 :		// DD 3POS
							if((Proc[ProcNum].ROW == 1) || (Proc[ProcNum].ROW == 2) || (Proc[ProcNum].ROW == 5) || (Proc[ProcNum].ROW == 6))    //RHS190810
							{
								_INV_TRAV1_MTSEL_ = 4;
								ForkSel = FK1;                       // 포크1인버터 선택
							}
							else if((Proc[ProcNum].ROW == 3) || (Proc[ProcNum].ROW == 4))
							{   
								_INV_TRAV1_MTSEL_ = 2; 
								ForkSel = FK2;                       // 포크2인버터 선택
							}
							break;
					}
					///////
					
					///////
				}
				else
				{
					ForkSel += FK1;                       // 포크1인버터 선택
					_INV_TRAV1_MTSEL_ = 2;
				}
            }
            
            if (Proc[ProcNum].FKNUM & FK2)          /* FK2 작업 */
            {   
                _INV_LIFT_MTSEL_ = 2;
                ForkSel += FK2;                       // 포크2인버터 선택
                Fork2Dir = 0;                       // 포크방향 설정 (중앙)
				Fork1Dir = Fork2Dir;
            }
			
			//RHS210823
			if (*pLift_UpPosMm_VRT)
			{
				if( _INV_TRAV1_MTSEL_ == 4)			ForkSel = FK1;
				else if( _INV_TRAV1_MTSEL_ == 2)	ForkSel = FK2;
			}				
            cnt_FK_IN[0] = 0;   // 테스트중
            cnt_FK_IN[1] = 0;
            cnt_FK_IN[2] = 0;
            cnt_FK_IN[3] = 0;
            TimeOverCnt = 0;
			cntFLT33_11 = 0;
            cntFkOut = 0;
            ProcStep = FK_IN;

            break;
        
        case    FK_IN :    // FK_IN ///////////////////////////////////////////////////////////////////
            // 포크인버터 작업 완료 확인
#ifdef  __USE_MDX        
//            if (JerkTime[LIFT] != uLtJerkTime1)    SetLtJerkTime(uLtJerkTime1);   // JERK TIME 변경
#endif
            if (FK_STATE == FK_IDLE)
            {
                AutoProcCntData[AutoProcCntNum][4] = AutoProcCnt;     // 동작 시간 측정
				if (!ST_FCLR12)
				{
					if (cntFLT33_11++ > 100)
					{
						cntFLT33_11 = 0;
						FaultRaise (33, 11);     //FLT33-11
					}
					break;
				}
                else
				{
					CVNO[STN_INFO[Proc[ProcNum].STN].INTERLOCK] = 0;
					TimeOverCnt = 0;
					cntFLT33_11 = 0;
					cnt10ms = 0;	flgNoGoxFlt = 0;	flgNoGoxFlt2 = 0;
					ProcStep = CHK_GOX;  // 테스트 FIN
				}
            }
            
            if (*pFkOutGwlrFltCnt != 0)                     // FOKL/R  타입 일경우 0으로 설정
            {
                int32_t FkOutDir = 0;
                int32_t FkLR = 0;
                
                switch (*pflg_FkType & 0x6)
                {
                    case    0 :     // SD
                        FkLR = 1;
                        break;
                        
                    case    2 :     // DD
                        FkLR = 2;
                        break;
                        
                    case    4 :     // DD 3POS
                    case    6 :     // TD  
                        FkLR = 3;
                        break;
                }
                
                if (Proc[ProcNum].STN != 0)		// STATION
                {
                    if (STN_INFO[Proc[ProcNum].STN].ROW <= FkLR)
                        FkOutDir = 1;       //  좌
                    else
                        FkOutDir = 2;       //  우
                }
                else                            // RACK
                {    
                    if (Proc[ProcNum].ROW <= FkLR)
                        FkOutDir = 1;
                    else
                        FkOutDir = 2;
                }                
                
                if (FkOutDir == 1)
                {
                    if (!(MKY43.GM[SA_STS1][0] & 0x8))	// GWR1
                    {
                        if (cntFkOut++ >= *pFkOutGwlrFltCnt)
                        {
                            FaultRaise (20, 8);     // FLT20-8
                            break;
                        }
                    }
                    else
                    {
                        cntFkOut = 0;
                    }
                }                                
                else if (FkOutDir == 2)
                {
                    if (!(MKY43.GM[SA_STS1][0] & 0x4))	// GWL1
                    {
                        if (cntFkOut++ >= *pFkOutGwlrFltCnt)
                        {
                            FaultRaise (20, 7);     // FLT20-7
                            break;
                        }
                    }
                    else
                    {
                        cntFkOut = 0;                            
                    }
                }                
            }            
            
            if (TimeOverCnt++ > *_FKTIMEOVERCNT_)   FaultRaise(81, 2);      // FLT81-2
            break;
            
        case    CHK_GOX :    // 화물상태 확인  /////////////////////////////////////////////////////////
			
			///////////////////		RHS220520
			if (ST_GWL1)				{FaultRaise(20, 1);break;}		//FLT20-1
			if (ST_GWR1)				{FaultRaise(20, 2);break;}		//FLT20-2
			if (ST_GWL1e)				{FaultRaise(20, 3);break;}		//FLT20-3
			if (ST_GWR1e)			 	{FaultRaise(20, 4);break;}		//FLT20-4
			
			if (ST_GDHFL1)  			{FaultRaise(21, 1);break;}    //FLT21-1
			if (ST_GDHFR1)				{FaultRaise(21, 2);break;}    //FLT21-2
			if (ST_GDHRL1)   			{FaultRaise(21, 3);break;}    //FLT21-3
			if (ST_GDHRR1)				{FaultRaise(21, 4);break;}    //FLT21-4
			if (ST_GDHL1)				{FaultRaise(21, 5);break;}    //FLT21-5
			if (ST_GDHR1)				{FaultRaise(21, 6);break;}    //FLT21-6
			
			if (*pflg_FkType & 0x1)
			{
				if (ST_GDHFL2)          {FaultRaise(21, 11);break;}    //FLT21-11
				if (ST_GDHFR2)          {FaultRaise(21, 12);break;}    //FLT21-12
				if (ST_GDHRL2)          {FaultRaise(21, 13);break;}    //FLT21-13
				if (ST_GDHRR2)          {FaultRaise(21, 14);break;}    //FLT21-14
//                    if (ST_GDHHL2)                          {FaultRaise(21, 15);break;}    //FLT21-15
//                    if (ST_GDHHR2)                          {FaultRaise(21, 16);break;}    //FLT21-16
			}
			////////////////////
			
			if (*pflg_FkType & 0x1)
			{
				//if (!_FK2_MT_TN_)
				{
					if (ST_GWL2)                     {FaultRaise(20, 11);break;}		//FLT20-11
					if (ST_GWR2)                     {FaultRaise(20, 12);break;}		//FLT20-12
				}
			}

			if(flgNoGoxFlt)
			{
				if(cnt10ms++ > 100)
				{
					flgNoGoxFlt2 = 1;
				}					
				//flgNoGoxFlt = 0;
				//break;
			}
			if (Proc[ProcNum].FKNUM == FK1)    // FK1
            {
				if ((Proc[ProcNum].LOAD == 1) && !ST_GOX1)
                {
					flgNoGoxFlt = 1;
					if(flgNoGoxFlt2)
					{
						if (*pHomeRtnFlt)
							HomeRtnFltCode = 64 | (1 << 16);    // FLT64-1
						else
							FaultRaise(64, 1);                  // FLT64-1
					}
                    break;
                }
                else if (Proc[ProcNum].LOAD == 2)
                {
                    if (ST_GOX1)
                    {
						flgNoGoxFlt = 1;
						//if(flgNoGoxFlt2)
						{							
							if (*pHomeRtnFlt)
								HomeRtnFltCode = 65 | (1 << 16);    // FLT65-1
							else
								FaultRaise(65, 1);                  // FLT65-1
						}
                        break;
                    }
                    
                    if (*pFkOutGwlrFltCnt != 0)
                    {	        
                        if (!(MKY43.GM[SA_STS1][0] & 0x4))	// GWL1
                        {
                            FaultRaise (20, 9);		// FLT20-5
                            break;
                        }
                        if (!(MKY43.GM[SA_STS1][0] & 0x8))	// GWR1
                        {
                            FaultRaise (20, 10);		//FLT20-6
                            break;
                        }
                        
                    }

                }
            }
            else if (Proc[ProcNum].FKNUM == FK2)    // FK2
            {
                if ((Proc[ProcNum].LOAD == 1) && !ST_GOX2)
                {
					flgNoGoxFlt = 1;
					if(flgNoGoxFlt2)
					{
						if (*pHomeRtnFlt)
							HomeRtnFltCode = 64 | (2 << 16);    // FLT64-2
						else
							FaultRaise(64, 2);                  // FLT64-2
					}
                    break;
                }
                else if ((Proc[ProcNum].LOAD == 2) && ST_GOX2)
                {
					flgNoGoxFlt = 1;
					//if(flgNoGoxFlt2)
					{
						if (*pHomeRtnFlt)
							HomeRtnFltCode = 65 | (2 << 16);    // FLT65-2
						else
							FaultRaise(65, 2);                  // FLT65-2
					}
                    break;
                }
            }
            else    // FK1 + FK2
            {
                if (Proc[ProcNum].LOAD == 1)
                {
                    if (!ST_GOX1 &&!ST_GOX2)
                    {
						flgNoGoxFlt = 1;
						if(flgNoGoxFlt2)
						{
							if (*pHomeRtnFlt)
								HomeRtnFltCode = 64 | (3 << 16);    // FLT64-3
							else
								FaultRaise (64, 3);                 // FLT64-3
						}
                        break;
                    }
                    else if (!ST_GOX1)
                    {
						flgNoGoxFlt = 1;
						if(flgNoGoxFlt2)
						{
							if (*pHomeRtnFlt)
								HomeRtnFltCode = 64 | (1 << 16);    // FLT64-1
							else
								FaultRaise (64, 1);                 // FLT64-1
						}
                        break;
                    }                        
                    else if (!ST_GOX2)
                    {
						flgNoGoxFlt = 1;
						if(flgNoGoxFlt2)
						{
							if (*pHomeRtnFlt)
								HomeRtnFltCode = 64 | (2 << 16);    // FLT64-2
							else
								FaultRaise (64, 2);                 // FLT64-2
						}
                        break;
                    }
                }
                else if (Proc[ProcNum].LOAD == 2)
                {
                    if (ST_GOX1 && ST_GOX2)
                    {
						flgNoGoxFlt = 1;
					//	if(flgNoGoxFlt2)
						{
							if (*pHomeRtnFlt)
								HomeRtnFltCode = 65 | (3 << 16);    // FLT65-3
							else
								FaultRaise (65, 3);                 // FLT65-3
						}
                        break;
                    }
                    else if (ST_GOX1)
                    {
						flgNoGoxFlt = 1;
						//if(flgNoGoxFlt2)
						{
							if (*pHomeRtnFlt)
								HomeRtnFltCode = 65 | (1 << 16);    // FLT65-1
							else
								FaultRaise (65, 1);                 // FLT65-1
						}
                        break;
                    }                        
                    else if (ST_GOX2)
                    {
						flgNoGoxFlt = 1;
						//if(flgNoGoxFlt2)
						{
							if (*pHomeRtnFlt)
								HomeRtnFltCode = 65 | (2 << 16);    // FLT65-2
							else
								FaultRaise (65, 2);                 // FLT65-2
						}
                        break;
                    }                    
                }
            }
			
			//if((cnt10ms++ < 50) && flgNoGoxFlt)

            TimeOverCnt = 0;

            if ((ST_GOX12 == 0) && (*pFkAtHomeCnt != 0))
            {
                FkAutoHomeCnt++;
                
                if (FkAutoHomeCnt >= *pFkAtHomeCnt)
                {
                    FkAutoHomeCnt = 0;
                    FkHomeStep = 1;
                    FK_STATE = FK_HOME;
                    ProcStep = FK_AT_HOME;
                }
                else
                {
                    ProcStep = FIN;
                }
            }
            else
                ProcStep = FIN;
                        
            break;
                      
        case    FK_AT_HOME :    // 포크 자동 홈복귀 //////////////////////////////////////////////////////
            if (FK_STATE == FK_IDLE)
            {
                ProcStep = FIN;
            }
            break;
       
        case    FIN :    // END ///////////////////////////////////////////////////////////////////
            // 작업 완료 및 삭제
            
            AutoProcCntData[AutoProcCntNum++][5] = AutoProcCnt;     // 동작 시간 측정
            if (AutoProcCntNum >= _AUTOPROCCNTMAX_)
                AutoProcCntNum = 0;
        
            if ((Proc[ProcNum+1].FKNUM == 0) || (ProcNum == 3)) // 다음 작업이 없으면
            {
                RxInstructionClear(3);
                ProcClear(3);
                mcu_ready_set();
                TimeOverCnt = 0;
                ProcStep = IDLE;
				*pflgAbnormalInit = 0;		//RHS220318
				LCD_SaveSprom(MENU_9XX, ITEM_939, *pflgAbnormalInit); 
				if(*pSelfTestMode)		//RHS220216
				{
					if(++SelfTestCnt >= *pSelfTestCnt)
					{
						SelfTestCnt = 0;
	                    _INV_LIFT_STOP_ = 0;    // 승강 INV BK ON
						_INV_TRAV1_STOP_ = 0;    // 주행 INV BK ON

						SC_STATE = PRE_ONLINE;
					}
				}
            }
            else
            {
                ProcNum++;              
                MENU_35X_List[ITEM_351].Value = ProcNum;
                LCD_SaveSprom(MENU_35X, ITEM_351, MENU_35X_List[ITEM_351].Value);
                TimeOverCnt = 0;
				cntFLT33_11 = 0;
                ProcStep = PRE_MOVE;                
            }
            break;  
    }
	oldProcStep = ProcStep;     //hsh180117	//RHS200904
}


uint32_t ChkTPR (uint32_t TYPE)
{
    uint32_t result = 0;
    
    switch (TYPE)
    {
		case LIFT :
            if ((POS_CONTROL[LIFT] + PosiTolerance2[LIFT] >= POS_STATE[LIFT])
                &&(POS_CONTROL[LIFT] - PosiTolerance2[LIFT] <= POS_STATE[LIFT]))
            {
                if (*pCtrlType[LIFT] == 0)  // DOG TYPE
                {
                    if (_INV_LIFT_STN_ == 0)    // RACK
                    {
                        if (((_INV_LIFT_LSUD_ == 0) && ST_LSU && !ST_LSD)   // 하위치
                         || ((_INV_LIFT_LSUD_ == 1) && !ST_LSU && ST_LSD))
                            result = 1;
                    }
                    else                        // STATION
                    {
                        if (((_INV_LIFT_LSUD_ == 0) && ST_SSU && !ST_SSD)   // 하위치
                         || ((_INV_LIFT_LSUD_ == 1) && !ST_SSU && ST_SSD))
                            result = 1;
                    }
                }
                else
                    result = 1;
            }

            break;
            
        case TRAV1 :
             if ((POS_CONTROL[TRAV1] + PosiTolerance2[TRAV1] >= POS_STATE[TRAV1])
                &&(POS_CONTROL[TRAV1] - PosiTolerance2[TRAV1] <= POS_STATE[TRAV1]))
                result = 1;
            break;
        case FORK1 :
             if ((POS_CONTROL[FORK1] + tempFk1PosiTolerance >= POS_STATE[FORK1])
                &&(POS_CONTROL[FORK1] - tempFk1PosiTolerance <= POS_STATE[FORK1]))
                result = 1;
			break;
		case FORK2 :
             if ((POS_CONTROL[FORK2] + tempFk2PosiTolerance >= POS_STATE[FORK2])
                &&(POS_CONTROL[FORK2] - tempFk2PosiTolerance <= POS_STATE[FORK2]))
                result = 1;
			 break;
    }
    return result;
}

/*
uint16_t ChkFkWork (Proc_TypeDef W1, Proc_TypeDef W2)
{
    int32_t temp = abs(POSI_MM[TRAV1][W1.BAY] - POSI_MM[TRAV1][W2.BAY]);  // 두 랙간 거리
       
    if ((W1.FKNUM != W2.FKNUM) && (W1.LOAD == W2.LOAD))     // 다른포크작업, 같은타입작업
    {
        if ((W1.STN == W2.STN) && (W1.STN != 0))   return 1;    // 같은 스테이션의 작업
        
        else if (((W1.ROW == W2.ROW) && (W1.LEV == W2.LEV))             // 같은 ROW, 같은 LEV
            && ((temp >= (*pFk1toFk2Mm - *pPosiTolerance[TRAV1])) && (temp <= (*pFk1toFk2Mm + *pPosiTolerance[TRAV1]))))  // 랙간 거리와 포크1,2간 거리가 같을 경우
        {
            if (((W1.FKNUM == FK1) && ((W2.BAY + 1) == W1.BAY))
             || ((W1.FKNUM == FK2) && ((W1.BAY + 1) == W2.BAY)))  return 1;
        }
    }
 
    return 0;    
}*/
uint16_t ChkFkWork (Proc_TypeDef W1, Proc_TypeDef W2)
{
    int32_t temp = abs(POSI_MM[TRAV1][W1.BAY] - POSI_MM[TRAV1][W2.BAY]);  // 두 랙간 거리
     
	
	
    if ((W1.FKNUM != W2.FKNUM) && (W1.LOAD == W2.LOAD))     // 다른포크작업, 같은타입작업
    {
        if ((W1.STN == W2.STN) && (W1.STN != 0))
		{
			if(STN_INFO[W1.STN].TYPE < 4)		//기존과 동일하게 같은 스테이션 작업 처리		//RHS221202
			{
				return 1;    // 같은 스테이션의 작업
			}
			//스테이션 타입 4,5의 경우 동일한 위치스테이션이여도 동시 작업 수행없이 FK1, FK2개별 수행
		}        
        else if (((W1.ROW == W2.ROW) && (W1.LEV == W2.LEV))             // 같은 ROW, 같은 LEV
            && ((temp >= (*pFk1toFk2Mm - *pPosiTolerance[TRAV1] - 10)) && (temp <= (*pFk1toFk2Mm + *pPosiTolerance[TRAV1]) + 10)))  // 랙간 거리와 포크1,2간 거리가 같을 경우
        {
            if (((W1.FKNUM == FK1) && ((W2.BAY + 1) == W1.BAY))
             || ((W1.FKNUM == FK2) && ((W1.BAY + 1) == W2.BAY)))  return 1;
        }
    }
 
    return 0;       
}



void CommandLoad(void)
{
    int32_t i;
    int32_t ItemNum = ITEM_352;
    
    for (i = 0 ; i < 4 ; i++)
    {
        RxInstruction[i].FKNUM = MENU_35X_List[ItemNum++].Value;
        RxInstruction[i].STN   = MENU_35X_List[ItemNum++].Value;
        RxInstruction[i].ROW   = MENU_35X_List[ItemNum++].Value;
        RxInstruction[i].BAY   = MENU_35X_List[ItemNum++].Value;
        RxInstruction[i].LEV   = MENU_35X_List[ItemNum++].Value;
        RxInstruction[i].LOAD  = MENU_35X_List[ItemNum++].Value;
    }
    
    ProcNum = MENU_35X_List[ITEM_351].Value;
    
}


void CommandSave(void)
{
    int32_t i;
    int32_t ItemNum = ITEM_352;
    
    for (i = 0 ; i < 4 ; i++)
    {
        MENU_35X_List[ItemNum].Value = RxInstruction[i].FKNUM;
        LCD_SaveSprom(MENU_35X, ItemNum, MENU_35X_List[ItemNum].Value);
        ItemNum++;
        
        MENU_35X_List[ItemNum].Value = RxInstruction[i].STN;
        LCD_SaveSprom(MENU_35X, ItemNum, MENU_35X_List[ItemNum].Value);
        ItemNum++;
        
        MENU_35X_List[ItemNum].Value = RxInstruction[i].ROW;
        LCD_SaveSprom(MENU_35X, ItemNum, MENU_35X_List[ItemNum].Value);
        ItemNum++;
        
        MENU_35X_List[ItemNum].Value = RxInstruction[i].BAY;
        LCD_SaveSprom(MENU_35X, ItemNum, MENU_35X_List[ItemNum].Value);
        ItemNum++;
        
        MENU_35X_List[ItemNum].Value = RxInstruction[i].LEV;
        LCD_SaveSprom(MENU_35X, ItemNum, MENU_35X_List[ItemNum].Value);
        ItemNum++;
        
        MENU_35X_List[ItemNum].Value = RxInstruction[i].LOAD;
        LCD_SaveSprom(MENU_35X, ItemNum, MENU_35X_List[ItemNum].Value);
        ItemNum++;
    }
}

uint32_t CommandExecute(void)	//RHS220120
{
    uint16_t i = 0;
    uint16_t j;
       
    
    for (j = 0 ; j < 4; j++)
    {
        if ((RxInstruction[j].STN == 0) && (RxInstruction[j].FKNUM != 0) && (RxInstruction[j].BAY != 0)&& (RxInstruction[j].LEV != 0))   // 랙 명령
        {
            if (ChkInhRack(RxInstruction[j].ROW, RxInstruction[j].BAY, RxInstruction[j].LEV))
            {
                return 1;		//FLT66-1
            }
            
            if ((RxInstruction[j].LEV < PosiNumMin[LIFT]) || (RxInstruction[j].LEV > *pPosiNumMax[LIFT]))
            {
                return 2;		//FLT66-2
            }
            if (((RxInstruction[j].FKNUM == FK1) && (RxInstruction[j].LEV != 0) && (RxInstruction[j].BAY < PosiNumMin[TRAV1]))
             || ((RxInstruction[j].FKNUM == FK2) && (RxInstruction[j].LEV != 0) && (RxInstruction[j].BAY < (PosiNumMin[TRAV1] - 1))))
            {
				if((RxInstruction[j].FKNUM == FK1) && (RxInstruction[j].LEV != 0) && (RxInstruction[j].BAY < PosiNumMin[TRAV1]))
				{
					RxTempA = RxInstruction[j].FKNUM;
					RxTempB = RxInstruction[j].LEV;
					RxTempC = RxInstruction[j].BAY;			
					RxTempD = PosiNumMin[TRAV1];			
				}
				else if((RxInstruction[j].FKNUM == FK2) && (RxInstruction[j].LEV != 0) && (RxInstruction[j].BAY < (PosiNumMin[TRAV1] - 1)))
				{
					RxTempA = RxInstruction[j].FKNUM;
					RxTempB = RxInstruction[j].LEV;
					RxTempC = RxInstruction[j].BAY;
					RxTempD = PosiNumMin[TRAV1];
				}
                return 3;		//FLT66-3
            }
            if (((RxInstruction[j].FKNUM == FK1) && (RxInstruction[j].LEV != 0) && (RxInstruction[j].BAY > *pPosiNumMax[TRAV1]))
             || ((RxInstruction[j].FKNUM == FK2) && (RxInstruction[j].LEV != 0) && (RxInstruction[j].BAY > ((*pPosiNumMax[TRAV1]) - 1))))
            {
                return 4;		//FLT66-4
            }
            switch (*pflg_FkType & 0x6) //hsh180711
            {
                case 4 : //DD 3POS FORK TYPE
                    if((RxInstruction[j].ROW == 2) || (RxInstruction[j].ROW == 5))
                    {
                        return 9;//FLT66-9
                    }                        
                    break;
            }
			if(*pflg_FkType & 0x1)	//TWIN		//RHS221006
			{
				for (int k = 1 ; k <= *pSTN_MAX ; k++)		//주행마지막 랙보다 더 뒤쪽에 있는 스테이션이 있는지 체크
				{
					if (STN_INFO[k].TRAV_MM < POSI_MM[TRAV1][*pPosiNumMax[TRAV1]])		//랙 뒤쪽에는 스테이션이 없음
					{	//그러면 포크2는 마지막 랙으로 가면 안됨
						if((RxInstruction[j].FKNUM == FK2) && RxInstruction[j].BAY == *pPosiNumMax[TRAV1])
						{
							return 11;
						}
					}
				}					
			}
            
        }
        else if ((RxInstruction[j].STN != 0) && (RxInstruction[j].FKNUM != 0))  // 스테이션 명령
        {
            if (RxInstruction[j].STN > *pSTN_MAX)
            {
                return 5;		//FLT66-5
            }
			//RHS221202
            if ((RxInstruction[j].LOAD == 1) && ((STN_INFO[RxInstruction[j].STN].TYPE == 0) || (STN_INFO[RxInstruction[j].STN].TYPE == 2)|| (STN_INFO[RxInstruction[j].STN].TYPE == 4)))
            {
                return 6;		//FLT66-6
            }
			//RHS221202
            if ((RxInstruction[j].LOAD == 2) && ((STN_INFO[RxInstruction[j].STN].TYPE == 0) || (STN_INFO[RxInstruction[j].STN].TYPE == 1) || (STN_INFO[RxInstruction[j].STN].TYPE == 5)))
            {
                return 7;		//FLT66-7
            }
        }
/*		else if ((RxInstruction[j].STN == 0) && (RxInstruction[j].FKNUM == 0) && (RxInstruction[j].BAY == 0)&& (RxInstruction[j].LEV == 0))
		{
			return 8;	//FLT66-8
		}*/
    }
        
    Proc[i] = RxInstruction[0];
        
    for (j = 1 ; j < 4 ; j++)
    {
        if (RxInstruction[j].FKNUM == 0) break;
                  
        if (ChkFkWork(Proc[i], RxInstruction[j]))   // 동시작업 조건 확인
        {
            Proc[i].FKNUM = FK1 | FK2;
            if (RxInstruction[j].FKNUM == FK1) Proc[i].BAY = RxInstruction[j].BAY;    // 동시작업일 경우 FK1 기준으로 BAY 설정
        }
        else
        {
            Proc[++i] = RxInstruction[j];
        }   
    }
    
    for (j = 0 ; j < 4 ; j++)
    {
        if (Proc[j].FKNUM == 0) break;
        if (Proc[j].BAY != 0)
        {
            Proc[j].BAY += *pBayNumOffset;
            if (Proc[j].BAY > *pPosiNumMax[TRAV1])  return 8;
        }
        if (Proc[j].LEV != 0)       //RHS190809
        {
            Proc[j].LEV += *pLevNumOffset;      
            if (Proc[j].LEV > *pPosiNumMax[LIFT])  return 10;
        }
        
    }
    return 0;
}


void ProcClear (uint16_t FKNUM)//RHS190302
{
    uint32_t i;
    
    switch (FKNUM)
    {
        case 1:            
        case 2:
            if((Proc[0].FKNUM == 3) || (Proc[2].FKNUM == 3) || (Proc[3].FKNUM == 3))
            {
                flg_Dwork = 1;
                if((Proc[0].FKNUM == 3) && (Proc[1].FKNUM == 3)) //동시작업 가능조건
                {//FROM & TO 작업 모두 동시 작업 가능
                    if(FKNUM == 1)      {Proc[0].FKNUM = 2; Proc[1].FKNUM = 2;  Proc[0].BAY--; Proc[1].BAY--;}     
                    else if(FKNUM == 2) {Proc[0].FKNUM = 1; Proc[1].FKNUM = 1; }         
                    flg_ReAutoProc = 1;
                    if(ST_GOX1 || ST_GOX2)  ProcNum = 1;
                }
                else if((Proc[0].FKNUM == 3) && (Proc[2].FKNUM != 0) && (Proc[3].FKNUM == 0)) //동시작업 가능조건
                {//FROM 만 동시작업 가능
                    if(FKNUM == 1)      
                    {
                        Proc[0].FKNUM = 2; 
                        Proc[0].BAY--; 
                        Proc[1].FKNUM = Proc[2].FKNUM; 
                        Proc[1].STN = Proc[2].STN;
                        Proc[1].ROW = Proc[2].ROW;
                        Proc[1].BAY = Proc[2].BAY;
                        Proc[1].LEV = Proc[2].LEV;
                        Proc[1].LOAD = Proc[2].LOAD;
                        Proc[2].FKNUM = Proc[2].STN = Proc[2].ROW = Proc[2].BAY = Proc[2].LEV = Proc[2].LOAD = 0;
                    }
                    else if(FKNUM == 2) 
                    {
                        Proc[0].FKNUM = 1; 
                        Proc[2].FKNUM = Proc[2].STN = Proc[2].ROW = Proc[2].BAY = Proc[2].LEV = Proc[2].LOAD = 0;
                    }         
                    
                    flg_ReAutoProc = 1;
                }
                else if((Proc[1].FKNUM != 0) && (Proc[2].FKNUM == 3) && (Proc[3].FKNUM == 0)) //동시작업 가능조건
                {//TO 만 동시작업 가능
                    if(FKNUM == 1)      
                    {
                        Proc[0].FKNUM = Proc[0].STN = Proc[0].ROW = Proc[0].BAY = Proc[0].LEV = Proc[0].LOAD = 0;
                        Proc[2].FKNUM = 2; 
                        Proc[2].BAY--;
                        if(ProcNum == 0) ProcNum = 1;                   
                        if(ST_GOX1 || ST_GOX2) ProcNum = 2;
                    }
                    else if(FKNUM == 2) 
                    {
                        Proc[0].FKNUM = 1;
                        Proc[1].FKNUM = Proc[1].STN = Proc[1].ROW = Proc[1].BAY = Proc[1].LEV = Proc[1].LOAD = 0;
                        Proc[2].FKNUM = 1;
                        if(ProcNum == 1) ProcNum = 0;
                        if(ST_GOX1 || ST_GOX2) ProcNum = 2;
                    }         
                    
                    flg_ReAutoProc = 1;
                }            
            }
            else
            {
                if(!flg_Dwork)//혹시 상위에서 2번 반복된 삭제 명령 들어오더라도 작업안되도록 하기 위함
                {
                    if((Proc[0].FKNUM != 0) && (Proc[1].FKNUM != 0) && (Proc[2].FKNUM == 0) && (Proc[3].FKNUM == 0))//단일 명령
                    {
                        if(ST_GOX1 || ST_GOX2)  ProcNum = 1;
                        else                    ProcNum = 0;
                        flg_ReAutoProc = 0;
                        mcu_ready_set();
                    }
                    else if(((Proc[0].FKNUM == 0) && (Proc[1].FKNUM != 0) && (Proc[2].FKNUM == 0) && (Proc[3].FKNUM != 0)) && !flg_Dwork2)//단일 명령
                    {
                        flg_ReAutoProc = 0;
                        mcu_ready_set();
                        ProcNum = 1;
                    }
                    
                    else if((Proc[0].FKNUM != 0) && (Proc[1].FKNUM == 0) && (Proc[2].FKNUM != 0) && (Proc[3].FKNUM == 0))//단일 명령
                    {
                        flg_ReAutoProc = 0;
                        mcu_ready_set();
                        ProcNum = 0;
                    }
                    else if((Proc[0].FKNUM != 0) && (Proc[1].FKNUM != 0) && (Proc[2].FKNUM != 0) && (Proc[3].FKNUM != 0))//복수명령
                    {   
                        flg_Dwork2 = 1;
                        if(FKNUM == 1)
                        {
                            if(ST_GOX2)  ProcNum = 2;
                            else         ProcNum = 1;
                            Proc[2].FKNUM = Proc[3].FKNUM;
                            Proc[2].STN = Proc[3].STN;
                            Proc[2].ROW = Proc[2].ROW;
                            Proc[2].BAY = Proc[3].BAY;
                            Proc[2].LEV = Proc[3].LEV;
                            Proc[2].LOAD= Proc[3].LOAD;
                            Proc[3].FKNUM = FKNUM;
                        }
                        else if(FKNUM == 2)
                        {
                            if(ST_GOX1)  ProcNum = 2;
                            else         ProcNum = 0;                        
                        }
                    }
       ////////             
                    for (i = 0 ; i < 4 ; i++)
                    {
                        if (Proc[i].FKNUM == FKNUM)
                        {
                            Proc[i].FKNUM = 0;
                            Proc[i].STN = 0;
                            Proc[i].ROW = 0;
                            Proc[i].BAY = 0;
                            Proc[i].LEV = 0;
                            Proc[i].LOAD= 0;
                        }    
                    }
                }
            }
            
            
            break;
        case 3:
            for (i = 0 ; i < 4 ; i++)
            {
                Proc[i].FKNUM = 0;
                Proc[i].STN = 0;
                Proc[i].ROW = 0;
                Proc[i].BAY = 0;
                Proc[i].LEV = 0;
                Proc[i].LOAD= 0;
            }
            flg_ReAutoProc = 0;
            ProcNum = 0;
            flg_Dwork = 0;flg_Dwork2 = 0;
            break;
    }
    if((Proc[0].FKNUM == 0) && (Proc[1].FKNUM == 0) && (Proc[2].FKNUM == 0) && (Proc[3].FKNUM == 0))    ProcNum = 0; 
    MENU_35X_List[ITEM_351].Value = ProcNum;
    LCD_SaveSprom(MENU_35X, ITEM_351, MENU_35X_List[ITEM_351].Value);        
}

void RxInstructionClear(uint16_t FKNUM)
{
    int32_t i, j;
    
    switch (FKNUM)
    {
        case 3 :    // 포크 1, 2 명령 삭제
            for (i = 0 ; i < 4 ; i++)
            {
                RxInstruction[i].FKNUM = 0;
                RxInstruction[i].STN   = 0;
                RxInstruction[i].ROW   = 0;
                RxInstruction[i].BAY   = 0;
                RxInstruction[i].LEV   = 0;
                RxInstruction[i].LOAD  = 0;
            }
            break;
            
        case 1 :    // 포크 1 명령 삭제
        case 2 :    // 포크 2 명령 삭제
            for (i = 3 ; i >= 0 ; i--)
            {
                if (RxInstruction[i].FKNUM == FKNUM)
                {
                    for (j = i ; j < 3 ; j++)
                    {
                        RxInstruction[j].FKNUM  = RxInstruction[j+1].FKNUM;
                        RxInstruction[j].STN    = RxInstruction[j+1].STN;
                        RxInstruction[j].ROW    = RxInstruction[j+1].ROW;
                        RxInstruction[j].BAY    = RxInstruction[j+1].BAY;
                        RxInstruction[j].LEV    = RxInstruction[j+1].LEV;
                        RxInstruction[j].LOAD   = RxInstruction[j+1].LOAD;
                    }
                    RxInstruction[3].FKNUM  = 0;
                    RxInstruction[3].STN    = 0;
                    RxInstruction[3].ROW    = 0;
                    RxInstruction[3].BAY    = 0;
                    RxInstruction[3].LEV    = 0;
                    RxInstruction[3].LOAD   = 0;
                }
            }
            break;
    }
    CommandSave();
}


uint32_t ChkProcStep(void)
{
    uint32_t    result;
    
    switch (Proc[ProcNum].LOAD)
    {
        case 0 :    // 이동 명령
            result = FIN;  // 완료
            break;
        
        case 1 :    // LOAD 명령
            if      ((ST_GOX12 & Proc[ProcNum].FKNUM) == 0)                        // 재실행                   
            {
                result = PRE_MOVE;                                
            }
            else if ((ST_GOX12 & Proc[ProcNum].FKNUM) == Proc[ProcNum].FKNUM)      // 완료       
            {
                result = FIN;                                             
            }
            else if ((ST_GOX12 & Proc[ProcNum].FKNUM) == FK1)                      // FK2만 재실행                   
            {
                Proc[ProcNum].FKNUM = 2;
                result = PRE_MOVE;
            }
            else if ((ST_GOX12 & Proc[ProcNum].FKNUM) == FK2)                      // FK1만 재실행
            {
                Proc[ProcNum].FKNUM = 1;
                result = PRE_MOVE;
            }   
            else
            {
                FaultRaise (63, 1);     //FLT63-1
            }
            break;
        
        case 2 :    // UNLOAD 명령
            if      ((ST_GOX12 & Proc[ProcNum].FKNUM) == 0)                        // 완료
            {
                result = FIN;                                 
            }
            else if ((ST_GOX12 & Proc[ProcNum].FKNUM) == Proc[ProcNum].FKNUM)      // 재실행    
            {
                result = PRE_MOVE;                                   
            }
            else if ((ST_GOX12 & Proc[ProcNum].FKNUM) == FK1)                      // FK1만 재실행
            {
                Proc[ProcNum].FKNUM = 1;
                result = PRE_MOVE;
            }
            else if ((ST_GOX12 & Proc[ProcNum].FKNUM) == FK2)                      // FK2만 재실행
            {
                Proc[ProcNum].FKNUM = 2;
                result = PRE_MOVE;
            }
            else
            {
                FaultRaise (63, 2);     //FLT63-2
            }   
            break;
    }
    return result;
}


uint32_t ChkInhRack(uint32_t ROW, uint32_t BAY, uint32_t LEV)
{
	uint32_t i;
    uint32_t irrack_check = 0;
	
	if (!((ROW == 0) && (BAY == 0) && (LEV == 0)))
	{
        switch (*pflg_FkType & 0x6)
        {
			case 	0 : 	// SD
			case	1 :		// SD TWIN
				if(ROW == 8)	ROW = 2;
				break;
            case    2 :     // DD
                if ((ROW >= 1) && (ROW <= 2))
                    ROW = 1;
                else if ((ROW >= 3) && (ROW <= 4))
                    ROW = 2;
				else if(ROW == 8)	ROW = 2;
                break;
                
            case    4 :     // DD 3POS
            case    6 :     // TD
                if ((ROW >= 1) && (ROW <= 3))
                    ROW = 1;
                else if ((ROW >= 4) && (ROW <= 6))
                    ROW = 2;
				else if(ROW == 8)	ROW = 2;
                break;
        }        
        
        for (i = 1; i < ((*pINHRACK_MAX) + 1) ; i++)
		{
			uint32_t InhROW = (uint32_t)((MENU_7XX_List[i].Value / 1000000) % 1000);
            uint32_t InhBAY = (uint32_t)((MENU_7XX_List[i].Value / 1000) % 1000);
            uint32_t InhLEV = (uint32_t)(MENU_7XX_List[i].Value % 1000);
            
            if ((ROW == InhROW) && (BAY == InhBAY) && (LEV == InhLEV))
                irrack_check = 1;

		}
	}

    return irrack_check;
}


uint32_t ChkSRack(uint32_t ROW, uint32_t BAY, uint32_t LEV)
{
	uint32_t i;
    uint32_t Srack_check = 0;
      
    switch (*pflg_FkType & 0x6)
    {
        case    2 :     // DD
            if ((ROW >= 1) && (ROW <= 2))
                ROW = 1;
            else if ((ROW >= 3) && (ROW <= 4))
                ROW = 2;
            break;
            
        case    4 :     // DD 3POS
        case    6 :     // TD
            if ((ROW >= 1) && (ROW <= 3))
                ROW = 1;
            else if ((ROW >= 4) && (ROW <= 6))
                ROW = 2;
            break;
    }
    
    for (i = 1; i < ((*pSRACK_MAX) + 1) ; i++)
    {
        uint32_t SBL = (uint32_t)((MENU_8XX_List[i].Value / 1000000) % 1000);
        uint32_t SROW = (uint32_t)((MENU_8XX_List[i].Value / 1000) % 1000);
        uint32_t SVAL = (uint32_t)(MENU_8XX_List[i].Value % 1000);
				TEMP_SBL = SBL;
				TEMP_SROW = SROW;
				TEMP_SVAL = SVAL;
				TEMP_ROW = ROW;
				TEMP_BAY = BAY;
				TEMP_LEV = LEV;
        if (SBL == 1)         // BAY
        {
            if ((ROW == SROW) && (BAY == SVAL))
                Srack_check = 1;
        }
        else if (SBL == 2)    // LEV
        {
            if ((ROW == SROW) && (LEV == SVAL))
                Srack_check = 1;
        }
    }
    return Srack_check;
}


//RHS190117
uint32_t ChkSRack2(uint32_t ROW, uint32_t BAY, uint32_t LEV)
{
	uint32_t i;
    uint32_t Srack_check = 0;
      
    switch (*pflg_FkType & 0x6)
    {
        case    2 :     // DD
            if ((ROW >= 1) && (ROW <= 2))
                ROW = 1;
            else if ((ROW >= 3) && (ROW <= 4))
                ROW = 2;
            break;
            
        case    4 :     // DD 3POS
        case    6 :     // TD
            if ((ROW >= 1) && (ROW <= 3))
                ROW = 1;
            else if ((ROW >= 4) && (ROW <= 6))
                ROW = 2;
            break;
    }
    
    for (i = 1; i < ((*pSRACK_MAX) + 1) ; i++)
    {
        uint32_t SRType = (uint32_t)((MENU_8XX_List[i].Value / 10000000));
        uint32_t SBL = (uint32_t)((MENU_8XX_List[i].Value / 1000000) % 10);
        uint32_t SROW = (uint32_t)((MENU_8XX_List[i].Value / 1000) % 1000);
        uint32_t SVAL = (uint32_t)(MENU_8XX_List[i].Value % 1000);

        switch(SRType)
        {
            case 2 :    //1 : GOX + GOXH          	
                if ((Proc[ProcNum].FKNUM & FK1) && ST_GOXH1)      
                {
                    if (SBL == 1)         // BAY
                    {
                        if ((ROW == SROW) && (BAY == SVAL))
                            Srack_check = 1;
                    }
                    else if (SBL == 2)    // LEV
                    {
                        if ((ROW == SROW) && (LEV == SVAL))
                            Srack_check = 1;
                    }
                }
				break;
            case 1 :    //2 : GOX + GOXM
                if ((Proc[ProcNum].FKNUM & FK1) && ST_GOXM1)      
                {
                    if (SBL == 1)         // BAY
                    {
                        if ((ROW == SROW) && (BAY == SVAL))
                            Srack_check = 1;
                    }
                    else if (SBL == 2)    // LEV
                    {
                        if ((ROW == SROW) && (LEV == SVAL))
                            Srack_check = 1;
                    }
                    if(Srack_check && ST_GOXH1) //ST_GOXH가 들어오는 경우 에러 처리        //RHS200731
                    {
						Srack_check = 0;
                    }
                }
		        break;
            case 3 :    //2 : GOXH만 넣는 공간에 GOXM도 가능한 세팅(제일 큰 공간에 작은것도 넣고, 중간것도 넣고 큰것도 넣을수 있음.)
                if ((Proc[ProcNum].FKNUM & FK1) && (ST_GOXM1 || ST_GOXH1))      
                {
                    if (SBL == 1)         // BAY
                    {
                        if ((ROW == SROW) && (BAY == SVAL))
                            Srack_check = 1;
                    }
                    else if (SBL == 2)    // LEV
                    {
                        if ((ROW == SROW) && (LEV == SVAL))
                            Srack_check = 1;
                    }
                }
		        break;
            
            case 9 :        //스페셜 랙 체크 x 
                Srack_check = 1;
		        break;
        }
		if(Srack_check)	break;
    }//end of for
    return Srack_check;
}





uint32_t ChkLiftDelay(void)
{
    uint32_t    DelayCnt = 0;
    int32_t     Cnt[2];
    uint32_t    tempConstVelMinMM[2];
    float       tempConstVelt13[2];
    float       tempConstVels13[2];
    float       tempConstVelv[2];
    float       tempConstVelt123[2];
    float       tempConstVela1[2];
    float       tempConstVela3[2];
    uint32_t    MoveMM[2];
            
    if (POS_CONTROL[LIFT] > POS_STATE[LIFT])    // 승강 상승운전일 경우
    {
        if (ST_GOX12) 
        {
            // 화물有
            tempConstVelv[LIFT] = (float)SpdSet[LIFT][SS_AT_M].SPEED / 60.f;
            tempConstVelMinMM[LIFT] = ConstVelMinMM[LIFT][SS_AT_M];
            tempConstVelt13[LIFT] = ConstVelt1[LIFT][SS_AT_M] + ConstVelt3[LIFT][SS_AT_M];
            tempConstVels13[LIFT] = ConstVels1[LIFT][SS_AT_M] + ConstVels3[LIFT][SS_AT_M];
            tempConstVela1[LIFT] = SpdSet[LIFT][SS_AT_M].fACC;
            tempConstVela3[LIFT] = SpdSet[LIFT][SS_AT_M].fDEC;
        
            tempConstVelv[TRAV1] = (float)SpdSet[TRAV1][SS_AT_M].SPEED / 60.f;
            tempConstVelMinMM[TRAV1] = ConstVelMinMM[TRAV1][SS_AT_M];
            tempConstVelt13[TRAV1] = ConstVelt1[TRAV1][SS_AT_M] + ConstVelt3[TRAV1][SS_AT_M];
            tempConstVels13[TRAV1] = ConstVels1[TRAV1][SS_AT_M] + ConstVels3[TRAV1][SS_AT_M];
            tempConstVela1[TRAV1] = SpdSet[TRAV1][SS_AT_M].fACC;
            tempConstVela3[TRAV1] = SpdSet[TRAV1][SS_AT_M].fDEC;
        }
        else
        {
            // 화물無
            tempConstVelv[LIFT] = (float)SpdSet[LIFT][SS_AT_H].SPEED / 60.f;
            tempConstVelMinMM[LIFT] = ConstVelMinMM[LIFT][SS_AT_H];
            tempConstVelt13[LIFT] = ConstVelt1[LIFT][SS_AT_H] + ConstVelt3[LIFT][SS_AT_H];
            tempConstVels13[LIFT] = ConstVels1[LIFT][SS_AT_H] + ConstVels3[LIFT][SS_AT_H];
            tempConstVela1[LIFT] = SpdSet[LIFT][SS_AT_H].fACC;
            tempConstVela3[LIFT] = SpdSet[LIFT][SS_AT_H].fDEC;
            
            tempConstVelv[TRAV1] = (float)SpdSet[TRAV1][SS_AT_H].SPEED / 60.f;
            tempConstVelMinMM[TRAV1] = ConstVelMinMM[TRAV1][SS_AT_H];
            tempConstVelt13[TRAV1] = ConstVelt1[TRAV1][SS_AT_H] + ConstVelt3[TRAV1][SS_AT_H];
            tempConstVels13[TRAV1] = ConstVels1[TRAV1][SS_AT_H] + ConstVels3[TRAV1][SS_AT_H];
            tempConstVela1[TRAV1] = SpdSet[TRAV1][SS_AT_H].fACC;
            tempConstVela3[TRAV1] = SpdSet[TRAV1][SS_AT_H].fDEC;           
        }
        
        // 이동거리 계산
        MoveMM[LIFT] = labs(POS_CONTROL[LIFT] - POS_STATE[LIFT]);
        MoveMM[TRAV1] = labs(POS_CONTROL[TRAV1] - POS_STATE[TRAV1]);
        
        if (MoveMM[LIFT] > tempConstVelMinMM[LIFT])   // 등속 구간 존재여부 확인
        {
            // 등속구간 존재
            tempConstVelt123[LIFT] = (((float)MoveMM[LIFT] - tempConstVels13[LIFT]) / tempConstVelv[LIFT] / 1000.f) + tempConstVelt13[LIFT];
            Cnt[LIFT] = tempConstVelt123[LIFT] * 100.f + 0.5f + 30.f;   // 승강딜레이 300ms 추가
        }
        else
        {
            // 등속구간 미존재
            // 가능 최대 속도 계산
            tempConstVelv[LIFT] = sqrt(2*(float)MoveMM[LIFT]/1000.f*tempConstVela1[LIFT]*tempConstVela3[LIFT]/(tempConstVela1[LIFT]+tempConstVela3[LIFT]));   //m/sec
            tempConstVelt13[LIFT] = (tempConstVelv[LIFT] / tempConstVela1[LIFT]) + (tempConstVelv[LIFT] / tempConstVela3[LIFT]) + fLtJerkTime;
            Cnt[LIFT] = tempConstVelt13[LIFT] * 100.f + 0.5f + 30.f;
        }
                
        if (MoveMM[TRAV1] > tempConstVelMinMM[TRAV1])   // 등속 구간 존재
        {
            // 등속구간 존재
            tempConstVelt123[TRAV1] = (((float)MoveMM[TRAV1] - tempConstVels13[TRAV1]) / tempConstVelv[TRAV1] / 1000.f) + tempConstVelt13[TRAV1];
            Cnt[TRAV1] = tempConstVelt123[TRAV1] * 100.f + 0.5f;
        }
        else
        {
            // 등속구간 미존재
            tempConstVelv[TRAV1] = sqrt(2*(float)MoveMM[TRAV1]/1000.f*tempConstVela1[TRAV1]*tempConstVela3[TRAV1]/(tempConstVela1[TRAV1]+tempConstVela3[TRAV1]));   //m/sec
            tempConstVelt13[TRAV1] = (tempConstVelv[TRAV1] / tempConstVela1[TRAV1]) + (tempConstVelv[TRAV1] / tempConstVela3[TRAV1]) + fTrJerkTime;
            Cnt[TRAV1] = tempConstVelt13[TRAV1] * 100.f + 0.5f;
        }
                
        if (Cnt[TRAV1] > Cnt[LIFT])
        {
            DelayCnt = Cnt[TRAV1] - Cnt[LIFT];
        }
    }    
    return DelayCnt;
}

uint32_t ChkDSTL (void)
{
    uint32_t    result  = 0;
    
    switch (Proc[ProcNum].LOAD)
    {
        case    1 :     // LOAD
            if (Proc[ProcNum].FKNUM & 1)      // FK1
            {
                switch (*pflg_FkType & 0x6)
                {
                    case    0 :     // SD
                        // 확인 안함
                        break;
                    case    2 :     // DD
                    case    4 :     // DD 3POS
                        if (MdxFkControl[TRAV1].bit.FK_MODE == 0)   // FULL MODE
                        {
                            if (ST_ODSTL1 && (Fork1Dir == 1))
                            {
								if(*pChgDSTLCode)		result = 0x1E;      // 방향		
								else					result = 0x11;      // 방향			
                            }
                            else if (ST_ODSTR1 && (Fork1Dir == 2))
                            {
								if(*pChgDSTLCode)		result = 0x2E;
								else					result = 0x21;
                            }
                        }     
						break;
                    case    6 :     // TD
                        // 추가 예정
                        if (Fork1Dir == 1)
                            result = 0x11;
                        else if (Fork1Dir == 2)
                            result = 0x21;                        
                        break;
                }                
            }
            
            if (Proc[ProcNum].FKNUM & 2)      // FK2
            {
                switch (*pflg_FkType & 0x6)
                {
                    case    0 :     // SD
                        // 확인 안함
                        break;
                    
                    case    2 :     // DD
                    case    4 :     // DD 3POS
                        if (MdxFkControl[LIFT].bit.FK_MODE == 0)   // FULL MODE
                        {
                            if (ST_ODSTL2 && (Fork2Dir == 1))
                            {
                                result |= 0x12;      // 방향
                            }
                            else if (ST_ODSTR2 && (Fork2Dir == 2))
                            {
                                result |= 0x22;
                            }
                        }                        
                        break;
                        
                    case    6 :     // TD
                        // 추가 예정
                        if (Fork2Dir == 1)
                            result |= 0x12;
                        else if (Fork2Dir == 2)
                            result |= 0x22;
                        break;
                }              
            }
            break;
        
        case    2 :     // UNLOAD
            if (Proc[ProcNum].FKNUM & 1)      // FK1
            {
                switch (*pflg_FkType & 0x6)
                {
                    case    0 :     // SD
                        if ((ST_DSTL1 || ST_DSTL1e) && (Fork1Dir == 1))
                        {
                            result = 0x11;      // 방향
                        }
                        else if ((ST_DSTR1 || ST_DSTR1e) && (Fork1Dir == 2))
                        {
                            result = 0x21;
                        }                        
                        break;
                        
                    case    2 :     // DD
                    case    4 :     // DD 3POS
                        if (MdxFkControl[TRAV1].bit.FK_MODE == 0)   //FULL MODE
                        {
							if(*pChgDSTLCode)		//RHS220114
							{	
								if ((ST_DSTL1 || ST_DSTL1e ) && (Fork1Dir == 1))
								{
									result = 0x1C;      // 방향
								}
								else if (ST_DSTLR1 && (Fork1Dir == 1))
								{
									result = 0x1D;      // 방향
								}
								else if ((ST_DSTR1 || ST_DSTR1e ) && (Fork1Dir == 2))
								{	
									result = 0x2C;
								}
								else if (ST_DSTRR1 && (Fork1Dir == 2))
								{
									result = 0x2D;
								}
							}
							else
							{	
								if ((ST_DSTL1 || ST_DSTL1e || ST_DSTLR1) && (Fork1Dir == 1))
								{
									result = 0x11;      // 방향
								}
								else if ((ST_DSTR1 || ST_DSTR1e || ST_DSTRR1) && (Fork1Dir == 2))
								{
									result = 0x21;
								}
								else if (flg_LUPos && ST_ODSTL1 && (Fork1Dir == 1) && (flg_LRack_level == 2) && (*pLift_UpPosMm_VRT))
								{
									result = 0x11;      // 방향			
								}
								else if (flg_LUPos && ST_ODSTR1 && (Fork1Dir == 2) && (flg_LRack_level == 2) && (*pLift_UpPosMm_VRT))
								{
									result = 0x21;      // 방향			
								}
							}
                        }
                        else                        //HALF MODE
                        {
							if(*pChgDSTLCode)		//RHS220114
							{
								if ((ST_DSTL1 || ST_DSTL1e) && (Fork1Dir == 1))
								{
									result = 0x1B;      // 방향
								}
								else if ((ST_DSTR1 || ST_DSTR1e) && (Fork1Dir == 2))
								{
									result = 0x2B;
								}
							} 
							else
							{
								if ((ST_DSTL1 || ST_DSTL1e) && (Fork1Dir == 1))
								{
									result = 0x11;      // 방향
								}
								else if ((ST_DSTR1 || ST_DSTR1e) && (Fork1Dir == 2))
								{
									result = 0x21;
								}
							}
                        }                        
                        break;
                        
                    case    6 :     // TD
                        // 추가 예정
                        if (Fork1Dir == 1)
                            result = 0x11;
                        else if (Fork1Dir == 2)
                            result = 0x21;                        
                        break;
                }
            }
            if (Proc[ProcNum].FKNUM & 2)      // FK2
            {
                switch (*pflg_FkType & 0x6)
                {
                    case    0 :     // SD
                        if ((ST_DSTL2 || ST_DSTL2e) && (Fork2Dir == 1))
                        {
                            result |= 0x12;      // 방향
                        }
                        else if ((ST_DSTR2 || ST_DSTR2e) && (Fork2Dir == 2))
                        {
                            result |= 0x22;
                        }                        
                        break;
                        
                    case    2 :     // DD
                    case    4 :     // DD 3POS
                        if (MdxFkControl[LIFT].bit.FK_MODE == 0)   // FULL MODE
                        {
                            if ((ST_DSTL2 || ST_DSTLR2 || ST_DSTL2e) && (Fork2Dir == 1))
                            {
                                result |= 0x12;      // 방향
                            }
                            else if ((ST_DSTR2 || ST_DSTRR2 || ST_DSTR2e) && (Fork2Dir == 2))
                            {
                                result |= 0x22;
                            }
                        }
                        else                                        // HALF MODE
                        {
                            if ((ST_DSTL2 || ST_DSTL2e) && (Fork2Dir == 1))
                            {
                                result |= 0x12;      // 방향
                            }
                            else if ((ST_DSTR2 || ST_DSTR2e) && (Fork2Dir == 2))
                            {
                                result |= 0x22;
                            }
                        }                        
                        break;
                    case    6 :     // TD
                        // 추가 예정
                        if (Fork2Dir == 1)
                            result |= 0x12;
                        else if (Fork2Dir == 2)
                            result |= 0x22;
                        break;
                }            
            }
			if(!result && *pChgDSTLCode && (Proc[ProcNum].STN != 0))		//RHS210317
				result += 0x03;
            break;
    }
    return result;
}


void UpdateFkControl(void)
{
    int32_t ROW;
    
    ForkSel = 0;
    
    _INV_LIFT_MTSEL_ = 2;
    ForkSpd = Proc[ProcNum].LOAD;           // 1 : 고속, 2 : 저속
    
    if (Proc[ProcNum].STN != 0)
        ROW = STN_INFO[Proc[ProcNum].STN].ROW;
    else
        ROW = Proc[ProcNum].ROW;
	
    if (Proc[ProcNum].FKNUM & 1)    // FK1
    {
		if(*pLift_UpPosMm_VRT)
		{
			if(*pflg_FkType == 4)	// 3POS
			{
				if(Proc[ProcNum].STN == 0)//랙 작업
				{
					if((Proc[ProcNum].ROW == 1) || (Proc[ProcNum].ROW == 2) || (Proc[ProcNum].ROW == 5) ||(Proc[ProcNum].ROW == 6))    //RHS190810
					{
						_INV_TRAV1_MTSEL_ = 4;
					}
					else if((Proc[ProcNum].ROW == 3) || (Proc[ProcNum].ROW == 4))
					{   
						_INV_TRAV1_MTSEL_ = 2;
					}
					else
					{
						//에러 처리
					}
				}
				else//스테이션 위치       //RHS200113
				{
					if((STN_INFO[Proc[ProcNum].STN].ROW == 1) || (STN_INFO[Proc[ProcNum].STN].ROW == 2) || (STN_INFO[Proc[ProcNum].STN].ROW == 5) || (STN_INFO[Proc[ProcNum].STN].ROW == 6))
						_INV_TRAV1_MTSEL_ = 4;
					else if((STN_INFO[Proc[ProcNum].STN].ROW == 3) || (STN_INFO[Proc[ProcNum].STN].ROW == 4))
						_INV_TRAV1_MTSEL_ = 2;    
					else
					{
						//에러 처리
					}
				}
			}
			else					// 나머지
			{
				if(Proc[ProcNum].STN == 0)//랙 작업
				{
					if((Proc[ProcNum].ROW == 1) || (Proc[ProcNum].ROW == 4))    //RHS190810
					{
						_INV_TRAV1_MTSEL_ = 4;
					}
					else if((Proc[ProcNum].ROW == 2) || (Proc[ProcNum].ROW == 3))
					{   
						_INV_TRAV1_MTSEL_ = 2;
					}
					else
					{
						//에러 처리
					}
				}
				else//스테이션 위치       //RHS200113
				{
					if((STN_INFO[Proc[ProcNum].STN].ROW == 1) || (STN_INFO[Proc[ProcNum].STN].ROW == 4))
						_INV_TRAV1_MTSEL_ = 4;
					else if((STN_INFO[Proc[ProcNum].STN].ROW == 2) || (STN_INFO[Proc[ProcNum].STN].ROW == 3))
						_INV_TRAV1_MTSEL_ = 2;    
					else
					{
						//에러 처리
					}
				}
			}
			if(_INV_TRAV1_MTSEL_ == 4)		//Full
				ForkSel = FK1;
			else if(_INV_TRAV1_MTSEL_ == 2)	//Half
				ForkSel = FK2;

			if(*pflg_FkType == 4)	// 3POS
			{
				//////////////////////
				switch (ROW)
				{
					case    1 :                
						Fork1Dir = 1;                               // 포크 좌
						MdxFkControl[TRAV1].bit.FK_MODE = 0;        // F MODE
						break;
					case    2 :
						Fork1Dir = 1;                               // 포크 좌
						MdxFkControl[TRAV1].bit.FK_MODE = 2;        // M MODE
						break;
					case    3 :           
						Fork1Dir = 1;                               // 포크 좌
						MdxFkControl[TRAV1].bit.FK_MODE = 1;        // H MODE         
						break;
					case    4 :
						Fork1Dir = 2;                               // 포크 우
						MdxFkControl[TRAV1].bit.FK_MODE = 1;        // H MODE             
						break;
					case    5 :
						Fork1Dir = 2;                               // 포크 우
						MdxFkControl[TRAV1].bit.FK_MODE = 2;        // M MODE              
						break;
					case    6 :
						Fork1Dir = 2;                               // 포크 우
						MdxFkControl[TRAV1].bit.FK_MODE = 0;        // F MODE               
						break;                                
				}
			}
			else
			{	
				//////////////////////
				switch (ROW)
				{
					case    1 :                
						Fork1Dir = 1;                               // 포크 좌
						MdxFkControl[TRAV1].bit.FK_MODE = 0;        // F MODE
						break;
					case    2 :
						switch (*pflg_FkType & 0x6)
						{
							case    0 :     // SD
								Fork1Dir = 2;
								MdxFkControl[TRAV1].bit.FK_MODE = 0;        // F MODE
								break;
							case    2 :     // DD
								Fork1Dir = 1;                               // 포크 좌
								MdxFkControl[TRAV1].bit.FK_MODE = 1;        // H MODE
								break;
							case    4 :     // DD 3POS
							case    6 :     // TD
								Fork1Dir = 1;                               // 포크 좌
								MdxFkControl[TRAV1].bit.FK_MODE = 2;        // M MODE
								break;
						}                
						break;
					
					case    3 :           
						switch (*pflg_FkType & 0x6)
						{
							case    2 :     // DD
								Fork1Dir = 2;                               // 포크 우
								MdxFkControl[TRAV1].bit.FK_MODE = 1;        // H MODE
								break;
							case    4 :     // DD 3POS
							case    6 :     // TD
								Fork1Dir = 1;                               // 포크 좌
								MdxFkControl[TRAV1].bit.FK_MODE = 1;        // H MODE
								break;
						}                
						break;
					
					case    4 :
						switch (*pflg_FkType & 0x6)
						{
							case    2 :     // DD
								Fork1Dir = 2;                               // 포크 우
								MdxFkControl[TRAV1].bit.FK_MODE = 0;        // F MODE
								break;
							case    4 :     // DD 3POS
							case    6 :     // TD
								Fork1Dir = 2;                               // 포크 우
								MdxFkControl[TRAV1].bit.FK_MODE = 1;        // H MODE
								break;
						}                 
						break;
						
					case    5 :
						switch (*pflg_FkType & 0x6)
						{
							case    4 :     // DD 3POS
							case    6 :     // TD
								Fork1Dir = 2;                               // 포크 우
								MdxFkControl[TRAV1].bit.FK_MODE = 2;        // M MODE
								break;
						}                 
						break;
						
					case    6 :
						switch (*pflg_FkType & 0x6)
						{
							case    4 :     // DD 3POS
							case    6 :     // TD
								Fork1Dir = 2;                               // 포크 우
								MdxFkControl[TRAV1].bit.FK_MODE = 0;        // F MODE
								break;
						}                 
						break;                                
				}
			}
			
		}
		else
		{
			ForkSel = FK1;                          // 포크1인버터 동작
		
			switch (ROW)
			{
				case    1 :                
					/*switch (*pflg_FkType & 0x6)
					{
						case    0 :     // SD
						case    2 :     // DD
						case    4 :     // DD 3POS
						case    6 :     // TD
							Fork1Dir = 1;                               // 포크 좌
							MdxFkControl[TRAV1].bit.FK_MODE = 0;        // F MODE
							break;
					}
					*/
				//RHS210614
					Fork1Dir = 1;                               // 포크 좌
					MdxFkControl[TRAV1].bit.FK_MODE = 0;        // F MODE
					break;
				case    2 :
					if (*pflg_FkType == 1)		//TWIN
					{
						Fork1Dir = 2;
						MdxFkControl[TRAV1].bit.FK_MODE = 0;        // F MODE
					}
					switch (*pflg_FkType & 0x6)
					{
						case    0 :     // SD
							Fork1Dir = 2;
							MdxFkControl[TRAV1].bit.FK_MODE = 0;        // F MODE
							break;
						case    2 :     // DD
							Fork1Dir = 1;                               // 포크 좌
							MdxFkControl[TRAV1].bit.FK_MODE = 1;        // H MODE
							break;
						case    4 :     // DD 3POS
						case    6 :     // TD
							Fork1Dir = 1;                               // 포크 좌
							MdxFkControl[TRAV1].bit.FK_MODE = 2;        // M MODE
							break;
					}                
					break;
				
				case    3 :           
					switch (*pflg_FkType & 0x6)
					{
						case    2 :     // DD
							Fork1Dir = 2;                               // 포크 우
							MdxFkControl[TRAV1].bit.FK_MODE = 1;        // H MODE
							break;
						case    4 :     // DD 3POS
						case    6 :     // TD
							Fork1Dir = 1;                               // 포크 좌
							MdxFkControl[TRAV1].bit.FK_MODE = 1;        // H MODE
							break;
					}                
					break;
				
				case    4 :
					switch (*pflg_FkType & 0x6)
					{
						case    2 :     // DD
							Fork1Dir = 2;                               // 포크 우
							MdxFkControl[TRAV1].bit.FK_MODE = 0;        // F MODE
							break;
						case    4 :     // DD 3POS
						case    6 :     // TD
							Fork1Dir = 2;                               // 포크 우
							MdxFkControl[TRAV1].bit.FK_MODE = 1;        // H MODE
							break;
					}                 
					break;
					
				case    5 :
					switch (*pflg_FkType & 0x6)
					{
						case    4 :     // DD 3POS
						case    6 :     // TD
							Fork1Dir = 2;                               // 포크 우
							MdxFkControl[TRAV1].bit.FK_MODE = 2;        // M MODE
							break;
					}                 
					break;
					
				case    6 :
					switch (*pflg_FkType & 0x6)
					{
						case    4 :     // DD 3POS
						case    6 :     // TD
							Fork1Dir = 2;                               // 포크 우
							MdxFkControl[TRAV1].bit.FK_MODE = 0;        // F MODE
							break;
					}                 
					break;                                
			}
		}
    }
    
    if (Proc[ProcNum].FKNUM & 2)    // FK2
    {   		
		ForkSel |= FK2;                          // 포크2인버터 동작
        
        switch (ROW)
        {
            case    1 :                
                /*switch (*pflg_FkType & 0x6)
                {
                    case    0 :     // SD
                    case    2 :     // DD
                    case    4 :     // DD 3POS
                    case    6 :     // TD
                        Fork2Dir = 1;
                        MdxFkControl[LIFT].bit.FK_MODE = 0;     // F MODE
                        break;
                }*/
							//RHS210614
				Fork2Dir = 1;
                MdxFkControl[LIFT].bit.FK_MODE = 0;     // F MODE
                break;
            
            case    2 :
                if (*pflg_FkType == 1)		//TWIN
				{
					Fork2Dir = 2;
                    MdxFkControl[LIFT].bit.FK_MODE = 0;        // F MODE
				}
				
				switch (*pflg_FkType & 0x6)
                {
                    case    0 :     // SD
                        Fork2Dir = 2;
                        MdxFkControl[LIFT].bit.FK_MODE = 0;     // HALF MODE
                        break;
                    case    2 :     // DD
                        Fork2Dir = 1;                           // 포크 좌
                        MdxFkControl[LIFT].bit.FK_MODE = 1;     // H MODE
                        break;
                    case    4 :     // DD 3POS
                    case    6 :     // TD
                        Fork2Dir = 1;                           // 포크 좌
                        MdxFkControl[LIFT].bit.FK_MODE = 2;     // M MODE
                        break;
                }                
                break;
            
            case    3 :           
                switch (*pflg_FkType & 0x6)
                {
                    case    2 :     // DD
                        Fork2Dir = 2;                           // 포크 우
                        MdxFkControl[LIFT].bit.FK_MODE = 1;     // H MODE
                        break;
                    case    4 :     // DD 3POS
                    case    6 :     // TD
                        Fork2Dir = 1;                           // 포크 좌
                        MdxFkControl[LIFT].bit.FK_MODE = 1;     // H MODE
                        break;
                }                
                break;
            
            case    4 :
                switch (*pflg_FkType & 0x6)
                {
                    case    2 :     // DD
                        Fork2Dir = 2;                           // 포크 우
                        MdxFkControl[LIFT].bit.FK_MODE = 0;     // FULL MODE
                        break;
                    case    4 :     // DD 3POS
                    case    6 :     // TD
                        Fork2Dir = 2;                           // 포크 우
                        MdxFkControl[LIFT].bit.FK_MODE = 1;     // H MODE
                        break;
                }                 
                break;
                
            case    5 :
                switch (*pflg_FkType & 0x6)
                {
                    case    4 :     // DD 3POS
                    case    6 :     // TD
                        Fork2Dir = 2;                           // 포크 우
                        MdxFkControl[LIFT].bit.FK_MODE = 2;     // M MODE
                        break;
                }                 
                break;
                
            case    6 :
                switch (*pflg_FkType & 0x6)
                {
                    case    4 :     // DD 3POS
                    case    6 :     // TD
                        Fork2Dir = 2;                           // 포크 우
                        MdxFkControl[LIFT].bit.FK_MODE = 0;     // F MODE
                        break;
                }                 
                break;                                
        }
		Fork1Dir = Fork2Dir;
    }
}


void UpdateFkDlycnt (void)	//hsh171015
{
	if((*pFkDlyCnt1 == 0) || (*pFkDlyCnt1 >= *pFkDlyCnt2))
	{
			FkDlyCntd = 0;
	}
	else
	{
			FkDlyCntd = (int32_t)((float)(*pFkDlyCnt2 - *pFkDlyCnt1) / (float)(*pPosiNumMax[LIFT] - 1));
	}
}

