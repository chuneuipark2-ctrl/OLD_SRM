#include "base.h"

uint32_t    flg_FAULT = 0;
uint32_t    FltCode = 0;
uint32_t    FltSubCode = 0;
uint32_t    FltType = 0;       // 이상종류 (일반감속이상, 급정지이상, 인버터이상)
uint16_t    FltRstStep;
int32_t     LtIntFltRstStep = 0;        //hsh180704
int32_t     TrIntFltRstStep = 0;        //hsh180704
int32_t     FkIntFltRstStep = 0;        //hsh180704
uint32_t    FaultState[10+1][30];

uint16_t    Menam_Fault = 0;
extern uint32_t SC_STATE;
extern uint16_t MC_Status; 
int32_t     PRUFltRstStep = 0;          //RHS190813
int16_t     CntMdxFltRst = 20; //약 1초

void FaultRaise(uint16_t Code, uint16_t SubCode)
{    
    if (flg_FAULT) return;
    
    flg_FAULT = 1;
    SC_STATE = FAULT;    
    FltCode = Code;
    FltSubCode = SubCode;
    FaultState[0][0] = FltCode;
    FaultState[0][1] = SubCode;
    RTC_DateTimeShow();
    FaultState[0][2] = (RTC_DateStructure.RTC_Year << 16) | (RTC_DateStructure.RTC_Month << 8) | (RTC_DateStructure.RTC_Date);
    FaultState[0][3] = (RTC_TimeStructure.RTC_Hours << 16) | (RTC_TimeStructure.RTC_Minutes << 8) | (RTC_TimeStructure.RTC_Seconds);
    FaultState[0][4] = (MCU_DI.all << 16) | (MCU_DO.all);
    FaultState[0][5] = CuReadBit64(MKY43.GM[SA_STS1]);
    FaultState[0][6] = CuReadBit64(MKY43.GM[SA_STS2]);
    FaultState[0][7] = SC_STATE;//RHS180920  CuReadBit64(MKY43.GM[SA_STS3]);
	FaultState[0][8] = ProcStep;
	FaultState[0][9] = ProcNum;
	FaultState[0][10] = Stamp_FState[0];
	FaultState[0][11] = Stamp_FState[1];//MdxFkControl[TRAV1].bit.FK_DIR;
	FaultState[0][12] = Stamp_FState[2];
	FaultState[0][13] = Fork1Dir;

#ifdef  __USE_STMC    
    FaultState[0][6] = STMC_DI.all;
    FaultState[0][7] = STMC_DO.all;
#endif
#ifdef  __USE_MDX    
    FaultState[0][14] = MDX61B.CONTROL1[LIFT].part.CONTROL;
    FaultState[0][15] = MDX61B.CONTROL1[LIFT].part.POSITION;
    FaultState[0][16] = MDX61B.CONTROL2[LIFT].part.SPEED;
    FaultState[0][17] = MDX61B.CONTROL2[LIFT].part.ACC_MSEC;
    FaultState[0][18] = MDX61B.CONTROL2[LIFT].part.DEC_MSEC;
    FaultState[0][19] = MDX61B.STATE1[LIFT].part.STATE;
    FaultState[0][20] = MDX61B.STATE1[LIFT].bit.INVST;
    FaultState[0][21] = MDX61B.STATE1[LIFT].part.POSITION;
    FaultState[0][22] = MDX61B.STATE2[LIFT].part.SPEED;
    FaultState[0][23] = MDX61B.STATE2[LIFT].part.CURRENT;
    FaultState[0][24] = 0;//MDX61B.STATE2[LIFT].part.UTILISATION;       //RHS190829
#endif    
    FaultState[0][25] = MC_Status;//POS_CONTROL[LIFT];  //RHS180920
    FaultState[0][26] = POS_STATE[LIFT];    //RHS180920
    FaultState[0][27] = ST_MCTM;             //RHS180920
    FaultState[0][28] = ST_MCFM;             //RHS180920
    FaultState[0][29] = MdxDogPosiOffset[LIFT]; //RHS180920
    
    switch (Code)
    {
        case 3 :
            TsData.ERR1.bit.GrEMS = 1;      
            FltType = 2;    //긴급정지에러
        
        case 10 :   // RTF, RTR
            TsData.ERR1.bit.LRTEr = 1;
            FltType = 1;
            break;     
        
        case 13 :   // 승강 리미트 스위치 (해당 인버터에서 정지 함)
            TsData.ERR1.bit.LSTEr = 1;
            FltType = 1;
            break;     
        
        case 14 :     // 주행 리미트 스위치 (해당 인버터에서 정지 함)
            TsData.ERR1.bit.TSTEr = 1;
            FltType = 1;
            break;
        
        case 19 :       // 광모뎀 에러
            TsData.ERR3.bit.OMDCtEr = 1;
            FltType = 1;
            break;     
        
        case 20 :   // GWL, GWR
            TsData.ERR1.bit.GWEr = 1;
            FltType = 1;
            break;
        case 33 :   // 포크 센서 이상
            HpChkFk = 0;
            FltType = 1;    
        case 38 :   // 승강 감속 이상
		case 39 :	// 주행 감속 이상
            FltType = 1;
            break;
        case 42 :   // PRU 이상
            FltType = 1;
            break;        
        case 46 :   // 주행1 인버터 에러
		case 49 :	// 주행2 인버터 에러
		case 91 :	// 주행 데이터 이상
            TsData.ERR2.bit.TINVEr = 1;
            POS_CONTROL[TRAV1] = Trav_MinMm;        // SW LIMIT
			HpChk[TRAV1] = 0;
            FltType = 1;
            break;
        case 43 : //    //상부모터 적용시 에러 //RHS190829
            FltType = 1;
            break;
        case 47 :   // 승강인버터 에러
		case 92 :	// 승강 데이터 이상
            POS_CONTROL[LIFT] = Lift_MinMm + *pLift_DnPosMm;            // SW LIMIT     
            TsData.ERR2.bit.LINVEr = 1;
			HpChk[LIFT] = 0;
            FltType = 1;
            break;
        
        case 48 :   // 포크1, 포크2 인버터 에러
#ifdef  __USE_STMC            
            TsData.STAT1.bit.HP = 0;    // 포크 원점 재확인 필요
            HpChkFk = 0;
            FltType = 1;
        
#elif   __USE_MDX_FK    // 포크동작 중 인버터 에러
            TsData.ERR2.bit.TINVEr = 1;
            POS_CONTROL[TRAV1] = Trav_MinMm;        // SW LIMIT
			HpChk[TRAV1] = 0;
            FltType = 1;
#endif        
            break;
        case 50 :   // 승강 원점확인 이상
            HpChk[LIFT] = 0;
            FltType = 1;            
            break;
        case 52 :   // 포크 원점확인 이상
            HpChkFk = 0;
            FltType = 1;            
            break;
        
        case 53 :   // 승강 감속 센서 이상
        case 54 :   // 주행 감속 센서 이상
            FltType = 2;
            break;
        
        case 88 :   // ST통신 이상
            TsData.STAT1.bit.HP = 0;    // 포크 원점 재확인 필요
            HpChkFk = 0;
            TsData.ERR3.bit.STCmEr = 1;
            FltType = 1;
            break;
        case 93 :
            hht_paraReq = 0;        // HHT Para Req Cancel
            break;
		case 94 :
			if(!HpChkFk)
			{
				MCU_DO.bit.F1IHB = 0;
				MCU_DO.bit.F2IHB = 0;
			}
			break;
		case 95 :
            MKY43.REG.MR0CR = 0x0080;   // MAIL0 RCV Clear
            MKY43.REG.MR1CR = 0x0080;   // MAIL0 RCV Clear    
            MKY43.REG.MR0CR |= 0x0040;   // MAIL0 RDY
            MKY43.REG.MR1CR |= 0x0040;   // MAIL1 RDY
			if(!HpChkFk)
			{
				MCU_DO.bit.F1IHB = 0;
				MCU_DO.bit.F2IHB = 0;
			}
            break;
        
        case 96 :   // 광모뎀 에러
            FltType = 2;    // 지상반 비상정지 포함
            break;
        
        case 98 :   // 기상반 비상정지
            TsData.ERR3.bit.CrEMS = 1;
            FltType = 2;
            break;
        
        case 99 :
            POS_CONTROL[LIFT] = Lift_MinMm + *pLift_DnPosMm;
            POS_CONTROL[TRAV1] = Trav_MinMm;        // SW LIMIT;
            break;        
        
        default :
            TsData.ERR3.bit.QusEr = 1;
            FltType = 4;
            break;
    }
    
    
    // 1: 일반에러, 2: 긴급정지에러, 3: 인버터간 통신 에러, 4: 
    switch (FltType)   // 일반에러
    {
        case 0 :    // 미설정
        case 4 :    // 미정의 
        case 1 :    // 일반에러 정지 // 추가 확인필요
            _INV_LIFT_RPDSTOP_ = 0;
            _INV_TRAV1_RPDSTOP_ = 0;      
            _INV_FORK1_RPDSTOP_ = 0;
            _INV_FORK2_RPDSTOP_ = 0;      
            _INV_LIFT_STOP_ = 0;
            _INV_TRAV1_STOP_ = 0;
            _INV_FORK1_STOP_ = 0;
			_INV_FORK2_STOP_ = 0;
			_INV_LIFT_START_ = 0;  
            _INV_TRAV1_START_ = 0;
			_INV_FORK1_START_ = 0;
			_INV_FORK2_START_ = 0;
#ifdef  __USE_MDX
            if (*pCtrlType[LIFT] == 0)
                LtMdxDogProcStart = 0;
#endif
        
#ifdef  __USE_STMC
            if (FK_STATE) 
                StopFork(2);    // Quick Stop
#elif   __USE_HIMC
            if (FK_STATE)
            {
                HIMC[LIFT].CONTROL3.bit.FK_RPD_STOP = 0;
                HIMC[TRAV1].CONTROL3.bit.FK_RPD_STOP = 0;

            }
#elif   __USE_MDX_FK
            if (FK_STATE)
            {
                MdxFkControl[TRAV1].bit.FK_STOP = 0;
                MdxFkControl[LIFT].bit.FK_STOP = 0;
                ST_MCFB = 0;
                ST_MCFB2 = 0;
            }
#endif            
        
        case 2 :    // 급정지필요 에러
            _INV_LIFT_RPDSTOP_ = 0;
            _INV_TRAV1_RPDSTOP_ = 0;
            _INV_LIFT_STOP_ = 0;
            _INV_TRAV1_STOP_ = 0;
            _INV_LIFT_START_ = 0;  
            _INV_TRAV1_START_ = 0;
#ifdef  __USE_MDX
            if (*pCtrlType[LIFT] == 0)
                LtMdxDogProcStart = 0;
#endif        
            
        
#ifdef  __USE_STMC
            if (FK_STATE) 
                StopFork(2);    // Quick Stop
#elif   __USE_HIMC
            if (FK_STATE)
            {
                HIMC[LIFT].CONTROL3.bit.FK_RPD_STOP = 0;
                HIMC[TRAV1].CONTROL3.bit.FK_RPD_STOP = 0;
            }            
#endif
            break;
        
        case 3 :    // MCU - 인버터간 통신 이상 (MCU_DO 출력으로 정지)
            
            break;
    }



    
#ifdef  __USE_STMC        
    //if (FK_STATE) StopFork(1);    // Deceleration Stop
    //STMC_DO.bit.FK1_SON = 0;
    //STMC_DO.bit.FK2_SON = 0;
	FkSonOffCnt = 0;
#elif   __USE_HIMC
    HIMC[LIFT].CONTROL3.bit.FK_STOP = 0;
    HIMC[TRAV1].CONTROL3.bit.FK_STOP = 0;
#elif   __USE_MDX_FK
    
#endif        
	for(uint16_t ii = 0; ii < 3; ii++)
		Stamp_FState[ii] = 0;
    // 통신데이터 초기화
    _INV_LIFT_JOGP_ = 0;
    _INV_LIFT_JOGN_ = 0;
    _INV_TRAV1_JOGP_ = 0;
    _INV_TRAV1_JOGN_ = 0;
	_INV_FORK1_JOGP_ = 0;
    _INV_FORK1_JOGN_ = 0;
    _INV_FORK2_JOGP_ = 0;
    _INV_FORK2_JOGN_ = 0;
   
	_INV_LIFT_MODESEL_ = 0;
    _INV_TRAV1_MODESEL_ = 0;
    _INV_LIFT_HOME_ = 0;
    _INV_TRAV1_HOME_ = 0;
    SpdData[LIFT].SPEED = 0;
    SpdData[TRAV1].SPEED = 0;
	SpdData[FORK1].SPEED = 0;
    SpdData[FORK2].SPEED = 0;
    _INV_LIFT_STOP_ = 0;
    _INV_TRAV1_STOP_ = 0;
    _INV_FORK1_STOP_ = 0;
    _INV_FORK2_STOP_ = 0;
    _INV_LIFT_START_ = 0;
    _INV_TRAV1_START_ = 0;
	_INV_FORK1_START_ = 0;
	_INV_FORK2_START_ = 0;
#ifdef  __USE_MDX
    if (*pCtrlType[LIFT] == 0)
        LtMdxDogProcStart = 0;
#endif    
	FK_STATE = FK_IDLE;
	FkAutoStep = 0;
    FkHomeStep = 0;
    HomeRtnFltCode = 0;
    TsData.STAT1.bit.RdyOnline = 0;
}
     
