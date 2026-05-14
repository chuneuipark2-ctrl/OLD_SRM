#include "base.h"
#include <stdlib.h>

MANCMD_TypeDef      ManCmd; //수동운전 명령
MANCMD_TypeDef      OldManCmd; // 예전수동운전 명령
MANCMD_TypeDef      ChkManCmd; // 쳌메뉴얼명령
MANCMD_TypeDef      NewManCmd; // 새로운 메뉴얼명령
MANCMD_TypeDef      OnManCmd; // 메뉴얼이 켜져있는지 여부
MANCMD_TypeDef      OffManCmd; // 메뉴얼이 꺼져있는지 여부

int32_t FkOutUpPosMm; //포크를뻗었을때 상승위치일떄 몇미리?
int32_t FkOutDnPosMm; //포크를뻗었을떄 아래위치 몇미리?

    //uint32_t flgTrPosOut = 0;
    //uint32_t flgTrPosStop = 0;
    //uint32_t flgLtPosOut = 0;
    //uint32_t flgLtPosStop = 0;
    
int32_t GcpManuCmd; // 지상반 수동운전 명령 변수
uint32_t Temp_FK_MODE = 0,IniFkMode = 0;//RHS180712
uint32_t  _Temp_FK_MODE_; //RHS190810
uint16_t cannotMoveFk;






void ManualHandler (void)
{
	uint32_t	temp; //32_t는 4바이트다 임시변수
	
    GcpManuCmd = 0; //지상반 수동명령인지 보는 변수로 보여짐. 초기값 0세팅
    
  
	/////////
	if(*pLift_UpPosMm_VRT)       // 인코더 센서 FAULT 사용
		// 승강 업포지션 버라이언트 포크일때 높이 주소값 반환 
        // *pLift_UpPosMm_VRT이 1 일때 포크 높이 주소값이 들어있다고 판단하여 사용, 0이면 기존방식으로 동작
	    // 아마도 엔코더 센서 fault를 사용한다고 하면 1이고, 엔코더 센서 fault를 사용하지 않겟다고 하면 0인듯

    {		
		if (MCU_DI.bit.KEY_AUTO && !MCU_DI.bit.KEY_INSP)    // 자동, mci di 비트중 key_auto로 돌아가져있을떄, mcu di.bit.key가 메뉴얼 모드가 아닐때를 동시에봄
		{
			if (RHS1.bit.ManuSel)      // 지상반 KEY MANU 
			{
				temp = SCCmd & 0xFFF;
				GcpManuCmd = 1;
				_Temp_FK_MODE_ = (SCCmd >> 13) & 3;   //RHS190810
			}
			else                        // 지상반 !KEY MANU 일 경우
			{
				temp = 0;
				_Temp_FK_MODE_ =  0;    //RHS190810
			}
		}
		else if (!MCU_DI.bit.KEY_AUTO && MCU_DI.bit.KEY_INSP)    // 수동
		{
			if (MCU_DI.bit.TS_ENB || !(*pTsEnb)) 
			{
				temp = (uint32_t)TsData.TsCmd.all & 0xFFF;
				_Temp_FK_MODE_ = (TsData.TsCmd.bit.FKMODE);
			}
			else
			{
				temp = 0;
				_Temp_FK_MODE_ =  0;    //RHS190810
			}
		}
		else
		{
			temp = 0;
			_Temp_FK_MODE_ =  0;    //RHS190810
		}  
	}
	else
	{
		if (MCU_DI.bit.KEY_AUTO && !MCU_DI.bit.KEY_INSP)    // 자동
		{
			if (RHS1.bit.ManuSel)      // 지상반 KEY MANU 
			{
				temp = SCCmd & 0xFFF;
				GcpManuCmd = 1;
			}
			else                        // 지상반 KEY MANU 일 경우
			{
				temp = 0;
			}
		}
		else if (!MCU_DI.bit.KEY_AUTO && MCU_DI.bit.KEY_INSP)    // 수동
		{
			if (MCU_DI.bit.TS_ENB || !(*pTsEnb)) 
			{
				temp = (uint32_t)TsData.TsCmd.all & 0xFFF;          // 터치스크린 키상태 로드
			}
			else
			{
				temp = 0;
			}
		}
		else
		{
			temp = 0;
		}    	
	}
	
    //------------------------------Touch Screen KEY Command 체크---------------------------------
	switch (temp)
	{
		//전진 (저속)
		case	0x00000001	:
		case	0x00010000	:
			ManCmd.bit.FWDLS = 1;
			ManCmd.part.MOVEKEY &= 0x0001;
            _INV_TRAV1_MTSEL_ = 1;
			break;
		
		//전진 (중속)
		case	0x00000002	:
		case	0x00020000	:
			ManCmd.bit.FWDMS = 1;
			ManCmd.part.MOVEKEY &= 0x0002;
            _INV_TRAV1_MTSEL_ = 1;
			break;
		
		//후진 (저속)
		case	0x00000004	:
		case	0x00040000	:
			ManCmd.bit.REVLS = 1;
			ManCmd.part.MOVEKEY &= 0x0004;
			_INV_TRAV1_MTSEL_ = 1;
            break;
			
		//후진 (중속)
		case	0x00000008	:
		case	0x00080000	:
			ManCmd.bit.REVMS = 1;
			ManCmd.part.MOVEKEY &= 0x0008;
			_INV_TRAV1_MTSEL_ = 1;
            break;
		
		//하강 (저속)
		case	0x00000010	:
		case	0x00100000	:
			ManCmd.bit.DNLS = 1;
			ManCmd.part.MOVEKEY &= 0x0010;
			_INV_LIFT_MTSEL_ = 1;
			break;
			
		//하강 (중속)			
		case	0x00000020	:	
		case	0x00200000	:	
			ManCmd.bit.DNMS = 1;
			ManCmd.part.MOVEKEY &= 0x0020;
			_INV_LIFT_MTSEL_ = 1;
			break;
		
		//상승 (저속)
		case	0x00000040	:
		case	0x00400000	:		
			ManCmd.bit.UPLS = 1;
			ManCmd.part.MOVEKEY &= 0x0040;
			_INV_LIFT_MTSEL_ = 1;
			break;
		
		//상승 (중속)
		case	0x00000080	:
		case	0x00800000	:
			ManCmd.bit.UPMS = 1;
			ManCmd.part.MOVEKEY &= 0x0080;
			_INV_LIFT_MTSEL_ = 1;
			break;
		
		//포크1 좌	
		case	0x00000100	:
		case	0x01000000	:
			ManCmd.bit.FK1L = 1;
			ManCmd.part.MOVEKEY = 0x0100;
            _INV_TRAV1_MTSEL_ = 2;
		
			if(*pLift_UpPosMm_VRT)
			{
				if(!_Temp_FK_MODE_)     //FULL
					_INV_TRAV1_MTSEL_ = 4;
				else                            //HALF
					_INV_TRAV1_MTSEL_ = 2;
			}		
			break;
			
		//포크1 우		
		case	0x00000200	:
		case	0x02000000	:
			ManCmd.bit.FK1R = 1;
			ManCmd.part.MOVEKEY = 0x0200;
			_INV_TRAV1_MTSEL_ = 2;
		
			if(*pLift_UpPosMm_VRT)
			{
				if(!_Temp_FK_MODE_)     //FULL
					_INV_TRAV1_MTSEL_ = 4;
				else                            //HALF
					_INV_TRAV1_MTSEL_ = 2;
			}		
            break;
			
		//포크2 좌		
		case	0x00000400	:
		case	0x04000000	:
			ManCmd.bit.FK2L = 1;
			ManCmd.part.MOVEKEY = 0x0400;
			_INV_LIFT_MTSEL_ = 2;
            break;
			
		//포크2 우		
		case	0x00000800	:
		case	0x08000000	:
			ManCmd.bit.FK2R = 1;
			ManCmd.part.MOVEKEY = 0x0800;
			_INV_LIFT_MTSEL_ = 2;
            break;
			
		default	:
			ManCmd.part.MOVEKEY = 0;
			break;
	}
    
    ChkManCmd.part.MOVEKEY = NewManCmd.part.MOVEKEY;
	NewManCmd.part.MOVEKEY = ManCmd.part.MOVEKEY;
	
	//if ((NewManCmd.part.MOVEKEY) && (ChkManCmd.part.MOVEKEY  ==  NewManCmd.part.MOVEKEY))
	{
		OnManCmd.part.MOVEKEY  = (OldManCmd.part.MOVEKEY ^ NewManCmd.part.MOVEKEY) & NewManCmd.part.MOVEKEY;
		OffManCmd.part.MOVEKEY = (OldManCmd.part.MOVEKEY ^ NewManCmd.part.MOVEKEY) & OldManCmd.part.MOVEKEY;
		OldManCmd.part.MOVEKEY = NewManCmd.part.MOVEKEY;
    }
    //else
	{
		//OldManCmd.part.MOVEKEY = 0;
		//ChkManCmd.part.MOVEKEY = 0;
	}
       
    
	//ManCmd.bit.FORCED = (TMC1.bit.FORCED | RMC1.bit.FORCED);
    //ManCmd.bit.RESET = (RMC2.bit.RESET | RHS2.bit.RESET | RDC.bit.RESET);
    //ManCmd.bit.START = (RMC2.bit.START | RDC.bit.START);
    //ManCmd.bit.GOHOME = (RMC2.bit.GOHOME | RDC.bit.GOHOME);
    
}


