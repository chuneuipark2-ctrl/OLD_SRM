#include "base.h"


#ifdef __USE_MDX_FK
    

    
uint32_t McSel[2];
uint32_t McRdy[2];
int32_t  cntMCTMCHGT = _CNT_MCCHGT_ >> 1;
int32_t  cntMCTMRDYT = _CNT_MCRDYT_ >> 1;
int32_t  cntMCTMFLTT;
int32_t  cntT1PSF;
int32_t  cntMCLMCHGT = _CNT_MCCHGT_ >> 1;
int32_t  cntMCLMRDYT = _CNT_MCRDYT_ >> 1;
int32_t  cntMCLMFLTT;
int32_t  cntLPSF;
uint16_t Fkdelaycnt = 0;
//RHS191225
uint16_t Fk1HomeStep = 0x10;
uint16_t Fk2HomeStep = 0x10;					

uint32_t MdxFk1Sensor;
uint32_t MdxFk2Sensor;

control3_ST MdxFkControl[2];
    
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

//int32_t *pFK_STROKE_AT_H = &MENU_30X_List[ITEM_325].Value;
//int32_t *pFK_STROKE_AT_M = &MENU_30X_List[ITEM_326].Value;

//int32_t *pFK_STROKE_AT_H_DD = &MENU_30X_List[ITEM_331].Value;
//int32_t *pFK_STROKE_AT_M_DD = &MENU_30X_List[ITEM_332].Value;

int32_t *pFK_STROKE_AT_H_F = &MENU_30X_List[ITEM_325].Value;
int32_t *pFK_STROKE_AT_M_F = &MENU_30X_List[ITEM_326].Value;
int32_t *pFK_STROKE_AT_H_H = &MENU_30X_List[ITEM_331].Value;
int32_t *pFK_STROKE_AT_M_H = &MENU_30X_List[ITEM_332].Value;
int32_t *pFK_STROKE_AT_H_M = &MENU_30X_List[ITEM_338].Value;
int32_t *pFK_STROKE_AT_M_M = &MENU_30X_List[ITEM_339].Value;

int32_t *pRATE_FK_MPM = &MENU_30X_List[ITEM_327].Value;
int32_t *pRATE_FK_RPM = &MENU_30X_List[ITEM_328].Value;
int32_t *pFK1Option = &MENU_30X_List[ITEM_329].Value;
int32_t *pFK2Option = &MENU_30X_List[ITEM_330].Value;

int32_t	*pFkPosiTolerance = &MENU_30X_List[ITEM_333].Value;
int32_t	*pFkPosiHysteresis = &MENU_30X_List[ITEM_334].Value;


int32_t *pFK_ENC_CTRL = &MENU_30X_List[ITEM_340].Value;
int32_t *pFK_STROKE_MM_F = &MENU_30X_List[ITEM_341].Value;
int32_t *pFK_STROKE_MM_H = &MENU_30X_List[ITEM_342].Value;
int32_t *pFK_STROKE_MM_M = &MENU_30X_List[ITEM_343].Value;
int32_t *pFK_ENC_PLUSE_MM = &MENU_30X_List[ITEM_345].Value;
int32_t *_cntfkStop_ = &MENU_30X_List[ITEM_335].Value;

int32_t *pfkCenterStop = &MENU_30X_List[ITEM_313].Value;        // 240626 shk 포크 센터 정지 딜레이 추가
//RHS200215
int32_t *pFK_STROKE_MM_RF = &MENU_30X_List[ITEM_346].Value;
int32_t *pFK_STROKE_MM_RH = &MENU_30X_List[ITEM_347].Value;
int32_t *pFK_STROKE_MM_RM = &MENU_30X_List[ITEM_348].Value;
int32_t *pFK2_STROKE_MM = &MENU_30X_List[ITEM_349].Value;
//RHS180920
int32_t *pMcChgCnt = &MENU_9XX_List[ITEM_926].Value;
int32_t *pMcRdyCnt = &MENU_9XX_List[ITEM_927].Value;
int32_t *pMcFltCnt = &MENU_9XX_List[ITEM_928].Value;
int32_t *InvPsfRdyCnt = &MENU_9XX_List[ITEM_929].Value;
int32_t *VFkDDHomeOption = &MENU_9XX_List[ITEM_955].Value;
//~RHS180920
uint16_t FkHomeStep;
uint16_t flgFIN_FkHome;
uint16_t Mky44Discon;
uint16_t FkAutoStep,FkManuStep;
int32_t F1SenPos, F2SenPos;//RHS190527
int32_t FkDecMM_AH;
int32_t FkDecMM_AM;
float MAX_FORK_RPM, MAX_FORK_MPM;//RHS191225

uint32_t    Fk1EncSTurn;
uint32_t    Fk1EncMTurn;
int32_t     Fk1Enc1;
int32_t     Fk1Enc2;
int32_t     Fk1EncData;
float       Fk1EncMm;
int32_t     Fk1EncPos,Fk2EncPos;
uint32_t Temp_FkSpd = 0, Temp_FkStrk = 0,Temp_FK_START_POS = 0,Temp_FK_DIR = 0,Temp2_FkSpdStopSen = 0;
uint16_t    MC_Status = 0;  //RHS180920
int32_t		Fk_Stop_cnt = 5;
uint16_t 	old_HpChkFk = 0,Init_FK_SEN = 0;
    int32_t FkHomeStopCnt;
uint16_t	Fk1Step = 0x10,Fk2Step = 0x10;
int32_t     tempFk1PosiTolerance;
int32_t     tempFk2PosiTolerance;
extern uint16_t ForkRefStep;
uint16_t 	FkStep;		//RHS220102
uint16_t	MonManualStep;
uint16_t	FKMon1,FKMon2,FKMon3;
void UpdateFkData (void)
{
    FkDecMM_AH = (int32_t)((float)*pFKUS_AH / 60.f) * ((float)*pFKUS_AH / 60.f) / ((float)*pFKDEC_AH * 0.1f) * 0.5f;
    FkDecMM_AM = (int32_t)((float)*pFKUS_AM / 60.f) * ((float)*pFKUS_AM / 60.f) / ((float)*pFKDEC_AH * 0.1f) * 0.5f;
}

uint16_t ChkFkStopMdx (uint16_t AX)	    //1:AX0, 2:AX1, 3:AX0/1         // 포크모터 회전상태 체크
{
	switch(AX)
	{
		case AX0 :
			if (!_INV_FORK1_MTTN_)   return 1;              // 포크1 모터 회전 비트    MDX61B.STATE1[FORK1].bit.MT_TN
			break;
			
		case AX1 :
			if (!_INV_FORK2_MTTN_)	return 1;               // 포크2 모터 회전 비트    MDX61B.STATE1[FORK2].bit.MT_TN    
            break;
			
		case AX0_1 :
			if (!_INV_FORK1_MTTN_ && !_INV_FORK2_MTTN_) return 1;
            break;
	}
	return 0;
}


void    Fork_eAuto_Mdx(uint16_t FKNUM, uint16_t FK1DIR, uint16_t SPEED)     
{         
  static int32_t  cntMtTn;
  static int32_t cntStopDly;
	  
    switch (FkAutoStep)
    {	
      case	0 :			
			switch (SPEED)
			{
				case	1 :		// 고속
					SpdData[FORK1] = SpdSet[FORK1][SS_AT_H];
                    SpdData[FORK2] = SpdSet[FORK2][SS_AT_H];
					break;
				
				case	2 :		// 중속
					SpdData[FORK1] = SpdSet[FORK1][SS_AT_M];
                    SpdData[FORK2] = SpdSet[FORK2][SS_AT_M];
					break;
			}	
			if(*pLift_UpPosMm_VRT)
			{
				switch (FK1DIR)
				{
					case 	0 :
						POS_CONTROL[FORK1] = 0;
						POS_CONTROL[FORK2] = 0;
						break;
					
					case	1 ://좌
						if(MdxFkControl[TRAV1].bit.FK_MODE == 0)//FULL
							POS_CONTROL[FORK1]= *pFK_STROKE_MM_F;
						else if(MdxFkControl[TRAV1].bit.FK_MODE == 1)//HALF
							POS_CONTROL[FORK2]= *pFK_STROKE_MM_H;
						else if(MdxFkControl[TRAV1].bit.FK_MODE == 2)//MIDDLE
							POS_CONTROL[FORK1]= *pFK_STROKE_MM_M;
						break;
					
					case	2 ://우
						if(MdxFkControl[TRAV1].bit.FK_MODE == 0)//FULL
							POS_CONTROL[FORK1]= -*pFK_STROKE_MM_RF;
						else if(MdxFkControl[TRAV1].bit.FK_MODE == 1)//HALF
							POS_CONTROL[FORK2]= -*pFK_STROKE_MM_RH;
						else if(MdxFkControl[TRAV1].bit.FK_MODE == 2)//MIDDLE
							POS_CONTROL[FORK1]= -*pFK_STROKE_MM_RM;
						break;
				}
				
				if(_INV_TRAV1_MTSEL_ == 4)	//FULL, FK1
				{
					_INV_FORK1_MODESEL_ = FORK1_AUTO_MODE;
					_INV_FORK1_STOP_ = 1;
					_INV_FORK1_RPDSTOP_ = 1;
					_INV_FORK1_START_ = 1;
					ST_MCFB = 1;
				}
				else if(_INV_TRAV1_MTSEL_ == 2)	//HALF, FK2
				{
					_INV_FORK2_MODESEL_ = FORK1_AUTO_MODE;
					_INV_FORK2_STOP_ = 1;
					_INV_FORK2_RPDSTOP_ = 1;
					_INV_FORK2_START_ = 1;
					ST_MCFB2 = 1;
				}
				cntMtTn = 0;
				FkAutoStep = 1;	
			}
			else
			{
				if (FKNUM & 1)   // FK1
				{				
					switch (FK1DIR)
					{
						case 	0 :
							POS_CONTROL[FORK1] = 0;
							break;
						
						case	1 ://좌
							if(MdxFkControl[TRAV1].bit.FK_MODE == 0)//FULL
								POS_CONTROL[FORK1]= *pFK_STROKE_MM_F;
							else if(MdxFkControl[TRAV1].bit.FK_MODE == 1)//HALF
								POS_CONTROL[FORK1]= *pFK_STROKE_MM_H;
							else if(MdxFkControl[TRAV1].bit.FK_MODE == 2)//MIDDLE
								POS_CONTROL[FORK1]= *pFK_STROKE_MM_M;
							break;
						
						case	2 ://우
							if(MdxFkControl[TRAV1].bit.FK_MODE == 0)//FULL
								POS_CONTROL[FORK1]= -*pFK_STROKE_MM_RF;
							else if(MdxFkControl[TRAV1].bit.FK_MODE == 1)//HALF
								POS_CONTROL[FORK1]= -*pFK_STROKE_MM_RH;
							else if(MdxFkControl[TRAV1].bit.FK_MODE == 2)//MIDDLE
								POS_CONTROL[FORK1]= -*pFK_STROKE_MM_RM;
							break;
					}					
					_INV_FORK1_MODESEL_ = FORK1_AUTO_MODE;
					_INV_FORK1_STOP_ = 1;
					_INV_FORK1_RPDSTOP_ = 1;
					_INV_FORK1_START_ = 1;
					ST_MCFB = 1;
				}
				if (FKNUM & 2)   // FK2
				{				
					switch (FK1DIR)
					{
						case 	0 :
							POS_CONTROL[FORK2] = 0;
							break;
						
						case	1 ://좌
							if(MdxFkControl[LIFT].bit.FK_MODE == 0)//FULL
								POS_CONTROL[FORK2]= *pFK_STROKE_MM_F;
							else if(MdxFkControl[LIFT].bit.FK_MODE == 1)//HALF
								POS_CONTROL[FORK2]= *pFK_STROKE_MM_H;
							else if(MdxFkControl[LIFT].bit.FK_MODE == 2)//MIDDLE
								POS_CONTROL[FORK2]= *pFK_STROKE_MM_M;
							break;
						
						case	2 ://우
							if(MdxFkControl[LIFT].bit.FK_MODE == 0)//FULL
								POS_CONTROL[FORK2]= -*pFK_STROKE_MM_RF;
							else if(MdxFkControl[LIFT].bit.FK_MODE == 1)//HALF
								POS_CONTROL[FORK2]= -*pFK_STROKE_MM_RH;
							else if(MdxFkControl[LIFT].bit.FK_MODE == 2)//MIDDLE
								POS_CONTROL[FORK2]= -*pFK_STROKE_MM_RM;
							break;
					}
					
					_INV_FORK2_MODESEL_ = FORK1_AUTO_MODE;
					_INV_FORK2_STOP_ = 1;
					_INV_FORK2_RPDSTOP_ = 1;
					_INV_FORK2_START_ = 1;
					ST_MCFB2 = 1;
				}
				cntMtTn = 0;
				IniFkMode = MdxFkControl[TRAV1].bit.FK_MODE;
				FkAutoStep = 1;	
			}
            break;
            
    case    1 :
        if(*pLift_UpPosMm_VRT)
		{
			switch (_INV_TRAV1_MTSEL_)
			{
				case    4 :    //FULL      
					if (_INV_FORK1_MTTN_)     // MOTOR TURN
					{
						if (cntMtTn++ > 250)    //0.5s
						{
							FkAutoStep = 2; 
						}
					}
					else
					{
						cntMtTn = 0;  
					}
					break;
					
				case    2 :		//HALF
					if (_INV_FORK2_MTTN_)     // MOTOR TURN
					{
						if (cntMtTn++ > 250)    //0.5s
						{
							FkAutoStep = 2; 
						}
					}
					else
					{
						cntMtTn = 0;  
					}       
					break;                    
			}
		}
		else
		{
			switch (FKNUM)
			{
				case    1 :          
					if (_INV_FORK1_MTTN_)     // MOTOR TURN
					{
						if (cntMtTn++ > 250)    //0.5s
						{
							FkAutoStep = 2; 
						}
					}
					else
					{
						cntMtTn = 0;  
					}
					break;
					
				case    2 :
					//if (_INV_FORK2_MTTN_ == 1)
					//    FkAutoStep = 2; 
					if (_INV_FORK2_MTTN_)     // MOTOR TURN
					{
						if (cntMtTn++ > 250)    //0.5s
						{
							FkAutoStep = 2; 
						}
					}
					else
					{
						cntMtTn = 0;  
					}                
					break; 

				case    3 :
					//if ((_INV_FORK1_MTTN_ == 1) && (_INV_FORK2_MTTN_ == 1))
					//    FkAutoStep = 2; 
					if ((_INV_FORK1_MTTN_) && (_INV_FORK2_MTTN_))     // MOTOR TURN
					{
						if (cntMtTn++ > 250)    //0.5s
						{
							FkAutoStep = 2; 
						}
					}
					else
					{
						cntMtTn = 0;  
					}
					break;                    
			}
		}
		
        break;
        
		case	2 :
			if(*pLift_UpPosMm_VRT)	
			{	
				switch (_INV_TRAV1_MTSEL_)
				{	
					case 4 :		//FK1	(FULL + MIDDLE)
						if ((_INV_FORK1_MTTN_ == 0) && ChkTPR(FORK1))//(MDX61B.STATE1[FORK].bit.TPR == 1))
						{
							_INV_FORK1_START_ = 0;
							_INV_FORK1_STOP_ = 0;
							ST_MCFB = 0;
						}
						else if(!_INV_FORK1_START_)
						{
							if(!ChkTPR(FORK1))
								FaultRaise (81, 5);     //FLt81-5
						}
						break;
					
					case 2 :		//FK2	HALF
						if ((_INV_FORK2_MTTN_ == 0) && (ChkTPR(FORK2)))
						{
							_INV_FORK2_START_ = 0;
							_INV_FORK2_STOP_ = 0;
						}
						else if(!_INV_FORK2_START_)
						{
							if(!ChkTPR(FORK2))
								FaultRaise (81, 6);     //FLt81-6
						}
						break;
				}
				if (!_INV_FORK1_START_ && !_INV_FORK2_START_)
				{
					FK_STATE = FK_IDLE;
					FkAutoStep = 0; 
				}
			}
			else					
			{								
				if (FKNUM & 1)	// FK1
				{
					//if ((_INV_FORK1_MTTN_ == 0) && ChkTPR(FORK1))//(MDX61B.STATE1[FORK].bit.TPR == 1))
					if ((_INV_FORK1_MTTN_ == 0) && ChkTPR(FORK1))//(MDX61B.STATE1[FORK].bit.TPR == 1))		//RHS220725
					{
                        if(*pfkCenterStop < cntStopDly++){      // 240626 shk 
                            _INV_FORK1_START_ = 0;
                            _INV_FORK1_STOP_ = 0;
                            ST_MCFB = 0;
                        }
					}
                    else{
                        cntStopDly = 0;
                    }
				}

				if (FKNUM & 2)	// FK2
				{
					//if ((_INV_FORK2_MTTN_ == 0) && (ChkTPR(FORK2)))
					if ((_INV_FORK2_MTTN_ == 0) && ChkTPR(FORK2))
					{
						_INV_FORK2_START_ = 0;
						_INV_FORK2_STOP_ = 0;
					}
				}		
				/*else
				{
					if (((_INV_FORK1_MTTN_ == 0) && (ChkTPR(FORK1))) && ((_INV_FORK2_MTTN_ == 0) && (ChkTPR(FORK2))))
					{
						_INV_FORK1_START_ = 0;
						_INV_FORK1_STOP_ = 0;
						_INV_FORK2_START_ = 0;
						_INV_FORK2_STOP_ = 0;
						ST_MCFB = 0;
					}

					else if((_INV_FORK1_MTTN_ == 0) && (_INV_FORK2_MTTN_ == 0))
					{
						if((!ChkTPR(FORK1)) || (!ChkTPR(FORK2)))
							FaultRaise (81, 7);     //FLt81-7
					}
				}    */
				
				if (!_INV_FORK1_START_ && !_INV_FORK2_START_)
				{
					if (FKNUM & 1)	// FK1
					{
						if(_INV_FORK1_MTTN_ == 0)       // 동작 멈춤
						{
							if(!ChkTPR(FORK1))
								FaultRaise (81, 5);     //FLt81-5
						}
					}
					
					if (FKNUM & 2)	// FK2
					{
						if(_INV_FORK2_MTTN_ == 0)
						{
							if(!ChkTPR(FORK2))
								FaultRaise (81, 6);     //FLt81-6
						}
					}
					
					FK_STATE = FK_IDLE;
					FkAutoStep = 0; 
				}
			}
			break;
	}
}