void INCLFltRst(void)
{
    int CntResetFlt = 0;
    
    do
    {
        CntResetFlt++;
        MCU_DO.bit.INCLSTR = 1;        
        FltRstStep = 0x0;
    }
    while(CntResetFlt<20);

    if(CntResetFlt >=20)
    {
        MCU_DO.bit.INCLSTR = 0;
        CntResetFlt = 0;
        FltRstStep = 0xFF;
    }
}
int32_t PRUFltRst (void)//RHS190813
{
    static int16_t CntMdxFltRst = 20; //약 1초
    int32_t  result = 0;
    switch (PRUFltRstStep)
    {
        case 0 :
            MCU_DO.bit.ALLRST = 1;  //RHS190803                
            PRUFltRstStep = 1;
            CntMdxFltRst = 10;
            result = 0;
            break;
        case 1 :
            MCU_DO.bit.ALLRST = 1;  //RHS190803                
            if (CntMdxFltRst-- < 0)    
            {
                MCU_DO.bit.ALLRST = 0;  //RHS190803
                CntMdxFltRst = 10;
                PRUFltRstStep = 2;
                result = 0;
            }
            break;
        case 2 :
            if (!MCU_DI.bit.TS_ENB)                       
            {    
                MCU_DO.bit.ALLRST = 0;  //RHS190803
                PRUFltRstStep = 0;
                result = 1;
            }
            if (CntMdxFltRst-- <0)       
            {
                PRUFltRstStep = 0;
                result = 0;
            } 
            break;
    }        
    return result;
}