void LtManualOperation (void)
{
    int32_t    tempMM;
    int32_t    tempMM_A;
    int32_t    tempMM_B;
   
    // 상승 저속 버튼
    if (OnManCmd.bit.UPLS)
    {
        if (flgLDT) return;
        _INV_LIFT_MTSEL_ = 1;

        if (ST_FCLR12 || flg_ForcedMode)   // 포크1,2 중앙, 강제모드 일때 (상/하위치 정지)
        {
            if (!flg_ForcedMode)    // 일반모드
            {                
                switch (ST_GOX12)
                {
                    case    0 :     // 포크1,2 화물 무   - 하위치 정지
                        tempMM_A = *pLift_DnPosMm;
                        tempMM_B = *pLift_DnPosMm;
                        break;
                
                    case    1 :     // 포크 1 or 2 화물 유   - 하위치, 상위치 정지
                    case    2 :
                         if (*pflg_FkType & 0x1)  // TWIN FORK
                         {
                            tempMM_A = *pLift_DnPosMm;
                            tempMM_B = *pLift_UpPosMm;
                         }
                         else               // SINGLE FORK
                         {
                            tempMM_A = *pLift_UpPosMm;
                            tempMM_B = *pLift_UpPosMm;
                         }
                        break;
                
                    case    3 :     // 포크 1,2 화물 유  - 상위치 정지
                        tempMM_A = *pLift_UpPosMm;
                        tempMM_B = *pLift_UpPosMm;
                        break;
                }
            }
            else                    // 강제모드
            {
                tempMM_A = *pLift_DnPosMm;       // 강제모드일 경우 항상 상,하위치 모두 정지
                tempMM_B = *pLift_UpPosMm;    
            }

																			
            if( !flg_TRack && flg_TStn && (!flg_ForcedMode))//STN 주행정위치 + 정위치 방향 뒤바뀜 임시, 조건 수정 필요...RHS220916
			{
				_INV_LIFT_STN_ = 0;    // 도그방식    

				for (uint32_t i = 1; i < ((*pSTN_MAX) + 1) ; i++)
				{
					if (((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < (STN_INFO[i].LIFT_MM + tempMM_A)))
					{	
						tempMM = STN_INFO[i].LIFT_MM + tempMM_A;
						if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
						else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
						_INV_LIFT_STN_ = 1;    // 도그방식
						break;
					}
					else if (((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < (STN_INFO[i].LIFT_MM + tempMM_B)))
					{
						tempMM = STN_INFO[i].LIFT_MM + tempMM_B;
						if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
						else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
						_INV_LIFT_STN_ = 1;    // 도그방식             
						break;
					}
				}
			}
			else{			
				if ((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < (POSI_MM[LIFT][LevNum] + tempMM_A))
				{
					tempMM = POSI_MM[LIFT][LevNum] + tempMM_A;
					if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
					else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
				}
				else if ((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < (POSI_MM[LIFT][LevNum] + tempMM_B))
				{
					tempMM = POSI_MM[LIFT][LevNum] + tempMM_B;
					if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
					else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
				}
				//VRT 추가한 부분    //RHS200109
				else if ((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < (POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + tempMM_A))
				{
					tempMM = POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + tempMM_A;
					if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
					else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
				}
				else if ((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < (POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + tempMM_B))
				{
					tempMM = POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + tempMM_B;
					if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
					else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
				}
				else
				{
					if (LevNum != *pPosiNumMax[LIFT])       
					{
						tempMM = POSI_MM[LIFT][LevNum + 1] + tempMM_A;
						if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
						else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
					}
					else
					{
						if(*pLift_UpPosMm_VRT)//RHS190106
						{
							if((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < (POSI_MM[LIFT][LevNum] + tempMM_A))
							{
								tempMM = Lift_MaxMm + tempMM_B; // 추가 검토 필요
							}
							else
							{
								tempMM = Lift_MaxMm + *pLift_UpPosMm_VRT + tempMM_B;
							}
						}
						else
						{
							tempMM = Lift_MaxMm + tempMM_B; // 추가 검토 필요
							if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
							else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
						}
					}                              
				}

				_INV_LIFT_STN_ = 0;    // 도그방식    
				
				if((flg_TStn) || (!flg_TRack) || flg_ForcedMode)
				{	
					for (uint32_t i = 1; i < ((*pSTN_MAX) + 1) ; i++)
					{																														     
						if (((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < (STN_INFO[i].LIFT_MM + tempMM_A)) && ((STN_INFO[i].LIFT_MM + tempMM_A) < tempMM))
						{		
							tempMM = STN_INFO[i].LIFT_MM + tempMM_A;
							if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
							else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
							_INV_LIFT_STN_ = 1;    // 도그방식
						}
						else if (((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < (STN_INFO[i].LIFT_MM + tempMM_B)) && ((STN_INFO[i].LIFT_MM + tempMM_B) < tempMM))
						{
							tempMM = STN_INFO[i].LIFT_MM + tempMM_B;
							if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
							else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
							_INV_LIFT_STN_ = 1;    // 도그방식             
						}
					}
				}
			}
        }
        else    // 일반모드의 포크 OUT 상태
        {
            if (flg_LStn == 0)
            {
                _INV_LIFT_STN_ = 0;
                if(*pLift_UpPosMm_VRT)//값이 들어있으면 동작
                {
                    if(flg_LRack_level == 2)
                        tempMM = POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + *pLift_UpPosMm;
                    else
                        tempMM = POSI_MM[LIFT][LevNum] + *pLift_UpPosMm;    
                }
                else
                {
                    tempMM = POSI_MM[LIFT][LevNum] + *pLift_UpPosMm;    
                }
				if(flg_Stn_Part && flg_TStn_Stop)		//주행정위치 + 승강 Up/DN Level 사이
				{
					tempMM = STN_INFO[Stn_Pos_Num].LIFT_MM + *pLift_UpPosMm;   //RHS190809
				}

            }
            else
            {     
            //    tempMM = STN_INFO[flg_LStn].LIFT_MM + *pLift_UpPosMm;   
                    tempMM = STN_INFO[Stn_Pos_Num].LIFT_MM + *pLift_UpPosMm;   //RHS190809
                    _INV_LIFT_STN_ = 1;
            }
            _INV_LIFT_LSUD_ = 1;                   // 상위치 (도그방식)
        }
        
        if (!flg_ForcedMode)    // 일반모드
        {        
       		//RHS210323
			if(ST_FCLR12)
				SpdData[LIFT] = SpdSet[LIFT][SS_MA_L];
			else
			{
				if(((uint16_t)MENU_20X_List[ITEM_204].Value > 100) || ((uint16_t)MENU_20X_List[ITEM_204].Value == 0))//RHS210318
					SpdData[LIFT].SPEED = 10;
				else
					SpdData[LIFT].SPEED = (uint16_t)MENU_20X_List[ITEM_204].Value;
			}
        }
        else                    // 강제모드
        {
            SpdData[LIFT] = SpdSet[LIFT][SS_FCD];
            /*  //hsh180711
            if ((LevNum == *pPosiNumMax[LIFT]) && flg_LUPos)
            {
                tempMM = Lift_MaxMm + *pLift_UpPosMm + 50;   
                _INV_LIFT_STN_ = 0;
            }
            */
        }

        if ((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) >= tempMM)    return;
		
        POS_CONTROL[LIFT] = tempMM;
		
		if (*pCtrlType[LIFT] == 0)       // DOG TYPE
        {
            if (labs(POS_CONTROL[LIFT] - POS_STATE[LIFT]) < ((*pLift_UpPosMm - *pLift_DnPosMm) + *pPosiTolerance[LIFT] + *pPosiTolerance[LIFT]))
            {
                SpdData[LIFT].SPEED = *pCreepSpd[LIFT];
                
                if (flg_ForcedMode)     // 강제모드
                {
                    if (SpdData[LIFT].SPEED > SpdSet[LIFT][SS_FCD].SPEED)
                        SpdData[LIFT].SPEED = SpdSet[LIFT][SS_FCD].SPEED;
                }
            }
        }
		
        _INV_LIFT_STOP_ = 1;
        _INV_LIFT_START_ = 1;
    }
    
    // 하강 저속 버튼 ///////////////////////////////////////////////////////////////////////////////////////////////
    else if (OnManCmd.bit.DNLS)
    {
        _INV_LIFT_MTSEL_ = 1;
        if (ST_FCLR12 || flg_ForcedMode)   // 포크1,2 중앙, 강제모드 일때
        {
            if (!flg_ForcedMode)
            {
                switch (ST_GOX12)  // 일반모드
                {
                    case    0 :     // 포크1,2 화물 무   - 하위치 정지
                        tempMM_A = *pLift_DnPosMm;
                        tempMM_B = *pLift_DnPosMm;
                        break;
                
                    case    1 :     // 포크 1 or 2 화물 유   - 하위치, 상위치 정지
                    case    2 :
                         if (*pflg_FkType & 0x1)  // TWIN FORK
                         {
                            tempMM_A = *pLift_DnPosMm;
                            tempMM_B = *pLift_UpPosMm;
                         }
                         else               // SINGLE FORK
                         {
                            tempMM_A = *pLift_UpPosMm;
                            tempMM_B = *pLift_UpPosMm;
                         }
                        break;
                
                    case    3 :     // 포크 1,2 화물 유  - 상위치 정지
                        tempMM_A = *pLift_UpPosMm;
                        tempMM_B = *pLift_UpPosMm;
                        break;
                }
            }
            else                            // 강제모드
            {
                tempMM_A = *pLift_DnPosMm;
                tempMM_B = *pLift_UpPosMm;
            }
	
            if(!flg_TRack && flg_TStn && (!flg_ForcedMode))//STN 주행정위치 + 정위치 방향 뒤바뀜 임시, 조건 수정 필요...RHS220916			
//            if((*pChk_AT_FK_DIR) && flg_TStn)
			{
				//STN 주행정위치 + 정위치 방향 뒤바뀜 임시, 조건 수정 필요...RHS220916
				
				_INV_LIFT_STN_ = 0;    // 도그방식    
            
	            for (uint32_t i = 1; i < ((*pSTN_MAX) + 1) ; i++)
				{
					if (((POS_STATE[LIFT] - *pPosiTolerance[LIFT])> (STN_INFO[i].LIFT_MM + tempMM_B)) && ((STN_INFO[i].LIFT_MM + tempMM_B) > tempMM))
					{
						tempMM = STN_INFO[i].LIFT_MM + tempMM_B;
						if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
						else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
						_INV_LIFT_STN_ = 1;    // 도그방식    
					}
					else if (((POS_STATE[LIFT] - *pPosiTolerance[LIFT])> (STN_INFO[i].LIFT_MM + tempMM_A)) && ((STN_INFO[i].LIFT_MM + tempMM_A) > tempMM))
					{
						tempMM = STN_INFO[i].LIFT_MM + tempMM_A;
						if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
						else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
						_INV_LIFT_STN_ = 1;    // 도그방식    
					}
				}    

				
			}
			else{			

				if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) > (POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + tempMM_B))
				{
					tempMM = POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + tempMM_B;
					if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
					else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
				}
				else if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) > (POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + tempMM_A))
				{
					tempMM = POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + tempMM_A;
					if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
					else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
				}      
				else if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) > (POSI_MM[LIFT][LevNum] + tempMM_B))
				{
					tempMM = POSI_MM[LIFT][LevNum] + tempMM_B;
					if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
					else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
				}
				else if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) > (POSI_MM[LIFT][LevNum] + tempMM_A))
				{
					tempMM = POSI_MM[LIFT][LevNum] + tempMM_A;
					if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
					else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
				}
				else
				{
					if (LevNum != 1)
					{
						if(*pLift_UpPosMm_VRT)
							tempMM = POSI_MM[LIFT][LevNum-1] + *pLift_UpPosMm_VRT + tempMM_B;
						else
							tempMM = POSI_MM[LIFT][LevNum-1] + tempMM_B;
						if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
						else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
					}
					else        //Lev : 1
					{
						if(*pLift_UpPosMm_VRT)//RHS190106
						{
							if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) > (POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + tempMM_A))
								tempMM = Lift_MinMm + *pLift_UpPosMm_VRT + tempMM_A;
							else
								tempMM = Lift_MinMm + tempMM_A;
						}
						else
						{
							tempMM = Lift_MinMm + tempMM_A;
							if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
							else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
						}
					}                               
				}
			}               
            _INV_LIFT_STN_ = 0;    // 도그방식    
            ///if(flg_TStn || flg_ForcedMode)
			if((flg_TStn) || (!flg_TRack) || flg_ForcedMode)
			{
				for (uint32_t i = 1; i < ((*pSTN_MAX) + 1) ; i++)
				{
					if (((POS_STATE[LIFT] - *pPosiTolerance[LIFT])> (STN_INFO[i].LIFT_MM + tempMM_B)) && ((STN_INFO[i].LIFT_MM + tempMM_B) > tempMM))
					{
						tempMM = STN_INFO[i].LIFT_MM + tempMM_B;
						if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
						else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
						_INV_LIFT_STN_ = 1;    // 도그방식    
					}
					else if (((POS_STATE[LIFT] - *pPosiTolerance[LIFT])> (STN_INFO[i].LIFT_MM + tempMM_A)) && ((STN_INFO[i].LIFT_MM + tempMM_A) > tempMM))
					{
						tempMM = STN_INFO[i].LIFT_MM + tempMM_A;
						if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
						else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
						_INV_LIFT_STN_ = 1;    // 도그방식    
					}
				}    
			}
        }
        else    // 포크 OUT 상태
        { 
            if (flg_LStn == 0)
            {
                tempMM = POSI_MM[LIFT][LevNum] + *pLift_DnPosMm;
                _INV_LIFT_STN_ = 0;    // 도그방식  
                if(*pLift_UpPosMm_VRT)//값이 들어있으면 동작
                {
                    if(flg_LRack_level == 2)
                        tempMM = POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + *pLift_DnPosMm;
                    else
                        tempMM = POSI_MM[LIFT][LevNum] + *pLift_DnPosMm;
                }
                else
                    tempMM = POSI_MM[LIFT][LevNum] + *pLift_DnPosMm;       

				if(flg_Stn_Part && flg_TStn_Stop)		//주행정위치 + 승강 Up/DN Level 사이
				{
					tempMM = STN_INFO[Stn_Pos_Num].LIFT_MM + *pLift_DnPosMm;   //RHS190809
				}
            }
            else        //스테이션 영역
            {
//                tempMM = STN_INFO[flg_LStn].LIFT_MM + *pLift_DnPosMm;   
                    tempMM = STN_INFO[Stn_Pos_Num].LIFT_MM + *pLift_DnPosMm;   //RHS190809 
                    _INV_LIFT_STN_ = 1;
                
            }    
            _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)                 
        }
        
       if (!flg_ForcedMode)    // 일반모드
        {        
       		//RHS210323
			if(ST_FCLR12)
				SpdData[LIFT] = SpdSet[LIFT][SS_MA_L];
			else
			{
				if(((uint16_t)MENU_20X_List[ITEM_204].Value > 100) || ((uint16_t)MENU_20X_List[ITEM_204].Value == 0))//RHS210318
					SpdData[LIFT].SPEED = 10;
				else
					SpdData[LIFT].SPEED = (uint16_t)MENU_20X_List[ITEM_204].Value;
			}
        }
        else                    // 강제모드
        {
            SpdData[LIFT] = SpdSet[LIFT][SS_FCD];
            /*  hsh180711
            if ((LevNum == PosiNumMin[LIFT]) && flg_LDPos)
            {
                tempMM = Lift_MinMm + *pLift_DnPosMm - 50;   
                _INV_LIFT_STN_ = 0;
            }
            */
        }       
        
        if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) <= tempMM)    return;
        ////////////////////RHS221124
		if (!flg_ForcedMode)
		{
			uint16_t tempMinData = STN_INFO[1].LIFT_MM;
			for (uint32_t i = 1; i < ((*pSTN_MAX) + 1) ; i++)
			{
				if((tempMinData > STN_INFO[i].LIFT_MM) && (STN_INFO[i].LIFT_MM != 0))
				{
					tempMinData = STN_INFO[i].LIFT_MM;
				}
			}
			
			for (uint32_t i = 1; i < ((*pPosiNumMax[LIFT]) + 1) ; i++)
			{
				if((tempMinData > POSI_MM[LIFT][i]) && (POSI_MM[LIFT][i] != 0))
				{
					tempMinData = POSI_MM[LIFT][i];
				}
			}
			if(tempMM < (tempMinData + *pLift_DnPosMm))	return;
		}
		/////////////////
		
        POS_CONTROL[LIFT] = tempMM;
		        
        if (*pCtrlType[LIFT] == 0)       // DOG TYPE
        {
            if (labs(POS_CONTROL[LIFT] - POS_STATE[LIFT]) < ((*pLift_UpPosMm - *pLift_DnPosMm) + *pPosiTolerance[LIFT] + *pPosiTolerance[LIFT]))
            {
                SpdData[LIFT].SPEED = *pCreepSpd[LIFT];
                
                if (flg_ForcedMode)     // 강제모드
                {
                    if (SpdData[LIFT].SPEED > SpdSet[LIFT][SS_FCD].SPEED)
                        SpdData[LIFT].SPEED = SpdSet[LIFT][SS_FCD].SPEED;
                }
            }
        }
       
        _INV_LIFT_STOP_ = 1;
        _INV_LIFT_START_ = 1;
    }
    
    // 상승 중속 버튼 ///////////////////////////////////////////////////////////////////////////////////////////////
    else if (OnManCmd.bit.UPMS)
    { 
        if (flgLDT) return;
        _INV_LIFT_MTSEL_ = 1;
        _INV_LIFT_LSUD_ = 1;                   // 상위치 (도그방식)
        
        if (ST_FCLR12)   // 포크1,2 중앙일때
        {
            tempMM = Lift_MaxMm + *pLift_UpPosMm;    // 상승 END 지점을 목적위치로 설정
            _INV_LIFT_STN_ = 0;
            if(*pLift_UpPosMm_VRT)//값이 들어있으면 동작
            {
                tempMM += *pLift_UpPosMm_VRT;
            }
        }
        else            // 포크 OUT 상태
        {               
            if (flg_LStn == 0)
            {
                _INV_LIFT_STN_ = 0;
                
                if(*pLift_UpPosMm_VRT)//값이 들어있으면 동작
                {
                    if(flg_LRack_level == 2)
                        tempMM = POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + *pLift_UpPosMm;
                    else
                        tempMM = POSI_MM[LIFT][LevNum] + *pLift_UpPosMm;
                }
                else
                    tempMM = POSI_MM[LIFT][LevNum] + *pLift_UpPosMm;
				
				if(flg_Stn_Part && flg_TStn_Stop)		//주행정위치 + 승강 Up/DN Level 사이
				{
					tempMM = STN_INFO[Stn_Pos_Num].LIFT_MM + *pLift_UpPosMm;   //RHS190809
				}
            }
            else
            {
                    //tempMM = STN_INFO[flg_LStn].LIFT_MM + *pLift_UpPosMm;
                    tempMM = STN_INFO[Stn_Pos_Num].LIFT_MM + *pLift_UpPosMm;        //RHS190809
                    _INV_LIFT_STN_ = 1;
                
            }
        }
        
        if (!flg_ForcedMode)    // 일반모드
        {        
            SpdData[LIFT] = SpdSet[LIFT][SS_MA_M];
        }
        else                    // 강제모드
        {
            SpdData[LIFT] = SpdSet[LIFT][SS_FCD];
            /*
            if (flg_LUPos)
            {
                tempMM = Lift_MaxMm + *pLift_UpPosMm;
                _INV_LIFT_STN_ = 0;
                if (LevNum == *pPosiNumMax[LIFT])
                {
                    tempMM += 500;
                }
            }
            */
        }
              
        if ((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) >= tempMM) return;
        
        POS_CONTROL[LIFT] = tempMM;
	        
        if (*pCtrlType[LIFT] == 0)       // DOG TYPE
        {
            if (labs(POS_CONTROL[LIFT] - POS_STATE[LIFT]) < ((*pLift_UpPosMm - *pLift_DnPosMm) + *pPosiTolerance[LIFT] + *pPosiTolerance[LIFT]))
            {
                SpdData[LIFT].SPEED = *pCreepSpd[LIFT];
                
                if (flg_ForcedMode)     // 강제모드
                {
                    if (SpdData[LIFT].SPEED > SpdSet[LIFT][SS_FCD].SPEED)
                        SpdData[LIFT].SPEED = SpdSet[LIFT][SS_FCD].SPEED;
                }
            }
        }
  
        _INV_LIFT_STOP_ = 1;
        _INV_LIFT_START_ = 1;
    }
    
    // 하강 중속 버튼  ///////////////////////////////////////////////////////////////////////////////////////////////
    else if (OnManCmd.bit.DNMS)
    {
        _INV_LIFT_MTSEL_ = 1;
        _INV_LIFT_LSUD_ = 0;
        
        if (ST_FCLR12)   // 포크1,2 중앙일때
        {
            tempMM = Lift_MinMm + *pLift_DnPosMm;
            _INV_LIFT_STN_ = 0;
        }
        else            // 포크 OUT 상태
        {               
            if (flg_LStn == 0)
            {
                _INV_LIFT_STN_ = 0;
                if(*pLift_UpPosMm_VRT)//값이 들어있으면 동작
                {
                    if(flg_LRack_level == 2)
                        tempMM = POSI_MM[LIFT][LevNum] + *pLift_UpPosMm_VRT + *pLift_DnPosMm;
                    else
                        tempMM = POSI_MM[LIFT][LevNum] + *pLift_DnPosMm;
                }
                else
                    tempMM = POSI_MM[LIFT][LevNum] + *pLift_DnPosMm;
				
				if(flg_Stn_Part && flg_TStn_Stop)		//주행정위치 + 승강 Up/DN Level 사이
				{
					tempMM = STN_INFO[Stn_Pos_Num].LIFT_MM + *pLift_DnPosMm;   //RHS190809
				}
            }
            else//스테이션 위치
            {  
                //tempMM = STN_INFO[flg_LStn].LIFT_MM + *pLift_DnPosMm;
                tempMM = STN_INFO[Stn_Pos_Num].LIFT_MM + *pLift_DnPosMm;        //RHS190809
                _INV_LIFT_STN_ = 1;
                
            }
        }
        
        if (!flg_ForcedMode)    // 일반모드
        {        
            SpdData[LIFT] = SpdSet[LIFT][SS_MA_M];
        }
        else                    // 강제모드
        {
            SpdData[LIFT] = SpdSet[LIFT][SS_FCD];
            /*
            if (flg_LUPos)
            {
                tempMM = Lift_MinMm + *pLift_DnPosMm;
                _INV_LIFT_STN_ = 0;
                if (LevNum == PosiNumMin[LIFT])
                {
                    tempMM -= 500;
                }
            }
            */
        }
        if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) <= tempMM)    return;
        ////////////////////스테이션이나 랙의 최하단 값 보다 더 작게 되는 경우 방지	RHS221124
		if (!flg_ForcedMode)
		{
			uint16_t tempMinData = STN_INFO[1].LIFT_MM;
			for (uint32_t i = 1; i < ((*pSTN_MAX) + 1) ; i++)
			{
				if((tempMinData > STN_INFO[i].LIFT_MM) && (STN_INFO[i].LIFT_MM != 0))
				{
					tempMinData = STN_INFO[i].LIFT_MM;
				}
			}
			
			for (uint32_t i = 1; i < ((*pPosiNumMax[LIFT]) + 1) ; i++)
			{
				if((tempMinData > POSI_MM[LIFT][i]) && (POSI_MM[LIFT][i] != 0))
				{
					tempMinData = POSI_MM[LIFT][i];
				}
			}
			if(tempMM < (tempMinData + *pLift_DnPosMm))  	return;
		}
		/////////////////
        POS_CONTROL[LIFT] = tempMM;
        
        if (*pCtrlType[LIFT] == 0)       // DOG TYPE
        {
            if (labs(POS_CONTROL[LIFT] - POS_STATE[LIFT]) < ((*pLift_UpPosMm - *pLift_DnPosMm) + *pPosiTolerance[LIFT] + *pPosiTolerance[LIFT]))
            {
                SpdData[LIFT].SPEED = *pCreepSpd[LIFT];
                
                if (flg_ForcedMode)     // 강제모드
                {
                    if (SpdData[LIFT].SPEED > SpdSet[LIFT][SS_FCD].SPEED)
                        SpdData[LIFT].SPEED = SpdSet[LIFT][SS_FCD].SPEED;
                }
            }
        }
        
        _INV_LIFT_STOP_ = 1;
        _INV_LIFT_START_ = 1;
    }
    else{
        //SpdData[LIFT].SPEED = 0;        // 231211 ksh  버튼 예외 Else 조건 추가
    }

    
    
    if (NewManCmd.part.MOVEKEY == 0)
    {
        SpdData[LIFT].SPEED = 0;     
    }
    
    if (!_INV_LIFT_MTTN_ && !NewManCmd.part.MOVEKEY)
    {
        _INV_LIFT_START_ = 0;
        _INV_LIFT_STOP_ = 0;
    }
  
    if (!_INV_LIFT_MTTN_ && ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]  <= POS_CONTROL[LIFT]) && (POS_STATE[LIFT] + *pPosiTolerance[LIFT]  >= POS_CONTROL[LIFT])))
    {
        _INV_LIFT_START_ = 0;
        _INV_LIFT_STOP_ = 0;
    }
}


