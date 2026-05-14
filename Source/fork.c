#include "base.h"

uint16_t FK_STATE = FK_IDLE;

#ifdef __USE_HIMC
int32_t *pFKUS_AH = &MENU_30X_List[ITEM_300].Value;           // [mpm] 자동 화물 無
int32_t *pFKLS_AH = &MENU_30X_List[ITEM_301].Value;          // [mpm] Creep 속도
int32_t *pFKACC_AH = &MENU_30X_List[ITEM_302].Value;          // [mps2]
int32_t *pFKDEC_AH = &MENU_30X_List[ITEM_303].Value;
int32_t *pFKJT_AH = &MENU_30X_List[ITEM_304].Value;

int32_t *pFKUS_AM = &MENU_30X_List[ITEM_305].Value;           // [mpm] 자동 화물 有
int32_t *pFKLS_AM = &MENU_30X_List[ITEM_306].Value;          // [mpm] Creep 속도
int32_t *pFKACC_AM = &MENU_30X_List[ITEM_307].Value;          // [mps2]
int32_t *pFKDEC_AM = &MENU_30X_List[ITEM_308].Value;
int32_t *pFKJT_AM = &MENU_30X_List[ITEM_309].Value;

int32_t *pFKUS_MA = &MENU_30X_List[ITEM_310].Value;           // [mpm] 수동 속도
int32_t *pFKLS_MA = &MENU_30X_List[ITEM_311].Value;          // [mpm] Creep 속도
int32_t *pFKACC_MA = &MENU_30X_List[ITEM_312].Value;          // [mps2]
int32_t *pFKDEC_MA = &MENU_30X_List[ITEM_313].Value;
int32_t *pFKJT_MA = &MENU_30X_List[ITEM_314].Value;

int32_t *pFKUS_FCD = &MENU_30X_List[ITEM_315].Value;           // [mpm] 자동 강제모드
int32_t *pFKLS_FCD = &MENU_30X_List[ITEM_316].Value;          // [mpm] Creep 속도
int32_t *pFKACC_FCD = &MENU_30X_List[ITEM_317].Value;          // [mps2]
int32_t *pFKDEC_FCD = &MENU_30X_List[ITEM_318].Value;
int32_t *pFKJT_FCD = &MENU_30X_List[ITEM_319].Value;

int32_t *pFKUS_HOME = &MENU_30X_List[ITEM_320].Value;           // [mpm] 자동 원점확인
int32_t *pFKLS_HOME = &MENU_30X_List[ITEM_321].Value;          // [mpm] Creep 속도
int32_t *pFKACC_HOME = &MENU_30X_List[ITEM_322].Value;          // [mps2]
int32_t *pFKDEC_HOME = &MENU_30X_List[ITEM_323].Value;
int32_t *pFKJT_HOME = &MENU_30X_List[ITEM_324].Value;

int32_t *pFK_STROKE_AT_H = &MENU_30X_List[ITEM_325].Value;
int32_t *pFK_STROKE_AT_M = &MENU_30X_List[ITEM_326].Value;

int32_t *pRATE_FK_MPM = &MENU_30X_List[ITEM_327].Value;
int32_t *pRATE_FK_RPM = &MENU_30X_List[ITEM_328].Value;

uint16_t FkHomeStep;
uint16_t flgFIN_FkHome;
uint16_t Mky44Discon;
uint16_t FkAutoStep;


uint16_t ChkFkStopHimc (uint16_t AX)	    //1:AX0, 2:AX1, 3:AX0/1
{
	switch(AX)
	{
		case AX0 :
			if (!_FK1_MT_TN_)   return 1;
			break;
			
		case AX1 :
			if (!_FK2_MT_TN_)	return 1;
            break;
			
		case AX0_1 :
			if (!_FK1_MT_TN_ && !_FK2_MT_TN_) return 1;
            break;
	}
	return 0;
}