void FaultReset(void)
{
        
    switch (FltCode)
    {
        case 42 : //PRU에러 
            //FltRstStep = 1;
            if(PRUFltRst())
            {
                FltRstStep = 0xFF;
            }
            break;

        case 43 :
            FltRstStep = 1; 
            INCLFltRst();
            break;
        case 46 : // 주행인버터 에러           
		case 91 :
#ifdef  __USE_MDX
                
            if ((MdxFltRst(TRAV1)) ==  0xFF)
            {
                FltRstStep = 0xFF;
            }
#else        
            HimcFltRst();
#endif        
            break;
        
        case 47 : // 승강인버터 에러
		case 92 :
#ifdef  __USE_MDX
//            FltRstStep = 1;     //hsh180704        
            if ((MdxFltRst(LIFT)) == 0xFF)
            {
               FltRstStep = 0xFF;
            }
#else        
            HimcFltRst();
#endif      
            break;
            
        case 48 :   // 포크인버터 에러
            if (MdxFltRst(FORK1) == 0xFF)
            {
                FltRstStep = 0xFF;
            }
            break;            
        case 49 :   // 주행인버터 2       
			if ((MdxFltRst(TRAV2)) == 0xFF)
			{
				FltRstStep = 0xFF;
			}
            break;
            
        case 88 :   // H-NET통신 에러
#ifdef  __USE_MDX
            flg_ST_LNG = 0;
            cnt_ST_LNG = 0;
            FltRstStep = 0xFF;
#else                
            HimcFltRst();   // HIMC 인버터도 같이 리셋
#endif
            break;
        
        default :   // 미정의 에러
            FltRstStep = 0xFF;
            break;
    }
    
    if (FltRstStep == 0xFF)
    {
        if ((Proc[0].FKNUM != 0) && (FltCode != 62)) // 작업이 있을 경우, FLT62는 작업확인 안함.
            flg_ReAutoProc = 1;
        TrIntFltRstStep = 0;
        LtIntFltRstStep = 0;
		FkIntFltRstStep = 0;
		PRUFltRstStep = 0;
        MCU_DO.bit.ALLRST = 0;
        flg_FAULT = 0;
        SC_STATE = INIT;	*pflgAbnormalInit = 0;
        FltCode = 0;
        FltSubCode = 0;
        FltRstStep = 0;
        TsData.ERR1.all = 0;
        TsData.ERR2.all = 0;
        TsData.ERR3.all = 0;
        _SC_MOVE_CNT_ = 0;
        LCD_ErrorUpdate = 0;
		RDC.bit.FkGoHOME = 0;
        MDX61B.CONTROL1[LIFT].bit.RPD_STOP = 1;
        MDX61B.CONTROL1[TRAV1].bit.RPD_STOP = 1;
        MDX61B.CONTROL1[FORK1].bit.RPD_STOP = 1;
        MDX61B.CONTROL1[FORK2].bit.RPD_STOP = 1;
        ProcStep = IDLE;
        RDC.bit.RESET = 0;
        RHS2.bit.RESET = 0;		
		TsData.TsFuncKey.bit.RESET = 0;
        
        
        // CALIB
        if (*pCalibCmd[TRAV1] == 1)     *pCalibCmd[TRAV1] = 0;
        MailPosStep[TRAV1] = 0;
        TrCalibStep = 0;
        TsData.STAT3.bit.T_INI = 0;
        if (*pCalibCmd[LIFT] == 1)      *pCalibCmd[LIFT] = 0;
        MailPosStep[LIFT] = 0;
        LtCalibStep = 0;
        TsData.TunningCmd.bit.LTTUNNING = 0;
        TsData.TunningCmd.bit.TRTUNNING = 0;
        TsData.STAT3.bit.L_INI = 0;
        flgCycleStop = 0;
        LtHomeStep = 0;
        TrHomeStep = 0;
        cntProcStep = 0;    //hsh180207		//RHS200904
		TrOverrunCnt = 0;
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
    }
}
/*
int32_t MdxFltRst (uint16_t INV)
{
    static uint16_t CntMdxFltRst = 20; //약 1초
    int32_t  result = 0;
    
    switch (INV)
    {
        case    TRAV1 :      // 주행인버터
		case	TRAV2 :		 // 주행인버터2
            switch (TrIntFltRstStep)
            {
                case 0 :
                    if (_INV_TRAV1_ERR_)
                    {
                        _INV_TRAV1_RESET_ = 1;
                        MCU_DO.bit.ALLRST = 1;  //RHS190803
                    }
                    if (*pUseTrav2 && _INV_TRAV2_ERR_)
                    {
                        _INV_TRAV2_RESET_ = 1;
                        MCU_DO.bit.ALLRST = 1;  //RHS190803
                    }
                    TrIntFltRstStep = 1;
                    CntMdxFltRst = 30;
                    break;
                case 1 :
                    if (_INV_TRAV1_ERR_)
                    {
                        _INV_TRAV1_RESET_ = 1;
                        MCU_DO.bit.ALLRST = 1;  //RHS190803
                    }
                    if (*pUseTrav2 && _INV_TRAV2_ERR_)
                    {
                        _INV_TRAV2_RESET_ = 1;
                        MCU_DO.bit.ALLRST = 1;  //RHS190803
                    }
                    if (!CntMdxFltRst--)    
                    {
                        _INV_TRAV1_RESET_ = 0;             
                        MCU_DO.bit.ALLRST = 0;  //RHS190803                        
                        if (*pUseTrav2)
                        {
                            _INV_TRAV2_RESET_ = 0;
                        }
                        TrIntFltRstStep = 2;
                        CntMdxFltRst = 20;
                    }
                    break;
                case 2 :                  
                    if (*pUseTrav2)
                    {
                        if ((!_INV_TRAV1_ERR_) && (!_INV_TRAV2_ERR_))
                        {
                            TrIntFltRstStep = 0;
                            result = 1;
                        }
                    }
                    else
                    {
                        if (!_INV_TRAV1_ERR_)
                        {
                            TrIntFltRstStep = 0;
                            result = 1;
                        }
                    }
                    if (!CntMdxFltRst--)       
                    {
                        TrIntFltRstStep = 0;
                        result = 1;
                    }                        
                    break;
            }           
        
            break;
        
        case    LIFT :
            switch (LtIntFltRstStep)
            {
                case 0 :
                    _INV_LIFT_RESET_ = 1;     
                    MCU_DO.bit.ALLRST = 1;  //RHS190803
                    LtIntFltRstStep = 1;
                    CntMdxFltRst = 10;
                    break;
                case 1 :
                    if (!CntMdxFltRst--)    
                    {
                        _INV_LIFT_RESET_ = 0;
                        MCU_DO.bit.ALLRST = 0;  //RHS190803
                        CntMdxFltRst = 20;
                        LtIntFltRstStep = 2;
                    }
                    break;
                case 2 :
                    if (_INV_LIFT_ERR_)                       
                    {    
                        LtIntFltRstStep = 0;
                        result = 1;
                    }
                    if (!CntMdxFltRst--)       
                    {
                        LtIntFltRstStep = 0;
                        result = 1;
                    } 
                    break;
            }        
            break;
    }
    return result;
}
*/