void TrManualOperation (void)
{
    uint32_t    i;
    int32_t    tempMM;
 
    if (flgLDT) return;
    // 전진 저속 버튼
    if (OnManCmd.bit.FWDLS)
    {        
        _INV_TRAV1_MTSEL_ = 1;
//        MCU_DO.bit.T2EN = 1;
        if (BayNum > *pPosiNumMax[TRAV1])
        {    
            tempMM = Trav_MaxMm;
        }
        else if (BayNum < PosiNumMin[TRAV1])
        {
            tempMM = POSI_MM[TRAV1][PosiNumMin[TRAV1]];
        }
        else if ((POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]) < POSI_MM[TRAV1][BayNum])     // 현재BAY값 정위치 지점보다 작을때 (뒤에 있을 때)
        {
            tempMM = POSI_MM[TRAV1][BayNum];   // 현재 BAY 값을 목적위치로 설정
        }
        else
        {
            if (BayNum < *pPosiNumMax[TRAV1])
            {
                tempMM = POSI_MM[TRAV1][BayNum + 1];
            }
            else    // 현재BAY 값이 최대값일 때
            {
                tempMM = Trav_MaxMm;    // 주행 END 지점을 목적위치로 설정
            }                              
        }
        
        // 스테이션 확인
        for (i = 1; i < ((*pSTN_MAX) + 1) ; i++)
        {
            if (((POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]) < STN_INFO[i].TRAV_MM) && (STN_INFO[i].TRAV_MM < tempMM))
            {
                tempMM = STN_INFO[i].TRAV_MM;
            }
        }
        
        if (!flg_ForcedMode)    // 일반모드
        {
            SpdData[TRAV1] = SpdSet[TRAV1][SS_MA_L];
            if (!ST_FCLR12)    return;
        }
        else                    // 강제모드
        {
            SpdData[TRAV1] = SpdSet[TRAV1][SS_FCD];
            /*  //hsh180711
            if (tempMM == Trav_MaxMm)
            {
                if ((POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]) >= Trav_MaxMm)
                {
                    tempMM = Trav_MaxMm + 50;
                }
            }
            */
        }
        
        if (((POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]) >= tempMM) && ((POS_STATE[TRAV1] - *pPosiTolerance[TRAV1]) <= tempMM)) return;
        
        POS_CONTROL[TRAV1] = tempMM;
        
#ifdef  __USE_MDX_FK                
        InvConStopStart[TRAV1] = 1;
#else                
        _INV_TRAV1_STOP_ = 1;
        _INV_TRAV1_START_ = 1;
#endif
    }    

    // 후진 저속 버튼
    else if (OnManCmd.bit.REVLS)
    {
        _INV_TRAV1_MTSEL_ = 1;
//        MCU_DO.bit.T2EN = 1;
        if (BayNum > *pPosiNumMax[TRAV1])
        {    
            tempMM = POSI_MM[TRAV1][*pPosiNumMax[TRAV1]];
        }
        else if (BayNum < PosiNumMin[TRAV1])
        {
            tempMM = Trav_MinMm; 
        }
        else if ((POS_STATE[TRAV1] - *pPosiTolerance[TRAV1]) > POSI_MM[TRAV1][BayNum])
        {
            tempMM = POSI_MM[TRAV1][BayNum];
        }
        else
        {
            if (BayNum > PosiNumMin[TRAV1])
            {
                tempMM = POSI_MM[TRAV1][BayNum - 1];
            }
            else
            {
                tempMM = Trav_MinMm; 
            }                              
        }
        
        for (i = 1; i < ((*pSTN_MAX) + 1) ; i++)
        {
            if (((POS_STATE[TRAV1]  - *pPosiTolerance[TRAV1]) > STN_INFO[i].TRAV_MM) && (STN_INFO[i].TRAV_MM > tempMM))
            {
                tempMM = STN_INFO[i].TRAV_MM;
            }
        }
        
        if (!flg_ForcedMode)    // 일반모드
        {
            SpdData[TRAV1] = SpdSet[TRAV1][SS_MA_L];
            if (!ST_FCLR12)    return;
        }
        else                    // 강제모드
        {
            SpdData[TRAV1] = SpdSet[TRAV1][SS_FCD];
            /*  //hsh180711
            if (tempMM == Trav_MinMm)
            {
                if ((POS_STATE[TRAV1] - *pPosiTolerance[TRAV1]) <= Trav_MinMm)
                {
                    tempMM = Trav_MinMm - 50;   
                }
            }
            */
        }
        
        if (((POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]) >= tempMM) && ((POS_STATE[TRAV1] - *pPosiTolerance[TRAV1]) <= tempMM)) return;
        
        POS_CONTROL[TRAV1] = tempMM;
        
#ifdef  __USE_MDX_FK                
        InvConStopStart[TRAV1] = 1;
#else                
        _INV_TRAV1_STOP_ = 1;
        _INV_TRAV1_START_ = 1;
#endif        
    }
    
    // 전진 중속 버튼
    else if (OnManCmd.bit.FWDMS)
    {
        _INV_TRAV1_MTSEL_ = 1;
//        MCU_DO.bit.T2EN = 1;
        tempMM = Trav_MaxMm;            
        
        if (!flg_ForcedMode)    // 일반모드
        {        
            SpdData[TRAV1] = SpdSet[TRAV1][SS_MA_M];
            //tempMM = Trav_MaxMm;
            if (!ST_FCLR12)    return;
        }
        else                    // 강제모드
        {
            SpdData[TRAV1] = SpdSet[TRAV1][SS_FCD];
            /* //hsh180711
            if (tempMM == Trav_MaxMm)
            {
                if ((POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]) >= Trav_MaxMm)
                {
                    tempMM = Trav_MaxMm + 50;
                }
            }
            */
        }
        
        
        if (((POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]) >= tempMM) && ((POS_STATE[TRAV1] - *pPosiTolerance[TRAV1]) <= tempMM)) return;
        
        POS_CONTROL[TRAV1] = tempMM;
#ifdef  __USE_MDX_FK                
        InvConStopStart[TRAV1] = 1;
#else                
        _INV_TRAV1_STOP_ = 1;
        _INV_TRAV1_START_ = 1;
#endif
    }
    
    // 후진 중속 버튼
    else if (OnManCmd.bit.REVMS)
    {
        _INV_TRAV1_MTSEL_ = 1;
//        MCU_DO.bit.T2EN = 1;
        tempMM = Trav_MinMm;    
        
        if (!flg_ForcedMode)    // 일반모드
        {       
            SpdData[TRAV1] = SpdSet[TRAV1][SS_MA_M];
            //tempMM = Trav_MinMm;                         // 주행 END 지점을 목적위치로 설정
            if (!ST_FCLR12)    return;
        }
        else                    // 강제모드
        {
            SpdData[TRAV1] = SpdSet[TRAV1][SS_FCD];
            /*  //hsh180711
            if (tempMM == Trav_MinMm)
            {
                if ((POS_STATE[TRAV1] - *pPosiTolerance[TRAV1]) <= Trav_MinMm)
                {
                    tempMM = Trav_MinMm - 50;   
                }
            }
            */
        }
        
        if (((POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]) >= tempMM) && ((POS_STATE[TRAV1] - *pPosiTolerance[TRAV1]) <= tempMM)) return;
        
        POS_CONTROL[TRAV1] = tempMM;
#ifdef  __USE_MDX_FK                
        InvConStopStart[TRAV1] = 1;
#else                
        _INV_TRAV1_STOP_ = 1;
        _INV_TRAV1_START_ = 1;
#endif
    }
#ifdef  __USE_MDX_FK   
    if (_INV_TRAV1_MTSEL_ == 1)
#endif    
    {
        if (NewManCmd.part.MOVEKEY == 0)
        {
            SpdData[TRAV1].SPEED = 0;        
        }
        
        //if (!MDX61B.STATE1[TRAV1].bit.MT_TN && !MDX61B.CONTROL1[TRAV1].bit.START)     MDX61B.CONTROL1[TRAV1].bit.STOP = 0;

        if (!_INV_TRAV1_MTTN_ && !NewManCmd.part.MOVEKEY)
        {
            _INV_TRAV1_START_ = 0;
            _INV_TRAV1_STOP_ = 0;
            InvConStopStart[TRAV1] = 0;
//            MCU_DO.bit.T2EN = 0;
            
        }
        
        if (!_INV_TRAV1_MTTN_ && ((POS_STATE[TRAV1] - *pPosiTolerance[TRAV1]  <= POS_CONTROL[TRAV1]) && (POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]  >= POS_CONTROL[TRAV1])))
        {
            _INV_TRAV1_START_ = 0;
            _INV_TRAV1_STOP_ = 0;
            InvConStopStart[TRAV1] = 0;
//            MCU_DO.bit.T2EN = 0;
        }
    }
    
 #ifdef  __USE_MDX_FK                    
    if (InvConStopStart[TRAV1])
    {
//        if (McRdy[TRAV1] == 1)
        {
            _INV_TRAV1_STOP_ = 1;
            _INV_TRAV1_START_ = 1;
        }
    }
#endif
}


void LtManualOperation2 (void)
{
    static uint32_t flgLtPosOut = 0;
    static uint32_t flgLtPosStop = 0;
    
    if ((!ST_LSU && !ST_LSD) || (ST_LSU && ST_LSD)) flgLtPosOut = 1;
     
    // 상승 저속 //
    if ((ManCmd.bit.UPLS && !flgLtPosStop)
     || (ManCmd.bit.UPMS && ST_LHP && ST_LDU) 
     || (ManCmd.bit.UPMS && !ST_FCLR12)
     || (ManCmd.bit.UPMS && flg_ForcedMode))
    {
        if (!(ST_LHP && ST_LDU && !ST_GOX12 && ST_LSU && !ST_LSD) 
         || !(ST_LHP && ST_LDU && ST_GOX12 && !ST_LSU && ST_LSD)
         || flg_ForcedMode)
        {
            if ((ST_FCLR12) || (!ST_FCLR12 && !flg_LUPos) || (flg_ForcedMode))  
            {
                _INV_LIFT_MTSEL_ = 1;
                //if (SpdData[LIFT].SPEED == SpdSet[LIFT][SS_HOME2].SPEED)
                if (SpdData[LIFT].CODE == SpdSet[LIFT][SS_HOME2C].CODE)
                {
                    _INV_LIFT_JOGP_ = 1;
                }
                SpdData[LIFT] = SpdSet[LIFT][SS_HOME2C];
                _INV_LIFT_STOP_ = 1;
            }
        }
        
        if (((ST_GOX12 == 0) && flgLtPosOut && ST_LSU && !ST_LSD)
         || ((ST_GOX12 == 1) && flgLtPosOut && !ST_LSU && ST_LSD && ((*pflg_FkType & 0x1) == 0))
         || ((ST_GOX12 == 3) && flgLtPosOut && !ST_LSU && ST_LSD && ((*pflg_FkType & 0x1) == 1)) 
         || ((ST_GOX12 == 1) && flgLtPosOut && ((ST_LSU && !ST_LSD) || (!ST_LSU && ST_LSD)))
         || ((ST_GOX12 == 2) && flgLtPosOut && ((ST_LSU && !ST_LSD) || (!ST_LSU && ST_LSD)))
         || (!ST_FCLR12 && flgLtPosOut && ((ST_LSU && !ST_LSD) || (!ST_LSU && ST_LSD))))
        {
            _INV_LIFT_JOGP_ = 0;
            _INV_LIFT_STOP_ = 0;
            SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
            //SpdData[LIFT].SPEED = 0;                
            flgLtPosStop = 1;
        }
    }
    else if (ManCmd.bit.UPMS)   // 상승 중속
    {
        _INV_LIFT_MTSEL_ = 1;
        //if (SpdData[LIFT].SPEED == SpdSet[LIFT][SS_HOME1].SPEED)
        if (SpdData[LIFT].CODE == SpdSet[LIFT][SS_HOME2].CODE)
        {
            _INV_LIFT_JOGP_ = 1;
        }
        SpdData[LIFT] = SpdSet[LIFT][SS_HOME2];
        _INV_LIFT_STOP_ = 1;
    }
    // 하강 저속 //
    else if ((ManCmd.bit.DNLS && !flgLtPosStop)
          || (ManCmd.bit.DNMS && ST_LHP && ST_LDD) 
          || (ManCmd.bit.DNMS && !ST_FCLR12)
          || (ManCmd.bit.DNMS && flg_ForcedMode))
    {
        if (!(ST_LHP && ST_LDD && !ST_GOX12 && ST_LSU && !ST_LSD)
         || !(ST_LHP && ST_LDD && ST_GOX12 && !ST_LSU && ST_LSD)
         || flg_ForcedMode)
        {
            if ((ST_FCLR12) || (!ST_FCLR12 && !flg_LDPos) || (flg_ForcedMode))
            {    
                _INV_LIFT_MTSEL_ = 1;
                //if (SpdData[LIFT].SPEED == SpdSet[LIFT][SS_HOME2].SPEED)
                if (SpdData[LIFT].CODE == SpdSet[LIFT][SS_HOME2C].CODE)
                {
                    _INV_LIFT_JOGN_ = 1;
                }
                SpdData[LIFT] = SpdSet[LIFT][SS_HOME2C];
                _INV_LIFT_STOP_ = 1;
            }
        }
        
        if (((ST_GOX12 == 0) && flgLtPosOut && ST_LSU && !ST_LSD)
         || ((ST_GOX12 == 1) && flgLtPosOut && !ST_LSU && ST_LSD && ((*pflg_FkType & 0x1) == 0))
         || ((ST_GOX12 == 3) && flgLtPosOut && !ST_LSU && ST_LSD && ((*pflg_FkType & 0x1) == 1)) 
         || ((ST_GOX12 == 1) && flgLtPosOut && ((ST_LSU && !ST_LSD) || (!ST_LSU && ST_LSD)))
         || ((ST_GOX12 == 2) && flgLtPosOut && ((ST_LSU && !ST_LSD) || (!ST_LSU && ST_LSD)))
         || (!ST_FCLR12 && flgLtPosOut && ((ST_LSU && !ST_LSD) || (!ST_LSU && ST_LSD))))
        {
            _INV_LIFT_JOGN_ = 0;
            _INV_LIFT_STOP_ = 0;
            SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
            //SpdData[LIFT].SPEED = 0;       
            flgLtPosStop = 1;
        }
    }
    else if (ManCmd.bit.DNMS)   // 하강 중속
    {
        _INV_LIFT_MTSEL_ = 1;
        //if (SpdData[LIFT].SPEED == SpdSet[LIFT][SS_HOME1].SPEED)
        if (SpdData[LIFT].CODE == SpdSet[LIFT][SS_HOME2].CODE)
        {
            _INV_LIFT_JOGN_ = 1;
        }
        SpdData[LIFT] = SpdSet[LIFT][SS_HOME2];
        _INV_LIFT_STOP_ = 1;
    }
    else{
        //SpdData[LIFT].SPEED = 0;        // 231211 ksh  버튼 예외 Else 조건 추가
    }
    
    if (NewManCmd.part.MOVEKEY == 0)
    {
        _INV_LIFT_JOGP_ = 0;
        _INV_LIFT_JOGN_ = 0;
        //_INV_LIFT_STOP_ = 0;
        flgLtPosOut = 0;
    }
    
    if (!_INV_LIFT_MTTN_ && !_INV_LIFT_JOGP_ && !_INV_LIFT_JOGN_)
    {
        _INV_LIFT_STOP_ = 0;
        flgLtPosStop = 0; 
    }
}


void TrManualOperation2 (void)
{
    static uint32_t flgTrPosOut = 0;
    static uint32_t flgTrPosStop = 0;
    
    if (!ST_TSF && !ST_TSR) flgTrPosOut = 1;
    
    if (ST_FCLR12 || flg_ForcedMode)//RHS180705
    {    
//        MCU_DO.bit.T2EN = 1;     //RHS20200201
        if ((ManCmd.bit.FWDLS && !flgTrPosStop) || (ManCmd.bit.FWDMS && ST_THP && ST_TDF))  // 전진 저속
        {  
            if (!(ST_THP && ST_TDF && ST_TSF && ST_TSR))
			{  
				_INV_TRAV1_MTSEL_ = 1;
                
				//if (SpdData[TRAV1].SPEED == SpdSet[TRAV1][SS_HOME2].SPEED)
                if (SpdData[TRAV1].CODE == SpdSet[TRAV1][SS_HOME2].CODE)
				{
					_INV_TRAV1_JOGP_ = 1;
				}
				SpdData[TRAV1] = SpdSet[TRAV1][SS_HOME2];
#ifdef  __USE_MDX_FK                
                InvConStop[TRAV1] = 1;
#else                
                _INV_TRAV1_STOP_ = 1;
#endif                
			}
            
            if (flgTrPosOut && ST_TSF && ST_TSR)
            {
                _INV_TRAV1_JOGP_ = 0;
                flgTrPosStop = 1;
            }
        }
        else if (ManCmd.bit.FWDMS)  // 전진 중속
        {
            _INV_TRAV1_MTSEL_ = 1;
            //if (SpdData[TRAV1].SPEED == SpdSet[TRAV1][SS_HOME1].SPEED)
            if (SpdData[TRAV1].CODE == SpdSet[TRAV1][SS_HOME1].CODE)
            {
                _INV_TRAV1_JOGP_ = 1;
            }
            SpdData[TRAV1] = SpdSet[TRAV1][SS_HOME1];
#ifdef  __USE_MDX_FK                
                InvConStop[TRAV1] = 1;
#else                
                _INV_TRAV1_STOP_ = 1;
#endif
        }
        else if ((ManCmd.bit.REVLS && !flgTrPosStop)  // 후진 저속
              || (ManCmd.bit.REVMS && ST_THP && ST_TDR))
        {
            if (!(ST_THP && ST_TDR && ST_TSF && ST_TSR))
            {
				_INV_TRAV1_MTSEL_ = 1;
				//if (SpdData[TRAV1].SPEED == SpdSet[TRAV1][SS_HOME2].SPEED)
                if (SpdData[TRAV1].CODE == SpdSet[TRAV1][SS_HOME2].CODE)
				{
					_INV_TRAV1_JOGN_ = 1;
				}
				SpdData[TRAV1] = SpdSet[TRAV1][SS_HOME2];
#ifdef  __USE_MDX_FK                
                InvConStop[TRAV1] = 1;
#else                
                _INV_TRAV1_STOP_ = 1;
#endif
			}
            
            if (flgTrPosOut && ST_TSF && ST_TSR)
            {
                _INV_TRAV1_JOGN_ = 0;
                flgTrPosStop = 1;
            }
        }
        else if (ManCmd.bit.REVMS)  // 후진 중속
        {
            _INV_TRAV1_MTSEL_ = 1;
            //if (SpdData[TRAV1].SPEED == SpdSet[TRAV1][SS_MA_M].SPEED)
            if (SpdData[TRAV1].CODE == SpdSet[TRAV1][SS_HOME1].CODE)
            {
                _INV_TRAV1_JOGN_ = 1;
            }
            SpdData[TRAV1] = SpdSet[TRAV1][SS_HOME1];
#ifdef  __USE_MDX_FK                
                InvConStop[TRAV1] = 1;
#else                
                _INV_TRAV1_STOP_ = 1;
#endif
        }
    }
    else
    {
        _INV_TRAV1_JOGP_ = 0;
        _INV_TRAV1_JOGN_ = 0; 
        
    }
    
    if (NewManCmd.part.MOVEKEY == 0)
    {
        _INV_TRAV1_JOGP_ = 0;
        _INV_TRAV1_JOGN_ = 0;
        flgTrPosOut = 0;
//        MCU_DO.bit.T2EN = 0;     //RHS20200201
    }
#ifdef  __USE_MDX_FK
    if (_INV_TRAV1_MTSEL_ == 1)
#endif        
    {
        if (!_INV_TRAV1_MTTN_ && !_INV_TRAV1_JOGP_ && !_INV_TRAV1_JOGN_)
        {
            _INV_TRAV1_STOP_ = 0;
            InvConStop[TRAV1] = 0;
            flgTrPosStop = 0;
        }
    }
        
#ifdef  __USE_MDX_FK                    
    if (InvConStop[TRAV1])
    {
//        if (McRdy[TRAV1] == 1)        //RHS191213
        {
            _INV_TRAV1_STOP_ = 1;
        }
    }
#endif
}