void    Fork_Auto_Himc(uint16_t FKNUM, uint16_t FK1DIR, uint16_t FK2DIR, uint16_t SPEED) //1=고속, 2=저속
{    
    static uint32_t Fk1Sensor = 0;
    static uint32_t Fk2Sensor = 0;
    
	switch (FkAutoStep)
	{	
		case 0:
			if (FKNUM & 0x1)   // FK1
            {
                Fk1Sensor = ST_FCL1 | (ST_FCR1 << 1) | (ST_FEL1 << 2) | (ST_FER1 << 3);
                switch (Fk1Sensor)
                {
                    case    0x0003 :    // FCL, FCR 
                        if (FK1DIR == 1)        HIMC[TRAV1].CONTROL3.bit.FK_DIR = 1;
                        else if (FK1DIR == 2)   HIMC[TRAV1].CONTROL3.bit.FK_DIR = 2;  
                        break;
                    case    0x0004 :     // FEL
                        if (FK1DIR == 0)        HIMC[TRAV1].CONTROL3.bit.FK_DIR = 2;
                        break;
                    case    0x0008 :    // FER
                        if (FK1DIR == 0)        HIMC[TRAV1].CONTROL3.bit.FK_DIR = 1;
                        break;
                    default :
                        HIMC[TRAV1].CONTROL3.bit.FK_DIR = 0;
                        break;
                }
                
                if (HIMC[TRAV1].CONTROL3.bit.FK_DIR == 0)
                {
                    FaultRaise(93, 3);          //FLT93-3
                    FK_STATE = FK_IDLE;
                    FkAutoStep = 0;
                    return;
                }
                
                if (SPEED == 1) HIMC[TRAV1].CONTROL3.bit.FK_SPD = SS_FK_AT_H;
                else            HIMC[TRAV1].CONTROL3.bit.FK_SPD = SS_FK_AT_M;
                HIMC[TRAV1].CONTROL3.bit.FK_STOP = 1;

                if (FKNUM == 1)   FkAutoStep = 1;
			}
            
            if (FKNUM & 0x2)   // FK2
            {
                Fk2Sensor = ST_FCL2 | (ST_FCR2 << 1) | (ST_FEL2 << 2) | (ST_FER2 << 3);
                switch (Fk2Sensor)
                {
                    case    0x0003 :    
                        if (FK2DIR == 1)        HIMC[LIFT].CONTROL3.bit.FK_DIR = 1;
                        else if (FK2DIR == 2)   HIMC[LIFT].CONTROL3.bit.FK_DIR = 2;  
                        break;
                    case    0x0004 :
                        if (FK2DIR == 0)        HIMC[LIFT].CONTROL3.bit.FK_DIR = 2;
                        break;
                    case    0x0008 :
                        if (FK2DIR == 0)        HIMC[LIFT].CONTROL3.bit.FK_DIR = 1;
                        break;
                    default :
                        HIMC[LIFT].CONTROL3.bit.FK_DIR = 0;
                        break;
                }
                
                if (HIMC[LIFT].CONTROL3.bit.FK_DIR == 0)
                {
                    FaultRaise(93, 4);          //FLT93-4
                    FK_STATE = FK_IDLE;
                    FkAutoStep = 0;
                    return;
                }
                
                if (SPEED == 1) HIMC[LIFT].CONTROL3.bit.FK_SPD = SS_FK_AT_H;
                else            HIMC[LIFT].CONTROL3.bit.FK_SPD = SS_FK_AT_M;
                HIMC[LIFT].CONTROL3.bit.FK_STOP = 1;

                FkAutoStep = 1;    
            }
                
            break;
			
		case 1:
			if (FKNUM & 0x1)
            {
                if(ChkFkStopHimc(FK1))
                {        
                    if (Fk1Sensor != (ST_FCL1 | (ST_FCR1 << 1) | (ST_FEL1 << 2) | (ST_FER1 << 3)))
                    {
                        HIMC[TRAV1].CONTROL3.bit.FK_DIR = 0;
                        HIMC[TRAV1].CONTROL3.bit.FK_STOP = 0;
                    }
                }
            }
            if (FKNUM & 0x2)
            {
                if(ChkFkStopHimc(FK2))
                {
                    if (Fk2Sensor != (ST_FCL2 | (ST_FCR2 << 1) | (ST_FEL2 << 2) | (ST_FER2 << 3)))
                    {
                        HIMC[LIFT].CONTROL3.bit.FK_DIR = 0;
                        HIMC[LIFT].CONTROL3.bit.FK_STOP = 0;
                    }
                }
            }
            
            if (!HIMC[TRAV1].CONTROL3.bit.FK_STOP && !HIMC[LIFT].CONTROL3.bit.FK_STOP)
            {
                Fk1Sensor = 0;
                Fk2Sensor = 0;
                FK_STATE = FK_IDLE;
                FkAutoStep = 0;
            }
			break;
	}
}