int32_t MdxFltRst (uint16_t INV)
{
    switch (INV)
    {
        case    TRAV1 :     // 주행인버터
        case    TRAV2 :     // 주행인버터2
		case	LIFT  :
		case	FORK1 :
		case	FORK2 :
			switch (FltRstStep)
			{
                case 0 :
					_INV_TRAV1_RESET_ = 1;
					_INV_TRAV2_RESET_ = 1;
					_INV_LIFT_RESET_ = 1;
					_INV_FORK1_RESET_ = 1;
					_INV_FORK2_RESET_ = 1;
                    MCU_DO.bit.ALLRST = 1;  //RHS190803
				
					FltRstStep = 1;
					CntMdxFltRst = 20;
				case 1 :
					//_INV_TRAV1_RESET_ = 1;
                    MCU_DO.bit.ALLRST = 1;  //RHS190803
					if (CntMdxFltRst-- < 0)    
                    {                 
                        if (*pUseTrav2)
                        {
                    //        _INV_TRAV2_RESET_ = 0;             
                        }
                        FltRstStep = 2;
                        CntMdxFltRst = 20;
                    }
                    break;
				case 2 :
					if (CntMdxFltRst-- < 0)       
					{
						_INV_TRAV1_RESET_ = 0;
						_INV_TRAV2_RESET_ = 0;
						_INV_LIFT_RESET_ = 0;
						_INV_FORK1_RESET_ = 0;
						_INV_FORK2_RESET_ = 0;
						MCU_DO.bit.ALLRST = 0;  //RHS190803   
						CntMdxFltRst = 0;
						FltRstStep = 0xFF;
					}   
			}					
    }
    return FltRstStep;
}

void HimcFltRst (void)
{
    static int16_t CntHimcFltRst;
    
    switch (FltRstStep)
    {
        case 0 :
            _INV_TRAV1_RESET_ = 1;
            _INV_LIFT_RESET_ = 1;
            CntHimcFltRst = 10;     //0.5초
            FltRstStep = 1;

            break;
            
        case 1 :
            if (!CntHimcFltRst--)    
            {
                _INV_TRAV1_RESET_ = 0;
                _INV_LIFT_RESET_ = 0;
                CntHimcFltRst = 100;    // 5초
                FltRstStep = 2;
            }
            
        case 2 :
            if (((!_INV_TRAV1_ERR_) && (!_INV_LIFT_ERR_)) || !CntHimcFltRst--)
            {
                FltRstStep = 3;
            }
            break;
                    
        case 3 :
            flg_ST_LNG = 0;
            cnt_ST_LNG = 0;
            FltRstStep = 0xFF;
            break;         
    }
}