void LtManualOperation3 (void)
{
    int32_t    tempMM;
   
    // 상승 버튼
    if (OnManCmd.bit.UPLS || OnManCmd.bit.UPMS)
    {
        _INV_LIFT_MTSEL_ = 1;
        
        if ((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < (POSI_MM[LIFT][LevNum]))
        {
            tempMM = POSI_MM[LIFT][LevNum];
        }
        else
        {
            if (LevNum != *pPosiNumMax[LIFT])       
            {
                tempMM = POSI_MM[LIFT][LevNum + 1];
            }
            else
            {
                tempMM = POSI_MM[LIFT][*pPosiNumMax[LIFT]];;
            }                              
        }

        for (uint32_t i = 1; i < ((*pSTN_MAX) + 1) ; i++)
        {
            if (((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < STN_INFO[i].LIFT_MM) && (STN_INFO[i].LIFT_MM < tempMM))
            {
                tempMM = STN_INFO[i].LIFT_MM;
            }
        }
    
        if ((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) >= tempMM)    return;
        
        POS_CONTROL[LIFT] = tempMM;
        
        SpdData[LIFT] = SpdSet[LIFT][SS_HOME2];
		
		
        _INV_LIFT_STOP_ = 1;
        _INV_LIFT_START_ = 1;
    }
    
    // 하강 버튼 ///////////////////////////////////////////////////////////////////////////////////////////////
    else if (OnManCmd.bit.DNLS || OnManCmd.bit.DNMS) 
    {
        _INV_LIFT_MTSEL_ = 1;
       

        if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) > POSI_MM[LIFT][LevNum])
        {
            tempMM = POSI_MM[LIFT][LevNum];
        }
        else
        {
            if (LevNum != 1)
            {
                tempMM = POSI_MM[LIFT][LevNum-1];
            }
            else
            {
                tempMM = POSI_MM[LIFT][PosiNumMin[LIFT]];
            }                              
        }
               
        for (uint32_t i = 1; i < ((*pSTN_MAX) + 1) ; i++)
        {
            if (((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) > STN_INFO[i].LIFT_MM) && (STN_INFO[i].LIFT_MM > tempMM))
            {
                tempMM = STN_INFO[i].LIFT_MM;
            }
        }    
               
        if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) <= tempMM)    return;
        
        POS_CONTROL[LIFT] = tempMM;
        
        SpdData[LIFT] = SpdSet[LIFT][SS_HOME2];
       
        _INV_LIFT_STOP_ = 1;
        _INV_LIFT_START_ = 1;
    }
    else{
        //SpdData[LIFT].SPEED = 0;        // 231211 ksh  버튼 예외 Else 조건 추가
    }
    
   
    if (NewManCmd.part.MOVEKEY == 0)
    {
        SpdData[LIFT].SPEED = 0;     
    }
    
    if (!_INV_LIFT_MTTN_ && !NewManCmd.part.MOVEKEY)
    {
        _INV_LIFT_START_ = 0;
        _INV_LIFT_STOP_ = 0;
    }
  
    if (!_INV_LIFT_MTTN_ && ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]  <= POS_CONTROL[LIFT]) && (POS_STATE[LIFT] + *pPosiTolerance[LIFT]  >= POS_CONTROL[LIFT])))
    {
        _INV_LIFT_START_ = 0;
        _INV_LIFT_STOP_ = 0;
    }
}


void TrManualOperation3 (void)
{
    uint32_t    i;
    int32_t    tempMM;
 
    // 전진 버튼
    if (OnManCmd.bit.FWDLS || OnManCmd.bit.FWDMS)
    {        
        _INV_TRAV1_MTSEL_ = 1;
//        MCU_DO.bit.T2EN = 1;     //RHS20200201
        if ((POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]) < POSI_MM[TRAV1][BayNum])     // 현재BAY값 정위치 지점보다 작을때 (뒤에 있을 때)
        {
            tempMM = POSI_MM[TRAV1][BayNum];   // 현재 BAY 값을 목적위치로 설정
        }
        else
        {
            if (BayNum != *pPosiNumMax[TRAV1])
            {
                tempMM = POSI_MM[TRAV1][BayNum + 1];
            }
            else    // 현재BAY 값이 최대값일 때
            {
                tempMM = Trav_MaxMm;    // 주행 END 지점을 목적위치로 설정
            }                              
        }
        
        // 스테이션 확인
        for (i = 1; i < ((*pSTN_MAX) + 1) ; i++)
        {
            if (((POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]) < STN_INFO[i].TRAV_MM) && (STN_INFO[i].TRAV_MM < tempMM))
            {
                tempMM = STN_INFO[i].TRAV_MM;
            }
        }
       
        if (((POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]) >= tempMM) && ((POS_STATE[TRAV1] - *pPosiTolerance[TRAV1]) <= tempMM)) return;
        
        POS_CONTROL[TRAV1] = tempMM;
        
        SpdData[TRAV1] = SpdSet[TRAV1][SS_HOME2];
        
#ifdef  __USE_MDX_FK                
        InvConStopStart[TRAV1] = 1;
#else                
        _INV_TRAV1_STOP_ = 1;
        _INV_TRAV1_START_ = 1;
#endif
    }    

    // 후진 저속 버튼
    else if (OnManCmd.bit.REVLS || OnManCmd.bit.REVMS)
    {
        _INV_TRAV1_MTSEL_ = 1;
//        MCU_DO.bit.T2EN = 1;     //RHS20200201
        if ((POS_STATE[TRAV1] - *pPosiTolerance[TRAV1]) > POSI_MM[TRAV1][BayNum])
        {
            tempMM = POSI_MM[TRAV1][BayNum];
        }
        else
        {
            if (BayNum != PosiNumMin[TRAV1])
            {
                tempMM = POSI_MM[TRAV1][BayNum - 1];
            }
            else
            {
                tempMM = Trav_MinMm; 
            }                              
        }
        
        for (i = 1; i < ((*pSTN_MAX) + 1) ; i++)
        {
            if (((POS_STATE[TRAV1]  - *pPosiTolerance[TRAV1]) > STN_INFO[i].TRAV_MM) && (STN_INFO[i].TRAV_MM > tempMM))
            {
                tempMM = STN_INFO[i].TRAV_MM;
            }
        }
        
        if (((POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]) >= tempMM) && ((POS_STATE[TRAV1] - *pPosiTolerance[TRAV1]) <= tempMM)) return;

        POS_CONTROL[TRAV1] = tempMM;
        
        SpdData[TRAV1] = SpdSet[TRAV1][SS_HOME2];
                
#ifdef  __USE_MDX_FK                
        InvConStopStart[TRAV1] = 1;
#else                
        _INV_TRAV1_STOP_ = 1;
        _INV_TRAV1_START_ = 1;
#endif
    }
   
#ifdef  __USE_MDX_FK   
    if (_INV_TRAV1_MTSEL_ == 1)
#endif    
    {
        if (NewManCmd.part.MOVEKEY == 0)
        {
            SpdData[TRAV1].SPEED = 0;        
        }
        
        //if (!MDX61B.STATE1[TRAV1].bit.MT_TN && !MDX61B.CONTROL1[TRAV1].bit.START)     MDX61B.CONTROL1[TRAV1].bit.STOP = 0;

        if (!_INV_TRAV1_MTTN_ && !NewManCmd.part.MOVEKEY)
        {
            _INV_TRAV1_START_ = 0;
            _INV_TRAV1_STOP_ = 0;
            InvConStopStart[TRAV1] = 0;
//            MCU_DO.bit.T2EN = 0;     //RHS20200201
            
        }
        
        if (!_INV_TRAV1_MTTN_ && ((POS_STATE[TRAV1] - *pPosiTolerance[TRAV1]  <= POS_CONTROL[TRAV1]) && (POS_STATE[TRAV1] + *pPosiTolerance[TRAV1]  >= POS_CONTROL[TRAV1])))
        {
            _INV_TRAV1_START_ = 0;
            _INV_TRAV1_STOP_ = 0;
            InvConStopStart[TRAV1] = 0;
//            MCU_DO.bit.T2EN = 0;     //RHS20200201
        }
    }
    
 #ifdef  __USE_MDX_FK                    
    if (InvConStopStart[TRAV1])
    {
//        if (McRdy[TRAV1] == 1)
        {
            _INV_TRAV1_STOP_ = 1;
            _INV_TRAV1_START_ = 1;
        }
    }
#endif    
    
}

void LtManualOperation_MdxDog1 (void)
{
    int32_t    tempMM;
    int32_t    tempMM_A;
    int32_t    tempMM_B;
   
    // 상승 저속 버튼
    if (OnManCmd.bit.UPLS)
    {
        if (flgLDT) return;
        _INV_LIFT_MTSEL_ = 1;

        if (ST_FCLR12 || flg_ForcedMode)   // 포크1,2 중앙, 강제모드 일때 (상/하위치 정지)
        {
            if (!flg_ForcedMode)    // 일반모드
            {                
                switch (ST_GOX12)
                {
                    case    0 :     // 포크1,2 화물 무   - 하위치 정지
                        tempMM_A = *pLift_DnPosMm;
                        tempMM_B = *pLift_DnPosMm;
                        break;
                
                    case    1 :     // 포크 1 or 2 화물 유   - 하위치, 상위치 정지
                    case    2 :
                         if (*pflg_FkType & 0x1)  // 1: TWIN FORK  0: SINGLE FORK
                         {
                            tempMM_A = *pLift_DnPosMm;
                            tempMM_B = *pLift_UpPosMm;
                         }
                         else               // SINGLE FORK
                         {
                            tempMM_A = *pLift_UpPosMm;
                            tempMM_B = *pLift_UpPosMm;
                         }
                        break;
                
                    case    3 :     // 포크 1,2 화물 유  - 상위치 정지
                        tempMM_A = *pLift_UpPosMm;
                        tempMM_B = *pLift_UpPosMm;
                        break;
                }
            }
            else                    // 강제모드
            {
                tempMM_A = *pLift_DnPosMm;       // 강제모드일 경우 항상 상,하위치 모두 정지
                tempMM_B = *pLift_UpPosMm;    
            }
            
            if ((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < (POSI_MM[LIFT][LevNum] + tempMM_A))
            {
                tempMM = POSI_MM[LIFT][LevNum] + tempMM_A;
                if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
                else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
            }
            else if ((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < (POSI_MM[LIFT][LevNum] + tempMM_B))
            {
                tempMM = POSI_MM[LIFT][LevNum] + tempMM_B;
                if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
                else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
            }
            else
            {
                if (LevNum != *pPosiNumMax[LIFT])       // 다르면아니고 작으면 일듯.. ksh
                {
                    tempMM = POSI_MM[LIFT][LevNum + 1] + tempMM_A;
                    if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
                    else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
                }
                else
                {
                    tempMM = Lift_MaxMm + tempMM_B; // 추가 검토 필요
                    if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
                    else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
                }                              
            }
   
            _INV_LIFT_STN_ = 0;    // 도그방식    

            for (uint32_t i = 1; i < ((*pSTN_MAX) + 1) ; i++)
            {
                if (((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < (STN_INFO[i].LIFT_MM + tempMM_A)) && ((STN_INFO[i].LIFT_MM + tempMM_A) < tempMM))
                {
                    tempMM = STN_INFO[i].LIFT_MM + tempMM_A;
                    if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
                    else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
                    _INV_LIFT_STN_ = 1;    // 도그방식
                }
                else if (((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < (STN_INFO[i].LIFT_MM + tempMM_B)) && ((STN_INFO[i].LIFT_MM + tempMM_B) < tempMM))
                {
                    tempMM = STN_INFO[i].LIFT_MM + tempMM_B;
                    if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
                    else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
                    _INV_LIFT_STN_ = 1;    // 도그방식             
                }
            }
        }
        else    // 일반모드의 포크 OUT 상태
        {
            if (StnNum[0] == 0)
            {
                tempMM = POSI_MM[LIFT][LevNum] + *pLift_UpPosMm;
                _INV_LIFT_STN_ = 0;
            }
            else
            {
                tempMM = STN_INFO[StnNum[0]].LIFT_MM + *pLift_UpPosMm;   
                _INV_LIFT_STN_ = 1;
            }
            _INV_LIFT_LSUD_ = 1;                   // 상위치 (도그방식)
        }
/*  //hsh180711        
        if (flg_ForcedMode)    // 강제모드
        {
            if ((LevNum == *pPosiNumMax[LIFT]) && flg_LUPos)
            {
                tempMM = Lift_MaxMm + *pLift_UpPosMm + 50;   
                _INV_LIFT_STN_ = 0;
            }
        }
*/        
        if ((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) >= tempMM)    return;
        
        POS_CONTROL[LIFT] = tempMM;
        
        if (!flg_ForcedMode)    // 일반모드
        {        
            SpdData[LIFT] = SpdSet[LIFT][SS_MA_L];
            
            if (labs(POS_CONTROL[LIFT] - POS_STATE[LIFT]) < ((*pLift_UpPosMm - *pLift_DnPosMm) + *pPosiTolerance[LIFT] + *pPosiTolerance[LIFT]))
            {
                SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
            }            
            else if (labs(POS_CONTROL[LIFT] - POS_STATE[LIFT]) < *pCreepMm[LIFT])
            {
                SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
            }
        }
        else                    // 강제모드
        {
            //SpdData[LIFT] = SpdSet[LIFT][SS_FCD];   //hsh180711
            SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];   //hsh180711
        }

        LtMdxDogProcStart = 1;
    }
    
    // 하강 저속 버튼 ///////////////////////////////////////////////////////////////////////////////////////////////
    else if (OnManCmd.bit.DNLS)
    {
        _INV_LIFT_MTSEL_ = 1;
        if (ST_FCLR12 || flg_ForcedMode)   // 포크1,2 중앙, 강제모드 일때
        {
            if (!flg_ForcedMode)
            {
                switch (ST_GOX12)  // 일반모드
                {
                    case    0 :     // 포크1,2 화물 무   - 하위치 정지
                        tempMM_A = *pLift_DnPosMm;
                        tempMM_B = *pLift_DnPosMm;
                        break;
                
                    case    1 :     // 포크 1 or 2 화물 유   - 하위치, 상위치 정지
                    case    2 :
                         if (*pflg_FkType & 0x1)  // TWIN FORK
                         {
                            tempMM_A = *pLift_DnPosMm;
                            tempMM_B = *pLift_UpPosMm;
                         }
                         else               // SINGLE FORK
                         {
                            tempMM_A = *pLift_UpPosMm;
                            tempMM_B = *pLift_UpPosMm;
                         }
                        break;
                
                    case    3 :     // 포크 1,2 화물 유  - 상위치 정지
                        tempMM_A = *pLift_UpPosMm;
                        tempMM_B = *pLift_UpPosMm;
                        break;
                }
            }
            else                            // 강제모드
            {
                tempMM_A = *pLift_DnPosMm;
                tempMM_B = *pLift_UpPosMm;
            }

            if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) > (POSI_MM[LIFT][LevNum] + tempMM_B))
            {
                tempMM = POSI_MM[LIFT][LevNum] + tempMM_B;
                if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
                else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
            }
            else if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) > (POSI_MM[LIFT][LevNum] + tempMM_A))
            {
                tempMM = POSI_MM[LIFT][LevNum] + tempMM_A;
                if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
                else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
            }
            else
            {
                if (LevNum != 1)
                {
                    tempMM = POSI_MM[LIFT][LevNum-1] + tempMM_B;
                    if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
                    else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
                }
                else
                {
                    tempMM = Lift_MinMm + tempMM_A;
                    if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
                    else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
                }                              
            }
               
            _INV_LIFT_STN_ = 0;    // 도그방식    
            
            for (uint32_t i = 1; i < ((*pSTN_MAX) + 1) ; i++)
            {
                if (((POS_STATE[LIFT] - *pPosiTolerance[LIFT])> (STN_INFO[i].LIFT_MM + tempMM_B)) && ((STN_INFO[i].LIFT_MM + tempMM_B) > tempMM))
                {
                    tempMM = STN_INFO[i].LIFT_MM + tempMM_B;
                    if (tempMM_B == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
                    else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
                    _INV_LIFT_STN_ = 1;    // 도그방식    
                }
                else if (((POS_STATE[LIFT] - *pPosiTolerance[LIFT])> (STN_INFO[i].LIFT_MM + tempMM_A)) && ((STN_INFO[i].LIFT_MM + tempMM_A) > tempMM))
                {
                    tempMM = STN_INFO[i].LIFT_MM + tempMM_A;
                    if (tempMM_A == *pLift_DnPosMm) _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)
                    else                            _INV_LIFT_LSUD_ = 1;   // 상위치 (도그방식)
                    _INV_LIFT_STN_ = 1;    // 도그방식    
                }
            }    
        }
        else    // 포크 OUT 상태
        { 
            if (StnNum[0] == 0)
            {
                tempMM = POSI_MM[LIFT][LevNum] + *pLift_DnPosMm;
                _INV_LIFT_STN_ = 0;    // 도그방식  
            }
            else
            {
                tempMM = STN_INFO[StnNum[0]].LIFT_MM + *pLift_DnPosMm;   
                _INV_LIFT_STN_ = 1;
            }  
            _INV_LIFT_LSUD_ = 0;   // 하위치 (도그방식)                 
        }
/*  //hsh180711       
        if (flg_ForcedMode)     // 강제모드
        {
            if ((LevNum == PosiNumMin[LIFT]) && flg_LDPos)
            {
                tempMM = Lift_MinMm + *pLift_DnPosMm - 50;   
                _INV_LIFT_STN_ = 0;
            }
        }       
*/        
        if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) <= tempMM)    return;
        
        POS_CONTROL[LIFT] = tempMM;
        
        if (!flg_ForcedMode)    // 일반모드
        {        
            SpdData[LIFT] = SpdSet[LIFT][SS_MA_L];
            
            if (*pCtrlType[LIFT] == 0)       // DOG TYPE
            {
                if (labs(POS_CONTROL[LIFT] - POS_STATE[LIFT]) < ((*pLift_UpPosMm - *pLift_DnPosMm) + *pPosiTolerance[LIFT] + *pPosiTolerance[LIFT]))
                {
                    SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
                }
                else if (labs(POS_CONTROL[LIFT] - POS_STATE[LIFT]) < *pCreepMm[LIFT])
                {
                    SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
                }
            }
        }
        else                    // 강제모드
        {
            //SpdData[LIFT] = SpdSet[LIFT][SS_FCD];   //hsh180711
            SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];   //hsh180711
        }         
       
        LtMdxDogProcStart = 1;
    }
    
    // 상승 중속 버튼 ///////////////////////////////////////////////////////////////////////////////////////////////
    else if (OnManCmd.bit.UPMS)
    { 
        if (flgLDT) return;
        _INV_LIFT_MTSEL_ = 1;
        _INV_LIFT_LSUD_ = 1;                   // 상위치 (도그방식)
        
        if (ST_FCLR12)   // 포크1,2 중앙일때
        {
            tempMM = Lift_MaxMm + *pLift_UpPosMm;    // 상승 END 지점을 목적위치로 설정
            _INV_LIFT_STN_ = 0;
        }
        else            // 포크 OUT 상태
        {               
            if (StnNum[0] == 0)
            {
                tempMM = POSI_MM[LIFT][LevNum] + *pLift_UpPosMm;
                _INV_LIFT_STN_ = 0;
            }
            else
            {
                tempMM = STN_INFO[StnNum[0]].LIFT_MM + *pLift_UpPosMm;
                _INV_LIFT_STN_ = 1;
            }
        }
                      
        if ((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) >= tempMM) return;
        
        POS_CONTROL[LIFT] = tempMM;
	        
        if (!flg_ForcedMode)    // 일반모드
        {        
            SpdData[LIFT] = SpdSet[LIFT][SS_MA_M];

            if (*pCtrlType[LIFT] == 0)       // DOG TYPE
            {
                if (labs(POS_CONTROL[LIFT] - POS_STATE[LIFT]) < ((*pLift_UpPosMm - *pLift_DnPosMm) + *pPosiTolerance[LIFT] + *pPosiTolerance[LIFT]))
                {
                    SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
                }
                else if (labs(POS_CONTROL[LIFT] - POS_STATE[LIFT]) < *pCreepMm[LIFT])
                {
                    SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
                }                  
            }            
        }
        else                    // 강제모드
        {
            //SpdData[LIFT] = SpdSet[LIFT][SS_FCD];   //hsh180711
            SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];   //hsh180711
        }
  
        LtMdxDogProcStart = 1;
    }
    
    // 하강 중속 버튼  ///////////////////////////////////////////////////////////////////////////////////////////////
    else if (OnManCmd.bit.DNMS)
    {
        _INV_LIFT_MTSEL_ = 1;
        _INV_LIFT_LSUD_ = 0;
        
        if (ST_FCLR12)   // 포크1,2 중앙일때
        {
            tempMM = Lift_MinMm + *pLift_DnPosMm;
            _INV_LIFT_STN_ = 0;
        }
        else            // 포크 OUT 상태
        {               
            if (StnNum[0] == 0)
            {
                tempMM = POSI_MM[LIFT][LevNum] + *pLift_DnPosMm;
                _INV_LIFT_STN_ = 0;
            }
            else
            {
                tempMM = STN_INFO[StnNum[0]].LIFT_MM + *pLift_DnPosMm;
                _INV_LIFT_STN_ = 1;
            }
        }      
        
        if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) <= tempMM)    return;
        
        POS_CONTROL[LIFT] = tempMM;
        
        if (!flg_ForcedMode)    // 일반모드
        {        
            SpdData[LIFT] = SpdSet[LIFT][SS_MA_M];
            if (*pCtrlType[LIFT] == 0)       // DOG TYPE
            {
                if (labs(POS_CONTROL[LIFT] - POS_STATE[LIFT]) < ((*pLift_UpPosMm - *pLift_DnPosMm) + *pPosiTolerance[LIFT] + *pPosiTolerance[LIFT]))
                {
                    SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
                }
                else if (labs(POS_CONTROL[LIFT] - POS_STATE[LIFT]) < *pCreepMm[LIFT])
                {
                    SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
                }                 
            }
        }
        else                    // 강제모드
        {
            //SpdData[LIFT] = SpdSet[LIFT][SS_FCD];   //hsh180711
            SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];   //hsh180711
        }
        
        LtMdxDogProcStart = 1;
    }

    if (NewManCmd.part.MOVEKEY == 0)
    {
        LtMdxDogProcStart = 0;
        _INV_LIFT_START_ = 0;
        _INV_LIFT_STOP_ = 0;      
    }
}