void Fork_eManual_Mdx(uint16_t FKNUM, uint16_t DIR)
{
	int32_t	INVSEL;
    static int32_t cntMtTn;
    control3_ST*    pFKCONTROL;
    static uint16_t    sensor;
    STSDI*      fST_SEN;
    uint32_t    FK_SEN2;
	
    switch (FKNUM)
    {
        case 1 :
			INVSEL = FORK1;
            break;
        
        case 2 :
			INVSEL = FORK2;
            break; 
    }
	
	if(*pLift_UpPosMm_VRT)
	{
		if((TsData.TsCmd.bit.FKMODE == 0) || (TsData.TsCmd.bit.FKMODE == 2))//FULL MODE or MIDDLE
		{
			INVSEL = FORK1;
		}
		else if(TsData.TsCmd.bit.FKMODE == 1)//HALF MODE
		{
			INVSEL = FORK2;
		}
	}
	
	if (GcpManuCmd)
        pFKCONTROL->bit.FK_MODE = (SCCmd >> 13) & 3;    // 태국 메남//RHS180710
    else
        pFKCONTROL->bit.FK_MODE = TsData.TsCmd.bit.FKMODE;

    MDX61B.CONTROL1[INVSEL].bit.MODE_SEL = FORK1_AUTO_MODE;
  	
	switch(FkManuStep)
	{	
		case 	0 :
            fST_SEN = &ST18;
            pFKCONTROL = &MdxFkControl[TRAV1];
        
            if (*pflg_FkType & 0x6)     // DD, DD 3POS, TD FK Type
                FK_SEN2 = ST20.part.X16_X31 & 0xF;
            else
                FK_SEN2 = 0;
    
			if (!flg_ForcedMode)
				pFKCONTROL->bit.FK_SPD = SS_FK_AT_M;    //SS_FK_MA;
			else
				pFKCONTROL->bit.FK_SPD = SS_FK_FCD;    //RHS171013;
          
			if (GcpManuCmd)
				pFKCONTROL->bit.FK_MODE = (SCCmd >> 13) & 3;    // 태국 메남//RHS180710
			else
				pFKCONTROL->bit.FK_MODE = TsData.TsCmd.bit.FKMODE;
                  
			sensor = (fST_FCL | (fST_FCR << 1) | (fST_FEL << 2) | (fST_FER << 3) | (FK_SEN2 << 4));
			
			if(!sensor)
			{
				pFKCONTROL->bit.FK_SPD = SS_FK_FCD;    			//RHS200116
			}
			if (!flg_ForcedMode)
			{
				pFKCONTROL->bit.FK_SPD = SS_FK_AT_M;    		//SS_FK_MA;
				SpdData[INVSEL] = SpdSet[INVSEL][SS_AT_M];		//RHS201211
			}
			else
			{
				pFKCONTROL->bit.FK_SPD = SS_FK_FCD;    			//RHS171013;
				SpdData[INVSEL] = SpdSet[INVSEL][SS_FCD];		//RHS201211
			}          
			
			switch (DIR)
			{
				case	0 :
					POS_CONTROL[INVSEL] = 0;
					break;
				case	1 ://좌  
					//좌우스트로크 다르게 설정하려면 이곳에 프로그램 추가 해야함
					if(pFKCONTROL->bit.FK_MODE == 1)//HALF MODE
					{
						POS_CONTROL[INVSEL] = *pFK_STROKE_MM_H;
					}
					else if(pFKCONTROL->bit.FK_MODE == 0)//FULL MODE
					{
						POS_CONTROL[INVSEL] = *pFK_STROKE_MM_F;
					}
					else if(pFKCONTROL->bit.FK_MODE == 2)//MID MODE
					{
						POS_CONTROL[INVSEL] = *pFK_STROKE_MM_M;
					}
					if(INVSEL == FORK1)
					{
						if((_INV_FORK1_STEPOS1_ < 0) && !ST_FCL1 && !ST_FCR1 && !(Fk1EncPos & 1))
						{
		//                    if((_INV_FORK1_STEPOS1_ + POS_CONTROL[INVSEL]) > 0)
							POS_CONTROL[INVSEL] = 0;
						}
						if(!ST_FCL1 && !ST_FCR1 && ST_FER1)		POS_CONTROL[INVSEL] = 0;
					}
					else if(INVSEL == FORK2)
					{
						if(*pLift_UpPosMm_VRT)
						{
							if((_INV_FORK2_STEPOS1_ < 0) && !ST_FCL1 && !ST_FCR1 && !(Fk2EncPos & 1))
							{
			//                    if((_INV_FORK1_STEPOS1_ + POS_CONTROL[INVSEL]) > 0)
								POS_CONTROL[INVSEL] = 0;
							}
						}
						else
						{
							if((_INV_FORK2_STEPOS1_ < 0) && !ST_FCL2 && !ST_FCR2 && !(Fk2EncPos & 3))
							{
			//                    if((_INV_FORK1_STEPOS1_ + POS_CONTROL[INVSEL]) > 0)
								POS_CONTROL[INVSEL] = 0;
							}
							if(!ST_FCL2 && !ST_FCR2 && ST_FER2)		POS_CONTROL[INVSEL] = 0;
						}
					}
					break;
            
				case	2 ://우
					if(pFKCONTROL->bit.FK_MODE == 1)//HALF MODE
					{
						POS_CONTROL[INVSEL]= -*pFK_STROKE_MM_RH;
					}
					else if(pFKCONTROL->bit.FK_MODE == 0)//FULL MODE
					{
						POS_CONTROL[INVSEL]= -*pFK_STROKE_MM_RF;
					}
					else if(pFKCONTROL->bit.FK_MODE == 2)//MID MODE
					{
						POS_CONTROL[INVSEL]= -*pFK_STROKE_MM_RM;
					}
					//          POS_CONTROL[INVSEL] = *pFK_STROKE;
					
					if(INVSEL == FORK1)
					{
						if((_INV_FORK1_STEPOS1_ > 0) && !ST_FCL1 && !ST_FCR1/* && !(Fk1EncPos & 3)*/)
						{
						//                 if((_INV_FORK1_STEPOS1_ + POS_CONTROL[INVSEL]) < 0)
							POS_CONTROL[INVSEL] = 0;
						}
						if(!ST_FCL1 && !ST_FCR1 && ST_FEL1)		POS_CONTROL[INVSEL] = 0;
					}
					else if(INVSEL == FORK2)
					{
						if(*pLift_UpPosMm_VRT)
						{
							if((_INV_FORK2_STEPOS1_ > 0) && !ST_FCL1 && !ST_FCR1/* && !(Fk2EncPos & 3)*/)
							{
								POS_CONTROL[INVSEL] = 0;
							}							
						}
						else
						{
							if((_INV_FORK2_STEPOS1_ > 0) && !ST_FCL2 && !ST_FCR2/* && !(Fk2EncPos & 3)*/)
							{
								POS_CONTROL[INVSEL] = 0;
							}	
							if(!ST_FCL2 && !ST_FCR2 && ST_FEL2)		POS_CONTROL[INVSEL] = 0;
						}
					}
					break;
				default :
					break;
            }    
			MDX61B.CONTROL1[INVSEL].bit.START = 1;
			MDX61B.CONTROL1[INVSEL].bit.RPD_STOP = 1;
			MDX61B.CONTROL1[INVSEL].bit.STOP = 1;
			ST_MCFB = 1;	//RHS230201
            cntMtTn = 0;
            FkManuStep = 1;
        break;
			
		case	1 :
            //if (MOVIAXIS[INVSEL].STATE1.bit.MT_STOP == 0)     // MOTOR TURN
            if(MDX61B.STATE1[INVSEL].bit.MT_TN == 1)//MT TN
            {
                if (cntMtTn++ > 50)
                {
                    FkManCmdStop = 0;
                    FkManuStep = 2;
                }
            }
            if (FkManCmdStop)//임시 추가한 코드
            {   //RHS201130
//                MDX61B.CONTROL1[INVSEL].bit.START = 0;//RHS230201
				SpdData[INVSEL].SPEED = 0;//RHS201211
                MDX61B.CONTROL1[INVSEL].bit.START = 0; // 240702 shk
				MDX61B.CONTROL1[INVSEL].bit.STOP = 0;  // 240702 shk
                FkManuStep = 2;	
                FkManCmdStop = 1;
                cntMtTn = 0;
//				FORK_TEST[0]++;
            }
			break;
			
		case	2 :

//			FORK_TEST[4]++;
			if((MDX61B.STATE1[INVSEL].bit.MT_TN == 0) && (MDX61B.STATE1[INVSEL].bit.IPOS_RF || FkManCmdStop))//MT TN
			{		
                MDX61B.CONTROL1[INVSEL].bit.START = 0;////RHS20200213
				SpdData[INVSEL].SPEED = 0;//RHS201211
                MDX61B.CONTROL2[INVSEL].part.SPEED = 0;
                MDX61B.CONTROL1[INVSEL].bit.STOP = 0;
				FK_STATE = FK_IDLE;
				FkManuStep = 0;	
                FkManCmdStop = 0;
                ST_MCFB = 0;		ST_MCFB2 = 0;
//				FORK_TEST[2]++;
			}
			else
			{
				if (FkManCmdStop)
				{	//RHS201130

                    MDX61B.CONTROL2[INVSEL].part.SPEED = 0;
					SpdData[INVSEL].SPEED = 0;//RHS201211
					MDX61B.CONTROL1[INVSEL].bit.START = 0; // 240702 shk
					MDX61B.CONTROL1[INVSEL].bit.STOP = 0; // 240702 shk

//					FkManCmdStop = 0;
//					FK_STATE = FK_IDLE;
//					FkManuStep = 0;	
				}
			}
			break;
	}
}

uint16_t Fork2_Home_Mdx(uint16_t  FKNUM)
{

	uint16_t    sensor;
    uint16_t    FIN = 0;
    control3_ST*    pFKCONTROL;
    static int32_t  Fkcnt;
    static int32_t  Fk2cnt = 0;
    
	SpdData[FORK2] = SpdSet[FORK2][SS_HOME1];
	//FkHomeStopCnt = *pFk2HomeStopCnt;
	MDX61B.CONTROL1[FORK2].bit.MODE_SEL = FORK1_JOG_MODE;

	switch(Fk2Step)
	{
		case 0x10 :
            if (*pFoklrType)
            {
                sensor = ST_FCL2 | (ST_FCR2 << 1) | (ST_GWL2 << 2) | (ST_GWR2 << 3);
            }
            else
            {
                sensor = ST_FCL2 | (ST_FCR2 << 1) | (ST_FOKL2 << 2) | (ST_FOKR2 << 3);
            }	
			Fk2Step = sensor & 0x0F;
			break;
			
		case 0 : // 0000
		case 1 : // 0001 (FCL : ON)	
		case 2 : // 0010 (FCR : ON)	
		case 3 : // 0011 (FCL, FCR : ON)
        case 9 : // 1001 (GWR, FCL : ON)
        case 7 : // 0111 (GWL, FCL, FCR : ON)
		case 8 : // 1000 (GWR : ON)
        case 10 : // FCR, GWR
		case 11: // 1000 (GWR, FCL, FCR : ON)
			// 좌측 이동
			MDX61B.CONTROL1[FORK2].bit.JOG_P = 1;
			MDX61B.CONTROL1[FORK2].bit.JOG_N = 0;
			MDX61B.CONTROL1[FORK2].bit.STOP = 1;

			Fk2Step = 0x11;
			Fk2cnt = 0;
			Fkcnt = 0;
			break;
        case 15 :
			FaultRaise (52, 16);     // FLT52-16
			break;
		case 6 : // 0110 (GWL, FCR : ON)	
		case 5 :
		case 4 : // 0100 (GWL : ON)
			// 우측 이동
			MDX61B.CONTROL1[FORK2].bit.JOG_P = 0;
			MDX61B.CONTROL1[FORK2].bit.JOG_N = 1;
			MDX61B.CONTROL1[FORK2].bit.STOP = 1;
			Fkcnt = 0;
			Fk2Step = 0x12;
			break;
        
        case 0x14 : // 정지확인
            if(ChkFkStopMdx(FKNUM) != 0) Fk2Step = 4;	// 우측 이동
            break;
			
		case 0x11 :
			pFKCONTROL->bit.FK_STOP = 1;
			MDX61B.CONTROL1[FORK2].bit.JOG_P = 1;
			MDX61B.CONTROL1[FORK2].bit.JOG_N = 0;
			MDX61B.CONTROL1[FORK2].bit.STOP = 1;
			
			// GWL 센서 감지 후 감속정지
			if((((ST_GWL2 && !ST_FCL2) && *pFoklrType) || ((ST_FOKL2 && !ST_FCL2) && !*pFoklrType)) || ST_FEL2)
			{
				pFKCONTROL->bit.FK_DIR = 0;
				pFKCONTROL->bit.FK_STOP = 0;
				MDX61B.CONTROL1[FORK2].bit.JOG_P = 0;
				MDX61B.CONTROL1[FORK2].bit.JOG_N = 0;
				MDX61B.CONTROL1[FORK2].bit.STOP = 0;
				
				Fk2Step = 0x14;				
			}
			break;
						
		case 0x12 :	
			// 중앙 센서 감지 후 감속정지
			MDX61B.CONTROL1[FORK2].bit.JOG_P = 0;
			MDX61B.CONTROL1[FORK2].bit.JOG_N = 1;
			MDX61B.CONTROL1[FORK2].bit.STOP = 1;
			
			//if(!(ST_FCL2 && ST_FCR2))	return 0;
            if (ST_FCL2 && ST_FCR2)
			{
				if (Fkcnt++ > *pFk2HomeStopCnt)	//return 0;
				{
					pFKCONTROL->bit.FK_DIR = 0;
					pFKCONTROL->bit.FK_STOP = 0;
					MDX61B.CONTROL1[FORK2].bit.JOG_P = 0;
					MDX61B.CONTROL1[FORK2].bit.JOG_N = 0;
					MDX61B.CONTROL1[FORK2].bit.STOP = 0;
				
					Fk2Step = 0x13;
				}
			}
			if(ST_FER1)		FaultRaise (52, 17);     // FLT52-17			
			break;
			
		case 0x13 :
			//정지 후 센서 확인
			if(ChkFkStopMdx(FKNUM) == 0)	return 0;
			if (ST_FCL2 && ST_FCR2)
            {
                Fk2Step = 0x99;
            }
            else
            {
                FaultRaise (52, FKNUM);     // FLT52-1, FLT52-2
            }
        case 0x99 :
			
            if (Fk2Step == 0x99)
            {                
                flgFIN_FkHome |= 2;
                //FkHomeStep = 3;
                Fk2Step = 0x10;
                FIN = FKNUM;
            }          
            break;
			
		default :
			//센서 이상
			Fk2Step = 0x10;
			return 0;
	}
    return FIN;
}
uint16_t VFork1_Home_Mdx(uint16_t  FKNUM)
{
	uint16_t    sensor;
    uint16_t    FIN = 0;
    control3_ST*    pFKCONTROL;
    static int32_t  Fkcnt;
    static int32_t  Fk1cnt = 0;
	//if(!( *pflg_FkType & 0x1))
	//	ST_FCR1 = ST_FCL1;
	SpdData[FORK1] = SpdSet[FORK1][SS_HOME1];
	//FkHomeStopCnt = *pFk2HomeStopCnt;
	MDX61B.CONTROL1[FORK1].bit.MODE_SEL = FORK1_JOG_MODE;

	switch(Fk1Step)
	{
		case 0x10 :
/*            if (*pFoklrType)
            {
                sensor = ST_FCL1 | (ST_FCR1 << 1) | (ST_GWL1 << 2) | (ST_GWR1 << 3);
            }
            else
            {*/
                sensor = ST_FCL1 | (ST_FCR1 << 1) | (ST_FOKL1 << 2) | (ST_FOKR1 << 3);
           // }	
			Fk1Step = sensor & 0x0F;
			break;
			
		case 0 : // 0000
		case 1 : // 0001 (FCL : ON)	
		case 2 : // 0010 (FCR : ON)	
		case 3 : // 0011 (FCL, FCR : ON)
        case 9 : // 1001 (GWR, FCL : ON)
        case 7 : // 0111 (GWL, FCL, FCR : ON)
		case 8 : // 1000 (GWR : ON)
		case 10 : // FCR, GWR
        case 11: // 1000 (GWR, FCL, FCR : ON)
			// 좌측 이동
			pFKCONTROL->bit.FK_STOP = 1;
			MDX61B.CONTROL1[FORK1].bit.JOG_P = 1;
			MDX61B.CONTROL1[FORK1].bit.JOG_N = 0;
			MDX61B.CONTROL1[FORK1].bit.STOP = 1;

			Fk1Step = 0x11;
			Fk1cnt = 0;
			Fkcnt = 0;
			break;
        case 15 :
			FaultRaise (52, 14);     // FLT52-14
			break;
		case 6 : // 0110 (GWL, FCR : ON)	
		case 5 :
		case 4 : // 0100 (GWL : ON)
			// 우측 이동
			MDX61B.CONTROL1[FORK1].bit.JOG_P = 0;
			MDX61B.CONTROL1[FORK1].bit.JOG_N = 1;
			MDX61B.CONTROL1[FORK1].bit.STOP = 1;
            Fkcnt = 0;
			Fk1Step = 0x12;
			break;
        
        case 0x14 : // 정지확인
            if(ChkFkStopMdx(FKNUM) != 0) Fk1Step = 4;	// 우측 이동
            break;
			
		case 0x11 :
			MDX61B.CONTROL1[FORK1].bit.JOG_P = 1;
			MDX61B.CONTROL1[FORK1].bit.JOG_N = 0;
			MDX61B.CONTROL1[FORK1].bit.STOP = 1;
			
			if(((ST_FOKL1 && !ST_FCL1)) || ST_FEL1 || ST_FML1 || ST_FHL1)
			{
				pFKCONTROL->bit.FK_DIR = 0;
				pFKCONTROL->bit.FK_STOP = 0;
				MDX61B.CONTROL1[FORK1].bit.JOG_P = 0;
				MDX61B.CONTROL1[FORK1].bit.JOG_N = 0;
				MDX61B.CONTROL1[FORK1].bit.STOP = 0;
				
				Fk1Step = 0x14;				
			}
			break;
						
		case 0x12 :	
			// 중앙 센서 감지 후 감속정지
			MDX61B.CONTROL1[FORK1].bit.JOG_P = 0;
			MDX61B.CONTROL1[FORK1].bit.JOG_N = 1;
			MDX61B.CONTROL1[FORK1].bit.STOP = 1;

			//if(!(ST_FCL1 && ST_FCR1))	return 0;
            //RHS220615 if(ST_FCL1 && ST_FCR1)
		
			if((*VFkDDHomeOption && !ST_FOKL1) || (!*VFkDDHomeOption && ST_FCL1 && ST_FCR1))
			{
				if (Fkcnt++ > *pFk1HomeStopCnt)	
				{
					pFKCONTROL->bit.FK_DIR = 0;
					pFKCONTROL->bit.FK_STOP = 0;
					MDX61B.CONTROL1[FORK1].bit.JOG_P = 0;
					MDX61B.CONTROL1[FORK1].bit.JOG_N = 0;
					MDX61B.CONTROL1[FORK1].bit.STOP = 0;
					
					Fk1Step = 0x13;
				}
			}
			if(ST_FOKR1)	
			{
					pFKCONTROL->bit.FK_DIR = 0;
					pFKCONTROL->bit.FK_STOP = 0;
					MDX61B.CONTROL1[FORK1].bit.JOG_P = 0;
					MDX61B.CONTROL1[FORK1].bit.JOG_N = 0;
					MDX61B.CONTROL1[FORK1].bit.STOP = 0;
	                FaultRaise (52, 10);		//FLT52-10 RHS220615
			}	
			break;
			
		case 0x13 :
			//정지 후 센서 확인
			if(ChkFkStopMdx(FKNUM) == 0)	return 0;
			if (!ST_FOKL1 && !ST_FOKR1)
            {
                Fk1Step = 0x99;
            }
            else
            {
                FaultRaise (52, 8);		//FLT52-8 RHS220615	(FLT52-FKNUM)
            }
        case 0x99 :
			
            if (Fk1Step == 0x99)
            {                
                flgFIN_FkHome |= 1;
                Fk1Step = 0x10;
                FIN = FKNUM;
            }          
            break;
			
		default :
			//센서 이상
			Fk1Step = 0x10;
			return 0;
	}
    return FIN;
}

uint16_t VFork2_Home_Mdx(uint16_t  FKNUM)		//HALF
{
	uint16_t    sensor;
    uint16_t    FIN = 0;
    control3_ST*    pFKCONTROL;
    static int32_t  Fkcnt;
    static int32_t  Fk2cnt = 0;
    
	SpdData[FORK2] = SpdSet[FORK2][SS_HOME1];
	//FkHomeStopCnt = *pFk2HomeStopCnt;
	MDX61B.CONTROL1[FORK2].bit.MODE_SEL = FORK1_JOG_MODE;

	switch(Fk2Step)
	{
		case 0x10 :
            //if (*pFoklrType)
            {
                sensor = ST_FCL1 | (ST_FCR1 << 1) | (ST_GWL1 << 2) | (ST_GWR1 << 3);
            }
    		Fk2Step = sensor & 0x0F;
			break;
			
		case 0 : // 0000
		case 1 : // 0001 (FCL : ON)	
		case 2 : // 0010 (FCR : ON)	
		case 3 : // 0011 (FCL, FCR : ON)
        case 9 : // 1001 (GWR, FCL : ON)
        case 7 : // 0111 (GWL, FCL, FCR : ON)
		case 8 : // 1000 (GWR : ON)
        case 10 : // FCR, GWR
		case 11: // 1000 (GWR, FCL, FCR : ON)
			// 좌측 이동
			MDX61B.CONTROL1[FORK2].bit.JOG_P = 1;
			MDX61B.CONTROL1[FORK2].bit.JOG_N = 0;
			MDX61B.CONTROL1[FORK2].bit.STOP = 1;

			Fk2Step = 0x11;
			Fk2cnt = 0;
			Fkcnt = 0;
			break;
        case 15 :
			FaultRaise (52, 18);     // FLT52-18
			break;
		case 6 : // 0110 (GWL, FCR : ON)	
		case 5 :
		case 4 : // 0100 (GWL : ON)
			// 우측 이동
			MDX61B.CONTROL1[FORK2].bit.JOG_P = 0;
			MDX61B.CONTROL1[FORK2].bit.JOG_N = 1;
			MDX61B.CONTROL1[FORK2].bit.STOP = 1;
			Fkcnt = 0;
			Fk2Step = 0x12;
			break;
        
        case 0x14 : // 정지확인
            if(ChkFkStopMdx(FKNUM) != 0) Fk2Step = 4;	// 우측 이동
            break;
			
		case 0x11 :
			pFKCONTROL->bit.FK_STOP = 1;
			MDX61B.CONTROL1[FORK2].bit.JOG_P = 1;
			MDX61B.CONTROL1[FORK2].bit.JOG_N = 0;
			MDX61B.CONTROL1[FORK2].bit.STOP = 1;
			
			// GWL 센서 감지 후 감속정지
			if(((ST_GWL1 && !ST_FCL1))  || ST_FEL1)
			{
				pFKCONTROL->bit.FK_DIR = 0;
				pFKCONTROL->bit.FK_STOP = 0;
				MDX61B.CONTROL1[FORK2].bit.JOG_P = 0;
				MDX61B.CONTROL1[FORK2].bit.JOG_N = 0;
				MDX61B.CONTROL1[FORK2].bit.STOP = 0;
				
				Fk2Step = 0x14;				
			}
			break;
						
		case 0x12 :	
			// 중앙 센서 감지 후 감속정지Fflt60
		
			MDX61B.CONTROL1[FORK2].bit.JOG_P = 0;
			MDX61B.CONTROL1[FORK2].bit.JOG_N = 1;
			MDX61B.CONTROL1[FORK2].bit.STOP = 1;
			
            if (ST_FCL1 && ST_FCR1)
			{
				if (Fkcnt++ > *pFk2HomeStopCnt)	//return 0;
				{
					pFKCONTROL->bit.FK_DIR = 0;
					pFKCONTROL->bit.FK_STOP = 0;
					MDX61B.CONTROL1[FORK2].bit.JOG_P = 0;
					MDX61B.CONTROL1[FORK2].bit.JOG_N = 0;
					MDX61B.CONTROL1[FORK2].bit.STOP = 0;
				
					Fk2Step = 0x13;
				}
			}
			if(ST_FER1)
				FaultRaise (52, 19);     // FLT52-19
			break;
			
		case 0x13 :
			//정지 후 센서 확인
			if(ChkFkStopMdx(FKNUM) == 0)	return 0;
			if (ST_FCL1 && ST_FCR1)
            {
                Fk2Step = 0x99;
            }
            else
            {
                FaultRaise (52, 9);     //RHS220615 FLT52-9 <- FLT52-1, FLT52-2
            }
        case 0x99 :
			
            if (Fk2Step == 0x99)
            {                
                flgFIN_FkHome |= 2;
                Fk2Step = 0x10;
                FIN = FKNUM;
            }          
            break;
			
		default :
			//센서 이상
			Fk2Step = 0x10;
			return 0;
	}
    return FIN;

}