void Fork_Manual_Himc(uint16_t FKNUM, uint16_t DIR)
{
    static uint16_t Fk1Step = 0;
    static uint16_t Fk2Step = 0;
    static uint16_t    sensor;
    
    uint32_t    FkStop = 0;
    uint16_t*   fStep;
    STSDI*      fST_SEN;
    control3_ST*    pFKCONTROL;
    
    switch (FKNUM)
    {
        case 1 :
            fStep = &Fk1Step;
            fST_SEN = &ST18;
            pFKCONTROL = &HIMC[TRAV1].CONTROL3;
            break;
        
        case 2 :
            fStep = &Fk2Step;
            fST_SEN = &ST20;
            pFKCONTROL = &HIMC[LIFT].CONTROL3;
            break; 
   
        default :
            return;
    }
	
	switch(*fStep)
	{	
		case 0:
            sensor = fST_FCL | (fST_FCR << 1) | (fST_FEL << 2) | (fST_FER << 3);
            switch (sensor)
            {
                case 0 :
                case 1 :
                case 2 :
                case 3 :
                    break;
                case 4 :    // FEL
                    if (DIR == 1)   // LEFT
                    {
                        FK_STATE = FK_IDLE;
                        *fStep = 0;
                        return;
                    }
                    break;
                case 8 :    // FER
                    if (DIR == 2)   // RIGHT
                    {
                        FK_STATE = FK_IDLE;
                        *fStep = 0;
                        return;
                    }
                    break;
                default :
                    // 포크 센서 이상
                    FK_STATE = FK_IDLE;
                    *fStep = 0;
                    FaultRaise(33, 1);      //FLT33-1
                    return;
            
            }
            pFKCONTROL->bit.FK_DIR = DIR;
            pFKCONTROL->bit.FK_SPD = SS_FK_MA;
            pFKCONTROL->bit.FK_STOP = 1;
			*fStep = 1;
            FkManCmdStop = 0;
			break;
			
		case 1:
            switch (sensor)
            {
                case 0 :    // NONE
                    if ((fST_FCL && fST_FCR) || fST_FEL || fST_FER)     FkStop = 1;
                    break;
                case 1 :    // FCL
                case 2 :    // FCR
                case 3 :    // FCL && FCR
                    if (fST_FEL || fST_FER) FkStop = 1;
                    break;
                case 4 :    // FEL
                    if ((fST_FCL && fST_FCR) || fST_FER)     FkStop = 1;
                    break;
                case 8 :    // FER
                    if ((fST_FCL && fST_FCR) || fST_FEL)     FkStop = 1;
                    break;
                default :
                    // 포크이상
                    FkStop = 1;
                    FaultRaise(33, 2);      //FLT33-2
                    break;
            }

            if (FkManCmdStop || FkStop)
            {
                if (FkManCmdStop){
                    pFKCONTROL->bit.FK_STOP = 0;
                }
                FkManCmdStop = 0;
                FkStop = 0;
				*fStep = 2;
			}
			break;
            
        case 2:
            if(ChkFkStopHimc(FKNUM))
			{		
				pFKCONTROL->bit.FK_DIR = 0;
                pFKCONTROL->bit.FK_STOP = 0;
                FK_STATE = FK_IDLE;
                *fStep = 0;
            }
            break;   
	}
}