void LtManualOperation_MdxDog2 (void)
{
    static uint32_t flgLtPosOut = 0;
    static uint32_t flgLtPosStop = 0;
    
    if ((!ST_LSU && !ST_LSD) || (ST_LSU && ST_LSD))
	{
		flgLtPosOut = 1;
		cntLtCrpStop = 0;
	}
     
    // 상승 저속 //
    if ((ManCmd.bit.UPLS && !flgLtPosStop)
     || (ManCmd.bit.UPMS && ST_LHP && ST_LDU && !flgLtPosStop) 
     || (ManCmd.bit.UPMS && !ST_FCLR12)
     || (ManCmd.bit.UPMS && flg_ForcedMode))
    {
        if (!(ST_LHP && ST_LDU && !ST_GOX12 && ST_LSU && !ST_LSD) 
         || !(ST_LHP && ST_LDU && ST_GOX12 && !ST_LSU && ST_LSD)
         || flg_ForcedMode)
        {
            if ((ST_FCLR12) || (!ST_FCLR12 && !flg_LUPos) || (flg_ForcedMode))  
            {
                _INV_LIFT_MTSEL_ = 1;
                //if (SpdData[LIFT].SPEED == SpdSet[LIFT][SS_HOME2].SPEED)
                if (SpdData[LIFT].CODE == SpdSet[LIFT][SS_HOME2C].CODE)
                {
                    _INV_LIFT_JOGP_ = 1;
                }
                SpdData[LIFT] = SpdSet[LIFT][SS_HOME2C];
                _INV_LIFT_STOP_ = 1;
            }
        }
        
        if (((ST_GOX12 == 0) && flgLtPosOut && ST_LSU && !ST_LSD)
         || ((ST_GOX12 == 1) && flgLtPosOut && !ST_LSU && ST_LSD && ((*pflg_FkType & 0x1) == 0))
         || ((ST_GOX12 == 3) && flgLtPosOut && !ST_LSU && ST_LSD && ((*pflg_FkType & 0x1) == 1)) 
         || ((ST_GOX12 == 1) && flgLtPosOut && ((ST_LSU && !ST_LSD) || (!ST_LSU && ST_LSD)))
         || ((ST_GOX12 == 2) && flgLtPosOut && ((ST_LSU && !ST_LSD) || (!ST_LSU && ST_LSD)))
         || (!ST_FCLR12 && flgLtPosOut && ((ST_LSU && !ST_LSD) || (!ST_LSU && ST_LSD))))
        {
			SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
			if (cntLtCrpStop++ > *pLtCreepStopDly)//2)      // hsh183013
			{
				_INV_LIFT_JOGP_ = 0;
				_INV_LIFT_STOP_ = 0;
				cntLtCrpStop = 0;		
				flgLtPosStop = 1;
			}
        }
    }
    else if (ManCmd.bit.UPMS && !flgLtPosStop)   // 상승 중속
    {
        _INV_LIFT_MTSEL_ = 1;
        //if (SpdData[LIFT].SPEED == SpdSet[LIFT][SS_HOME1].SPEED)
        if (SpdData[LIFT].CODE == SpdSet[LIFT][SS_HOME2].CODE)
        {
            _INV_LIFT_JOGP_ = 1;
        }
        SpdData[LIFT] = SpdSet[LIFT][SS_HOME2];
        _INV_LIFT_STOP_ = 1;
    }
    // 하강 저속 //
    else if ((ManCmd.bit.DNLS && !flgLtPosStop)
          || (ManCmd.bit.DNMS && ST_LHP && ST_LDD && !flgLtPosStop)     //hsh183015
          || (ManCmd.bit.DNMS && !ST_FCLR12)
          || (ManCmd.bit.DNMS && flg_ForcedMode))
    {
        if (!(ST_LHP && ST_LDD && !ST_GOX12 && ST_LSU && !ST_LSD)
         || !(ST_LHP && ST_LDD && ST_GOX12 && !ST_LSU && ST_LSD)
         || flg_ForcedMode)
        {
            if ((ST_FCLR12) || (!ST_FCLR12 && !flg_LDPos) || (flg_ForcedMode))
            {    
                _INV_LIFT_MTSEL_ = 1;
                //if (SpdData[LIFT].SPEED == SpdSet[LIFT][SS_HOME2].SPEED)
                if (SpdData[LIFT].CODE == SpdSet[LIFT][SS_HOME2C].CODE)
                {
                    _INV_LIFT_JOGN_ = 1;
                }
                SpdData[LIFT] = SpdSet[LIFT][SS_HOME2C];
                _INV_LIFT_STOP_ = 1;
            }
        }
        
        if (((ST_GOX12 == 0) && flgLtPosOut && ST_LSU && !ST_LSD)
         || ((ST_GOX12 == 1) && flgLtPosOut && !ST_LSU && ST_LSD && ((*pflg_FkType & 0x1) == 0))
         || ((ST_GOX12 == 3) && flgLtPosOut && !ST_LSU && ST_LSD && ((*pflg_FkType & 0x1) == 1)) 
         || ((ST_GOX12 == 1) && flgLtPosOut && ((ST_LSU && !ST_LSD) || (!ST_LSU && ST_LSD)))
         || ((ST_GOX12 == 2) && flgLtPosOut && ((ST_LSU && !ST_LSD) || (!ST_LSU && ST_LSD)))
         || (!ST_FCLR12 && flgLtPosOut && ((ST_LSU && !ST_LSD) || (!ST_LSU && ST_LSD))))
        {
            SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
         	
			if (cntLtCrpStop++ > *pLtCreepStopDly)//2)      //hsh180313
			{
				_INV_LIFT_JOGN_ = 0;
				_INV_LIFT_STOP_ = 0;
				cntLtCrpStop = 0;		
				flgLtPosStop = 1;
			}
        }
    }
    else if (ManCmd.bit.DNMS && !flgLtPosStop)   // 하강 중속   //hsh180315
    {
        _INV_LIFT_MTSEL_ = 1;
        //if (SpdData[LIFT].SPEED == SpdSet[LIFT][SS_HOME1].SPEED)
        if (SpdData[LIFT].CODE == SpdSet[LIFT][SS_HOME2].CODE)
        {
            _INV_LIFT_JOGN_ = 1;
        }
        SpdData[LIFT] = SpdSet[LIFT][SS_HOME2];
        _INV_LIFT_STOP_ = 1;
    }
    
    if (NewManCmd.part.MOVEKEY == 0)
    {
        _INV_LIFT_JOGP_ = 0;
        _INV_LIFT_JOGN_ = 0;
        //_INV_LIFT_STOP_ = 0;
        flgLtPosOut = 0;
    }
    
    if (!_INV_LIFT_MTTN_ && !_INV_LIFT_JOGP_ && !_INV_LIFT_JOGN_)
    {
        _INV_LIFT_STOP_ = 0;
        flgLtPosStop = 0; 
    }
}


void LtManualOperation_MdxDog3 (void)
{
    int32_t    tempMM;
   
    // 상승 버튼
    if (OnManCmd.bit.UPLS || OnManCmd.bit.UPMS)
    {
        _INV_LIFT_MTSEL_ = 1;
        
        if ((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < (POSI_MM[LIFT][LevNum]))
        {
            tempMM = POSI_MM[LIFT][LevNum];
        }
        else
        {
            if (LevNum != *pPosiNumMax[LIFT])       
            {
                tempMM = POSI_MM[LIFT][LevNum + 1];
            }
            else
            {
                tempMM = POSI_MM[LIFT][*pPosiNumMax[LIFT]];;
            }                              
        }

        for (uint32_t i = 1; i < ((*pSTN_MAX) + 1) ; i++)
        {
            if (((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) < STN_INFO[i].LIFT_MM) && (STN_INFO[i].LIFT_MM < tempMM))
            {
                tempMM = STN_INFO[i].LIFT_MM;
            }
        }
    
        if ((POS_STATE[LIFT] + *pPosiTolerance[LIFT]) >= tempMM)    return;
        
        POS_CONTROL[LIFT] = tempMM;
        
        SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
		
        LtMdxDogProcStart = 1;
    }
    
    // 하강 버튼 ///////////////////////////////////////////////////////////////////////////////////////////////
    else if (OnManCmd.bit.DNLS || OnManCmd.bit.DNMS) 
    {
        _INV_LIFT_MTSEL_ = 1;
       

        if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) > POSI_MM[LIFT][LevNum])
        {
            tempMM = POSI_MM[LIFT][LevNum];
        }
        else
        {
            if (LevNum != 1)
            {
                tempMM = POSI_MM[LIFT][LevNum-1];
            }
            else
            {
                tempMM = POSI_MM[LIFT][PosiNumMin[LIFT]];
            }                              
        }
               
        for (uint32_t i = 1; i < ((*pSTN_MAX) + 1) ; i++)
        {
            if (((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) > STN_INFO[i].LIFT_MM) && (STN_INFO[i].LIFT_MM > tempMM))
            {
                tempMM = STN_INFO[i].LIFT_MM;
            }
        }    
               
        if ((POS_STATE[LIFT] - *pPosiTolerance[LIFT]) <= tempMM)    return;
        
        POS_CONTROL[LIFT] = tempMM;
        
        SpdData[LIFT] = SpdSet[LIFT][SS_HOME2];
       
        LtMdxDogProcStart = 1;
    }
    
   
    if (NewManCmd.part.MOVEKEY == 0)
    {
        LtMdxDogProcStart = 0;
        _INV_LIFT_START_ = 0;
        _INV_LIFT_STOP_ = 0;      
    }
    
}