//----------------------------------------------FORK 1 홈복귀 동작---------------------------------------------------------

uint16_t Fork1_Home_Mdx(uint16_t  FKNUM)
{

	uint16_t    sensor;
    uint16_t    FIN = 0;
    control3_ST*    pFKCONTROL;
    static int32_t  Fkcnt;
    static int32_t  Fk1cnt = 0;
	static uint16_t cntFEL = 0, FEL_ON = 0;
	//if(!( *pflg_FkType & 0x1))
	//	ST_FCR1 = ST_FCL1;
	SpdData[FORK1] = SpdSet[FORK1][SS_HOME1];                               // ITEM_320 302 303 304 
	//FkHomeStopCnt = *pFk2HomeStopCnt;
	MDX61B.CONTROL1[FORK1].bit.MODE_SEL = FORK1_JOG_MODE;       // 조그모드로 동작

	switch(Fk1Step)
	{
		case 0x10 :                                                                                 // 포크 센서 상태 체크
            if (*pFoklrType)                    // 포크감지 GWL 사용     - ITEM_130
            {
                sensor = ST_FCL1 | (ST_FCR1 << 1) | (ST_GWL1 << 2) | (ST_GWR1 << 3);
            }
            else                                // 포크감지 FOKL 사용
            {
                sensor = ST_FCL1 | (ST_FCR1 << 1) | (ST_FOKL1 << 2) | (ST_FOKR1 << 3);
            }	
			Fk1Step = sensor & 0x0F;
			break;
			
		case 0 : // 0000
		case 1 : // 0001 (FCL : ON)	
		case 2 : // 0010 (FCR : ON)	
		case 3 : // 0011 (FCL, FCR : ON)
        case 9 : // 1001 (GWR, FCL : ON)
        case 7 : // 0111 (GWL, FCL, FCR : ON)
		case 8 : // 1000 (GWR : ON)
		case 10 : // FCR, GWR
        case 11: // 1000 (GWR, FCL, FCR : ON)
		case 12:
		case 13:
			// 좌측 이동
			pFKCONTROL->bit.FK_STOP = 1;
			MDX61B.CONTROL1[FORK1].bit.JOG_P = 1;           // 조그 정회전
			MDX61B.CONTROL1[FORK1].bit.JOG_N = 0;
			MDX61B.CONTROL1[FORK1].bit.STOP = 1;

			Fk1Step = 0x11;
			Fk1cnt = 0;
			Fkcnt = 0;
			break;
        case 15 :
			FaultRaise (52, 15);     // FLT52-15
			break;
		case 6 : // 0110 (GWL, FCR : ON)	
		case 5 :
		case 4 : // 0100 (GWL : ON)
			// 우측 이동
			MDX61B.CONTROL1[FORK1].bit.JOG_P = 0;       
			MDX61B.CONTROL1[FORK1].bit.JOG_N = 1;           // 조그 역회전
			MDX61B.CONTROL1[FORK1].bit.STOP = 1;
            Fkcnt = 0;
			Fk1Step = 0x12;
			break;
        
        case 0x14 : // 정지확인
            if(ChkFkStopMdx(FKNUM) != 0) Fk1Step = 4;	// 우측이동 스텝이동
            break;
			
		case 0x11 :                                 // 좌측이동 지속
			// GWL 센서 감지 후 감속정지
/*            if (*pFoklrType)
            {
                if((!ST_GWL1 || ST_FCL1) && !ST_FEL1) 	return 0;
            }
            else
            {
				if((!ST_FOKL1 || ST_FCL1)&& !ST_FEL1)	return 0;
            }*/
			MDX61B.CONTROL1[FORK1].bit.JOG_P = 1;      
			MDX61B.CONTROL1[FORK1].bit.JOG_N = 0;
			MDX61B.CONTROL1[FORK1].bit.STOP = 1;
			
			if(ST_FEL1){                            //  포크1 엔드센서 
				if(cntFEL++ > 10)                   // 2ms로직 10카운트(20ms) 동안 센서 감지 유지 시 FEL_ON 으로 인식
					FEL_ON = 1;
			}
			else
			{
				cntFEL = 0;
				FEL_ON = 0;
			}
			if((((ST_GWL1 && !ST_FCL1) && *pFoklrType) || ((ST_FOKL1 && !ST_FCL1) && !*pFoklrType)) || ST_FEL1)    // 포크 좌출 확인 또는 엔드센서 감지 시  이동정지
			{
				FEL_ON = 0;
				pFKCONTROL->bit.FK_DIR = 0;
				pFKCONTROL->bit.FK_STOP = 0;
				MDX61B.CONTROL1[FORK1].bit.JOG_P = 0;
				MDX61B.CONTROL1[FORK1].bit.JOG_N = 0;
				MDX61B.CONTROL1[FORK1].bit.STOP = 0;
				
				Fk1Step = 0x14;				                    // 정지확인 스텝이동
			}
			break;
						
		case 0x12 :	
			// 중앙 센서 감지 후 감속정지
			MDX61B.CONTROL1[FORK1].bit.JOG_P = 0;
			MDX61B.CONTROL1[FORK1].bit.JOG_N = 1;
			MDX61B.CONTROL1[FORK1].bit.STOP = 1;

			//if(!(ST_FCL1 && ST_FCR1))	return 0;
            if(ST_FCL1 && ST_FCR1)
			{
				if (Fkcnt++ > *pFk1HomeStopCnt)	
				{
					pFKCONTROL->bit.FK_DIR = 0;
					pFKCONTROL->bit.FK_STOP = 0;
					MDX61B.CONTROL1[FORK1].bit.JOG_P = 0;
					MDX61B.CONTROL1[FORK1].bit.JOG_N = 0;
					MDX61B.CONTROL1[FORK1].bit.STOP = 0;
					
					Fk1Step = 0x13;
				}
			}
			if(ST_FOKR1)	Fk1Step = 0x11;		//RHS230214
				
			break;
			
		case 0x13 :
			//정지 후 센서 확인
			if(ChkFkStopMdx(FKNUM) == 0)	return 0;
			if (ST_FCL1 && ST_FCR1)
            {
                Fk1Step = 0x99;
				pFKCONTROL->bit.FK_DIR = 0;
				pFKCONTROL->bit.FK_STOP = 0;
				MDX61B.CONTROL1[FORK1].bit.JOG_P = 0;
				MDX61B.CONTROL1[FORK1].bit.JOG_N = 0;
				MDX61B.CONTROL1[FORK1].bit.STOP = 0;

            }
            else
            {
                FaultRaise (52, FKNUM);     // FLT52-1, FLT52-2
            }
        case 0x99 :
			
            if (Fk1Step == 0x99)
            {                
                flgFIN_FkHome |= 1;
                //FkHomeStep = 3;
                Fk1Step = 0x10;
				pFKCONTROL->bit.FK_DIR = 0;
				pFKCONTROL->bit.FK_STOP = 0;
				MDX61B.CONTROL1[FORK1].bit.JOG_P = 0;
				MDX61B.CONTROL1[FORK1].bit.JOG_N = 0;
				MDX61B.CONTROL1[FORK1].bit.STOP = 0;

                FIN = FKNUM;
            }          
            break;
			
		default :
			//센서 이상
			Fk1Step = 0x10;
			return 0;
	}
    return FIN;
}