uint16_t Fork_Home_Himc(uint16_t  FKNUM)
{
	static uint16_t Fk1Step = 0x10;
    static uint16_t Fk2Step = 0x10;
	uint16_t    sensor;
    uint16_t*   fStep;
    uint16_t    FIN = 0;
    STSDI*      fST_SEN;
    control3_ST*    pFKCONTROL;
    
    if ((*pflg_FkType & 0x1) == 0)     // Single Fork Type
    {
        Fk2Step = 0x99;
    }
    
    switch (FKNUM)
    {
        case 1 :    // FK1
            fStep = &Fk1Step;
            fST_SEN = &ST18;
            pFKCONTROL = &HIMC[TRAV1].CONTROL3;
            break;
        
        case 2 :    // FK2
            fStep = &Fk2Step;
            fST_SEN = &ST20;
            pFKCONTROL = &HIMC[LIFT].CONTROL3;
            break;
    }
	
	switch(*fStep)
	{
		case 0x10 :
            pFKCONTROL->bit.FK_SPD = SS_FK_HOME;
			sensor = fST_FCL | (fST_FCR << 1) | (fST_GWL << 2) | (fST_GWR << 3);	
			*fStep = sensor & 0x0F;
			break;
			
		case 0 : // 0000
		case 1 : // 0001 (FCL : ON)	
		case 2 : // 0010 (FCR : ON)	
		case 3 : // 0011 (FCL, FCR : ON)
        case 9 : // 1001 (GWR, FCL : ON)
        case 7 : // 0111 (GWL, FCL, FCR : ON)
		case 8 : // 1000 (GWR : ON)
        case 11: // 1000 (GWR, FCL, FCR : ON)
			// 좌측 이동
            pFKCONTROL->bit.FK_DIR = 1;
            pFKCONTROL->bit.FK_STOP = 1;
			*fStep = 0x11;
			break;
        
		case 6 : // 0110 (GWL, FCR : ON)	
		case 4 : // 0100 (GWL : ON)
			// 우측 이동
			pFKCONTROL->bit.FK_DIR = 2;
            pFKCONTROL->bit.FK_STOP = 1;
			*fStep = 0x12;
			break;
        
        case 0x14 : // 정지확인
            if(ChkFkStopHimc(FKNUM) != 0) *fStep = 4;	// 우측 이동
            break;
			
		case 0x11 :
			// GWL 센서 감지 후 감속정지
			if(!fST_GWL || fST_FCL)	return 0;
			pFKCONTROL->bit.FK_DIR = 0;
            pFKCONTROL->bit.FK_STOP = 0;
            *fStep = 0x14;
			break;
						
		case 0x12 :	
			// 중앙 센서 감지 후 감속정지
			if(!(fST_FCL && fST_FCR))	return 0;
			pFKCONTROL->bit.FK_DIR = 0;
            pFKCONTROL->bit.FK_STOP = 0;
			*fStep = 0x13;
			break;
			
		case 0x13 :
			//정지 후 센서 확인
			if(ChkFkStopHimc(FKNUM) == 0)	return 0;
			if (fST_FCL && fST_FCR)
            {
                *fStep = 0x99;
            }
            else
            {
                FaultRaise (52, FKNUM);     // FLT52-1, FLT52-2
            }
        case 0x99 :
			
            if ((Fk1Step == 0x99) && (Fk2Step == 0x99))
            {                
                flgFIN_FkHome = 1;
                FkHomeStep = 3;
                Fk1Step = 0x10;
                Fk2Step = 0x10;
                *fStep = 0x10;
                FIN = FKNUM;
            }          
            break;
			
		default :
			//센서 이상
			*fStep = 0x10;
			return 0;
	}
    return FIN;
}



void ForkProc(void)
{    
    switch (FK_STATE)
    {
        // 0 : FK 대기상태
        case    FK_IDLE :
            FkManCmdStop = 0;
            break;
        
        // 1 : FK 원점확인
        case    FK_HOME :
            switch (FkHomeStep)
            {
                case 1 :                    
                    flgFIN_FkHome = 0;
                    FkHomeStep = 2;
                    break;
            
                case 2 :                       
                    if ((_FK1_RD_ || !(ForkSel & FK1)) && (_FK2_RD_ || !(ForkSel & FK2)))
                    {        
                        if (!(flgFIN_FkHome & 0x1))    flgFIN_FkHome |= Fork_Home_Himc(FK1);   // 원점 확인 완료 확인
                        if (!(flgFIN_FkHome & 0x2))    flgFIN_FkHome |= Fork_Home_Himc(FK2);
                        
                        if (flgFIN_FkHome == 3)
                        {
                            FkHomeStep = 3;
                        }
                    }
                    break;
                
                case 3 :
                    FK_STATE = FK_IDLE;
                    HpChkFk = 1;
                    FkHomeStep = 0;
                    break;
                    
            }
            break;
        
        // 2 : FK 수동
        case    FK_MANUAL :
            if ((_FK1_RD_ || !(ForkSel & FK1)) && (_FK2_RD_ || !(ForkSel & FK2)))
            {        
                Fork_Manual_Himc(ForkSel, Fork1Dir);
            }            

            break;
        
        // 3 : FK 자동
        case    FK_AUTO :       
            if ((_FK1_RD_ || !(ForkSel & FK1)) && (_FK2_RD_ || !(ForkSel & FK2)))
            {
                Fork_Auto_Himc(ForkSel, Fork1Dir, Fork2Dir, ForkSpd);
            }
            break;
    }
}
#endif