void ManualOperation_SetupMode (void)
{
#ifdef  __USE_MDX   
    
    MDX61B.CONTROL2[LIFT].part.ACC_MSEC = 1000;
    MDX61B.CONTROL2[LIFT].part.DEC_MSEC = 1000;
    MDX61B.CONTROL2[TRAV1].part.ACC_MSEC = 3000;
    MDX61B.CONTROL2[TRAV1].part.DEC_MSEC = 3000;
    
    if (ManCmd.bit.FWDLS)   // 전진 저속
    {  
        if (MDX61B.CONTROL2[TRAV1].part.SPEED == 1)
        {
            MDX61B.CONTROL1[TRAV1].bit.JOG_P = 1;
        }
        MDX61B.CONTROL2[TRAV1].part.SPEED = 1;
        MDX61B.CONTROL1[TRAV1].bit.STOP = 1;
    }    
    else if (ManCmd.bit.FWDMS)  // 전진 중속
    {
        if (MDX61B.CONTROL2[TRAV1].part.SPEED == 5)
        {
            MDX61B.CONTROL1[TRAV1].bit.JOG_P = 1;
        }
        MDX61B.CONTROL2[TRAV1].part.SPEED = 5;
        MDX61B.CONTROL1[TRAV1].bit.STOP = 1;
    }
    else if (ManCmd.bit.REVLS)  // 후진 저속
    {
        if (MDX61B.CONTROL2[TRAV1].part.SPEED == 1)
        {
            MDX61B.CONTROL1[TRAV1].bit.JOG_N = 1;
        }
        MDX61B.CONTROL2[TRAV1].part.SPEED = 1;
        MDX61B.CONTROL1[TRAV1].bit.STOP = 1;
    }
    else if (ManCmd.bit.REVMS)  // 후진 중속
    {
        if (MDX61B.CONTROL2[TRAV1].part.SPEED == 5)
        {
            MDX61B.CONTROL1[TRAV1].bit.JOG_N = 1;
        }
        MDX61B.CONTROL2[TRAV1].part.SPEED = 5;
        MDX61B.CONTROL1[TRAV1].bit.STOP = 1;
    }
    else if (ManCmd.bit.UPLS)   // 상승 저속
    {
        if (MDX61B.CONTROL2[LIFT].part.SPEED == 1)
        {
            MDX61B.CONTROL1[LIFT].bit.JOG_P = 1;
        }
        MDX61B.CONTROL2[LIFT].part.SPEED = 1;
        MDX61B.CONTROL1[LIFT].bit.STOP = 1;
    }
    else if (ManCmd.bit.UPMS)   // 상승 중속
    {
        if (MDX61B.CONTROL2[LIFT].part.SPEED == 5)
        {
            MDX61B.CONTROL1[LIFT].bit.JOG_P = 1;
        }
        MDX61B.CONTROL2[LIFT].part.SPEED = 5;
        MDX61B.CONTROL1[LIFT].bit.STOP = 1;
    }
    else if (ManCmd.bit.DNLS)   // 하강 저속
    {
        if (MDX61B.CONTROL2[LIFT].part.SPEED == 1)
        {
            MDX61B.CONTROL1[LIFT].bit.JOG_N = 1;
        }
        MDX61B.CONTROL2[LIFT].part.SPEED = 1;
        MDX61B.CONTROL1[LIFT].bit.STOP = 1;
    }
    else if (ManCmd.bit.DNMS)   // 하강 중속
    {
        if (MDX61B.CONTROL2[LIFT].part.SPEED == 5)
        {
            MDX61B.CONTROL1[LIFT].bit.JOG_N = 1;
        }
        MDX61B.CONTROL2[LIFT].part.SPEED = 5;
        MDX61B.CONTROL1[LIFT].bit.STOP = 1;
    }
    
    if (NewManCmd.part.MOVEKEY == 0)
    {
        MDX61B.CONTROL1[LIFT].bit.JOG_P = 0;
        MDX61B.CONTROL1[LIFT].bit.JOG_N = 0;
        MDX61B.CONTROL1[TRAV1].bit.JOG_P = 0;
        MDX61B.CONTROL1[TRAV1].bit.JOG_N = 0; 
    }

    if (!MDX61B.STATE1[LIFT].bit.MT_TN && !MDX61B.CONTROL1[LIFT].bit.JOG_P && !MDX61B.CONTROL1[LIFT].bit.JOG_N)        MDX61B.CONTROL1[LIFT].bit.STOP = 0;
    if (!MDX61B.STATE1[TRAV1].bit.MT_TN && !MDX61B.CONTROL1[TRAV1].bit.JOG_P && !MDX61B.CONTROL1[TRAV1].bit.JOG_N)     MDX61B.CONTROL1[TRAV1].bit.STOP = 0; 

#else
 
    if (ST_FCLR12)
    {    
        if (ManCmd.bit.FWDLS)       // 전진 저속
        {  
            _INV_TRAV1_MTSEL_ = 1;
            if (SpdData[TRAV1].SPEED == SpdSet[TRAV1][SS_MA_L].SPEED)
            {
                _INV_TRAV1_JOGP_ = 1;
            }
            SpdData[TRAV1] = SpdSet[TRAV1][SS_MA_L];
            _INV_TRAV1_STOP_ = 1;
        }
        else if (ManCmd.bit.FWDMS)  // 전진 중속
        {
            _INV_TRAV1_MTSEL_ = 1;
            if (SpdData[TRAV1].SPEED == SpdSet[TRAV1][SS_MA_M].SPEED)
            {
                _INV_TRAV1_JOGP_ = 1;
            }
            SpdData[TRAV1] = SpdSet[TRAV1][SS_MA_M];
            _INV_TRAV1_STOP_ = 1;
        }
        else if (ManCmd.bit.REVLS)  // 후진 저속
        {
            _INV_TRAV1_MTSEL_ = 1;
            if (SpdData[TRAV1].SPEED == SpdSet[TRAV1][SS_MA_L].SPEED)
            {
                _INV_TRAV1_JOGN_ = 1;
            }
            SpdData[TRAV1] = SpdSet[TRAV1][SS_MA_L];
            _INV_TRAV1_STOP_ = 1;
        }
        else if (ManCmd.bit.REVMS)  // 후진 중속
        {
            _INV_TRAV1_MTSEL_ = 1;
            if (SpdData[TRAV1].SPEED == SpdSet[TRAV1][SS_MA_M].SPEED)
            {
                _INV_TRAV1_JOGN_ = 1;
            }
            SpdData[TRAV1] = SpdSet[TRAV1][SS_MA_M];
            _INV_TRAV1_STOP_ = 1;
        }
        else if (ManCmd.bit.UPLS)   // 상승 저속
        {
            _INV_LIFT_MTSEL_ = 1;
            if (SpdData[LIFT].SPEED == SpdSet[LIFT][SS_MA_L].SPEED)
            {
                _INV_LIFT_JOGP_ = 1;
            }
            SpdData[LIFT] = SpdSet[LIFT][SS_MA_L];
            _INV_LIFT_STOP_ = 1;
        }
        else if (ManCmd.bit.UPMS)   // 상승 중속
        {
            _INV_LIFT_MTSEL_ = 1;
            if (SpdData[LIFT].SPEED == SpdSet[LIFT][SS_MA_M].SPEED)
            {
                _INV_LIFT_JOGP_ = 1;
            }
            SpdData[LIFT] = SpdSet[LIFT][SS_MA_M];
            _INV_LIFT_STOP_ = 1;
        }
        else if (ManCmd.bit.DNLS)   // 하강 저속
        {
            _INV_LIFT_MTSEL_ = 1;
            if (SpdData[LIFT].SPEED == SpdSet[LIFT][SS_MA_L].SPEED)
            {
                _INV_LIFT_JOGN_ = 1;
            }
            SpdData[LIFT] = SpdSet[LIFT][SS_MA_L];
            _INV_LIFT_STOP_ = 1;
        }
        else if (ManCmd.bit.DNMS)   // 하강 중속
        {
            _INV_LIFT_MTSEL_ = 1;
            if (SpdData[LIFT].SPEED == SpdSet[LIFT][SS_MA_M].SPEED)
            {
                _INV_LIFT_JOGN_ = 1;
            }
            SpdData[LIFT] = SpdSet[LIFT][SS_MA_M];
            _INV_LIFT_STOP_ = 1;
        }
    }
    else
    {
        _INV_TRAV1_JOGP_ = 0;
        _INV_TRAV1_JOGN_ = 0;
        _INV_LIFT_JOGP_ = 0;
        _INV_LIFT_JOGN_ = 0;  
    }
    
    if (NewManCmd.part.MOVEKEY == 0)
    {
        _INV_TRAV1_JOGP_ = 0;
        _INV_TRAV1_JOGN_ = 0;
        _INV_LIFT_JOGP_ = 0;
        _INV_LIFT_JOGN_ = 0;       
    }
    
    if (!_INV_TRAV1_MTTN_ && !_INV_TRAV1_JOGP_ && !_INV_TRAV1_JOGN_)    _INV_TRAV1_STOP_ = 0;
    if (!_INV_LIFT_MTTN_ && !_INV_LIFT_JOGP_ && !_INV_LIFT_JOGN_)       _INV_LIFT_STOP_ = 0;
#endif
}