uint16_t Fork_Home_Mdx(uint16_t  FKNUM)
{
	static uint16_t Fk1Step = 0x10;
    static uint16_t Fk2Step = 0x10;
	uint16_t    sensor;
    uint16_t*   fStep;
    uint16_t    FIN = 0;
    STSDI*      fST_SEN;
    control3_ST*    pFKCONTROL;
        int32_t*    fFkcnt;
	static int32_t  Fk1cnt = 0;
    static int32_t  Fk2cnt = 0;
    if ((*pflg_FkType & 0x1) == 0)     // Single Fork Type
    {
        Fk2Step = 0x99;
    }
    
    switch (FKNUM)
    {
        case 1 :    // FK1
            fStep = &Fk1Step;
            fST_SEN = &ST18;
		    fFkcnt = &Fk1cnt;
            FkHomeStopCnt = *pFk1HomeStopCnt;
			SpdData[FORK] = SpdSet[FORK1][SS_HOME1];
//            pFKCONTROL = &HIMC[TRAV1].CONTROL3;
            break;
        
        case 2 :    // FK2
            fStep = &Fk2Step;
            fST_SEN = &ST20;
            fFkcnt = &Fk2cnt;
			SpdData[FORK] = SpdSet[FORK2][SS_HOME1];
			FkHomeStopCnt = *pFk2HomeStopCnt;
//            pFKCONTROL = &HIMC[LIFT].CONTROL3;
            break;
    }
	switch(*fStep)
	{
		case 0x10 :
            //pFKCONTROL->bit.FK_SPD = SS_FK_HOME;
            if (*pFoklrType)
            {
                sensor = fST_FCL | (fST_FCR << 1) | (fST_GWL << 2) | (fST_GWR << 3);
            }
            else
            {
                sensor = fST_FCL | (fST_FCR << 1) | (fST_FOKL << 2) | (fST_FOKR << 3);
            }	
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
			MDX61B.CONTROL1[FKNUM+2].bit.JOG_P = 1;
			MDX61B.CONTROL1[FKNUM+2].bit.JOG_N = 0;
			MDX61B.CONTROL1[FKNUM+2].bit.STOP = 1;
			MDX61B.CONTROL1[FKNUM+2].bit.MODE_SEL = FORK1_JOG_MODE;

		//pFKCONTROL->bit.FK_DIR = 1;
            //pFKCONTROL->bit.FK_STOP = 1;
			*fStep = 0x11;
			(*fFkcnt) = 0;
			Fk1cnt = 0;
			Fk2cnt = 0;
			break;
        
		case 6 : // 0110 (GWL, FCR : ON)	
		case 4 : // 0100 (GWL : ON)
			// 우측 이동
//			pFKCONTROL->bit.FK_DIR = 2;
//            pFKCONTROL->bit.FK_STOP = 1;
			MDX61B.CONTROL1[FKNUM+2].bit.JOG_P = 0;
			MDX61B.CONTROL1[FKNUM+2].bit.JOG_N = 1;
			MDX61B.CONTROL1[FKNUM+2].bit.STOP = 1;
            
			*fStep = 0x12;
			break;
        
        case 0x14 : // 정지확인
            if(ChkFkStopMdx(FKNUM) != 0) *fStep = 4;	// 우측 이동
            break;
			
		case 0x11 :
			// GWL 센서 감지 후 감속정지
            if (*pFoklrType)
            {
                if((!fST_GWL || fST_FCL) && !fST_FEL) 	return 0;
            }
            else
            {
				if((FKNUM == 1)	&& !ST_FOKL1)	return 0;
				if((FKNUM == 2)	&& !ST_FOKL2)	return 0;
//                if((!fST_FOKL || fST_FCL)&& !fST_FEL)	return 0;
            }
			pFKCONTROL->bit.FK_DIR = 0;
            pFKCONTROL->bit.FK_STOP = 0;
            MDX61B.CONTROL1[FKNUM+2].bit.JOG_P = 0;
			MDX61B.CONTROL1[FKNUM+2].bit.JOG_N = 0;
			MDX61B.CONTROL1[FKNUM+2].bit.STOP = 0;
            
			*fStep = 0x14;
			break;
						
		case 0x12 :	
			// 중앙 센서 감지 후 감속정지
//			if(!(fST_FCL && fST_FCR))	return 0;
			if((FKNUM == 1)	&& !ST_FCL1 && !ST_FCR1)	return 0;
			if((FKNUM == 2)	&& !ST_FCL2 && !ST_FCR2)	return 0;

			pFKCONTROL->bit.FK_DIR = 0;
            pFKCONTROL->bit.FK_STOP = 0;
			MDX61B.CONTROL1[FKNUM+2].bit.JOG_P = 0;
			MDX61B.CONTROL1[FKNUM+2].bit.JOG_N = 0;
			MDX61B.CONTROL1[FKNUM+2].bit.STOP = 0;
            
			*fStep = 0x13;
			break;
			
		case 0x13 :
			//정지 후 센서 확인
		    (*fFkcnt)++;
            if (*fFkcnt < FkHomeStopCnt)     return 0;

			if(ChkFkStopMdx(FKNUM) == 0)	return 0;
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

void UpdateFKSenPos(void)
{
    if(ST_FCL1 && ST_FCR1)
        F1SenPos = 0x00000001;   //포크 센터
    else if(!ST_FCL1 && !ST_FCR1 && (ST_GWL1 || ST_FOKL1))
        F1SenPos = 0x00000002;   //포크 좌출
    else if(!ST_FCL1 && !ST_FCR1 && (ST_GWR1 || ST_FOKR1))
        F1SenPos = 0x00000004;   //포크 우출
    if (*pflg_FkType & 1)		// TWIN FORK
	{	
        if(ST_FCL2 && ST_FCR2)
            F2SenPos = 0x00000001;   //포크 센터
        else if(!ST_FCL2 && !ST_FCR2 && (ST_GWL2 || ST_FOKL2))
            F2SenPos = 0x00000002;   //포크 좌출
        else if(!ST_FCL2 && !ST_FCR2 && (ST_GWR2 || ST_FOKR2))
            F2SenPos = 0x00000004;   //포크 우출
    }
    
    if(*pflg_FkType & 0x6)      //2 : DD, 4 : DD 3POS, 6 : DD TWIN
    {
        if(ST_FEL1 && !ST_FCL1 && !ST_FCR1)                                 // 좌 FULL
            F1SenPos = 0x02000000;
        else if(ST_FER1 && !ST_FCL1 && !ST_FCR1)                        // 우 FULL
            F1SenPos = 0x04000000;
        else if(!ST_FEL1 && ST_FHL1&& !ST_FCL1 && !ST_FCR1)     // 좌 HALF
            F1SenPos = 0x00000200;
        else if(!ST_FER1 && ST_FHR1&& !ST_FCL1 && !ST_FCR1)     // 우 HALF
            F1SenPos = 0x00000400;
        else if(!ST_FEL1 && ST_FML1&& !ST_FCL1 && !ST_FCR1)     // 좌 MIDDLE
            F1SenPos = 0x00020000;
        else if(!ST_FER1 && ST_FMR1&& !ST_FCL1 && !ST_FCR1)     // 우 MIDDLE
            F1SenPos = 0x00040000;
    }
}
int32_t DriveReference (int32_t INV)
{
    int32_t Fin = 0;
    //MOVIAXIS[INV].CONTROL1.part.MODE = REF_MODE;
    
    MDX61B.CONTROL1[INV].bit.MODE_SEL = FORK1_REF_MODE;
	MDX61B.CONTROL1[INV].bit.STOP = 1;
	MDX61B.CONTROL1[INV].bit.START = 1;
   
    if  (MDX61B.STATE1[INV].bit.IPOS_RF == 1)
    {
        switch (INV)
        {
            case    LIFT :
            case    TRAV1 :
                if (MDX61B.STATE1[INV].part.POSITION == *pPosiOffset[INV])
                {
                    MDX61B.CONTROL1[INV].bit.MODE_SEL = TRAV1_AUTO_MODE;
                    Fin = 1;
                }
                else     
                break;
            case    FORK1 :
            case    FORK2 :
                if (MDX61B.STATE1[INV].part.POSITION == 0)
                {
                    MDX61B.CONTROL1[INV].bit.MODE_SEL = FORK1_AUTO_MODE;
                    MDX61B.CONTROL1[INV].bit.START = 0;
                    Fin = 1;
                }
                break;
        }
    }
    return Fin;    
}

void ForkAxisReference ()		//RHS221227
{	
	switch(ForkRefStep)
	{
		case 0 :
				MDX61B.CONTROL1[FORK1].bit.MODE_SEL = FORK1_REF_MODE;
				MDX61B.CONTROL1[FORK1].bit.STOP = 1;
				MDX61B.CONTROL1[FORK1].bit.START = 1;		
				if(MDX61B.STATE1[FORK1].bit.IPOS_RF == 1)
					ForkRefStep = 1;
			break;
		case 1 :
				if (MDX61B.STATE1[FORK1].part.POSITION == 0)
                {
                    MDX61B.CONTROL1[FORK1].bit.MODE_SEL = FORK1_AUTO_MODE;
                    MDX61B.CONTROL1[FORK1].bit.START = 0;
					MDX61B.CONTROL1[FORK1].bit.STOP = 0;
                }
				ForkRefStep = 9;
				if(*pflg_FkType & 0x1)	//TWIN 포크
					ForkRefStep = 2;				
			break;				
		//////////////////////////////////////
		case 2 :
				MDX61B.CONTROL1[FORK2].bit.MODE_SEL = FORK1_REF_MODE;
				MDX61B.CONTROL1[FORK2].bit.STOP = 1;
				MDX61B.CONTROL1[FORK2].bit.START = 1;		
				if(MDX61B.STATE1[FORK2].bit.IPOS_RF == 1)
					ForkRefStep = 3;
			break;
		case 3 :
				if (MDX61B.STATE1[FORK2].part.POSITION == 0)
                {
                    MDX61B.CONTROL1[FORK2].bit.MODE_SEL = FORK1_AUTO_MODE;
                    MDX61B.CONTROL1[FORK2].bit.START = 0;
					MDX61B.CONTROL1[FORK2].bit.STOP = 0;
                }
				ForkRefStep = 9;
			break;
		case 9 :		//대기
				
			break;
	}	
}


void Fork_Home_Proc_Mdx (void)                              // 포크 홈 복귀 동작
{            
	int32_t	FKNUM;
	
	if (*pflg_FkType % 2)//1,3,5 TYPE : TWIN FK
		FKNUM = 3;		// FK1 + FK2
	else
		FKNUM = 1;		// FK1
	
	//if (*pLift_UpPosMm_VRT)		//포크1,포크2 따로 쓰는 베리언트 타입 역시 FKNUM = 3
	//	FKNUM = 3;
	
    switch (FkHomeStep)
    {
        case 1 :                        
            flgFIN_FkHome = 0;
//            HpChk[FORK] = 0;
            //if(*pFK_ENC_CTRL)
            HpChkFk = 0;
            
            Fk1HomeStep = 0x10;
            Fk2HomeStep = 0x10;
			Fk1Step = 0x10;
			Fk2Step = 0x10;
            FkHomeStep = 2;
            ST_MCFB = 1;
			if(*pLift_UpPosMm_VRT)      // Control 46 - VARIANT UP MM 설정 되어 있을 경우
			{
				FkHomeStep = 11;
			}
		
            break;
		case 11 :
				FKNUM = 1;
		        if (!(flgFIN_FkHome & 0x1))
                {
                    flgFIN_FkHome |= VFork1_Home_Mdx(FK1);
                }
				else
				{
					FkHomeStep = 12;
					Fkdelaycnt = 0;
					_INV_FORK1_STOP_ = 0;
					_INV_FORK1_START_ = 0;
				}
				break;
		case 12 :
				FKNUM = 2;
		        if (!(flgFIN_FkHome & 0x2))
                {                    
                    flgFIN_FkHome |= VFork2_Home_Mdx(FK2);
                }
				else
				{
					FkHomeStep = 13;
					Fkdelaycnt = 0;
					_INV_FORK2_STOP_ = 0;
					_INV_FORK2_START_ = 0;
				}
			break;
		case 13 :
                if ((DriveReference(FORK1) + DriveReference(FORK2)) == 2)
                {
                    FkHomeStep = 4;
                }
				if(Fkdelaycnt++ > 5000)   
					FaultRaise (52, 7);     // FLT52-7
			break;
        case 2 :                        
            if (FKNUM & 0x1)                            //  FORK 1
            {
                if (!(flgFIN_FkHome & 0x1))         // 포크 홈 동작 미완료 시 - 동작루프 반복
                {
                    flgFIN_FkHome |= Fork1_Home_Mdx(FK1);
                }
                /*else
                {
                    _INV_FORK1_RPDSTOP_ = 1;
                    _INV_FORK1_STOP_ = 1;
                    _INV_FORK1_START_ = 1;
                }*/
            }
            
            if (FKNUM & 0x2)                              // FORK 2
            {
                if (!(flgFIN_FkHome & 0x2))
                {                    
                    flgFIN_FkHome |= Fork2_Home_Mdx(FK2);
                }
                /*else
                {
                    _INV_FORK2_RPDSTOP_ = 1;
                    _INV_FORK2_STOP_ = 1;
                    _INV_FORK2_START_ = 1;
                }*/
            }
            else
            {
                flgFIN_FkHome |= 2;
            }
            
            if (flgFIN_FkHome == 3)
            {
                _INV_FORK1_STOP_ = 0;
                _INV_FORK2_STOP_ = 0;
                _INV_FORK1_START_ = 0;
				_INV_FORK2_START_ = 0;
                Fkdelaycnt = 0;
                FkHomeStep = 3;
            }
            break;
            
        case 3 :   
            if (*pflg_FkType % 2)           // Twin Fork Type
            {
                if ((DriveReference(FORK1) + DriveReference(FORK2)) == 2)
                {
                    FkHomeStep = 4;
                }
            }
            else
            {
                if (DriveReference (FORK1))	// 원점 초기화    Ref -> Auto 포크 원점 재설정
                {
                    FkHomeStep = 4;
                }
            }
            if(Fkdelaycnt++ > 5000)   
                FaultRaise (52, 7);     // FLT52-7
            break;
        
        case 4 :
            FK_STATE = FK_IDLE;
          //  HpChk[FORK] = 1;
            HpChkFk = 1;
            FkAutoHomeCnt = 0;
            FkHomeStep = 0;
            //RHS190507
            CVNO[0] = 0;
            CVNO[1] = 0;
            CVNO[2] = 0;
            CVNO[3] = 0;
            CVNO[4] = 0;
            CVNO[5] = 0;
            CVNO[6] = 0;
            CVNO[7] = 0;
            ST_MCFB = 0;
            old_HpChkFk = 0;
            break; 
    }
}
void Fork_Manual_Jog_Mdx(uint16_t FKNUM, uint16_t DIR)
{
	int32_t	INVSEL;
    int16_t FCL = 0, FCR = 0, FEL = 0, FER = 0, FHL = 0, FHR = 0, FML = 0, FMR = 0;         // ksh 초기화 미진행 에러 수정
	uint16_t FK_SEN = 0;


    static int32_t Fkcnt;
    static int32_t cntMtTn;
	
    if(*pflg_FkType * 0x6)
	{
		if(*pLift_UpPosMm_VRT)
		{
			if((TsData.TsCmd.bit.FKMODE == 0) || (TsData.TsCmd.bit.FKMODE == 2))//FULL MODE or MIDDLE
			{
				INVSEL = FORK1;
			}
			else if(TsData.TsCmd.bit.FKMODE == 1)//HALF MODE
			{
				INVSEL = FORK2;
			}
			FCL = ST_FCL1;
			FCR = ST_FCR1;
			
			FK_SEN = (ST_FEL1 <<7) | (ST_FER1 <<6) | (ST_FML1 <<5) | (ST_FMR1 <<4) | (ST_FHL1 <<3) | (ST_FHR1 <<2) | (ST_FCL1 <<1) | (ST_FCR1); 
			switch (FKNUM)
			{
				case 1 :
					FkHomeStopCnt = *pFk1HomeStopCnt;
					break;
				
				case 2 :
					FkHomeStopCnt = *pFk2HomeStopCnt;
					break; 
			}
		}
		else
		{
			switch (FKNUM)
			{
				case 1 :
					INVSEL = FORK1;
					FCL = ST_FCL1;
					FCR = ST_FCR1;
					FHL = ST_FHL1;
					FHR = ST_FHR1;
					FML = ST_FML1;
					FMR	= ST_FMR1;
					FEL = ST_FEL1;
					FER = ST_FER1;
					FK_SEN = (ST_FEL1 <<7) | (ST_FER1 <<6) | (ST_FML1 <<5) | (ST_FMR1 <<4) | (ST_FHL1 <<3) | (ST_FHR1 <<2) | (ST_FCL1 <<1) | (ST_FCR1); 
					FkHomeStopCnt = *pFk1HomeStopCnt;
					break;
				
				case 2 :
					INVSEL = FORK2;
					FCL = ST_FCL2;
					FCR = ST_FCR2;
					/*FEL = ST_FEL2;
					FER = ST_FCR2;        */
					FHL = ST_FHL1;
					FHR = ST_FHR1;
					FML = ST_FML1;
					FMR	= ST_FMR1;
					FEL = ST_FEL1;
					FER = ST_FER1;
					FK_SEN = (ST_FEL2 <<7) | (ST_FER2 <<6) | (ST_FML2 <<5) | (ST_FMR2 <<4) | (ST_FHL2 <<3) | (ST_FHR2 <<2) | (ST_FCL2 <<1) | (ST_FCR2); 
					FkHomeStopCnt = *pFk2HomeStopCnt;
					break; 
			}
		}
	}
	else
	{
		switch (FKNUM)
		{
			case 1 :
				INVSEL = FORK1;
				FCL = ST_FCL1;
				FCR = ST_FCR1;
//				FEL = ST_FEL1;
//				FER = ST_FER1;
				FK_SEN = (ST_FEL1 <<7) | (ST_FER1 <<6) | (ST_FML1 <<5) | (ST_FMR1 <<4) | (ST_FHL1 <<3) | (ST_FHR1 <<2) | (ST_FCL1 <<1) | (ST_FCR1); 
				FkHomeStopCnt = *pFk1HomeStopCnt;
				break;
			
			case 2 :
				if(*pLift_UpPosMm_VRT)
				{
					INVSEL = FORK2;
					FCL = ST_FCL1;
					FCR = ST_FCR1;
					FK_SEN = (ST_FEL1 <<7) | (ST_FER1 <<6) | (ST_FML1 <<5) | (ST_FMR1 <<4) | (ST_FHL1 <<3) | (ST_FHR1 <<2) | (ST_FCL1 <<1) | (ST_FCR1); 
					FkHomeStopCnt = *pFk2HomeStopCnt;
				}
				else
				{
					INVSEL = FORK2;
					FCL = ST_FCL2;
					FCR = ST_FCR2;
	//				FEL = ST_FEL2;
	//				FER = ST_FCR2;        
					FK_SEN = (ST_FEL2 <<7) | (ST_FER2 <<6) | (ST_FML2 <<5) | (ST_FMR2 <<4) | (ST_FHL2 <<3) | (ST_FHR2 <<2) | (ST_FCL2 <<1) | (ST_FCR2); 
					FkHomeStopCnt = *pFk2HomeStopCnt;
				}
				break; 
		}
	}
	MDX61B.CONTROL1[INVSEL].bit.STOP = 1;
	MDX61B.CONTROL1[INVSEL].bit.MODE_SEL = FORK1_JOG_MODE;

	switch(FkManuStep)
	{	
		case 	0 :
        	switch (DIR)
			{
				case	1 :
					MDX61B.CONTROL1[INVSEL].bit.JOG_P = 1;
					MDX61B.CONTROL1[INVSEL].bit.JOG_N = 0;
					break;
				
				case	2 :
					MDX61B.CONTROL1[INVSEL].bit.JOG_P = 0;
					MDX61B.CONTROL1[INVSEL].bit.JOG_N = 1;
					break;
				
				default :
					break;
			}    
			Init_FK_SEN = (FK_SEN & 0xFF);
			SpdData[FORK] = SpdSet[FORK1][SS_HOME1];
			SpdData[FORK1] = SpdSet[FORK1][SS_HOME1];
			SpdData[FORK2] = SpdSet[FORK1][SS_HOME1];
            cntMtTn = 0;
			FkManuStep = 1;
			FkManCmdStop = 0;
            ST_MCFB = 1;
            break;
			
		case	1 :
            cntMtTn++;
			if (MDX61B.STATE1[INVSEL].bit.MT_TN == 1)     // MOTOR TURN
			{
				if(Init_FK_SEN)
				{
					if(Init_FK_SEN != FK_SEN)
					{
					//	FkManCmdStop = 0;
						FkManuStep = 2;
					}
				}
				else
                {
					if(cntMtTn > 20)
					{
					//	FkManCmdStop = 0;
						FkManuStep = 2;
					}
                }
			}   
            if (cntMtTn > 20)
            {
//                FaultRaise (81, 3);     // FLT81-3
            }
            if (FkManCmdStop)//임시 추가한 코드
            {
				SpdData[INVSEL].SPEED = 0;//RHS201211
//                MDX61B.CONTROL1[INVSEL].bit.STOP = 0;
				FkManuStep = 3;	
            }
			break;

		case	2 :
/*			if (MDX61B.STATE1[INVSEL].bit.MT_TN == 0)
			{		
                MDX61B.CONTROL1[INVSEL].bit.JOG_P = 0;
				MDX61B.CONTROL1[INVSEL].bit.JOG_N = 0;
                MDX61B.CONTROL1[INVSEL].bit.STOP = 0;
				FK_STATE = FK_IDLE;
				FkManuStep = 0;	
			}
			else*/
			{ 
                if ((DIR == 1 && FCL) || (DIR == 2 && FCR))
                {
                    Fkcnt = 0;
                    FkManuStep = 3;
                }
                else if ((DIR == 1 && (FEL || FHL || FML)) || (DIR == 2 && (FER || FHR || FMR)))		//END	 
                {
					MDX61B.CONTROL1[INVSEL].bit.JOG_P = 0;
					MDX61B.CONTROL1[INVSEL].bit.JOG_N = 0;
//                    MDX61B.CONTROL1[INVSEL].bit.STOP = 0;
                    FkManuStep = 3;	
                }
                else if (FkManCmdStop)
				{
//					MDX61B.CONTROL1[INVSEL].bit.START = 0;
					SpdData[INVSEL].SPEED = 0;//RHS201211
                    //MDX61B.CONTROL1[INVSEL].bit.STOP = 0;
                    FkManuStep = 3;	
                }
			}
			break;
            
        case    3 :
			if (MDX61B.STATE1[INVSEL].bit.MT_TN == 0)
			{		
                MDX61B.CONTROL1[INVSEL].bit.JOG_P = 0;
				MDX61B.CONTROL1[INVSEL].bit.JOG_N = 0;
                MDX61B.CONTROL1[INVSEL].bit.STOP = 0;
				FK_STATE = FK_IDLE;
				FkManuStep = 0;	
                ST_MCFB = 0;	ST_MCFB2 = 0;
			}
            else
            {
                Fkcnt++;
                if ((Fkcnt >= FkHomeStopCnt) || FkManCmdStop)
                {
//            		MDX61B.CONTROL1[INVSEL].bit.STOP = 0;
					MDX61B.CONTROL1[INVSEL].bit.JOG_P = 0;
					MDX61B.CONTROL1[INVSEL].bit.JOG_N = 0;
                }
            }
            break;
	}
}

void UpdateDDFkStop3Pos (void)
{
//    int32_t     tempFk1PosiTolerance;
//	int32_t     tempFk2PosiTolerance;
        
    if (Fk1EncPos & 0xF){
        tempFk1PosiTolerance = *pFkPosiTolerance + *pFkPosiHysteresis;
		tempFk2PosiTolerance = *pFkPosiTolerance + *pFkPosiHysteresis;
	}
    else{
        tempFk1PosiTolerance = *pFkPosiTolerance;
		tempFk2PosiTolerance = *pFkPosiTolerance;
	}

    if (((0 + tempFk1PosiTolerance) >= POS_STATE[FORK1])
     && ((0 - tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x001;  // 중앙 정위치
    }
    else if (((*pFK_STROKE_MM_F + tempFk1PosiTolerance) >= POS_STATE[FORK1])
          && ((*pFK_STROKE_MM_F - tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x003;      // 좌 F정위치
    }
	else if (((*pFK_STROKE_MM_M + tempFk1PosiTolerance) >= POS_STATE[FORK1])
          && ((*pFK_STROKE_MM_M - tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x005;      // 좌 M정위치
    }
	else if (((*pFK_STROKE_MM_H + tempFk1PosiTolerance) >= POS_STATE[FORK1])
          && ((*pFK_STROKE_MM_H - tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x007;      // 좌 H정위치
    }
	else if  (((-(*pFK_STROKE_MM_RF) + tempFk1PosiTolerance) >= POS_STATE[FORK1])//RHS190116
           && ((-(*pFK_STROKE_MM_RF) - tempFk1PosiTolerance) <= POS_STATE[FORK1]))//RHS190116
    {
        Fk1EncPos = 0x030;      // 우 F정위치
    }
	else if  (((-(*pFK_STROKE_MM_RM) + tempFk1PosiTolerance) >= POS_STATE[FORK1])//RHS190116
           && ((-(*pFK_STROKE_MM_RM) - tempFk1PosiTolerance) <= POS_STATE[FORK1]))//RHS190116
    {
        Fk1EncPos = 0x050;      // 우 M정위치
    }
	else if  (((-(*pFK_STROKE_MM_RH) + tempFk1PosiTolerance) >= POS_STATE[FORK1])//RHS190116
           && ((-(*pFK_STROKE_MM_RH) - tempFk1PosiTolerance) <= POS_STATE[FORK1]))//RHS190116
    {
        Fk1EncPos = 0x070;      // 우 H정위치
    }
    else if (((*pFK_STROKE_MM_H - tempFk1PosiTolerance) >= POS_STATE[FORK1])
          && ((0 + tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x002;      // 좌
    }
    else if (((*pFK_STROKE_MM_M - tempFk1PosiTolerance) >= POS_STATE[FORK1])
          && ((*pFK_STROKE_MM_H + tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x004;      // 좌
    }	
    else if (((*pFK_STROKE_MM_F - tempFk1PosiTolerance) >= POS_STATE[FORK1])
          && ((*pFK_STROKE_MM_M + tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x006;      // 좌
    }	
	
	else if  (((0 - tempFk1PosiTolerance) >= POS_STATE[FORK1])
           && ((-(*pFK_STROKE_MM_RH) + tempFk1PosiTolerance) <= POS_STATE[FORK1]))//RHS190116
    {
        Fk1EncPos = 0x020;      // 우
    }  
	else if  (((-(*pFK_STROKE_MM_RH) - tempFk1PosiTolerance) >= POS_STATE[FORK1])
           && ((-(*pFK_STROKE_MM_RM) + tempFk1PosiTolerance) <= POS_STATE[FORK1]))//RHS190116
    {
        Fk1EncPos = 0x040;      // 우
    }  
	else if  (((-(*pFK_STROKE_MM_RM) - tempFk1PosiTolerance) >= POS_STATE[FORK1])
           && ((-(*pFK_STROKE_MM_RF) + tempFk1PosiTolerance) <= POS_STATE[FORK1]))//RHS190116
    {
        Fk1EncPos = 0x060;      // 우
    }  
	else if ((*pFK_STROKE_MM_F + tempFk1PosiTolerance) < POS_STATE[FORK1])// 좌 끝
	{
		Fk1EncPos = 0x200;
	}
    else if ((-(*pFK_STROKE_MM_RF) - tempFk1PosiTolerance) > POS_STATE[FORK1])//우 끝 //RHS190116
    {
        Fk1EncPos = 0x400;
    }
    else
    {
        Fk1EncPos = 0; 
    }
	
	//if(*pFK2_STROKE_MM)
	
	if (((0 + tempFk2PosiTolerance) >= POS_STATE[FORK2])
	 && ((0 - tempFk2PosiTolerance) <= POS_STATE[FORK2]))
	{
		Fk2EncPos = 0x001;  // 중앙 정위치
	}
	else if (((*pFK_STROKE_MM_F + tempFk2PosiTolerance) >= POS_STATE[FORK2])
		  && ((*pFK_STROKE_MM_F - tempFk2PosiTolerance) <= POS_STATE[FORK2]))
	{
		Fk2EncPos = 0x003;      // 좌 F정위치
	}
	else if (((*pFK_STROKE_MM_M + tempFk2PosiTolerance) >= POS_STATE[FORK2])
		  && ((*pFK_STROKE_MM_M - tempFk2PosiTolerance) <= POS_STATE[FORK2]))
	{
		Fk2EncPos = 0x005;      // 좌 M정위치
	}
	else if (((*pFK_STROKE_MM_H + tempFk2PosiTolerance) >= POS_STATE[FORK2])
		  && ((*pFK_STROKE_MM_H - tempFk2PosiTolerance) <= POS_STATE[FORK2]))
	{
		Fk2EncPos = 0x007;      // 좌 H정위치
	}
	else if  (((-(*pFK_STROKE_MM_RF) + tempFk2PosiTolerance) >= POS_STATE[FORK2])//RHS190116
		   && ((-(*pFK_STROKE_MM_RF) - tempFk2PosiTolerance) <= POS_STATE[FORK2]))//RHS190116
	{
		Fk2EncPos = 0x030;      // 우 F정위치
	}
	else if  (((-(*pFK_STROKE_MM_RM) + tempFk2PosiTolerance) >= POS_STATE[FORK2])//RHS190116
		   && ((-(*pFK_STROKE_MM_RM) - tempFk2PosiTolerance) <= POS_STATE[FORK2]))//RHS190116
	{
		Fk2EncPos = 0x050;      // 우 M정위치
	}
	else if  (((-(*pFK_STROKE_MM_RH) + tempFk2PosiTolerance) >= POS_STATE[FORK2])//RHS190116
		   && ((-(*pFK_STROKE_MM_RH) - tempFk2PosiTolerance) <= POS_STATE[FORK2]))//RHS190116
	{
		Fk2EncPos = 0x070;      // 우 H정위치
	}
	else if (((*pFK_STROKE_MM_H - tempFk2PosiTolerance) >= POS_STATE[FORK2])
		  && ((0 + tempFk2PosiTolerance) <= POS_STATE[FORK2]))
	{
		Fk2EncPos = 0x002;      // 좌
	}
	else if (((*pFK_STROKE_MM_M - tempFk2PosiTolerance) >= POS_STATE[FORK2])
		  && ((*pFK_STROKE_MM_H + tempFk2PosiTolerance) <= POS_STATE[FORK2]))
	{
		Fk2EncPos = 0x004;      // 좌
	}	
	else if (((*pFK_STROKE_MM_F - tempFk2PosiTolerance) >= POS_STATE[FORK2])
		  && ((*pFK_STROKE_MM_M + tempFk2PosiTolerance) <= POS_STATE[FORK2]))
	{
		Fk2EncPos = 0x006;      // 좌
	}	

	else if  (((0 - tempFk2PosiTolerance) >= POS_STATE[FORK2])
		   && ((-(*pFK_STROKE_MM_RH) + tempFk2PosiTolerance) <= POS_STATE[FORK2]))//RHS190116
	{
		Fk2EncPos = 0x020;      // 우
	}  
	else if  (((-(*pFK_STROKE_MM_RH) - tempFk2PosiTolerance) >= POS_STATE[FORK2])
		   && ((-(*pFK_STROKE_MM_RM) + tempFk2PosiTolerance) <= POS_STATE[FORK2]))//RHS190116
	{
		Fk2EncPos = 0x040;      // 우
	}  
	else if  (((-(*pFK_STROKE_MM_RM) - tempFk2PosiTolerance) >= POS_STATE[FORK2])
		   && ((-(*pFK_STROKE_MM_RF) + tempFk2PosiTolerance) <= POS_STATE[FORK2]))//RHS190116
	{
		Fk2EncPos = 0x060;      // 우
	}  
	else if ((*pFK_STROKE_MM_F + tempFk2PosiTolerance) < POS_STATE[FORK2])// 좌 끝
	{
		Fk2EncPos = 0x200;
	}
	else if ((-(*pFK_STROKE_MM_RF) - tempFk2PosiTolerance) > POS_STATE[FORK2])//우 끝 //RHS190116
	{
		Fk2EncPos = 0x400;
	}
	else
	{
		Fk2EncPos = 0; 
	}
 
}

void    Fork_Auto_Mdx(uint16_t FKNUM, uint16_t FK1DIR, uint16_t FK2DIR, uint16_t SPEED) //1=고속, 2=저속
{    
//    static uint32_t Fk1Sensor = 0;
//    static uint32_t Fk2Sensor = 0;
    
	switch (FkAutoStep)
	{	
		case    0 :
			if (FKNUM & 0x1)   // FK1
            {                
                MdxFk1Sensor = ST_FCL1 | (ST_FCR1 << 1) | (ST_FEL1 << 2) | (ST_FER1 << 3) | (ST_FHL1 << 4) | (ST_FHR1 << 5) | (ST_FML1 << 6) | (ST_FMR1 << 7);
                
                switch (MdxFk1Sensor)
                {
					case    0x0003 :    // FCL, FCR 
                        if (FK1DIR == 1)        MdxFkControl[TRAV1].bit.FK_DIR = 1;
                        else if (FK1DIR == 2)   MdxFkControl[TRAV1].bit.FK_DIR = 2;  
                        else                    MdxFkControl[TRAV1].bit.FK_DIR = 0;  
                        break;
                    case    0x0004 :     // FEL
                        if (FK1DIR == 0)        MdxFkControl[TRAV1].bit.FK_DIR = 2;
                        else                    MdxFkControl[TRAV1].bit.FK_DIR = 0;  
                        break;
                    case    0x0008 :    // FER
                        if (FK1DIR == 0)        MdxFkControl[TRAV1].bit.FK_DIR = 1;
                        else                    MdxFkControl[TRAV1].bit.FK_DIR = 0;  
                        break;
                    case    0x0010 :    // FHL
                        if (FK1DIR == 0)        MdxFkControl[TRAV1].bit.FK_DIR = 2;
                        else                    MdxFkControl[TRAV1].bit.FK_DIR = 0;  
                        break;
                    case    0x0020 :    // FHR
                        if (FK1DIR == 0)        MdxFkControl[TRAV1].bit.FK_DIR = 1;
                        else                    MdxFkControl[TRAV1].bit.FK_DIR = 0;  
                        break;
                    case    0x0040 :    // FML  //RHS180709
                        if (FK1DIR == 0)        MdxFkControl[TRAV1].bit.FK_DIR = 2;
                        else                    MdxFkControl[TRAV1].bit.FK_DIR = 0;  
                        break;
                    case    0x0080 :    // FMR  //RHS180709
                        if (FK1DIR == 0)        MdxFkControl[TRAV1].bit.FK_DIR = 1;
                        else                    MdxFkControl[TRAV1].bit.FK_DIR = 0;  
                        break;                    
                    
                    default :
                        MdxFkControl[TRAV1].bit.FK_DIR = 0;
                        break;
                }
                
                if (MdxFkControl[TRAV1].bit.FK_DIR == 0)
                {
                    FaultRaise(93, 3);          //FLT93-3
                    FK_STATE = FK_IDLE;
                    FkAutoStep = 0;
                    return;
                }
                
                if (SPEED == 1) MdxFkControl[TRAV1].bit.FK_SPD = SS_FK_AT_H;
                else            MdxFkControl[TRAV1].bit.FK_SPD = SS_FK_AT_M;
                MdxFkControl[TRAV1].bit.FK_STOP = 1;
				ST_MCFB = 1;
                if (FKNUM == 1)
				{
					FkAutoStep = 1;
					break;
				}
			}
            
            if (FKNUM & 0x2)   // FK2
            {            
                MdxFk2Sensor = ST_FCL2 | (ST_FCR2 << 1) | (ST_FEL2 << 2) | (ST_FER2 << 3) | (ST_FHL2 << 4) | (ST_FHR2 << 5)  | (ST_FML2 << 6) | (ST_FMR2 << 7);
                switch (MdxFk2Sensor)
                {
                    case    0x0003 :    
                        if (FK2DIR == 1)        MdxFkControl[LIFT].bit.FK_DIR = 1;
                        else if (FK2DIR == 2)   MdxFkControl[LIFT].bit.FK_DIR = 2;  
                        else                    MdxFkControl[LIFT].bit.FK_DIR = 0;
                        break;
                    case    0x0004 :
                        if (FK2DIR == 0)        MdxFkControl[LIFT].bit.FK_DIR = 2;
                        else                    MdxFkControl[LIFT].bit.FK_DIR = 0;
                        break;
                    case    0x0008 :
                        if (FK2DIR == 0)        MdxFkControl[LIFT].bit.FK_DIR = 1;
                        else                    MdxFkControl[LIFT].bit.FK_DIR = 0;
                        break;
                    case    0x0010 :  
                        if (FK2DIR == 0)        MdxFkControl[LIFT].bit.FK_DIR = 2;    
                        else                    MdxFkControl[LIFT].bit.FK_DIR = 0;                        
                        break;
                    case    0x0020 :
                        if (FK2DIR == 0)        MdxFkControl[LIFT].bit.FK_DIR = 1;    
                        else                    MdxFkControl[LIFT].bit.FK_DIR = 0;
                        break;
                    case    0x0040 :    // FML  //RHS180709
                        if (FK2DIR == 0)        MdxFkControl[TRAV1].bit.FK_DIR = 2;
                        else                    MdxFkControl[TRAV1].bit.FK_DIR = 0;  
                        break;
                    case    0x0080 :    // FMR  //RHS180709
                        if (FK2DIR == 0)        MdxFkControl[TRAV1].bit.FK_DIR = 1;
                        else                    MdxFkControl[TRAV1].bit.FK_DIR = 0;  
                        break;                    



                    default :
                        MdxFkControl[LIFT].bit.FK_DIR = 0;
                        break;
                }
                
                if (MdxFkControl[LIFT].bit.FK_DIR == 0)
                {
                    FaultRaise(93, 4);          //FLT93-4
                    FK_STATE = FK_IDLE;
                    FkAutoStep = 0;
                    return;
                }
                
                if (SPEED == 1) MdxFkControl[LIFT].bit.FK_SPD = SS_FK_AT_H;
                else            MdxFkControl[LIFT].bit.FK_SPD = SS_FK_AT_M;
                MdxFkControl[LIFT].bit.FK_STOP = 1;

                FkAutoStep = 1;    
            } 
            break;
			
        case    1 :
			if (FKNUM == FK1)
            {
                if (!ChkFkStopMdx(FK1))
                    FkAutoStep = 2;
            }
            else if (FKNUM == FK2)
            {
                if (!ChkFkStopMdx(FK2))
                    FkAutoStep = 2;
            }
            else if (FKNUM == (FK1 + FK2))
            {
                if (!ChkFkStopMdx(FK1) && !ChkFkStopMdx(FK2))
                    FkAutoStep = 2;
            }
            break;
			
		case    2 :
			if (FKNUM & 0x1)
            {
                if(ChkFkStopMdx(FK1))
                {        
   //                 if (MdxFk1Sensor != (ST_FCL1 | (ST_FCR1 << 1) | (ST_FEL1 << 2) | (ST_FER1 << 3) | (ST_FHL1 << 4) | (ST_FHR1 <<5)))
                    {
                        //MdxFkControl[TRAV1].bit.FK_DIR = 0;
                        //MdxFkControl[TRAV1].bit.FK_STOP = 0;
                    }
                }
            }
            if (FKNUM & 0x2)
            {
                if(ChkFkStopMdx(FK2))
                {
                    //if (MdxFk2Sensor != (ST_FCL2 | (ST_FCR2 << 1) | (ST_FEL2 << 2) | (ST_FER2 << 3) | (ST_FHL2 << 4) | (ST_FHR2 <<5)))
                    {
                        //MdxFkControl[LIFT].bit.FK_DIR = 0;
                        //MdxFkControl[LIFT].bit.FK_STOP = 0;
                    }
                }
            }
			
			if (!MdxFkControl[TRAV1].bit.FK_STOP && !MdxFkControl[LIFT].bit.FK_STOP)
				FkAutoStep = 3;
				
			break;
			
		case	3 :
			/*
			if (FKNUM == FK1)
            {			
            
			}	
			else if (FKNUM == FK2)
            {
			

			}
			else if (FKNUM == (FK1 + FK2))*/
            {
				if (!MdxFkControl[TRAV1].bit.FK_STOP && !MdxFkControl[LIFT].bit.FK_STOP)
				{
					if (!_INV_FORK1_MTTN_ && !_INV_LIFT_MTTN_)
					{
						MdxFk1Sensor = 0;
						MdxFk2Sensor = 0;
						FK_STATE = FK_IDLE;
						FkAutoStep = 0;
					}
				}			
			}
			break;
	}
}


void Fork_Manual_Mdx(uint16_t FKNUM, uint16_t DIR)
{
    static uint16_t Fk1Step = 0;
    static uint16_t Fk2Step = 0;
    static uint16_t    sensor;
    
    uint32_t    FkStop = 0;
    uint16_t*   fStep;
    STSDI*      fST_SEN;
    control3_ST*    pFKCONTROL;
    uint32_t    FK_SEN2;
    
    switch (FKNUM)
    {
        case 1 :
            fStep = &Fk1Step;
            fST_SEN = &ST18;
            pFKCONTROL = &MdxFkControl[TRAV1];
        
            if (*pflg_FkType & 0x6)     // DD, DD 3POS, TD FK Type
                FK_SEN2 = ST20.part.X16_X31 & 0xF;
            else
                FK_SEN2 = 0;
            break;
        
        case 2 :
            fStep = &Fk2Step;
            fST_SEN = &ST20;
            pFKCONTROL = &MdxFkControl[LIFT];
        
            if (*pflg_FkType & 0x6)     // DD, DD 3POS, TD FK Type
                FK_SEN2 = (ST20.part.X16_X31 >> 8) & 0xF;
            else
                FK_SEN2 = 0;
            break; 
   
        default :
            return;
    }
	
	switch(*fStep)
	{	
		case 0:
            pFKCONTROL->bit.FK_DIR = DIR;
            if (!flg_ForcedMode)
                pFKCONTROL->bit.FK_SPD = SS_FK_AT_M;    //SS_FK_MA;
            else
                pFKCONTROL->bit.FK_SPD = SS_FK_FCD;    //RHS171013;
            
            if (GcpManuCmd)
                pFKCONTROL->bit.FK_MODE = (SCCmd >> 13) & 3;    // 태국 메남//RHS180710
            else
                pFKCONTROL->bit.FK_MODE = TsData.TsCmd.bit.FKMODE;
                    
            sensor = (fST_FCL | (fST_FCR << 1) | (fST_FEL << 2) | (fST_FER << 3) | (FK_SEN2 << 4));
            switch (sensor)
            {
                case 0x00 :
                case 0x01 :             // FCL
                case 0x02 :             // FCR
                case 0x03 :             // FCL, FCR
                    break;
                case 0x04 :             // FEL
                    if (DIR == 1)           // LEFT
                    {
                        FK_STATE = FK_IDLE;
                        *fStep = 0;
                        return;
                    }
                    
                    break;
                case 0x08 :             // FER
                    if (DIR == 2)           // RIGHT
                    {
                        FK_STATE = FK_IDLE;
                        *fStep = 0;
                        return;
                    }
                    break;
                case 0x10 :             // FHL
                    if ((DIR == 1) && (pFKCONTROL->bit.FK_MODE == 1))   // H MODE
                    {
                        FK_STATE = FK_IDLE;
                        *fStep = 0;
                        return;
                    }
                    break;
                case 0x20 :             // FHR
                    if ((DIR == 2) && (pFKCONTROL->bit.FK_MODE == 1))   // H MODE
                    {
                        FK_STATE = FK_IDLE;
                        *fStep = 0;
                        return;
                    }
                    break;
                case 0x40 :             // FML
                    if ((DIR == 1) && ((pFKCONTROL->bit.FK_MODE == 2) || (pFKCONTROL->bit.FK_MODE == 1)))   // M, H MODE
                    {
                        FK_STATE = FK_IDLE;
                        *fStep = 0;
                        return;
                    }
                    break;
                case 0x80 :             // FMR
                    if ((DIR == 2) && ((pFKCONTROL->bit.FK_MODE == 2) || (pFKCONTROL->bit.FK_MODE == 1)))   // M, H MODE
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
            MdxFkControl[TRAV1].bit.FK_STOP = 1;
            pFKCONTROL->bit.FK_STOP = 1;   
			ST_MCFB = 1;
			*fStep = 1;
            FkManCmdStop = 0;
			break;
			
		case 1:
            /*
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
            */
            if (pFKCONTROL->bit.FK_STOP == 0)
                FkStop = 1;

            if (FkManCmdStop || FkStop)
            {
                if (FkManCmdStop)   {_INV_FORK1_JOGP_ = 0;	_INV_FORK1_JOGN_ = 0;}	
				if (!_INV_FORK1_MTTN_) 		pFKCONTROL->bit.FK_STOP = 0;
                FkManCmdStop = 0;
                FkStop = 0;
				*fStep = 2;
			}
			break;
            
        case 2:
            if(ChkFkStopMdx(FKNUM))
			{		
				pFKCONTROL->bit.FK_DIR = 0;
                pFKCONTROL->bit.FK_STOP = 0;
                FK_STATE = FK_IDLE;
                *fStep = 0;
            }
            break;   
	}
	MonManualStep = *fStep;
}
void UpdateDDFkStopPos (void)
{
//    int32_t     tempFk1PosiTolerance;
//	int32_t     tempFk2PosiTolerance;
        
    if (Fk1EncPos & 0xF){                       // 정위치
        tempFk1PosiTolerance = *pFkPosiTolerance + *pFkPosiHysteresis;
		tempFk2PosiTolerance = *pFkPosiTolerance + *pFkPosiHysteresis;
	}
    else{                                               // 이동 중 or 중간 위치
        tempFk1PosiTolerance = *pFkPosiTolerance;
		tempFk2PosiTolerance = *pFkPosiTolerance;
	}

    if (((0 + tempFk1PosiTolerance) >= POS_STATE[FORK1])
     && ((0 - tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x001;  // 중앙 정위치
    }
    else if (((*pFK_STROKE_MM_F + tempFk1PosiTolerance) >= POS_STATE[FORK1])
          && ((*pFK_STROKE_MM_F - tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x003;      // 좌 F정위치
    }
	else if (((*pFK_STROKE_MM_M + tempFk1PosiTolerance) >= POS_STATE[FORK1])
          && ((*pFK_STROKE_MM_M - tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x005;      // 좌 M정위치
    }
	else if (((*pFK_STROKE_MM_H + tempFk1PosiTolerance) >= POS_STATE[FORK1])
          && ((*pFK_STROKE_MM_H - tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x007;      // 좌 H정위치
    }
	else if  (((-(*pFK_STROKE_MM_RF) + tempFk1PosiTolerance) >= POS_STATE[FORK1])//RHS190116
           && ((-(*pFK_STROKE_MM_RF) - tempFk1PosiTolerance) <= POS_STATE[FORK1]))//RHS190116
    {
        Fk1EncPos = 0x030;      // 우 F정위치
    }
	else if  (((-(*pFK_STROKE_MM_RM) + tempFk1PosiTolerance) >= POS_STATE[FORK1])//RHS190116
           && ((-(*pFK_STROKE_MM_RM) - tempFk1PosiTolerance) <= POS_STATE[FORK1]))//RHS190116
    {
        Fk1EncPos = 0x050;      // 우 M정위치
    }
	else if  (((-(*pFK_STROKE_MM_RH) + tempFk1PosiTolerance) >= POS_STATE[FORK1])//RHS190116
           && ((-(*pFK_STROKE_MM_RH) - tempFk1PosiTolerance) <= POS_STATE[FORK1]))//RHS190116
    {
        Fk1EncPos = 0x070;      // 우 H정위치
    }
    else if (((*pFK_STROKE_MM_H - tempFk1PosiTolerance) >= POS_STATE[FORK1])
          && ((0 + tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x002;      // 좌
    }
    else if (((*pFK_STROKE_MM_M - tempFk1PosiTolerance) >= POS_STATE[FORK1])
          && ((*pFK_STROKE_MM_H + tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x004;      // 좌
    }	
    else if (((*pFK_STROKE_MM_F - tempFk1PosiTolerance) >= POS_STATE[FORK1])
          && ((*pFK_STROKE_MM_M + tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x006;      // 좌
    }	
	
	else if  (((0 - tempFk1PosiTolerance) >= POS_STATE[FORK1])
           && ((-(*pFK_STROKE_MM_RH) + tempFk1PosiTolerance) <= POS_STATE[FORK1]))//RHS190116
    {
        Fk1EncPos = 0x020;      // 우
    }  
	else if  (((-(*pFK_STROKE_MM_RH) - tempFk1PosiTolerance) >= POS_STATE[FORK1])
           && ((-(*pFK_STROKE_MM_RM) + tempFk1PosiTolerance) <= POS_STATE[FORK1]))//RHS190116
    {
        Fk1EncPos = 0x040;      // 우
    }  
	else if  (((-(*pFK_STROKE_MM_RM) - tempFk1PosiTolerance) >= POS_STATE[FORK1])
           && ((-(*pFK_STROKE_MM_RF) + tempFk1PosiTolerance) <= POS_STATE[FORK1]))//RHS190116
    {
        Fk1EncPos = 0x060;      // 우
    }  
	else if ((*pFK_STROKE_MM_F + tempFk1PosiTolerance) < POS_STATE[FORK1])// 좌 끝
	{
		Fk1EncPos = 0x200;
	}
    else if ((-(*pFK_STROKE_MM_RF) - tempFk1PosiTolerance) > POS_STATE[FORK1])//우 끝 //RHS190116
    {
        Fk1EncPos = 0x400;
    }
    else
    {
        Fk1EncPos = 0; 
    }
	
	if (*pflg_FkType & 1)		// TWIN FORK
	{	
		    if (((0 + tempFk2PosiTolerance) >= POS_STATE[FORK2])
			 && ((0 - tempFk2PosiTolerance) <= POS_STATE[FORK2]))
			{
				Fk2EncPos = 0x001;  // 중앙 정위치
			}
			else if (((*pFK_STROKE_MM_F + tempFk2PosiTolerance) >= POS_STATE[FORK2])
				  && ((*pFK_STROKE_MM_F - tempFk2PosiTolerance) <= POS_STATE[FORK2]))
			{
				Fk2EncPos = 0x003;      // 좌 F정위치
			}
			else if (((*pFK_STROKE_MM_M + tempFk2PosiTolerance) >= POS_STATE[FORK2])
				  && ((*pFK_STROKE_MM_M - tempFk2PosiTolerance) <= POS_STATE[FORK2]))
			{
				Fk2EncPos = 0x005;      // 좌 M정위치
			}
			else if (((*pFK_STROKE_MM_H + tempFk2PosiTolerance) >= POS_STATE[FORK2])
				  && ((*pFK_STROKE_MM_H - tempFk2PosiTolerance) <= POS_STATE[FORK2]))
			{
				Fk2EncPos = 0x007;      // 좌 H정위치
			}
			else if  (((-(*pFK_STROKE_MM_RF) + tempFk2PosiTolerance) >= POS_STATE[FORK2])//RHS190116
				   && ((-(*pFK_STROKE_MM_RF) - tempFk2PosiTolerance) <= POS_STATE[FORK2]))//RHS190116
			{
				Fk2EncPos = 0x030;      // 우 F정위치
			}
			else if  (((-(*pFK_STROKE_MM_RM) + tempFk2PosiTolerance) >= POS_STATE[FORK2])//RHS190116
				   && ((-(*pFK_STROKE_MM_RM) - tempFk2PosiTolerance) <= POS_STATE[FORK2]))//RHS190116
			{
				Fk2EncPos = 0x050;      // 우 M정위치
			}
			else if  (((-(*pFK_STROKE_MM_RH) + tempFk2PosiTolerance) >= POS_STATE[FORK2])//RHS190116
				   && ((-(*pFK_STROKE_MM_RH) - tempFk2PosiTolerance) <= POS_STATE[FORK2]))//RHS190116
			{
				Fk2EncPos = 0x070;      // 우 H정위치
			}
			else if (((*pFK_STROKE_MM_H - tempFk2PosiTolerance) >= POS_STATE[FORK2])
				  && ((0 + tempFk2PosiTolerance) <= POS_STATE[FORK2]))
			{
				Fk2EncPos = 0x002;      // 좌
			}
			else if (((*pFK_STROKE_MM_M - tempFk2PosiTolerance) >= POS_STATE[FORK2])
				  && ((*pFK_STROKE_MM_H + tempFk2PosiTolerance) <= POS_STATE[FORK2]))
			{
				Fk2EncPos = 0x004;      // 좌
			}	
			else if (((*pFK_STROKE_MM_F - tempFk2PosiTolerance) >= POS_STATE[FORK2])
				  && ((*pFK_STROKE_MM_M + tempFk2PosiTolerance) <= POS_STATE[FORK2]))
			{
				Fk2EncPos = 0x006;      // 좌
			}	

			else if  (((0 - tempFk2PosiTolerance) >= POS_STATE[FORK2])
				   && ((-(*pFK_STROKE_MM_RH) + tempFk2PosiTolerance) <= POS_STATE[FORK2]))//RHS190116
			{
				Fk2EncPos = 0x020;      // 우
			}  
			else if  (((-(*pFK_STROKE_MM_RH) - tempFk2PosiTolerance) >= POS_STATE[FORK2])
				   && ((-(*pFK_STROKE_MM_RM) + tempFk2PosiTolerance) <= POS_STATE[FORK2]))//RHS190116
			{
				Fk2EncPos = 0x040;      // 우
			}  
			else if  (((-(*pFK_STROKE_MM_RM) - tempFk2PosiTolerance) >= POS_STATE[FORK2])
				   && ((-(*pFK_STROKE_MM_RF) + tempFk2PosiTolerance) <= POS_STATE[FORK2]))//RHS190116
			{
				Fk2EncPos = 0x060;      // 우
			}  
			else if ((*pFK_STROKE_MM_F + tempFk2PosiTolerance) < POS_STATE[FORK2])// 좌 끝
			{
				Fk2EncPos = 0x200;
			}
			else if ((-(*pFK_STROKE_MM_RF) - tempFk2PosiTolerance) > POS_STATE[FORK2])//우 끝 //RHS190116
			{
				Fk2EncPos = 0x400;
			}
			else
			{
				Fk2EncPos = 0; 
			}
    }
    
}  
void ForkProc_Mdx (void)                // ksh 엔코더 타입 SEW 포크 메인로직
{    
	if((*pflg_FkType == 0) || (*pflg_FkType == 4) ||(*pflg_FkType == 1))	//Single or Twin Single or 3pos Single
	{	
		UpdateFkStopPos();	
	}
	else		//DD
	{
		UpdateDDFkStopPos();
	}
	UpdateFKSenPos();//RHS190527
	
    switch (FK_STATE)
    {
		// 0 : FK 대기상태
		case    FK_IDLE :
			switch (SC_STATE)
			{
				case	MANUAL :
				case	SETUP_MODE :
                case    PRE_ONLINE :
					_INV_FORK1_INHB_ = 0;
					_INV_FORK2_INHB_ = 0;	
					break;
				
				case	ONLINE :
					if (ST_FCLR12)
					{
						_INV_FORK1_INHB_ = 0;
						_INV_FORK2_INHB_ = 0;		
					}
					break;
					
				case	FAULT :
					if (_INV_FORK1_MTTN_ == 0)
						_INV_FORK1_STOP_ = 0;
					if (_INV_FORK2_MTTN_ == 0)
						_INV_FORK2_STOP_ = 0;
					break;
					
				default :
//					_INV_FORK1_INHB_ = 1;
//					_INV_FORK2_INHB_ = 1;
                    _INV_FORK1_INHB_ = 0;
                    _INV_FORK2_INHB_ = 0;
                
					break;					
			}
			FkAutoStep = 0;
			FkManuStep = 0;
			FkHomeStep = 0;
			Fk1Step = 0;
			Fk2Step = 0;
            ST_MCFB = 0;
            ST_MCFB2 = 0;
			
            if (!_INV_FORK1_MTTN_ && !NewManCmd.part.MOVEKEY)
            {	
                _INV_FORK1_START_ = 0;
                _INV_FORK1_STOP_ = 0;                    
            }
			if (!_INV_FORK2_MTTN_ && !NewManCmd.part.MOVEKEY)
            {	
                _INV_FORK2_START_ = 0;
                _INV_FORK2_STOP_ = 0;                    
            }
/*                
                if (!_INV_FORK1_MTTN_ && ((POS_STATE[FORK] - *pPosiTolerance[TRAV1]  <= POS_CONTROL[TRAV1]) && (POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]  >= POS_CONTROL[TRAV1])))
                {
                    _INV_TRAV1_START_ = 0;
                    _INV_TRAV1_STOP_ = 0;
                    InvConStopStart[TRAV1] = 0;
                }
            */
			break;
		
		// 1 : FK 원점확인
		case    FK_HOME :                            
			Fork_Home_Proc_Mdx();
			if (TsData.TsFuncKey.bit.RESET || RHS2.bit.RESET || RDC.bit.RESET || FltRstStep)        // FK_HOME 스텝 중 Fault 시 리셋 버튼 클릭
			{
				MDX61B.CONTROL1[FORK1].bit.STOP = 0;
				MDX61B.CONTROL1[FORK2].bit.STOP = 0;
				_INV_FORK1_JOGP_ = 0;
				_INV_FORK1_JOGN_ = 0;
				_INV_FORK2_JOGP_ = 0;
				_INV_FORK2_JOGN_ = 0;

				flgFIN_FkHome |= 1;         // Quet? FIN Fork 2 는 안하는지
				Fk1Step = 0x00;	Fk2Step = 0x00;	FkHomeStep = 0;	FK_STATE = FK_IDLE;
            }
			break;
		
		// 2 : FK 수동
		case    FK_MANUAL :
            if(HpChkFk)
				Fork_eManual_Mdx(ForkSel, Fork1Dir);
			else
				Fork_Manual_Jog_Mdx(ForkSel, Fork1Dir);
			break;
		
		// 3 : FK 자동
		case    FK_AUTO :       
			Fork_eAuto_Mdx(ForkSel, Fork1Dir, ForkSpd);
			break;
	}
}
void MdxFkProc(void)
{    
    switch (FK_STATE)
    {
        // 0 : FK 대기상태
        case    FK_IDLE :
            if ((ST_FCL1 && ST_FCR1) && (!(Fk1EncPos & 1)))
            {
                MCU_DO.bit.MY15 = 1;
            }
            else
            {
                MCU_DO.bit.MY15 = 0;
            }
            FkManCmdStop = 0;
			if(!MdxFkControl[TRAV1].bit.FK_STOP && !_INV_FORK1_MTTN_)	_INV_FORK1_STOP_ = 0;		
			//ST_MCFB = 0;
			FkStep = 0;
		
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
                    if (((McRdy[TRAV1] == 2) || !(ForkSel & FK1)) && ((_INV_LIFT_MTSEL_ == 0x22) || !(ForkSel & FK2)))
                    {        
                        if (!(flgFIN_FkHome & 0x1))    flgFIN_FkHome |= Fork_Home_Mdx(FK1);   // 원점 확인 완료 확인
                        if (!(flgFIN_FkHome & 0x2))    flgFIN_FkHome |= Fork_Home_Mdx(FK2);
                        
                        if (flgFIN_FkHome == 3)
                        {
                            FkHomeStep = 3;
                        }
                        
                        Fork_Drive_Mdx();
                    }
                    break;
                
                case 3 :
                    FK_STATE = FK_IDLE;
                    HpChkFk = 1;
                    FkHomeStep = 0;
                    MCU_DO.bit.MY15 = 0;        //RHS181025
                    break;
            }
            
            break;
        
        // 2 : FK 수동
        case    FK_MANUAL :
            //if (((McRdy[TRAV1] == 2) || !(ForkSel & FK1)) && ((_INV_LIFT_MTSEL_ == 0x22) || !(ForkSel & FK2)))
			{        
                Fork_Manual_Mdx(ForkSel, Fork1Dir);
                Fork_Drive_Mdx();
            }  
            /*else        //RHS181025
            {
                MCU_DO.bit.MY15 = 0;
            } */           
            break;
        
        // 3 : FK 자동
        case    FK_AUTO :       
            //if (((McRdy[TRAV1] == 2) || !(ForkSel & FK1)) && ((_INV_LIFT_MTSEL_ == 0x22) || !(ForkSel & FK2)))
            {
                Fork_Auto_Mdx(ForkSel, Fork1Dir, Fork2Dir, ForkSpd);
                Fork_Drive_Mdx();
            }
            /*else        //RHS181025
            {
                MCU_DO.bit.MY15 = 0;
            }*/
            break;
    }
}


void UpdateMCTM (void)
{
    static int32_t oldT1PSF = 0xFF;
    
    if (ST_T1OSO)   // Output Stage ON
    {
        if (((ST_MCFM == 1) && ((_INV_TRAV1_MTSEL_ & 0x0F) == 1))
         || ((ST_MCTM == 1) && ((_INV_TRAV1_MTSEL_ & 0x0F) == 2)))
        {
            return;
        }
    }
    
    if (oldT1PSF != ST_T1PSF)
        cntT1PSF = 0;
    oldT1PSF = ST_T1PSF;
    
    switch (_INV_TRAV1_MTSEL_ & 0x0F)
    {
        case    1 :     // Main Motor (TRAV)
           // MCU_DO.bit.T1PSC = 0;
//RHS180920            //if (cntMCTMCHGT-- < _CNT_MCCHGT_) 
            if (cntMCTMCHGT-- < *pMcChgCnt)
            {
                ST_MCFM = 0;
                McRdy[TRAV1] &= ~2;
            }
            if (cntMCTMCHGT <= 0)
            {
                ST_MCTM = 1;
//                MCU_DO.bit.T2EN = 1;
                MCU_DO.bit.T1PSC = 0;//RHS180920
                cntMCTMCHGT = 0;
                if (ST_MCTMF)
                {
//RHS180920                    if (++cntMCTMRDYT > _CNT_MCRDYT_)
                    if (++cntMCTMRDYT > *pMcRdyCnt)
                    {
                        cntMCTMRDYT = *pMcRdyCnt;   //RHS180920
                        if (ST_T1PSF == 0)
                        {
                            if (++cntT1PSF > *InvPsfRdyCnt)     //RHS180920
                            {
                                cntT1PSF = *InvPsfRdyCnt;       //RHS180920
                                McRdy[TRAV1] = 1;
                            }
                        }
                    }
                }
                if (!ST_MCTMF || ST_MCFMF)
                {   
                    if (cntMCTMFLTT++ > *pMcFltCnt)     //RHS180920
                    {
                        FaultRaise (18, 1);     // FLT18-1
                        cntMCTMFLTT = *pMcFltCnt;
                    }
                }
                else
                    cntMCTMFLTT = 0;
            }
            break;
        
        case    2 :     // Sub Motor (FK1)
            //MCU_DO.bit.T1PSC = 1;
            if (cntMCTMCHGT++ > 0)
            {
                ST_MCTM = 0;
                McRdy[TRAV1] &= ~1;
            }
            if (cntMCTMCHGT >= _CNT_MCCHGT_)
            {
                ST_MCFM = 1;
//                MCU_DO.bit.T2EN = 0;
                MCU_DO.bit.T1PSC = 1;//RHS180920
                cntMCTMCHGT = _CNT_MCCHGT_;
                if (ST_MCFMF)
                {
                    if (--cntMCTMRDYT < 0)
                    {
                        cntMCTMRDYT = 0;
                        if (ST_T1PSF == 1)
                        {
                            if (++cntT1PSF > 10)
                            {
                                cntT1PSF = 10;
                                McRdy[TRAV1] = 2;
                            }                         
                        }
                    }
                }
                if (!ST_MCFMF || ST_MCTMF)
                {
                    if (cntMCTMFLTT++ > (_CNT_MCFLTT_))
                    {
                        FaultRaise (18, 3);     // FLT18-3
                        cntMCTMFLTT = _CNT_MCFLTT_;
                    }
                }
                else
                    cntMCTMFLTT = 0;
            }        
            break;
        
        case    0 :
        default :
            ST_MCTM = 0;
            ST_MCFM = 0;
            cntMCTMCHGT = _CNT_MCCHGT_ >> 1;
    }
    //RHS180920
//    MC_Status = ST_MCFM | (ST_MCTM << 1) | ( << 2) | (ST_T1PSF <<  3) | (ST_T1PSF << 4) | (McRdy[TRAV1] << 5)  | (ST_MCTMF << 6) | (ST_MCFMF << 7);       
    MC_Status = ST_MCFM | (ST_MCTM << 1) | (ST_MCFMF << 2) | (ST_MCTMF <<  3) | (ST_T1PSF << 4) | (McRdy[TRAV1] << 5)  | (MCU_DO.bit.T1PSC << 6) ;       
}


void UpdateMCLM (void)
{
    static int32_t oldLPSF = 0xFF;
    
    if (ST_LOSO)   // Output Stage ON
    {
        if (((ST_MCFM2 == 1) && ((_INV_LIFT_MTSEL_ & 0x0F) == 1))
         || ((ST_MCLM == 1) && ((_INV_LIFT_MTSEL_ & 0x0F) == 2)))
        {
            return;
        }
    }
    
    if (oldLPSF != ST_LPSF)
        cntLPSF = 0;
    oldLPSF = ST_LPSF;
            
    switch (_INV_LIFT_MTSEL_ & 0x0F)
    {
        case    1 :     // Main Motor (LIFT)
//            MCU_DO.bit.LPSC = 0;
            if (cntMCLMCHGT-- < _CNT_MCCHGT_)
            {
                ST_MCFM2 = 0;
                McRdy[LIFT] &= ~2;
            }
            if (cntMCLMCHGT <= 0)
            {
                ST_MCLM = 1;
                cntMCLMCHGT = 0;
                if (ST_MCLMF)
                {
                    if (++cntMCLMRDYT > _CNT_MCRDYT_)
                    {
                        cntMCLMRDYT = _CNT_MCRDYT_;
                        if (ST_LPSF == 0)
                        {
                            if (++cntLPSF > 10)
                            {
                                cntLPSF = 10;
                                McRdy[LIFT] = 1;
                            }
                        }
                    }
                }
                if (!ST_MCLMF || ST_MCFM2F)
                {
                    if (cntMCLMFLTT++ > _CNT_MCFLTT_)
                    {
                        FaultRaise (17, 1);     // FLT17-1
                        cntMCLMFLTT = _CNT_MCFLTT_;
                    }
                }
                else
                    cntMCLMFLTT = 0;
            }
            break;
        
        case    2 :     // Sub Motor (FK2)
//            MCU_DO.bit.LPSC = 1;
            if (cntMCLMCHGT++ > 0)
            {
                ST_MCLM = 0;
                McRdy[LIFT] &= ~1;
            }
            if (cntMCLMCHGT >= _CNT_MCCHGT_)
            {
                ST_MCFM2 = 1;
                cntMCLMCHGT = _CNT_MCCHGT_;
                if (ST_MCFM2F)
                {
                    if (--cntMCLMRDYT < 0)
                    {
                        cntMCLMRDYT = 0;
                        if (ST_LPSF == 1)
                        {
                            if (++cntLPSF > 10)
                            {
                                cntLPSF = 10;
                                McRdy[LIFT] = 2;
                            }                         
                        }
                    }
                }
                if (!ST_MCFM2F || ST_MCLMF)
                {
                    if (cntMCLMFLTT++ > (_CNT_MCFLTT_))
                    {
                        FaultRaise (17, 3);     // FLT17-3
                        cntMCLMFLTT = _CNT_MCFLTT_;
                    }
                }
                else
                    cntMCLMFLTT = 0;
            }        
            break;
        
        case    0 :
        default :
            ST_MCLM = 0;
            ST_MCFM2 = 0;
            cntMCLMCHGT = _CNT_MCCHGT_ >> 1;
    }
}


void UpdateMC (void)
{
    UpdateMCTM();
    if (*pflg_FkType & 0x1)    // TWIN FORK
    {
        UpdateMCLM();
    }
}


void Fork_Drive_Mdx (void)
{
    
    static uint32_t FkSpdStopSen;
    static int32_t  cntFkStrk;
    static int32_t  cntFkDec;
    static int32_t  cntFkStop;
    static int32_t  cntDly;     //hsh180703
    static uint32_t  FkStartPos;     //hsh180704
    int32_t FkPosFlt;
    
   
    if (FK_STATE == FK_IDLE)
    {
        MdxFkControl[TRAV1].bit.FK_STOP = 0;
		MdxFkControl[TRAV1].bit.FK_DIR = 0;
		if(!_INV_FORK1_MTTN_)	ST_MCFB = 0;
		if(!_INV_FORK2_MTTN_)	ST_MCFB2 = 0;

		FKMon1++;
    }
    else
    {
        if (MdxFkControl[TRAV1].bit.FK_STOP && MdxFkControl[TRAV1].bit.FK_RPD_STOP)
        {
			
            switch (FkStep)
            {
                case    0 :				
					if (FK_STATE != FK_AUTO)
						FkSpdStopSen = ChkFkSpdDirDD (FK1);
					else
						FkSpdStopSen = ChkFkSpdDirDDAuto (FK1);
                    Temp2_FkSpdStopSen =  FkSpdStopSen;
                    if ((FkSpdStopSen & 0xFFFF) == 0xFFFF)
                    {
                        FaultRaise (0, 0);
                        FkStep = 0;
                        break;
                    }
                    ST_T1FSPC = MdxFkControl[TRAV1].bit.FK_DIR - 1;
                    switch ((FkSpdStopSen >> 8) & 0xF)
                    {
                        case    SS_FK_AT_H :    // 고속
                            MCU_DO.bit.T1FSPD1 = 1;
                            MCU_DO.bit.T1FSPD2 = 1;
							SpdData[FORK1] = SpdSet[FORK1][SS_AT_H];
                            switch ((FkSpdStopSen >> 16) & 0xF)     // Stroke
                            {
                                case    0 :     // F MODE
                                    cntFkStrk = *pFK_STROKE_AT_H_F;
                                    if(!ST_FCLR12)
                                    {
                                        if(MdxFkControl[TRAV1].bit.FK_DIR == 1)
                                            _cntfkStop_ = &MENU_30X_List[ITEM_336].Value;        
                                        else if(MdxFkControl[TRAV1].bit.FK_DIR == 2)
                                            _cntfkStop_ = &MENU_30X_List[ITEM_335].Value;
                                        else
                                            _cntfkStop_ = &Fk_Stop_cnt;        //5
                                    }   
                                    else			// Center 출발
									{
										//if((_INV_TRAV1_MTSEL_ == 4) || (!*pflg_FkType))			//FULL
										{
											if(MdxFkControl[TRAV1].bit.FK_DIR == 1)						//왼쪽
												_cntfkStop_ = &MENU_30X_List[ITEM_314].Value;       
											else if(MdxFkControl[TRAV1].bit.FK_DIR == 2)				//오른쪽
												_cntfkStop_ = &MENU_30X_List[ITEM_317].Value;											
											else
												_cntfkStop_ = &Fk_Stop_cnt;        //5
										}
									}										
									
                                    break;
                                case    1 :     // H MODE
                                    cntFkStrk = *pFK_STROKE_AT_H_H;
                                    if(!ST_FCLR12)
                                    {
                                        if(MdxFkControl[TRAV1].bit.FK_DIR == 1)
                                            _cntfkStop_ = &MENU_30X_List[ITEM_336].Value;        
                                        else if(MdxFkControl[TRAV1].bit.FK_DIR == 2)
                                            _cntfkStop_ = &MENU_30X_List[ITEM_335].Value;
                                        else
                                            _cntfkStop_ = &Fk_Stop_cnt;        //5
                                    }
                                    else
									{
										//if((_INV_TRAV1_MTSEL_ == 2)  || (!*pflg_FkType))//HALF
										{
											if(MdxFkControl[TRAV1].bit.FK_DIR == 1)						//왼쪽
												_cntfkStop_ = &MENU_30X_List[ITEM_316].Value;       
											else if(MdxFkControl[TRAV1].bit.FK_DIR == 2)				//오른쪽
												_cntfkStop_ = &MENU_30X_List[ITEM_319].Value;
											else
												_cntfkStop_ = &Fk_Stop_cnt;        //5
										}
									}
                                    
                                    break;
                                case    2 :     // M MODE
                                    cntFkStrk = *pFK_STROKE_AT_H_M;
                                    if(!ST_FCLR12)
                                    {
                                        if(MdxFkControl[TRAV1].bit.FK_DIR == 1)
                                            _cntfkStop_ = &MENU_30X_List[ITEM_336].Value;        
                                        else if(MdxFkControl[TRAV1].bit.FK_DIR == 2)
                                            _cntfkStop_ = &MENU_30X_List[ITEM_335].Value;
                                        else
                                            _cntfkStop_ = &Fk_Stop_cnt;        //5
                                    }
                                    else
									{
										if(MdxFkControl[TRAV1].bit.FK_DIR == 1)						//왼쪽
											_cntfkStop_ = &MENU_30X_List[ITEM_315].Value;       
										else if(MdxFkControl[TRAV1].bit.FK_DIR == 2)				//오른쪽
											_cntfkStop_ = &MENU_30X_List[ITEM_318].Value;
										else
											_cntfkStop_ = &Fk_Stop_cnt;        //5
									}										
                                
                                    break;
                            }
                            break;
                        case    SS_FK_AT_M :    // 중속
                        case    SS_FK_MA :  // 중속
                            MCU_DO.bit.T1FSPD1 = 0;
                            MCU_DO.bit.T1FSPD2 = 1;	
							SpdData[FORK1] = SpdSet[FORK1][SS_AT_M];
                            switch ((FkSpdStopSen >> 16) & 0xF)
                            {
                                case    0 :     // F MODE
                                    cntFkStrk = *pFK_STROKE_AT_M_F;
                                    if(!ST_FCLR12)
                                    {
										if(MdxFkControl[TRAV1].bit.FK_DIR == 1)
											_cntfkStop_ = &MENU_30X_List[ITEM_336].Value;        
										else if(MdxFkControl[TRAV1].bit.FK_DIR == 2)
											_cntfkStop_ = &MENU_30X_List[ITEM_335].Value;
										else
											_cntfkStop_ = &Fk_Stop_cnt;        //5
									}
									else			// Center 출발
									{
									//	if((_INV_TRAV1_MTSEL_ == 4)  || (!*pflg_FkType))//FULL
										{
											if(MdxFkControl[TRAV1].bit.FK_DIR == 1)						//왼쪽
												_cntfkStop_ = &MENU_30X_List[ITEM_314].Value;       
											else if(MdxFkControl[TRAV1].bit.FK_DIR == 2)				//오른쪽
												_cntfkStop_ = &MENU_30X_List[ITEM_317].Value;											
											else
												_cntfkStop_ = &Fk_Stop_cnt;        //5
										}
									}		
                                    break;
                                case    1 :     // H MODE
                                    cntFkStrk = *pFK_STROKE_AT_M_H;
                                    if(!ST_FCLR12)
                                    {
										if(MdxFkControl[TRAV1].bit.FK_DIR == 1)
											_cntfkStop_ = &MENU_30X_List[ITEM_336].Value;        
										else if(MdxFkControl[TRAV1].bit.FK_DIR == 2)
											_cntfkStop_ = &MENU_30X_List[ITEM_335].Value;
										else
											_cntfkStop_ = &Fk_Stop_cnt;        //5
									}
                                    else
									{
									//	if((_INV_TRAV1_MTSEL_ == 2) || (!*pflg_FkType)) //HALF
										{
											if(MdxFkControl[TRAV1].bit.FK_DIR == 1)						//왼쪽
												_cntfkStop_ = &MENU_30X_List[ITEM_316].Value;       
											else if(MdxFkControl[TRAV1].bit.FK_DIR == 2)				//오른쪽
												_cntfkStop_ = &MENU_30X_List[ITEM_319].Value;
											else
												_cntfkStop_ = &Fk_Stop_cnt;        //5
										}
									}

									break;
                                case    2 :     // M MODE
                                    cntFkStrk = *pFK_STROKE_AT_M_M;
									if(!ST_FCLR12)
                                    {
										if(MdxFkControl[TRAV1].bit.FK_DIR == 1)
											_cntfkStop_ = &MENU_30X_List[ITEM_336].Value;        
										else if(MdxFkControl[TRAV1].bit.FK_DIR == 2)
											_cntfkStop_ = &MENU_30X_List[ITEM_335].Value;
										else
											_cntfkStop_ = &Fk_Stop_cnt;        //5
									}
                                    else
									{
										if(MdxFkControl[TRAV1].bit.FK_DIR == 1)						//왼쪽
											_cntfkStop_ = &MENU_30X_List[ITEM_315].Value;       
										else if(MdxFkControl[TRAV1].bit.FK_DIR == 2)				//오른쪽
											_cntfkStop_ = &MENU_30X_List[ITEM_318].Value;
										else
											_cntfkStop_ = &Fk_Stop_cnt;        //5
									}			
                                    
									break;
                            }
                            break;
                        default :   // Creep
							SpdData[FORK1] = SpdSet[FORK1][SS_AT_M];
							SpdData[FORK1].SPEED = SpdSet[FORK1][SS_FCD].SPEED;
                            MCU_DO.bit.T1FSPD1 = 1;
                            MCU_DO.bit.T1FSPD2 = 0;
                            cntFkStrk = 0;
													
							if(ST_FOKR1 && MdxFkControl[TRAV1].bit.FK_DIR == 1)
								_cntfkStop_ = &MENU_30X_List[ITEM_336].Value;        
							else if(ST_FOKL1 && MdxFkControl[TRAV1].bit.FK_DIR == 2)
								_cntfkStop_ = &MENU_30X_List[ITEM_335].Value;
							else{
								_cntfkStop_ = &Fk_Stop_cnt;        //5
							}	
                            break;
                    }
					if(MdxFkControl[TRAV1].bit.FK_DIR == 1)				{_INV_FORK1_JOGP_ = 1;	_INV_FORK1_JOGN_ = 0;}
					else if(MdxFkControl[TRAV1].bit.FK_DIR == 2)		{_INV_FORK1_JOGP_ = 0;	_INV_FORK1_JOGN_ = 1;}

					
					_INV_FORK1_MODESEL_ = FORK1_JOG_MODE;
                    ST_MCFB = 1;
                    cntDly = 0;     //hsh180703
                    FkStep = 1;
                    break;
                    
                case    1 :
                    /*if(*pFkBkDelay == 0)    *pFkBkDelay = 10;*/
                    // 포크 구동 시작
                    //if ((McRdy[TRAV1] == 2) && (cntDly++ > 0/**pFkBkDelay*/))     //hsh180703
                    {
                        _INV_FORK1_RPDSTOP_ = 1;
                        _INV_FORK1_STOP_ = 1;
                        cntFkDec = 0;
                        cntFkStop = 0;
                        cntDly = 0;         //hsh180703
                        
                        FkStep = 2;
                    }
                    // 시간초과 에러 추가
                    break;
                    
                case    2 :
                    // 포크 구동중, 감속 시작
                    if (cntFkDec++ >= cntFkStrk)
                    {
                        MCU_DO.bit.T1FSPD1 = 1;     // Creep
                        MCU_DO.bit.T1FSPD2 = 0;
						SpdData[FORK1].SPEED = SpdSet[FORK1][SS_FCD].SPEED;
                        cntFkDec = cntFkStrk;
                    }

                    if (cntFkDec >= cntFkStrk)
                    {
                        if  ((((ST18.part.X00_X15 >> 8) & 0xF) | ((ST20.part.X16_X31 & 0xF) << 4))
                            & (FkSpdStopSen & 0xFF))
                        {
							if (cntFkStop++ >= *_cntfkStop_)
                            {
                                //_INV_FORK1_STOP_ = 0;
								{_INV_FORK1_JOGP_ = 0;	_INV_FORK1_JOGN_ = 0;}
								if(!_INV_FORK1_MTTN_)   FkStep = 3;
                                cntFkStop = 0;
                            }
                        }
                        else
                        {
                            cntFkStop = 0;
                        }
                    }/*
                    if ((*pFK_ENC_CTRL == 1) && (!flg_ForcedMode))     //hsh180704
                    {
                        FkPosFlt = ChkFkPosFlt (FkStartPos, FkSpdStopSen, MdxFkControl[TRAV1].bit.FK_DIR);
                        if (FkPosFlt)
                            FaultRaise (78, FkPosFlt);     //FLT78-1
                    }*/
                    break;
                    
                case    3 :
                    // 정지 확인, 센서 확인
                    MdxFkControl[TRAV1].bit.FK_STOP = 0;
                    //ST_MCFB = 0;
					FKMon2++;
                    FkStep = 0;
                    break;
            }
        }
        else
        {
            MDX61B.CONTROL1[FORK1].bit.RPD_STOP = MdxFkControl[TRAV1].bit.FK_RPD_STOP;
            MDX61B.CONTROL1[FORK1].bit.STOP = MdxFkControl[TRAV1].bit.FK_STOP;
			//if(MDX61B.CONTROL1[FORK1].bit.STOP)				ST_MCFB = MDX61B.CONTROL1[FORK1].bit.STOP;
			if (!_INV_FORK1_MTTN_)
            {
                ST_MCFB = 0;        
                FkStep = 0;
				FKMon3++;
            }
        }
    }
    //Global_cntFkStrk = cntFkStrk;
	if(FKMon1 > 0xF)	FKMon1 = 0;
	if(FKMon2 > 0xF)	FKMon2 = 0;
	if(FKMon3 > 0xF)	FKMon3 = 0;
}


/*
uint32_t    ChkFkSpdDir (uint32_t   FKNUM)
{
    uint32_t    FkStopSensor;
    uint32_t    FkSpd = 0;
    uint32_t    InvSel;
    
    if (FKNUM == FK1)
        InvSel = TRAV1;
    else
        InvSel = LIFT;
   
    switch (MdxFkControl[InvSel].bit.FK_DIR)
    {
        case    1 :     // 포크 좌
            switch ((ST18.part.X00_X15 >> 8) & 0xF)
            {  
                case    0x0 :   // 0000
                    FkStopSensor = 0x9;         // 1001 FCR, FEL  
                    break;
                
                case    0x4 :   // 0100 FCL
                    FkStopSensor = 0x9;         // 0001 FCR, FEL
                    break;
                
                case    0x8 :   // 1000 FCR
                    FkStopSensor = 0x1;         // 0001 FEL
                    break;
                
                case    0x1 :   // 0001 FEL
                    FkSpd = 0xFF;
                    FkStopSensor = 0xFF;
                    break;
                
                case    0x2 :   // 0010 FER
                    if ((MdxFkControl[InvSel].bit.FK_SPD != SS_FK_FCD) && (MdxFkControl[InvSel].bit.FK_SPD != SS_FK_HOME))
                    {
                        FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                    }
                    FkStopSensor = 0x8;         // 1000 FCR
                    break;
                
                case    0xC :   // 1100 FCL, FCR
                    if ((MdxFkControl[InvSel].bit.FK_SPD != SS_FK_FCD) && (MdxFkControl[InvSel].bit.FK_SPD != SS_FK_HOME))
                    {
                        FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                    }
                    FkStopSensor = 0x1;         // 0001 FEL
                    break;
                
                default :
                    FkSpd = 0xFF;
                    FkStopSensor = 0xFF;
                    break;
            }
            break;
            
        case    2 :     // 포크 우
            switch ((ST18.part.X00_X15 >> 8) & 0xF)
            {  
                case    0x0 :   // 0000
                    FkStopSensor = 0x6;         // 0110 FCL, FER
                    break;
                
                case    0x4 :   // 0100 FCL
                    FkStopSensor = 0x2;         // 0010 FER
                    break;
                
                case    0x8 :   // 1000 FCR
                    FkStopSensor = 0x6;         // 0110 FCL, FER
                    break;
                
                case    0x1 :   // 0001 FEL     // 0100 FCL
                    if ((MdxFkControl[InvSel].bit.FK_SPD != SS_FK_FCD) && (MdxFkControl[InvSel].bit.FK_SPD != SS_FK_HOME))
                    {
                        FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                    }
                    FkStopSensor = 0x4;
                    break;
                
                case    0x2 :   // 0010 FER
                    FkSpd = 0xFF;
                    FkStopSensor = 0xFF;
                    break;
                
                case    0xC :   // 1100 FCL, FCR
                    if ((MdxFkControl[InvSel].bit.FK_SPD != SS_FK_FCD) && (MdxFkControl[InvSel].bit.FK_SPD != SS_FK_HOME))
                    {
                        FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                    }
                    FkStopSensor = 0x2;         // 0010 FER
                    break;
                
                default :
                    FkSpd = 0xFF;
                    FkStopSensor = 0xFF;
                    break;
            }            
            break;
        }
        
    return (FkSpd << 8) | FkStopSensor;
}
*/

uint32_t    ChkFkSpdDirDD (uint32_t   FKNUM)
{
    uint32_t    FkStopSensor;
    uint32_t    FkSpd = 0;
    uint32_t    InvSel;
    uint32_t    FkSenState;
    uint32_t    FkStrk = 0;     // 0 : FULL, 1 : HALF, 2 : MIDDLE
    
    if (FKNUM == FK1)
    {
        InvSel = TRAV1;
        FkSenState = ((ST18.part.X00_X15 >> 8) & 0xF) | ((ST20.part.X16_X31 & 0xF) << 4);
    }
    else
    {
        InvSel = LIFT;
        FkSenState = ((ST20.part.X00_X15 >> 8) & 0xF) | (((ST20.part.X16_X31 >> 8) & 0xF) << 4);
    }
       
    switch (MdxFkControl[InvSel].bit.FK_DIR)
    {
        case    1 :     // 포크 좌
            switch (FkSenState)
            {  
                case    0x00 :   // 000000
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {
                        case    0 :     // F MODE
                            FkStopSensor = 0x0B;        	// 0000 1011 FCR, FEL, FER
                            break;
                        case    1 :     // H MODE
                            FkStopSensor = 0x3B;        	// 0011 1011 FCR, FEL, FER, FHL, FHR
                            break;
                        case    2 :     // M MODE
                            FkStopSensor = 0xCB;        	// 1100 1011 FCR, FEL, FER, FML, FMR
                            break;
                    }
                    break;
                
                case    0x04 :   // 000100 FCL
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {
                        case    0 :     // F MODE
                            FkStopSensor = 0x09;                // 00001001 FCR, FEL
                            break;
                        case    1 :     // H MODE
                            FkStopSensor = 0x19;                // 00011001 FCR, FEL, FHL
                            break;
                        case    2 :     // M MODE
                            FkStopSensor = 0x49;                // 01001001 FCR, FEL, FML
                            break;
                    }                
                    break;
                
                case    0x08 :   // 001000 FCR
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {
                        case    0 :     // F MODE
                            FkStopSensor = 0x01;                // 00000001 FEL
                            break;
                        case    1 :     // H MODE
                            FkStopSensor = 0x11;                // 00010001 FEL, FHL
                            break;
                        case    2 :     // M MODE
                            FkStopSensor = 0x41;                // 01010001 FEL, FML
                            break;
                    }                 
                    break;
                
                case    0x01 :   // 000001 FEL
                    FkSpd = 0xFF;
                    FkStopSensor = 0xFF;
                    break;
                
                case    0x02 :   // 000010 FER
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {
                        case    0 :     // F MODE
                            if ((MdxFkControl[InvSel].bit.FK_SPD != SS_FK_FCD) && (MdxFkControl[InvSel].bit.FK_SPD != SS_FK_HOME))
                            {
                                FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                                FkStopSensor = 0x59;         // 01011001 FCR, FEL, FHL, FML
                                FkStrk = 0;
                            }
                            else
                            {
                                FkStopSensor = 0xA8;        // 10101000 FCR, FHR, FMR
                            }
                            break;
                        case    1 :     // H MODE
                            FkStopSensor = 0x28;         // 00101000 FCR, FHR
                            break;
                        case    2 :     // M MODE
                            FkStopSensor = 0x88;         // 10001000 FCR, FMR
                            break;
                    }                                     
                    break;
                
                case    0x0C :   // 001100 FCL, FCR
                    if ((MdxFkControl[InvSel].bit.FK_SPD != SS_FK_FCD) && (MdxFkControl[InvSel].bit.FK_SPD != SS_FK_HOME))
                    {
                        FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                        
                        switch (MdxFkControl[InvSel].bit.FK_MODE)
                        {
                            case    0 :     // F MODE
                                FkStopSensor = 0x01;        // 00000001 FEL
                                FkStrk = 0;
                                break;
                            case    1 :     // H MODE
                                FkStopSensor = 0x51;        // 00010000 FHL, FML, FEL
                                FkStrk = 1;
                                break;
                            case    2 :     // M MODE
                                FkStopSensor = 0x41;        // 01000000 FML, FEL
                                FkStrk = 2;
                                break;
                        }
                    }
                    else
                    {
                        FkStopSensor = 0x51;                // 00010000 FHL, FML, FEL
                    }
                    break;
                    
                case    0x10 :  // 010000 FHL
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {
                        case    0 :     // F MODE
                            FkStopSensor = 0x01;            // 00000001 FEL
                            break;
                        case    2 :     // M MODE
                            FkStopSensor = 0x41;            // 01000000 FML, FEL
                            break;
                        default :
                            FkSpd = 0xFF;
                            FkStopSensor = 0xFF;
                            break;
                    }
                    break;
                
                case    0x20 :  // 100000 FHR
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {
                        case    0 :     // F MODE
                            FkStopSensor = 0x59;        // 01011001 FCR, FEL, FHL, FML
                            break;
                        case    1 :     // H MODE
                            if ((MdxFkControl[InvSel].bit.FK_SPD != SS_FK_FCD) && (MdxFkControl[InvSel].bit.FK_SPD != SS_FK_HOME))
                            {
                                FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                            }
                            FkStopSensor = 0x59;        // 01011001 FCR, FEL, FHL, FML
                            FkStrk = 1;
                            break;
                        case    2 :     // M MODE
                            FkStopSensor = 0x59;        // 01011001 FCR, FEL, FHL, FML
                            break;
                    }                    
                    break;
                    
                case    0x40 :  // FML
    
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {
                        case    0 :     // F MODE
                            FkStopSensor = 0x01;            // 00000001 FEL
                            break;
                        default :
                            FkSpd = 0xFF;
                            FkStopSensor = 0xFF;
                            break;
                    }                    
                    break;
                
                case    0x80 :  // FMR 
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {
                        case    0 :     // F MODE
                            FkStopSensor = 0x79;        // 0111 1001 FCR, FEL, FHL, FHR, FML
                            break;
                        case    1 :     // H MODE
                            FkStopSensor = 0x79;        // 0111 1001 FCR, FEL, FHL, FHR, FML
                            break;
                        case    2 :     // M MODE
                            if ((MdxFkControl[InvSel].bit.FK_SPD != SS_FK_FCD) && (MdxFkControl[InvSel].bit.FK_SPD != SS_FK_HOME))
                            {
                                FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                            }
                            FkStopSensor = 0x59;         // 0101 1001 FCR, FEL, FML, FHL   
                            FkStrk = 2;
                            break;
                    }
                    break;
                    
                default :
                    FkSpd = 0xFF;
                    FkStopSensor = 0xFF;
                    break;
            }
            break;
            
        case    2 :     // 포크 우
            switch (FkSenState)
            {  
                case    0x00 :   // 000000
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {
                        case    0 :     // F MODE
                            FkStopSensor = 0x07;        // 0000 0111 FCL, FEL, FER
                            break;
                        case    1 :     // H MODE
                            FkStopSensor = 0x37;        // 0011 0111 FCL, FEL, FER, FHL, FHR, FML, FMR
                            break;
                        case    2 :     // M MODE
                            FkStopSensor = 0xC7;        // 1100 0111 FCL, FEL, FER, FHL, FHR, FML, FMR
                            break;
                    }
                    break;                    
                
                case    0x04 :   // 000100 FCL
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {
                        case    0 :     // F MODE
                            FkStopSensor = 0x02;            // 0000 0010 FER
                            break;
                        case    1 :     // H MODE
                            FkStopSensor = 0x22;            // 0010 0010 FER, FHR
                            break;
                        case    2 :     // M MODE
                            FkStopSensor = 0x82;            // 1000 0010 FER, FMR
                            break;
                    }                 
                    break;
                
                case    0x08 :   // 001000 FCR
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {
                        case    0 :     // F MODE
                            FkStopSensor = 0x07;            // 0000 0111 FCL, FEL, FER
                            break;
                        case    1 :     // H MODE
                            FkStopSensor = 0x27;            // 0010 0111 FCL, FEL, FER, FHR
                            break;
                        case    2 :     // M MODE
                            FkStopSensor = 0x87;            // 1000 0111 FCL, FEL, FER, FMR
                            break;
                    }                      
                    break;
                
                case    0x01 :   // 000001 FEL
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {
                        case    0 :     // F MODE                        
                            if ((MdxFkControl[InvSel].bit.FK_SPD != SS_FK_FCD) && (MdxFkControl[InvSel].bit.FK_SPD != SS_FK_HOME))
                            {
                                FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                                FkStopSensor = 0xA6;         // 10100110 FCL, FER, FHR, FMR
                                FkStrk = 0;
                            }
                            else
                            {
                                FkStopSensor = 0x54;         // 0101 0100 FCL, FHL, FML
                            }
                            break;
                        case    1 :     // H MODE
                            FkStopSensor = 0x14;         // 0001 0100 FCL, FHL
                            break;
                        case    2 :     // M MODE
                            FkStopSensor = 0x44;         // 01010100 FCL, FML
                            break;
                    }
                    break;                    
                
                case    0x02 :   // 000010 FER
                    FkSpd = 0xFF;
                    FkStopSensor = 0xFF;
                    break;
                
                case    0x0C :   // 001100 FCL, FCR                 
                    if ((MdxFkControl[InvSel].bit.FK_SPD != SS_FK_FCD) && (MdxFkControl[InvSel].bit.FK_SPD != SS_FK_HOME))
                    {
                        FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                        
                        switch (MdxFkControl[InvSel].bit.FK_MODE)
                        {  
                            case    0 :     // F MODE
                                FkStopSensor = 0x02;         // 000010 FER
                                FkStrk = 0;
                                break;
                            case    1 :     // H MODE
                                FkStopSensor = 0xA2;        // 10100010 FHR, FMR, FER
                                FkStrk = 1;
                                break;
                            case    2 :     // M MODE
                                FkStopSensor = 0x82;        // 10000010 FMR, FER
                                FkStrk = 2;
                                break;
                        }
                    }
                    else
                    {
                        FkStopSensor = 0xA2;                // 10100010 FHR, FMR, FER
                    }
                    break;  
                    
                case    0x10 :  // 010000 FHL
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {                    
                        case    0 :     // F MODE
                            FkStopSensor = 0xA6;         // 1010 0110 FCL, FER, FMR, FHR
                            break;
                        case    1 :     // H MODE
                            if ((MdxFkControl[InvSel].bit.FK_SPD != SS_FK_FCD) && (MdxFkControl[InvSel].bit.FK_SPD != SS_FK_HOME))
                            {
                                FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                            }
                            FkStopSensor = 0xA6;         // 1010 0110 FCL, FER, FMR, FHR
                            FkStrk = 1;
                            break;
                        case    2 :     // M MODE
                            FkStopSensor = 0xA6;         // 1010 0110 FCL, FER, FMR, FHR
                            break;
                    }
                    break;
                
                case    0x20 :  // 100000 FHR
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {
                        case    0 :     // F MODE
                            FkStopSensor = 0x02;         // 000010 FER
                            break;
                        case    2 :     // M MODE
                            FkStopSensor = 0x82;         // 10000010 FMR, FER
                            break;
                        default :
                            FkSpd = 0xFF;
                            FkStopSensor = 0xFF;
                            break;
                    }
                    break;

                case    0x40 :  // FML
                    if (MdxFkControl[InvSel].bit.FK_MODE == 2)   // M MODE
                    {                    
                        if ((MdxFkControl[InvSel].bit.FK_SPD != SS_FK_FCD) && (MdxFkControl[InvSel].bit.FK_SPD != SS_FK_HOME))
                        {
                            FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                        }
                        FkStrk = 2;
                    }
                    FkStopSensor = 0xA6;         // 10100110 FCL, FER, FMR, FHR       


                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {
                        case    0 :     // F MODE
                            FkStopSensor = 0xB6;         // 10110110 FCL, FER, FMR, FHR, FHL  
                            break;
                        case    1 :     // H MODE
                            FkStopSensor = 0xB6;         // 10110110 FCL, FER, FMR, FHR, FHL
                            break;
                        case    2 :     // M MODE
                            if ((MdxFkControl[InvSel].bit.FK_SPD != SS_FK_FCD) && (MdxFkControl[InvSel].bit.FK_SPD != SS_FK_HOME))
                            {
                                FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                            }
                            FkStopSensor = 0xA6;         // 10100110 FCL, FER, FMR, FHR     
                            FkStrk = 2;
                            break;
                    }                    
                    break;
                
                case    0x80 :  // FMR
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
                    {
                        case    0 :     // F MODE
                            FkStopSensor = 0x02;            // 00000010 FER
                            break;
                        default :
                            FkSpd = 0xFF;
                            FkStopSensor = 0xFF;
                            break;
                    }                        
                    break;
                
                default :
                    FkSpd = 0xFF;
                    FkStopSensor = 0xFF;
                    break;
            }            
            break;
        }
        
    return  (FkStrk << 16) | (FkSpd << 8) | FkStopSensor;
}


uint32_t	ChkFkSpdDirDDAuto (uint32_t	FKNUM)
{
    uint32_t    FkStopSensor;
    uint32_t    FkSpd = 0;
    uint32_t    InvSel;
    uint32_t    FkSenState;
    uint32_t    FkStrk = 0;     // 0 : FULL, 1 : HALF, 2 : MIDDLE
    
    if (FKNUM == FK1)
    {
        InvSel = TRAV1;
        FkSenState = ((ST18.part.X00_X15 >> 8) & 0xF) | ((ST20.part.X16_X31 & 0xF) << 4);
    }
    else
    {
        InvSel = LIFT;
        FkSenState = ((ST20.part.X00_X15 >> 8) & 0xF) | (((ST20.part.X16_X31 >> 8) & 0xF) << 4);
    }
       
    switch (MdxFkControl[InvSel].bit.FK_DIR)
    {
        case    1 :     // 포크 좌
            switch (FkSenState)
            {                
                case    0x02 :   // 000010 FER
                    FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                    FkStopSensor = 0x08;         // 1000 FCR
                    FkStrk = 0;
                    break;
                
                case    0x0C :   // 001100 FCL, FCR
					FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                        
                    switch (MdxFkControl[InvSel].bit.FK_MODE)
					{  
						case    0 :     // F MODE
                            FkStopSensor = 0x01;         // 000001 FEL
                            FkStrk = 0;
                            break;
                        case    1 :     // H MODE
                            FkStopSensor = 0x10;        // 010000 FHL
                            FkStrk = 1;
                            break;
                        case    2 :     // M MODE
                            FkStopSensor = 0x40;        // 01010000 FML
                            FkStrk = 2;
                            break;
					}
					break;
                
                case    0x20 :  // 100000 FHR
                    FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                    FkStopSensor = 0x08;         // 1000 FCR
                    FkStrk = 1;
                    break;
                
                case    0x80 :  // 10000000 FMR
                    FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                    FkStopSensor = 0x08;         // 1000 FCR
                    FkStrk = 2;
                    break;
                
                default :
                    FkSpd = 0xFF;
                    FkStopSensor = 0xFF;
                    break;
            }
            break;
            
        case    2 :     // 포크 우
            switch (FkSenState)
            {                 
                case    0x01 :   // 000001 FEL
                    FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                    FkStopSensor = 0x04;         // 0100 FCL
                    FkStrk = 0;
                    break;                    
                
                case    0x0C :   // 001100 FCL, FCR                 
					FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                        
					switch (MdxFkControl[InvSel].bit.FK_MODE)
					{  
						case    0 :     // F MODE
                            FkStopSensor = 0x02;         // 00000010 FER
                            FkStrk = 0;
                            break;
                        case    1 :     // H MODE
                            FkStopSensor = 0x20;        // 00100000 FHR
                            FkStrk = 1;
                            break;
                        case    2 :     // M MODE
                            FkStopSensor = 0x80;        // 10000000 FMR
                            FkStrk = 2;
                            break;
					}
                    break;  
                    
                case    0x10 :  // 010000 FHL
                    FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                    FkStopSensor = 0x04;         // 0100 FCL
                    FkStrk = 1;
                    break;
                
                case    0x40 :  // 01000000 FML
                    FkSpd = MdxFkControl[InvSel].bit.FK_SPD;
                    FkStopSensor = 0x04;         // 0100 FCL
                    FkStrk = 2;
                    break;
                
                default :
                    FkSpd = 0xFF;
                    FkStopSensor = 0xFF;
                    break;
            }            
            break;
        }
        
    return  (FkStrk << 16) | (FkSpd << 8) | FkStopSensor;	
	
}


void UpdateFkStopPos (void)
{
//    int32_t     tempFk1PosiTolerance;
//	int32_t     tempFk2PosiTolerance;
        
    if (Fk1EncPos & 0xF){
        tempFk1PosiTolerance = *pFkPosiTolerance + *pFkPosiHysteresis;
		tempFk2PosiTolerance = *pFkPosiTolerance + *pFkPosiHysteresis;
	}
    else{
        tempFk1PosiTolerance = *pFkPosiTolerance;
		tempFk2PosiTolerance = *pFkPosiTolerance;
	}

    if (((0 + tempFk1PosiTolerance) >= POS_STATE[FORK1])
     && ((0 - tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x001;  // 중앙 정위치
    }
    else if (((*pFK_STROKE_MM_F + tempFk1PosiTolerance) >= POS_STATE[FORK1])
          && ((*pFK_STROKE_MM_F - tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x002;      // 좌 정위치
    }
	else if  (((-(*pFK_STROKE_MM_RF) + tempFk1PosiTolerance) >= POS_STATE[FORK1])//RHS190116
           && ((-(*pFK_STROKE_MM_RF) - tempFk1PosiTolerance) <= POS_STATE[FORK1]))//RHS190116
    {
        Fk1EncPos = 0x004;      // 우 정위치
    }
    else if (((*pFK_STROKE_MM_F - tempFk1PosiTolerance) >= POS_STATE[FORK1])
          && ((0 + tempFk1PosiTolerance) <= POS_STATE[FORK1]))
    {
        Fk1EncPos = 0x020;      // 좌
    }
	else if  (((0 - tempFk1PosiTolerance) >= POS_STATE[FORK1])
           && ((-(*pFK_STROKE_MM_RF) + tempFk1PosiTolerance) <= POS_STATE[FORK1]))//RHS190116
    {
        Fk1EncPos = 0x040;      // 우
    }  
	else if ((*pFK_STROKE_MM_F + tempFk1PosiTolerance) < POS_STATE[FORK1])// 좌 끝
	{
		Fk1EncPos = 0x200;
	}
    else if ((-(*pFK_STROKE_MM_RF) - tempFk1PosiTolerance) > POS_STATE[FORK1])//우 끝 //RHS190116
    {
        Fk1EncPos = 0x400;
    }
    else
    {
        Fk1EncPos = 0; 
    }
	
	if ((*pflg_FkType & 1) || (*pflg_FkType == 4))		// TWIN FORK
	{	
		if (Fk2EncPos & 0xF)
            tempFk2PosiTolerance = *pFkPosiTolerance + *pFkPosiHysteresis;
        else
            tempFk2PosiTolerance = *pFkPosiTolerance;

        if (((0 + tempFk2PosiTolerance) >= POS_STATE[FORK2])
         && ((0 - tempFk2PosiTolerance) <= POS_STATE[FORK2]))
        {
            Fk2EncPos = 0x01;  // 중앙 정위치
        }
        else if (((*pFK_STROKE_MM_F + tempFk2PosiTolerance) >= POS_STATE[FORK2])
              && ((*pFK_STROKE_MM_F - tempFk2PosiTolerance) <= POS_STATE[FORK2]))
        {
            Fk2EncPos = 0x02;      // 좌 정위치
        }
        else if  (((-(*pFK_STROKE_MM_RF) + tempFk2PosiTolerance) >= POS_STATE[FORK2])   //RHS190116
               && ((-(*pFK_STROKE_MM_RF) - tempFk2PosiTolerance) <= POS_STATE[FORK2]))  //RHS190116
        {
            Fk2EncPos = 0x04;      // 우 정위치
        }
        else if (((*pFK_STROKE_MM_F - tempFk2PosiTolerance) >= POS_STATE[FORK2])
              && ((0 + tempFk2PosiTolerance) <= POS_STATE[FORK2]))
        {
            Fk2EncPos = 0x20;      // 좌
        }
        else if  (((0 - tempFk2PosiTolerance) >= POS_STATE[FORK2])
               && ((-(*pFK_STROKE_MM_RF) + tempFk2PosiTolerance) <= POS_STATE[FORK2]))  //RHS190116
        {
            Fk2EncPos = 0x40;      // 우
        }  
        else if ((*pFK_STROKE_MM_F + tempFk2PosiTolerance) < POS_STATE[FORK2])
        {
            Fk2EncPos = 0x200;
        }
        else if ((-(*pFK_STROKE_MM_RF) - tempFk2PosiTolerance) > POS_STATE[FORK2])//RHS190116
        {
            Fk2EncPos = 0x400;
        }
        else
        {
            Fk2EncPos = 0; 
        }
    }
    
}  

void UpdateFkEnc(void)
{
    cnt_SSI = 0;
    SPI3->CR1 |= SPI_CR1_SPE; 
    
    Fk1EncSTurn = Gray2Binary32(SSI_ENC.bit.STURN);
    Fk1EncMTurn = Gray2Binary32(SSI_ENC.bit.MTURN);
    
    if (Fk1EncMTurn & 0x800)
        Fk1Enc1 = Fk1EncMTurn - 0x1000;
    else
        Fk1Enc1 = Fk1EncMTurn;
    
    if (Fk1EncMTurn & 0x1)
        Fk1Enc2 = 0x3FFFF - Fk1EncSTurn;
    else
        Fk1Enc2 = Fk1EncSTurn;
    
    Fk1EncData = ((Fk1Enc1 & 0x3FFF) << 18) | (Fk1Enc2 & 0x3FFFF);
    
    Fk1EncMm = (float)Fk1EncData / (float)(*pFK_ENC_PLUSE_MM);
    
    UpdateFkStopPos();
}

int32_t ChkFkPosFlt (uint32_t FK_START_POS, uint32_t FK_STRK_SPD_STOPSEN, uint32_t  FK_DIR)
{
    uint32_t    FkStrk = (FK_STRK_SPD_STOPSEN >> 16) & 0xF;     // 0:FULL, 1:HALF, 2:MIDDLE
    uint32_t    FkSpd = (FK_STRK_SPD_STOPSEN >> 8) & 0xF;       // 1:AT-H, 2:AT-M, 3:MA, 그외 CREEP
    //uint32_t    FkStopSen =(FK_STRK_SPD_STOPSEN) & 0xFF;
    int32_t result = 0;
    
    Temp_FkSpd = FkSpd;
    Temp_FK_START_POS = FK_START_POS;
    Temp_FkStrk = FkStrk;
    Temp_FK_DIR = FK_DIR;
    if (!(FkSpd & 0x3))    // Creep속도는 확인 안함    //RHS180711
    {
       switch (FK_START_POS)
        {
            case    0x00000001 :
            case    0x00000002 :
            case    0x00000003 :    // 포크 중앙
                switch (FK_DIR)
                {
                    case    1 : // 좌
                        switch (FkStrk)
                        {
                            case    0 :     // FULL
                                if (Fk1EncPos & (~0x0222222F))
                                    result = 1; 
                                break;
                            case    1 :     // HALF
                                if (Fk1EncPos & (~0x0000022F))
                                    result = 2;                  
                                break;
                            case    2 :     // MIDDLE
                                if (Fk1EncPos & (~0x0002222F))
                                    result = 3;                  
                                break;
                        }
                        break;
                    case    2 : // 우
                        switch (FkStrk)
                        {
                            case    0 :     // FULL
                                if (Fk1EncPos & (~0x0444444F))
                                    result = 4; 
                                break;
                            case    1 :     // HALF
                                if (Fk1EncPos & (~0x0000044F))
                                    result = 5;                  
                                break;
                            case    2 :     // MIDDLE
                                if (Fk1EncPos & (~0x0004444F))
                                    result = 6;                  
                                break;
                        }                        
                        break;
                }
                break;
            
            case    0x00000200 :    // 포크 좌 HALF
                switch (FK_DIR)
                {
                    case    1 : // 좌
                        switch (FkStrk)
                        {
                            case    0 :     // FULL
                                if (Fk1EncPos & (~0x02222200))
                                    result = 7; 
                                break;
                            case    1 :     // HALF
                                if (Fk1EncPos & (~0x00000200))
                                    result = 8;                  
                                break;
                            case    2 :     // MIDDLE
                                if (Fk1EncPos & (~0x00022200))
                                    result = 9;                  
                                break;
                        }
                        break;
                    case    2 : // 우
                        switch (FkStrk)
                        {
                            case    0 :     // FULL
                                if (Fk1EncPos & (~0x0000022F))
                                    result = 10; 
                                break;
                            case    1 :     // HALF
                                if (Fk1EncPos & (~0x0000022F))
                                    result = 11;                  
                                break;
                            case    2 :     // MIDDLE
                                if (Fk1EncPos & (~0x0000022F))
                                    result = 12;                  
                                break;
                        }                        
                        break;
                }                
                break;
            
            case    0x00020000 :    // 포크 좌 MIDDLE
                switch (FK_DIR)
                {
                    case    1 : // 좌
                        switch (FkStrk)
                        {
                            case    0 :     // FULL
                                if (Fk1EncPos & (~0x02220000))
                                    result = 13; 
                                break;
                            case    1 :     // HALF
                                if (Fk1EncPos & (~0x00020000))
                                    result = 14;                  
                                break;
                            case    2 :     // MIDDLE
                                if (Fk1EncPos & (~0x00020000))
                                    result = 15;                  
                                break;
                        }
                        break;
                    case    2 : // 우
                        switch (FkStrk)
                        {
                            case    0 :     // FULL
                                if (Fk1EncPos & (~0x0002222F))
                                    result = 16; 
                                break;
                            case    1 :     // HALF
                                if (Fk1EncPos & (~0x00022200))
                                    result = 17;                  
                                break;
                            case    2 :     // MIDDLE
                                if (Fk1EncPos & (~0x0002222F))
                                    result = 18;                  
                                break;
                        }                        
                        break;
                }                 
                break;
            
            case    0x02000000 :    // 포크 좌 FULL
                switch (FK_DIR)
                {
                    case    1 : // 좌
                        switch (FkStrk)
                        {
                            case    0 :     // FULL
                                if (Fk1EncPos & (~0x02000000))
                                    result = 19; 
                                break;
                            case    1 :     // HALF
                                if (Fk1EncPos & (~0x02000000))
                                    result = 20;                  
                                break;
                            case    2 :     // MIDDLE
                                if (Fk1EncPos & (~0x02000000))
                                    result = 21;                  
                                break;
                        }
                        break;
                    case    2 : // 우
                        switch (FkStrk)
                        {
                            case    0 :     // FULL
                                if (Fk1EncPos & (~0x0222222F))
                                    result = 22; 
                                break;
                            case    1 :     // HALF
                                if (Fk1EncPos & (~0x02222200))
                                    result = 23;                  
                                break;
                            case    2 :     // MIDDLE
                                if (Fk1EncPos & (~0x02220000))
                                    result = 24;                  
                                break;
                        }                        
                        break;
                }                  
                break;

            case    0x00000400 :    // 포크 우 HALF
                switch (FK_DIR)
                {
                    case    1 : // 좌
                        switch (FkStrk)
                        {
                            case    0 :     // FULL
                                if (Fk1EncPos & (~0x0000044F))
                                    result = 25; 
                                break;
                            case    1 :     // HALF
                                if (Fk1EncPos & (~0x0000044F))
                                    result = 26;                  
                                break;
                            case    2 :     // MIDDLE
                                if (Fk1EncPos & (~0x0000044F))
                                    result = 27;                  
                                break;                            
                        }
                        break;
                    case    2 : // 우
                        switch (FkStrk)
                        {
                            case    0 :     // FULL
                                if (Fk1EncPos & (~0x04444400))
                                    result = 28; 
                                break;
                            case    1 :     // HALF
                                if (Fk1EncPos & (~0x00000400))
                                    result = 29;                  
                                break;
                            case    2 :     // MIDDLE
                                if (Fk1EncPos & (~0x00044400))
                                    result = 30;                  
                                break;
                        }                        
                        break;
                }                   
                break;
            
            case    0x00040000 :    // 포크 우 MIDDLE
                switch (FK_DIR)
                {
                    case    1 : // 좌
                        switch (FkStrk)
                        {
                            case    0 :     // FULL
                                if (Fk1EncPos & (~0x0004444F))
                                    result = 31; 
                                break;
                            case    1 :     // HALF
                                if (Fk1EncPos & (~0x00044400))
                                    result = 32;                  
                                break;
                            case    2 :     // MIDDLE
                                if (Fk1EncPos & (~0x0004444F))
                                    result = 33;                  
                                break;
                        }
                        break;
                    case    2 : // 우
                        switch (FkStrk)
                        {

                            case    0 :     // FULL
                                if (Fk1EncPos & (~0x04440000))
                                    result = 34; 
                                break;
                            case    1 :     // HALF
                                if (Fk1EncPos & (~0x00040000))
                                    result = 35;                  
                                break;
                            case    2 :     // MIDDLE
                                if (Fk1EncPos & (~0x00040000))
                                    result = 36;                  
                                break;                                
                        }                        
                        break;
                }                  
                break;
            
            case    0x04000000 :    // 포크 우 FULL
                switch (FK_DIR)
                {
                    case    1 : // 좌
                        switch (FkStrk)
                        {
                            case    0 :     // FULL
                                if (Fk1EncPos & (~0x0444444F))
                                    result = 37; 
                                break;
                            case    1 :     // HALF
                                if (Fk1EncPos & (~0x04444400))
                                    result = 38;                  
                                break;
                            case    2 :     // MIDDLE
                                if (Fk1EncPos & (~0x04440000))
                                    result = 39;                  
                                break;
                        }
                        break;
                    case    2 : // 우
                        switch (FkStrk)
                        {
                            case    0 :     // FULL
                                if (Fk1EncPos & (~0x04000000))
                                    result = 40; 
                                break;
                            case    1 :     // HALF
                                if (Fk1EncPos & (~0x04000000))
                                    result = 41;                  
                                break;
                            case    2 :     // MIDDLE
                                if (Fk1EncPos & (~0x04000000))
                                    result = 42;                  
                                break;
                        }
                        break;
                }                      
                break;            
        }  
    }
    return  result;
}

#endif