void FkManualOperation(void)            // 포크 수동 동작
{
    uint32_t i;
    uint32_t    flgStnFkOk = 0;
    control3_ST*    pFKCONTROL;
	
	if(*pLift_UpPosMm_VRT)
	{
		if(!flg_ForcedMode)//일반모드에서는 포크 센터가 들어와야 함
		{
			if (GcpManuCmd)
			{	
				Temp_FK_MODE = (SCCmd >> 13) & 3;    // 태국 메남//RHS180711
			}
			else
			{
				Temp_FK_MODE = TsData.TsCmd.bit.FKMODE;
			}
			/*if(ST_FCLR12)
			{
				IniFkMode = Temp_FK_MODE;
			}
			else
			{
				if(IniFkMode != Temp_FK_MODE)
				{	
					return;
				}
			}*/
		}
		else//강제모드
		{
			if (GcpManuCmd)
				Temp_FK_MODE = (SCCmd >> 13) & 3;    // 태국 메남//RHS180711
			else
			{
				Temp_FK_MODE = TsData.TsCmd.bit.FKMODE;
			}
		}
	}		
	else
	{
		if (GcpManuCmd)
			Temp_FK_MODE = (SCCmd >> 13) & 3;    // 태국 메남//RHS180711
		else
		{
			Temp_FK_MODE = TsData.TsCmd.bit.FKMODE;
		}
	}
    
    // 포크1 좌 //
#ifdef  __USE_STMC    
    if (OnManCmd.bit.FK1L && (FK1STRK_L_P > Fk1LPC))
#else
    if (OnManCmd.bit.FK1L && !ST_FEL1)
#endif        
    {
        if ((!flg_ForcedMode) && (SC_STATE != SETUP_MODE))     // 일반 모드
        {
			//RHS210504
			if((Temp_FK_MODE == 0) && *pLift_UpPosMm_VRT && !flg_TStn && !flg_Stn_Part && (flg_LRack_level & 0x1))	// Full + LOW위치 + 스테이션이 없는 위치
			{	
				cannotMoveFk = 1;
				return;
			}
			/*else if((Temp_FK_MODE == 1) && *pLift_UpPosMm_VRT && (flg_LRack_level & 0x2))	// HALF + High위치
				return;*/
			//else if((Temp_FK_MODE == 0) && *pLift_UpPosMm_VRT && ST_ODSTL1 && flg_LDPos)
            if ((!flg_LUPos && !flg_LDPos) || !flg_TPos)
			{
				cannotMoveFk = 2;
                return;
			}
			if(!flg_TRack && flg_TStn) //스테이션만 있는 곳, 스테이션 정위치		//RHS200904
			{
				//승강이 정위치 아니면 return
				if(!flg_LStn)	
				{	
					cannotMoveFk = 3;
					return;
				}
			}
            if ((*pPosDogChk & 1) && (!flg_LUPos && !flg_LDPos))
			{
				cannotMoveFk = 4;
                return;
			}
            if ((*pPosDogChk & 2) && !flg_TPos2)    
			{
				cannotMoveFk = 5;
                return;
			}
            if (ST_FCL1 && ST_FCR1)
            {
                if(*pLift_UpPosMm_VRT)
				{
					if(flg_LStn && flg_TStn)//스테이션 위치
					{
						if(*pStnDstlrFlt)//스테이션 이중입고 센서 체크
						{
							if(flg_LUPos && (ST_DSTL1 || ST_DSTL1e))
							{
								cannotMoveFk = 6;
								return;
							}
							//RHS221024
							if ((*pflg_FkType & 0x6) )     // DD, DD 3POS, TD Fork Type && FULL, HALF MODE
							{
								if(Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/)//MIDDLE OR HALF
								{
								//    if (flg_LUPos && (ST_DSTLR1))
								//        return;
									if (flg_LDPos && (ST_GOX1 /*|| ST_ODSTL1*/))//RHS180709
									{
										cannotMoveFk = 12;
										return;
									}
									if (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 2)//MIDDLE MODE//RHS180711
									{
										if(flg_LUPos && ST_DSTLR1)
										{
											cannotMoveFk = 13;
											return;
										}
									}
								}
								else if(Temp_FK_MODE == 0/*!TsData.TsCmd.bit.FKMODE*/)//FULL MODE
								{
								   if (flg_LUPos && ST_DSTLR1)
								   {
									   cannotMoveFk = 14;
										return;
								   }
								   if (flg_LDPos && (ST_GOX1 || ST_ODSTL1))
								   {
									   cannotMoveFk = 15;
										return;
								   }
								}
							}							
						}
						else// 스테이션 이중입고 센서 체크 x 
						{
							cannotMoveFk = 7;
						}
					}
					else    //일반 랙 위치
					{
						if (flg_LUPos && (ST_DSTL1 || ST_DSTL1e))
						{
							cannotMoveFk = 8;
							return;
						}
						if((*pLevNumOffset) && (TsData.LEV == 0))		//RHS200904
						{
							cannotMoveFk = 9;
							return;
						}
						//FULL MODE					
						if((Temp_FK_MODE == 0) && (ST_ODSTL1) && flg_LUPos && (flg_LRack_level == 2) && *pChk_AT_FK_DIR)
						{
							cannotMoveFk = 10;
							return;
						}
						//RHS221024
		   
		 
						if ((*pflg_FkType & 0x6) )     // DD, DD 3POS, TD Fork Type && FULL, HALF MODE
						{
							if(Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/)//MIDDLE OR HALF
							{
							//    if (flg_LUPos && (ST_DSTLR1))
							//        return;
								if (flg_LDPos && (ST_GOX1 /*|| ST_ODSTL1*/))//RHS180709
								{
									cannotMoveFk = 12;
									return;
								}
								if (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 2)//MIDDLE MODE//RHS180711
								{
									if(flg_LUPos && ST_DSTLR1)
									{
										cannotMoveFk = 13;
										return;
									}
								}
							}
							else if(Temp_FK_MODE == 0/*!TsData.TsCmd.bit.FKMODE*/)//FULL MODE
							{
							   if (flg_LUPos && ST_DSTLR1)
							   {
								   cannotMoveFk = 14;
									return;
							   }
							   if (flg_LDPos && (ST_GOX1 || ST_ODSTL1))
							   {
								   cannotMoveFk = 15;
									return;
							   }
							}
						}
					}
				}
                if (flg_LDPos && ST_GOX1)
				{
					cannotMoveFk = 11;
                    return;
				}
                
                if (flg_LStn && flg_TStn)
                {
                    flgStnFkOk = 0;
                        
                    for (i = 1 ; i <= *pSTN_MAX ; i++)
                    {
                        if (((STN_INFO[i].TRAV_MM + PosiTolerance2[TRAV1]) >= POS_STATE[TRAV1])
                        && ((STN_INFO[i].TRAV_MM - PosiTolerance2[TRAV1]) <= POS_STATE[TRAV1]))
                        {
                            if (((STN_INFO[i].LIFT_MM + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
                             && ((STN_INFO[i].LIFT_MM + *pLift_UpPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
                            {
                                // 상위치
                                switch (*pflg_FkType & 0x6)
                                {
                                    case    0 :     // SD FORK TYPE
                                        if((STN_INFO[i].ROW == 2) && (!flg_TRack && !flg_LRack))    //한쪽에 스테이션 있는 경우 반대편은 랙x
                                        {		cannotMoveFk = 16;
                                                break; //RHS190627
                                        }    
                                        if ((STN_INFO[i].ROW == 1) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)))
                                        {
                                            flgStnFkOk = i;
                                        }
                                        break;
                                        
                                    case    2 :     // DD FORK TYPE
                                        if(((STN_INFO[i].ROW == 3) || (STN_INFO[i].ROW == 4)) && (BayNum != 0) && (BayNum != *pPosiNumMax[TRAV1] + 1) && (BayNum != *pPosiNumMax[TRAV1]) && (!flg_TRack && !flg_LRack))//RHS200904
                                        {	cannotMoveFk = 17;
											break; //RHS190627
                                        }   
                                    
                                        if ((STN_INFO[i].ROW == 1) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
                                            flgStnFkOk = i;
											
											//flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 2) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
											flgStnFkOk = i;
//                                            flgStnFkOk = 1;
                                        }                                        
                                        break;
                                    
                                    case    4 :     // DD 3POS FORK TYPE
                                    case    6 :     // TD FORK TYPE
                                        if(((STN_INFO[i].ROW == 4) || (STN_INFO[i].ROW == 5) || (STN_INFO[i].ROW == 6)) && (BayNum != 0) && (BayNum != *pPosiNumMax[TRAV1] + 1) && (BayNum != *pPosiNumMax[TRAV1]) && (!flg_TRack && !flg_LRack))//RHS200904
                                        {	cannotMoveFk = 18;
											break; //RHS190627
                                        }   
                                        if ((STN_INFO[i].ROW == 1) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
											flgStnFkOk = i;
//                                            flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 2) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 2))//MID
                                        {   
											flgStnFkOk = i;
//                                            flgStnFkOk = 1;
                                        }    
                                        else if ((STN_INFO[i].ROW == 3) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
											flgStnFkOk = i;
//                                            flgStnFkOk = 1;
                                        }    
                                        break;
                                }
                                
                                if (flgStnFkOk)
								{	cannotMoveFk = 19;
                                    break;  
								}
                            }
                            else if (((STN_INFO[i].LIFT_MM + *pLift_DnPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
                                  && ((STN_INFO[i].LIFT_MM + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
                            {
                                // 하위치
                                switch (*pflg_FkType & 0x6)
                                {
                                    case    0 :     // SD FORK TYPE
                                        if((STN_INFO[i].ROW == 2) && (!flg_TRack && !flg_LRack))
                                        {	cannotMoveFk = 20;
                                                break; //RHS190627
                                        } 
                                    
                                        if ((STN_INFO[i].ROW == 1) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)))
                                        {
                                            
											flgStnFkOk = i;
//                                            flgStnFkOk = 1;
                                        }
                                        break;
                                        
                                    case    2 :     // DD FORK TYPE
                                        if(((STN_INFO[i].ROW == 3) || (STN_INFO[i].ROW == 4)) && (BayNum != 0) && (BayNum != *pPosiNumMax[TRAV1] + 1) && (BayNum != *pPosiNumMax[TRAV1]) && (!flg_TRack && !flg_LRack))//RHS200904
                                        {	cannotMoveFk = 21;
											break; //RHS190627
                                        }       
                                    
                                        if ((STN_INFO[i].ROW == 1) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
                                           
											flgStnFkOk = i;
//                                            flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 2) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
                                            
											flgStnFkOk = i;
//                                            flgStnFkOk = 1;
                                        }                                        
                                        break;
                                    
                                    case    4 :     // DD 3POS FORK TYPE
                                    case    6 :     // TD FORK TYPE
                                        if(((STN_INFO[i].ROW == 4) || (STN_INFO[i].ROW == 5) || (STN_INFO[i].ROW == 6)) && (BayNum != 0) && (BayNum != *pPosiNumMax[TRAV1] + 1) && (BayNum != *pPosiNumMax[TRAV1]) && (!flg_TRack && !flg_LRack))//RHS200904
                                        {	cannotMoveFk = 22;
											break; //RHS190627
                                        }   
                                        if ((STN_INFO[i].ROW == 1) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 2) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 2))//MID
                                        {
                                            flgStnFkOk = 1;
                                        }    
                                        else if ((STN_INFO[i].ROW == 3) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
                                            flgStnFkOk = 1;
                                        }    
                                        break;
                                }
                                if (flgStnFkOk)
								{	cannotMoveFk = 23;
                                    break;           
								}									
                            }
                        }
                    }
                    if (!flgStnFkOk)
                    {
                        if (flg_LRack && flg_TRack)
                        {
                            if (ChkInhRack (1, BayNum, LevNum))
							{
								cannotMoveFk = 24;
                                return;          
							}								
                        }
                        else    //RHS181113
						{
							cannotMoveFk = 25;
                            return;
						}
                    }
                }
                else
                {
                    if (flg_LRack && flg_TRack)
                    {
                        //if (ChkInhRack (1, BayNum, LevNum))
                        //    return;   
						//풀 or 미드				Down level 				하위치
						if((Temp_FK_MODE != 1) && *pLift_UpPosMm_VRT && (flg_LRack_level == 1) && flg_LDPos)
						{	cannotMoveFk = 26;
							return;
						}
						if (flg_LUPos && (ST_DSTL1 || ST_DSTL1e))
						{	cannotMoveFk = 27;
							return;
						}
						if((*pLevNumOffset) && (TsData.LEV == 0))		//RHS200904
						{	cannotMoveFk = 28;
							return;			
						}							
                        if (ChkInhRack (1, BayNum, LevNum))
						{
							cannotMoveFk = 29;
                            return;          
						}				
						if ((*pflg_FkType & 0x6) )     // DD, DD 3POS, TD Fork Type && FULL, HALF MODE
						{
							if(Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/)//MIDDLE OR HALF
							{
							//    if (flg_LUPos && (ST_DSTLR1))
							//        return;
								if (flg_LDPos && (ST_GOX1 /*|| ST_ODSTL1*/))//RHS180709
								{
									cannotMoveFk = 12;
									return;
								}
								if (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 2)//MIDDLE MODE//RHS180711
								{
									if(flg_LUPos && ST_DSTLR1)
									{
										cannotMoveFk = 13;
										return;
									}
								}
							}
							else if(Temp_FK_MODE == 0/*!TsData.TsCmd.bit.FKMODE*/)//FULL MODE
							{
							   if (flg_LUPos && ST_DSTLR1)
							   {
								   cannotMoveFk = 14;
									return;
							   }
							   if (flg_LDPos && (ST_GOX1 || ST_ODSTL1))
							   {
								   cannotMoveFk = 15;
									return;
							   }
							}
						}						
                    }                    
                }
            }
        }
        _INV_TRAV1_MTSEL_ = 2;
        ForkSel = FK1;
		
		if(*pLift_UpPosMm_VRT)		//베리언트
		{
			if((Temp_FK_MODE == 0) || (Temp_FK_MODE == 2))     //FULL
			{
				_INV_TRAV1_MTSEL_ = 4;
				ForkSel = FK1;
			}
			else if(Temp_FK_MODE == 1)                             //HALF
			{
				_INV_TRAV1_MTSEL_ = 2;
				ForkSel = FK2;
			}
		}		

#ifdef  __USE_STMC        
        if (Fk1LPC < 0) Fork1Dir = 0;   // 포크 중앙
        else            Fork1Dir = 1;   // 포크 좌
#else
        Fork1Dir = 1;
#endif

        FK_STATE = FK_MANUAL;     
    }
    
    // 포크1 우 //
#ifdef  __USE_STMC      
    else if (OnManCmd.bit.FK1R && (-FK1STRK_R_P < Fk1LPC))
#else
    else if (OnManCmd.bit.FK1R && !ST_FER1)                             // 우측 끝 위치 아닌지 확인
#endif
    {
        if ((!flg_ForcedMode) && (SC_STATE != SETUP_MODE))     // 일반 모드
        {
			//RHS210504
			if((Temp_FK_MODE == 0) && *pLift_UpPosMm_VRT  && !flg_TStn && !flg_Stn_Part && (flg_LRack_level & 0x1))	// Full + LOW위치
			{	cannotMoveFk = 30;
				return;
			}
			/*else if((Temp_FK_MODE == 1) && *pLift_UpPosMm_VRT && (flg_LRack_level & 0x2))	// Half + High위치
				return;*/
            if ((!flg_LUPos && !flg_LDPos) || !flg_TPos)            //주행정위치 아니거나, 상위치/하위치 아닐경우
			{
				cannotMoveFk = 31;
                return;
			}
			if(!flg_TRack && flg_TStn) //스테이션만 있는 곳, 스테이션 정위치		//RHS200901
			{
				//승강이 정위치 아니면 return
				if(!flg_LStn)	
				{	cannotMoveFk = 32;
					return;
				}
			}
            if ((*pPosDogChk & 1) && (!flg_LUPos && !flg_LDPos))
			{
				cannotMoveFk = 33;
                return;
			}
            if ((*pPosDogChk & 2) && !flg_TPos2)    
			{
				cannotMoveFk = 34;
                return;          
			}				
            if (ST_FCL1 && ST_FCR1)     // 포크 센터 상태
            {
				if(*pLift_UpPosMm_VRT)
				{
					if(flg_LStn && flg_TStn)//스테이션 위치
					{
						if(*pStnDstlrFlt)//스테이션 이중입고 센서 체크
						{
							if(flg_LUPos && (ST_DSTR1 || ST_DSTR1e))
							{	cannotMoveFk = 35;
								return;
							}
							//RHS221024
			                if (*pflg_FkType & 0x6)     // DD, DD 3POS, TD Fork Type && FULL, HALF MODE
							{
								if(Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/)
								{
								//    if (flg_LUPos && (ST_DSTLR1))
								//        return;
									if (flg_LDPos && (ST_GOX1 /*|| ST_ODSTL1*/))//RHS180709
									{	cannotMoveFk = 40;
										return;
									}
									if (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 2)//MIDDLE MODE//RHS180711
									{
										if(flg_LUPos && ST_DSTRR1)
										{	
											cannotMoveFk = 41;
											return;
										}
									}
								}
								else if((Temp_FK_MODE == 0)/*!TsData.TsCmd.bit.FKMODE*/)//FULL MODE
								{
								   if (flg_LUPos && ST_DSTRR1)
								   {
									   cannotMoveFk = 42;
										return;
								   }
								   if (flg_LDPos && (ST_GOX1 || ST_ODSTR1))
								   {
									   cannotMoveFk = 43;
										return;
								   }
								}
							}

						}
						else// 스테이션 이중입고 센서 체크 x 
						{
							
						}
					}
					else    //일반 랙 위치
					{
						if (flg_LUPos && (ST_DSTR1 || ST_DSTR1e))
						{	cannotMoveFk = 36;
							return;
						}
						if((*pLevNumOffset) && (TsData.LEV == 0))		//RHS200904
						{	cannotMoveFk = 37;
							return;
						}
						if((Temp_FK_MODE == 0) && (ST_ODSTR1) && flg_LUPos && (flg_LRack_level == 2) && *pChk_AT_FK_DIR)
						{	cannotMoveFk = 38;
							return;
						}
						//RHS221024
		   
		 
		                if (*pflg_FkType & 0x6)     // DD, DD 3POS, TD Fork Type && FULL, HALF MODE
						{
							if(Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/)
							{
							//    if (flg_LUPos && (ST_DSTLR1))
							//        return;
								if (flg_LDPos && (ST_GOX1 /*|| ST_ODSTL1*/))//RHS180709
								{	cannotMoveFk = 40;
									return;
								}
								if (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 2)//MIDDLE MODE//RHS180711
								{
									if(flg_LUPos && ST_DSTRR1)
									{	
										cannotMoveFk = 41;
										return;
									}
								}
							}
							else if((Temp_FK_MODE == 0) /*!TsData.TsCmd.bit.FKMODE*/)//FULL MODE
							{
							   if (flg_LUPos && ST_DSTRR1)
							   {
								   cannotMoveFk = 42;
									return;
							   }
							   if (flg_LDPos && (ST_GOX1 || ST_ODSTR1))
							   {
								   cannotMoveFk = 43;
									return;
							   }
							}
						}

					}
				}
                if (flg_LDPos && ST_GOX1)
				{	cannotMoveFk = 39;
                    return;
				}
                if (flg_LStn && flg_TStn)       // 주행/승강 스테이션 정위치
                {
                    flgStnFkOk = 0;
                        
                    for (i = 1 ; i <= *pSTN_MAX ; i++)
                    {
                        if (((STN_INFO[i].TRAV_MM + PosiTolerance2[TRAV1]) >= POS_STATE[TRAV1])
                        && ((STN_INFO[i].TRAV_MM - PosiTolerance2[TRAV1]) <= POS_STATE[TRAV1]))
                        {
                            if (((STN_INFO[i].LIFT_MM + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
                             && ((STN_INFO[i].LIFT_MM + *pLift_UpPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
                            {
                                // 상위치
                                switch (*pflg_FkType & 0x6)
                                {
                                    case    0 :     // SD FORK TYPE
                                        if((STN_INFO[i].ROW == 1) && (!flg_TRack && !flg_LRack))
                                        {	
											cannotMoveFk = 44;
                                                break; //RHS190627
                                        }
                                        if ((STN_INFO[i].ROW == 2) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)))
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        break;
                                        
                                    case    2 :     // DD FORK TYPE
                                        if(((STN_INFO[i].ROW == 1) || (STN_INFO[i].ROW == 2)) && (BayNum != 0) && (BayNum != *pPosiNumMax[TRAV1] + 1) && (BayNum != *pPosiNumMax[TRAV1]) && (!flg_TRack && !flg_LRack))//RHS200904
                                        {
											cannotMoveFk = 45;
											break; //RHS190627
                                        }
                                    
                                        if ((STN_INFO[i].ROW == 4) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 3) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
                                            flgStnFkOk = 1;
                                        }                                        
                                        break;
                                    
                                    case    4 :     // DD 3POS FORK TYPE
                                    case    6 :     // TD FORK TYPE
                                        if(((STN_INFO[i].ROW == 1) || (STN_INFO[i].ROW == 2) || (STN_INFO[i].ROW == 3)) && (BayNum != 0) && (BayNum != *pPosiNumMax[TRAV1] + 1) && (BayNum != *pPosiNumMax[TRAV1]) && (!flg_TRack && !flg_LRack))//RHS200904
                                        {
											cannotMoveFk = 46;
											break; //RHS190627
                                        }      
                                    
                                        if ((STN_INFO[i].ROW == 6) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 5) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 2))//MID
                                        {
                                            flgStnFkOk = 1;
                                        }    
                                        else if ((STN_INFO[i].ROW == 4) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
                                            flgStnFkOk = 1;
                                        }    
                                        break;
                                }
                                
                                if (flgStnFkOk )
                                    break; 
                            }
                            else if (((STN_INFO[i].LIFT_MM + *pLift_DnPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
                                  && ((STN_INFO[i].LIFT_MM + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
                            {
                                // 하위치
                                switch (*pflg_FkType & 0x6)
                                {
                                    case    0 :     // SD FORK TYPE
                                        if((STN_INFO[i].ROW == 1) && (!flg_TRack && !flg_LRack))
                                        {
											cannotMoveFk = 47;
											break; //RHS190627
                                        }
                                    
                                        if ((STN_INFO[i].ROW == 2) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)))
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        break;
                                        
                                    case    2 :     // DD FORK TYPE
                                        if(((STN_INFO[i].ROW == 1) || (STN_INFO[i].ROW == 2)) && (BayNum != 0) && (BayNum != *pPosiNumMax[TRAV1] + 1) && (BayNum != *pPosiNumMax[TRAV1]) && (!flg_TRack && !flg_LRack))//RHS200904
                                        {
											cannotMoveFk = 48;
											break; //RHS190627
                                        }
                                    
                                        if ((STN_INFO[i].ROW == 4) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 3) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
                                            flgStnFkOk = 1;
                                        }                                        
                                        break;
                                    
                                    case    4 :     // DD 3POS FORK TYPE
                                    case    6 :     // TD FORK TYPE
                                        if(((STN_INFO[i].ROW == 1) || (STN_INFO[i].ROW == 2) || (STN_INFO[i].ROW == 3)) && (BayNum != 0) && (BayNum != *pPosiNumMax[TRAV1] + 1) && (BayNum != *pPosiNumMax[TRAV1]) && (!flg_TRack && !flg_LRack))//RHS200904
                                        {
											cannotMoveFk = 49;
											break; //RHS190627
                                        }
                                    
                                        if ((STN_INFO[i].ROW == 6) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 5) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 2))//MID
                                        {
                                            flgStnFkOk = 1;
                                        }    
                                        else if ((STN_INFO[i].ROW == 4) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
                                            flgStnFkOk = 1;
                                        }    
                                        break;
                                }
                                
                                if (flgStnFkOk )
                                    break;                                   
                            }
                        }
                    }
                    if (!flgStnFkOk)
                    {
                        if (flg_LRack && flg_TRack)
                        {
                            if (ChkInhRack (8, BayNum, LevNum))
							{
								cannotMoveFk = 50;
                                return;          
							}								
                        }
                        else    //RHS181113
                            return;
                    }
                }
                else
                {
                    if (flg_LRack && flg_TRack)
                    {
                        if((Temp_FK_MODE != 1) && *pLift_UpPosMm_VRT && (flg_LRack_level == 1) && flg_LDPos)
						{
							cannotMoveFk = 51;
							return;
						}
						
						if (flg_LUPos && (ST_DSTR1 || ST_DSTR1e))
						{
							cannotMoveFk = 52;
							return;
						}
						if((*pLevNumOffset) && (TsData.LEV == 0))		//RHS200904
						{	cannotMoveFk = 53;
							return;	
						}
						
                        if (ChkInhRack (8, BayNum, LevNum))
						{	cannotMoveFk = 54;
                            return;          
						}		
						if (*pflg_FkType & 0x6)     // DD, DD 3POS, TD Fork Type && FULL, HALF MODE
						{
							if(Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/)
							{
							//    if (flg_LUPos && (ST_DSTLR1))
							//        return;
								if (flg_LDPos && (ST_GOX1 /*|| ST_ODSTL1*/))//RHS180709
								{	cannotMoveFk = 40;
									return;
								}
								if (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 2)//MIDDLE MODE//RHS180711
								{
									if(flg_LUPos && ST_DSTRR1)
									{	
										cannotMoveFk = 41;
										return;
									}
								}
							}
							else if((Temp_FK_MODE == 0)/*!TsData.TsCmd.bit.FKMODE*/)//FULL MODE
							{
							   if (flg_LUPos && ST_DSTRR1)
							   {
								   cannotMoveFk = 42;
									return;
							   }
							   if (flg_LDPos && (ST_GOX1 || ST_ODSTR1))
							   {
								   cannotMoveFk = 43;
									return;
							   }
							}
						}						
                    }                    
                }
            }
        }
        
        _INV_TRAV1_MTSEL_ = 2;
		ForkSel = FK1;
		if(*pLift_UpPosMm_VRT)		//베리언트
		{
			if((Temp_FK_MODE == 0) || (Temp_FK_MODE == 2))     //FULL
			{
				_INV_TRAV1_MTSEL_ = 4;
				ForkSel = FK1;
			}
			else if(Temp_FK_MODE == 1)                             //HALF
			{
				_INV_TRAV1_MTSEL_ = 2;
				ForkSel = FK2;
			}
		}		

        
        
#ifdef  __USE_STMC  
        if (Fk1LPC > 0) Fork1Dir = 0;   // 포크 중앙
        else            Fork1Dir = 2;   // 포크 우
#else
        Fork1Dir = 2;
#endif        
        FK_STATE = FK_MANUAL;
    }
    
    // 포크2 좌 //    
#ifdef  __USE_STMC      
    else if (OnManCmd.bit.FK2L && (FK2STRK_L_P > Fk2LPC))
#else
    else if (OnManCmd.bit.FK2L && !ST_FEL2)
#endif        
    {
        if ((!flg_ForcedMode) && (SC_STATE != SETUP_MODE))     // 일반 모드
        {
            if ((!flg_LUPos && !flg_LDPos) || !flg_TPos)
                return;
			if(!flg_TRack && flg_TStn) //스테이션만 있는 곳, 스테이션 정위치		//RHS200901
			{
				//승강이 정위치 아니면 return
				if(!flg_LStn)	
				{
					return;
				}
			}
            if ((*pPosDogChk & 1) && (!flg_LUPos && !flg_LDPos))
                return;
            if ((*pPosDogChk & 2) && !flg_TPos2)    
                return;           
            if (ST_FCL2 && ST_FCR2)
            {
                if(flg_LStn && flg_TStn)//스테이션 위치
                {
                    if(*pStnDstlrFlt)//스테이션 이중입고 센서 체크
                    {
                        if(flg_LUPos && ST_DSTL2 || ST_DSTL2e)
                        return;
						//RHS221024
						if ((*pflg_FkType & 0x6) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/))     // DD, DD 3POS, TD Fork Type && FULL, HALF MODE
						{
							if (flg_LUPos && (ST_DSTLR2))
								return;
							if (flg_LDPos && (ST_GOX2 || ST_ODSTL2))
								return;                
						}
                    }
                    else// 스테이션 이중입고 센서 체크 x 
                    {
                        
                    }
                }
                else    //일반 랙 위치
                {
                    if (flg_LUPos && ST_DSTL2 || ST_DSTL2e)
                        return;
					if((*pLevNumOffset) && (TsData.LEV == 0))		//RHS200904
						return;
					//RHS221024
		   
		 
	                if ((*pflg_FkType & 0x6) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/))     // DD, DD 3POS, TD Fork Type && FULL, HALF MODE
					{
						if (flg_LUPos && (ST_DSTLR2))
							return;
						if (flg_LDPos && (ST_GOX2 || ST_ODSTL2))
							return;                
					}            					
                }
                if (flg_LDPos && ST_GOX2)
                    return;

                if (flg_LStn && flg_TStn)
                {
                    flgStnFkOk = 0;
                        
                    for (i = 1 ; i <= *pSTN_MAX ; i++)
                    {
                        if (((STN_INFO[i].TRAV_MM + PosiTolerance2[TRAV1]) >= POS_STATE[TRAV1])
                        && ((STN_INFO[i].TRAV_MM - PosiTolerance2[TRAV1]) <= POS_STATE[TRAV1]))
                        {
                            if (((STN_INFO[i].LIFT_MM + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
                             && ((STN_INFO[i].LIFT_MM + *pLift_UpPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
                            {
                                // 상위치
                                switch (*pflg_FkType & 0x6)
                                {
                                    case    0 :     // SD FORK TYPE
                                        if((STN_INFO[i].ROW == 2) && (!flg_TRack && !flg_LRack))//RHS190627
                                        {
                                            break;
                                        }    
                                        if ((STN_INFO[i].ROW == 1) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)))
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        break;
                                        
                                    case    2 :     // DD FORK TYPE
                                        if(((STN_INFO[i].ROW == 3) || (STN_INFO[i].ROW == 4)) && (BayNum != 0) && (BayNum != *pPosiNumMax[TRAV1] + 1) && (BayNum != *pPosiNumMax[TRAV1]) && (!flg_TRack && !flg_LRack))//RHS200904
                                        {
                                            break;
                                        }  
                                    
                                        if ((STN_INFO[i].ROW == 1) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 2) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
                                            flgStnFkOk = 1;
                                        }                                        
                                        break;
                                    
                                    case    4 :     // DD 3POS FORK TYPE
                                    case    6 :     // TD FORK TYPE
                                        if(((STN_INFO[i].ROW == 4) || (STN_INFO[i].ROW == 5) || (STN_INFO[i].ROW == 6)) && (BayNum != 0) && (BayNum != *pPosiNumMax[TRAV1] + 1) && (BayNum != *pPosiNumMax[TRAV1]) && (!flg_TRack && !flg_LRack))//RHS200904
                                        {
                                            break;
                                        }    
                                    
                                        if ((STN_INFO[i].ROW == 1) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 2) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 2))//MID
                                        {
                                            flgStnFkOk = 1;
                                        }    
                                        else if ((STN_INFO[i].ROW == 3) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
                                            flgStnFkOk = 1;
                                        }    
                                        break;
                                }
                                
                                if (flgStnFkOk )
                                    break;    
                            }
                            else if (((STN_INFO[i].LIFT_MM + *pLift_DnPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
                                  && ((STN_INFO[i].LIFT_MM + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
                            {
                                // 하위치                                                          
                                switch (*pflg_FkType & 0x6)
                                {
                                    case    0 :     // SD FORK TYPE
                                        if((STN_INFO[i].ROW == 2) && (!flg_TRack && !flg_LRack))//RHS190627
                                        {
                                            break;
                                        }
                                        if ((STN_INFO[i].ROW == 1) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)))
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        break;
                                        
                                    case    2 :     // DD FORK TYPE
                                        if(((STN_INFO[i].ROW == 1) || (STN_INFO[i].ROW == 2)) && (BayNum != 0) && (BayNum != *pPosiNumMax[TRAV1] + 1) && (BayNum != *pPosiNumMax[TRAV1]) && (!flg_TRack && !flg_LRack))//RHS200904
                                        {
                                            break;
                                        }
                                        if ((STN_INFO[i].ROW == 1) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 2) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
                                            flgStnFkOk = 1;
                                        }                                        
                                        break;
                                    
                                    case    4 :     // DD 3POS FORK TYPE
                                    case    6 :     // TD FORK TYPE
                                        if(((STN_INFO[i].ROW == 1) || (STN_INFO[i].ROW == 2) || (STN_INFO[i].ROW == 3)) && (BayNum != 0) && (BayNum != *pPosiNumMax[TRAV1] + 1) && (BayNum != *pPosiNumMax[TRAV1]) && (!flg_TRack && !flg_LRack))//RHS200904
                                        {
                                            break;
                                        }
                                        if ((STN_INFO[i].ROW == 1) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 2) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 2))//MID
                                        {
                                            flgStnFkOk = 1;
                                        }    
                                        else if ((STN_INFO[i].ROW == 3) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
                                            flgStnFkOk = 1;
                                        }    
                                        break;
                                }
                                
                                if (flgStnFkOk )
                                    break;                                   
                            }
                        }
                    }
                    if (!flgStnFkOk)
                    {
                        if (flg_LRack && flg_TRack)
                        {
                            if (ChkInhRack (1, BayNum, LevNum))
                                return;                        
                        }
                        else    //RHS181113
                            return;
                    }
                }
                else
                {
                    if (flg_LRack && flg_TRack)
                    {
                        if (ChkInhRack (1, BayNum, LevNum))
                            return;                        
                    }                    
                }
            }
        }
        _INV_LIFT_MTSEL_ = 2;       
        ForkSel = FK2;

#ifdef  __USE_STMC           
        if (Fk2LPC < 0) Fork1Dir = 0;   // 포크 중앙
        else            Fork1Dir = 1;   // 포크 좌
#else
        Fork1Dir = 1;
#endif
        FK_STATE = FK_MANUAL;
    }
    
    // 포크2 우 //
#ifdef  __USE_STMC       
    else if (OnManCmd.bit.FK2R && (-FK2STRK_R_P < Fk2LPC))
#else
    else if (OnManCmd.bit.FK2R && !ST_FER2)
#endif
    {
        if ((!flg_ForcedMode) && (SC_STATE != SETUP_MODE))     // 일반 모드
        {
            if ((!flg_LUPos && !flg_LDPos) || !flg_TPos)
                return;
			if(!flg_TRack && flg_TStn) //스테이션만 있는 곳, 스테이션 정위치		//RHS200901
			{
				//승강이 정위치 아니면 return
				if(!flg_LStn)	
				{
					return;
				}
			}
            if ((*pPosDogChk & 1) && (!flg_LUPos && !flg_LDPos))
                return;
            if ((*pPosDogChk & 2) && !flg_TPos2)    
                return;           
            if (ST_FCL2 && ST_FCR2)
            {
                if(flg_LStn && flg_TStn)//스테이션 위치
                {
                    if(*pStnDstlrFlt)//스테이션 이중입고 센서 체크
                    {
                        if(flg_LUPos && (ST_DSTR2 || ST_DSTR2e))
							return;
						//RHS221024
						if ((*pflg_FkType & 0x6) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/))     // DD, DD 3POS, TD Fork Type && FULL, HALF MODE
						{
							if (flg_LUPos && (ST_DSTRR2))
								return;
							if (flg_LDPos && (ST_GOX2 || ST_ODSTR2))
								return;                
						}  
                    }
                    else// 스테이션 이중입고 센서 체크 x 
                    {
                        
                    }
                }
                else    //일반 랙 위치
                {
                    if (flg_LUPos && (ST_DSTR2 || ST_DSTR2e))
                        return;
					if((*pLevNumOffset) && (TsData.LEV == 0))		//RHS200904
						return;
					//RHS221024
		   
		 
					if ((*pflg_FkType & 0x6) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/))     // DD, DD 3POS, TD Fork Type && FULL, HALF MODE
					{
						if (flg_LUPos && (ST_DSTRR2))
							return;
						if (flg_LDPos && (ST_GOX2 || ST_ODSTR2))
							return;                
					}  
                }
                if (flg_LDPos && ST_GOX2)
                    return;
                
                if (flg_LStn && flg_TStn)
                {
                    flgStnFkOk = 0;
                        
                    for (i = 1 ; i <= *pSTN_MAX ; i++)
                    {
                        if (((STN_INFO[i].TRAV_MM + PosiTolerance2[TRAV1]) >= POS_STATE[TRAV1])
                        && ((STN_INFO[i].TRAV_MM - PosiTolerance2[TRAV1]) <= POS_STATE[TRAV1]))
                        {
                            if (((STN_INFO[i].LIFT_MM + *pLift_UpPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
                             && ((STN_INFO[i].LIFT_MM + *pLift_UpPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
                            {
                                // 상위치
                                switch (*pflg_FkType & 0x6)
                                {
                                    case    0 :     // SD FORK TYPE
                                        if((STN_INFO[i].ROW == 1) && (!flg_TRack && !flg_LRack))//RHS190627
                                        {
                                            break;
                                        }
                                    
                                        if ((STN_INFO[i].ROW == 2) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)))
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        break;
                                        
                                    case    2 :     // DD FORK TYPE
                                        if(((STN_INFO[i].ROW == 1) || (STN_INFO[i].ROW == 2)) && (BayNum != 0) && (BayNum != *pPosiNumMax[TRAV1] + 1) && (BayNum != *pPosiNumMax[TRAV1]) && (!flg_TRack && !flg_LRack))//RHS200904
                                        {
                                            break;
                                        }
                                        if ((STN_INFO[i].ROW == 4) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 3) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
                                            flgStnFkOk = 1;
                                        }                                        
                                        break;
                                    
                                    case    4 :     // DD 3POS FORK TYPE
                                    case    6 :     // TD FORK TYPE
                                        if(((STN_INFO[i].ROW == 1) || (STN_INFO[i].ROW == 2) || (STN_INFO[i].ROW == 3)) && (BayNum != 0) && (BayNum != *pPosiNumMax[TRAV1] + 1) && (BayNum != *pPosiNumMax[TRAV1]) && (!flg_TRack && !flg_LRack))//RHS200904
                                        {
                                            break;
                                        }
                                        if ((STN_INFO[i].ROW == 6) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 5) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 2))//MID
                                        {
                                            flgStnFkOk = 1;
                                        }    
                                        else if ((STN_INFO[i].ROW == 4) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
                                            flgStnFkOk = 1;
                                        }    
                                        break;
                                }
                                
                                if (flgStnFkOk )
                                    break;
                            }
                            else if (((STN_INFO[i].LIFT_MM + *pLift_DnPosMm + PosiTolerance2[LIFT]) >= POS_STATE[LIFT])
                                  && ((STN_INFO[i].LIFT_MM + *pLift_DnPosMm - PosiTolerance2[LIFT]) <= POS_STATE[LIFT]))
                            {
                                // 하위치
                                switch (*pflg_FkType & 0x6)
                                {
                                    case    0 :     // SD FORK TYPE
                                        if((STN_INFO[i].ROW == 1) && (!flg_TRack && !flg_LRack))//RHS190627
                                        {
                                            break;
                                        } 
                                        
                                        if ((STN_INFO[i].ROW == 2) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)))
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        break;
                                        
                                    case    2 :     // DD FORK TYPE
                                        if(((STN_INFO[i].ROW == 1) || (STN_INFO[i].ROW == 2)) && (!flg_TRack && !flg_LRack))//RHS190627
                                        {
                                            break;
                                        } 
                                    
                                        if ((STN_INFO[i].ROW == 4) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 3) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
                                            flgStnFkOk = 1;
                                        }                                        
                                        break;
                                    
                                    case    4 :     // DD 3POS FORK TYPE
                                    case    6 :     // TD FORK TYPE
                                        if(((STN_INFO[i].ROW == 1) || (STN_INFO[i].ROW == 2) || (STN_INFO[i].ROW == 3)) && (!flg_TRack && !flg_LRack))//RHS200904
                                        {
                                            break;
                                        }  
                                    
                                        if ((STN_INFO[i].ROW == 6) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 0))//FULL
                                        {
                                            flgStnFkOk = 1;
                                        }
                                        else if ((STN_INFO[i].ROW == 5) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 2))//MID
                                        {
                                            flgStnFkOk = 1;
                                        }    
                                        else if ((STN_INFO[i].ROW == 4) && (CVOK[STN_INFO[i].INTERLOCK/*i-1*/] || (*pStnItlType == 1)) && (Temp_FK_MODE/*TsData.TsCmd.bit.FKMODE*/ == 1))//HALF
                                        {
                                            flgStnFkOk = 1;
                                        }    
                                        break;
                                }
                                
                                if (flgStnFkOk )
                                    break;
                            }
                        }
                    }
                    if (!flgStnFkOk)
                    {
                        if (flg_LRack && flg_TRack)
                        {
                            if (ChkInhRack (8, BayNum, LevNum))
                                return;                        
                        }
                    }
                }
                else
                {
                    if (flg_LRack && flg_TRack)
                    {
                        if (ChkInhRack (8, BayNum, LevNum))
                            return;                        
                    }                    
                }             
            }
        }
        _INV_LIFT_MTSEL_ = 2;       
        ForkSel = FK2;

#ifdef  __USE_STMC           
        if (Fk2LPC > 0) Fork1Dir = 0;
        else            Fork1Dir = 2;
#else
        Fork1Dir = 2;
#endif        
        FK_STATE = FK_MANUAL;
    }
       
    // 포크 구동 정지
    //if (OffManCmd.bit.FK1L || OffManCmd.bit.FK1R || OffManCmd.bit.FK2L || OffManCmd.bit.FK2R)     FkManCmdStop = 1;
    if (FK_STATE == FK_MANUAL)
	{
		if (!NewManCmd.bit.FK1L && !NewManCmd.bit.FK1R && !NewManCmd.bit.FK2L && !NewManCmd.bit.FK2R)
			FkManCmdStop = 1;
	}
	
}


/*
void FkManualOperation2(void)		//백업
{
    // 포크1 좌 //
#ifdef  __USE_STMC    
    if (OnManCmd.bit.FK1L && (FK1STRK_L_P > Fk1LPC))
#else
    if (OnManCmd.bit.FK1L && !ST_FEL1)
#endif        
    {
        _INV_TRAV1_MTSEL_ = 2;
        ForkSel = FK1;

#ifdef  __USE_STMC        
        if (Fk1LPC < 0) Fork1Dir = 0;   // 포크 중앙
        else            Fork1Dir = 1;   // 포크 좌
#else
        Fork1Dir = 1;
#endif

        FK_STATE = FK_MANUAL;     
    }
    
    // 포크1 우 //
#ifdef  __USE_STMC      
    else if (OnManCmd.bit.FK1R && (-FK1STRK_R_P < Fk1LPC))
#else
    else if (OnManCmd.bit.FK1R && !ST_FER1)
#endif
    {
        _INV_TRAV1_MTSEL_ = 2;
        ForkSel = FK1;
        
#ifdef  __USE_STMC  
        if (Fk1LPC > 0) Fork1Dir = 0;   // 포크 중앙
        else            Fork1Dir = 2;   // 포크 우
#else
        Fork1Dir = 2;
#endif        
        FK_STATE = FK_MANUAL;
    }
    
    // 포크2 좌 //    
#ifdef  __USE_STMC      
    else if (OnManCmd.bit.FK2L && (FK2STRK_L_P > Fk2LPC))
#else
    else if (OnManCmd.bit.FK2L && !ST_FEL2)
#endif        
    {
        _INV_LIFT_MTSEL_ = 2;       
        ForkSel = FK2;

#ifdef  __USE_STMC           
        if (Fk2LPC < 0) Fork1Dir = 0;   // 포크 중앙
        else            Fork1Dir = 1;   // 포크 좌
#else
        Fork1Dir = 1;
#endif
        FK_STATE = FK_MANUAL;
    }
    
    // 포크2 우 //
#ifdef  __USE_STMC       
    else if (OnManCmd.bit.FK2R && (-FK2STRK_R_P < Fk2LPC))
#else
    else if (OnManCmd.bit.FK2R && !ST_FER2)
#endif
    {
        _INV_LIFT_MTSEL_ = 2;       
        ForkSel = FK2;

#ifdef  __USE_STMC           
        if (Fk2LPC > 0) Fork1Dir = 0;
        else            Fork1Dir = 2;
#else
        Fork1Dir = 2;
#endif        
        FK_STATE = FK_MANUAL;
    }
       
    // 포크 구동 정지
    if (OffManCmd.bit.FK1L || OffManCmd.bit.FK1R || OffManCmd.bit.FK2L || OffManCmd.bit.FK2R)     FkManCmdStop = 1;
}
*/


