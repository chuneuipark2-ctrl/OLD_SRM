#include    "base.h"
#include    <stdlib.h>
#include    <math.h>

#ifdef  __USE_MDX
float fMpm3000[3];
float fRpmMpm[3];

int32_t LtCrpStartMm;
int32_t LtCrpEndMm;
int32_t LtSenMm;
int32_t LtMdxDogProcStart;
int32_t MdxDogPosiOffset[2] = {0, 0};
int32_t	cntLtCrpStop;
uint32_t StopSenMask;
uint32_t StopSenStat;
int32_t SpdChgSpd1;
int32_t SpdChgSpd2;

int32_t LtOverrunCnt;


MdxItemType MDX_DATA_List[5][29] =  //RHS190509
{
    {   //  LIFT  //
        //	Min		Max		Value	Point   DataLength	Idex
        {   0,      0,      0,      0,      0,          0                   },      // dummy
        {   0,      0,      0,      0,      4,          JERKTIME            },  
        {   0,      0,      0,      0,      4,          RAMP_T11_DOWN_CW    },      // msec 2자리 유효 반올림
        {   0,      0,      0,      0,      4,          RAMP_T11_DOWN_CCW   },      // msec 2자리 유효 반올림
        {   0,      0,      0,      0,      4,          STOP_RAMP_T13       },      // msec 2자리 유효 반올림
        {   0,      0,      0,      0,      4,          EMG_RAMP_T14        },      // msec 2자리 유효 반올림
        {   0,      0,      0,      0,      4,          SW_LIMIT_CCW        },      // inc
        {   0,      0,      0,      0,      4,          SW_LIMIT_CW         },      // inc
        {   0,      0,      0,      0,      4,          POS_WINDOW          },      // inc
        {   0,      0,      0,      0,      4,          POS_OFFSET          },      // inc
        {   0,      0,      0,      0,      4,          BIN_DI04            },      // 0 or 0xE
        {   0,      0,      0,      0,      4,          BIN_DI05            },      // 0 or 0xF
        {   0,      0,      0,      0,      4,          LAG_ERR             },      // inc
        {   0,      0,      0,      0,      4,          JERKTIME            },      // JT2
        {   0,      0,      0,      0,      4,          RAMP_T21_UP_CW      },
        {   0,      0,      0,      0,      4,          RAMP_T21_DOWN_CW    },
        {   0,      0,      0,      0,      4,          RAMP_T21_UP_CCW     },
        {   0,      0,      0,      0,      4,          RAMP_T21_DOWN_CCW   },
        {   0,      0,      0,      0,      4,          RAMP_T22_UPDOWN     },
        {   0,      0,      0,      0,      4,          STOP_RAMP_T23       },
        {   0,      0,      0,      0,      4,          EMG_RAMP_T24        },
        {   0,      0,      0,      0,      4,          SETPOINT_N11        },
        {   0,      0,      0,      0,      4,          SETPOINT_N12        },
        {   0,      0,      0,      0,      4,          SETPOINT_N13        },
        {   0,      0,      0,      0,      4,          SETPOINT_N21        },
        {   0,      0,      0,      0,      4,          SETPOINT_N22        },
        {   0,      0,      0,      0,      4,          SETPOINT_N23        },
        {   0,      0,      0,      0,      4,          REFERENCE_OFFSET    },
        {   0,      0,      0,      0,      4,          OPERATION_MODE      }      //제어모드 //RHS190509
    }
    ,
    {   //  TRAV1  //
        //	Min		Max		Value	Point   DataLength	Idex
        {   0,      0,      0,      0,      0,          0                   },      // dummy
        {   0,      0,      0,      0,      4,          JERKTIME            },  
        {   0,      0,      0,      0,      4,          RAMP_T11_DOWN_CW    },      // msec 2자리 유효 반올림
        {   0,      0,      0,      0,      4,          RAMP_T11_DOWN_CCW   },      // msec 2자리 유효 반올림
        {   0,      0,      0,      0,      4,          STOP_RAMP_T13       },      // msec 2자리 유효 반올림
        {   0,      0,      0,      0,      4,          EMG_RAMP_T14        },      // msec 2자리 유효 반올림
        {   0,      0,      0,      0,      4,          SW_LIMIT_CCW        },      // inc
        {   0,      0,      0,      0,      4,          SW_LIMIT_CW         },      // inc
        {   0,      0,      0,      0,      4,          POS_WINDOW          },      // inc
        {   0,      0,      0,      0,      4,          POS_OFFSET          },      // inc
        {   0,      0,      0,      0,      4,          BIN_DI04            },      // 0 or 0xE
        {   0,      0,      0,      0,      4,          BIN_DI05            },      // 0 or 0xF
        {   0,      0,      0,      0,      4,          LAG_ERR             },      // inc
        {   0,      0,      0,      0,      4,          JERKTIME            },
        {   0,      0,      0,      0,      4,          RAMP_T21_UP_CW      },
        {   0,      0,      0,      0,      4,          RAMP_T21_DOWN_CW    },
        {   0,      0,      0,      0,      4,          RAMP_T21_UP_CCW     },
        {   0,      0,      0,      0,      4,          RAMP_T21_DOWN_CCW   },
        {   0,      0,      0,      0,      4,          RAMP_T22_UPDOWN     },
        {   0,      0,      0,      0,      4,          STOP_RAMP_T23       },
        {   0,      0,      0,      0,      4,          EMG_RAMP_T24        },
        {   0,      0,      0,      0,      4,          SETPOINT_N11        },
        {   0,      0,      0,      0,      4,          SETPOINT_N12        },
        {   0,      0,      0,      0,      4,          SETPOINT_N13        },
        {   0,      0,      0,      0,      4,          SETPOINT_N21        },
        {   0,      0,      0,      0,      4,          SETPOINT_N22        },
        {   0,      0,      0,      0,      4,          SETPOINT_N23        },        
        {   0,      0,      0,      0,      4,          REFERENCE_OFFSET    },
        {   0,      0,      0,      0,      4,          OPERATION_MODE      }      //제어모드 //RHS190509
    }
};


void InitMdxData (void)
{
    // 승강 120mpm / 4356rpm
    // 승강 3000rpm 일때  3000 * 120 / 4356 = 82.644 mpm ( 82.644/60 mps)
    // 승강 3000rpm 까지 2m/s2으로 도달 시간 = 82.644 / 60 / 2 = 0.6887
    //float LiftMpm3000 = 3000.f * 120.f / 4356.f;
    //float TravMpm3000 = 3000.f * 300.f / 4378.f;
    //float LiftMpm3000 = 3000.f / ((float)(*pRpmMpm[LIFT]) * 0.001f);
    //float TravMpm3000 = 3000.f / ((float)(*pRpmMpm[TRAV1]) * 0.001f);
    
    fRpmMpm[LIFT] = (float)(*pRpmMpm[LIFT]) * 0.001f;
    fRpmMpm[TRAV1] = (float)(*pRpmMpm[TRAV1]) * 0.001f;
    fMpm3000[LIFT] = 3000.f / fRpmMpm[LIFT];
    fMpm3000[TRAV1] = 3000.f / fRpmMpm[TRAV1];
#ifdef  __USE_MDX_FK
//RHS191212
			fRpmMpm[FORK] = ((float)(*pRATE_FK_RPM) * 0.01f) * (float)(*pRATE_FK_MPM) ;   
			float   fFkMpm3000 = 3000.f / ((float)(*pRATE_FK_RPM) * 0.01f) * (float)(*pRATE_FK_MPM);
			int32_t FkAccMsec = (int32_t)(fFkMpm3000 / 60.f / ((float)*pFKACC_AH * 0.1f) * 1000.f);
			int32_t FkDecMsec = (int32_t)(fFkMpm3000 / 60.f / ((float)*pFKDEC_AH * 0.1f) * 1000.f);
			
			if (FkAccMsec > 999)
				FkAccMsec = ROUNDOFF(FkAccMsec, -2);
			else
				FkAccMsec = ROUNDOFF(FkAccMsec, -1);
			
			MDX_DATA_List[FORK][MDX_ITEM_RAMP_T21_UP_CW].Value = FkAccMsec;
			MDX_DATA_List[FORK][MDX_ITEM_RAMP_T21_UP_CCW].Value = FkAccMsec;
			MDX_DATA_List[FORK][MDX_ITEM_RAMP_T22_UPDOWN].Value = FkAccMsec;
			
			if (FkDecMsec > 999)
				FkDecMsec = ROUNDOFF(FkDecMsec, -2);
			else
				FkDecMsec = ROUNDOFF(FkDecMsec, -1);
			
			MDX_DATA_List[FORK][MDX_ITEM_RAMP_T21_DOWN_CW].Value = FkDecMsec;
			MDX_DATA_List[FORK][MDX_ITEM_RAMP_T21_DOWN_CCW].Value = FkDecMsec;
			MDX_DATA_List[FORK][MDX_ITEM_STOP_RAMP_T23].Value = FkDecMsec;
			MDX_DATA_List[FORK][MDX_ITEM_EMG_RAMP_T24].Value = FkDecMsec;
			
			float   fFkMpm2Rpm = ((float)(*pRATE_FK_RPM) * 0.01f) / (float)(*pRATE_FK_MPM);
			int32_t FkSpd1 = (int32_t)((float)(*pFKUS_AH) * fFkMpm2Rpm * 1000.f);    // 자동 고속
			int32_t FkSpd2 = (int32_t)((float)(*pFKUS_AM) * fFkMpm2Rpm * 1000.f);    // 자동 중속
			int32_t FkSpd3 = (int32_t)((float)(*pFKLS_AH) * fFkMpm2Rpm * 1000.f);    // Creep
			
			FkSpd1 = ROUNDOFF(FkSpd1, -3);
			FkSpd2 = ROUNDOFF(FkSpd2, -3);
			FkSpd3 = ROUNDOFF(FkSpd3, -3);
			
			MDX_DATA_List[FORK][MDX_ITEM_SETPOINT_N11].Value = -FkSpd3;
			MDX_DATA_List[FORK][MDX_ITEM_SETPOINT_N12].Value = -FkSpd2;
			MDX_DATA_List[FORK][MDX_ITEM_SETPOINT_N13].Value = -FkSpd1;
			
			MDX_DATA_List[FORK][MDX_ITEM_SETPOINT_N21].Value = FkSpd3;
			MDX_DATA_List[FORK][MDX_ITEM_SETPOINT_N22].Value = FkSpd2;
			MDX_DATA_List[FORK][MDX_ITEM_SETPOINT_N23].Value = FkSpd1;
    
    ////////////////////////////////////////////
    
#endif      
    TEMP_[9] = 1;
    MDX_DATA_List[LIFT][MDX_ITEM_JERKTIME].Value = (int32_t)((float)MENU_20X_List[ITEM_203].Value * 10.f);
    MDX_DATA_List[LIFT][MDX_ITEM_JERKTIME2].Value = (int32_t)((float)MENU_20X_List[ITEM_203].Value * 10.f);
    
    if (SpdSet[LIFT][SS_CREEP].DEC_MSEC > 9999) 
    {        
        MDX_DATA_List[LIFT][MDX_ITEM_RAMP_T11_DOWN_CW].Value  = ROUNDOFF(SpdSet[LIFT][SS_CREEP].DEC_MSEC, -3);
        MDX_DATA_List[LIFT][MDX_ITEM_RAMP_T11_DOWN_CCW].Value = ROUNDOFF(SpdSet[LIFT][SS_CREEP].DEC_MSEC, -3);
    }  
    else if (SpdSet[LIFT][SS_CREEP].DEC_MSEC > 999)
    {        
        MDX_DATA_List[LIFT][MDX_ITEM_RAMP_T11_DOWN_CW].Value  = ROUNDOFF(SpdSet[LIFT][SS_CREEP].DEC_MSEC, -2);
        MDX_DATA_List[LIFT][MDX_ITEM_RAMP_T11_DOWN_CCW].Value = ROUNDOFF(SpdSet[LIFT][SS_CREEP].DEC_MSEC, -2);
    }
    else
    {
        MDX_DATA_List[LIFT][MDX_ITEM_RAMP_T11_DOWN_CW].Value  = ROUNDOFF(SpdSet[LIFT][SS_CREEP].DEC_MSEC, -1);
        MDX_DATA_List[LIFT][MDX_ITEM_RAMP_T11_DOWN_CCW].Value = ROUNDOFF(SpdSet[LIFT][SS_CREEP].DEC_MSEC, -1);
    }
    
    if (SpdSet[LIFT][SS_EMG].DEC_MSEC > 9999)
    {
        MDX_DATA_List[LIFT][MDX_ITEM_STOP_RAMP_T13].Value     = ROUNDOFF(SpdSet[LIFT][SS_EMG].DEC_MSEC, -3);
        MDX_DATA_List[LIFT][MDX_ITEM_EMG_RAMP_T14].Value      = ROUNDOFF(SpdSet[LIFT][SS_EMG].DEC_MSEC, -3); 
    }
    else if (SpdSet[LIFT][SS_EMG].DEC_MSEC > 999)
    {
        MDX_DATA_List[LIFT][MDX_ITEM_STOP_RAMP_T13].Value     = ROUNDOFF(SpdSet[LIFT][SS_EMG].DEC_MSEC, -2);
        MDX_DATA_List[LIFT][MDX_ITEM_EMG_RAMP_T14].Value      = ROUNDOFF(SpdSet[LIFT][SS_EMG].DEC_MSEC, -2); 
    }
    else
    {
        MDX_DATA_List[LIFT][MDX_ITEM_STOP_RAMP_T13].Value     = ROUNDOFF(SpdSet[LIFT][SS_EMG].DEC_MSEC, -1);
        MDX_DATA_List[LIFT][MDX_ITEM_EMG_RAMP_T14].Value      = ROUNDOFF(SpdSet[LIFT][SS_EMG].DEC_MSEC, -1);
    }    
    MDX_DATA_List[LIFT][MDX_ITEM_SW_LIMIT_CCW].Value = mm2inc(LIFT, MENU_20X_List[ITEM_232].Value);
    MDX_DATA_List[LIFT][MDX_ITEM_SW_LIMIT_CW].Value  = mm2inc(LIFT, MENU_20X_List[ITEM_233].Value);
    MDX_DATA_List[LIFT][MDX_ITEM_POS_WINDOW].Value   = mm2inc(LIFT, MENU_20X_List[ITEM_234].Value);
    MDX_DATA_List[LIFT][MDX_ITEM_POS_OFFSET].Value   = mm2inc(LIFT, MENU_20X_List[ITEM_243].Value);
    MDX_DATA_List[LIFT][MDX_ITEM_BIN_DI04].Value = 0xC;//RHS191231
    
    if ((*pLmtSwFlt) & 0x1)
    {
//        MDX_DATA_List[LIFT][MDX_ITEM_BIN_DI04].Value = 0xE;
 //       MDX_DATA_List[LIFT][MDX_ITEM_BIN_DI05].Value = 0xF;
            MDX_DATA_List[LIFT][MDX_ITEM_BIN_DI05].Value = 0xB;
		_INT_LIFT_LMTOFF_ = 0;
    }
    else
    {
//        MDX_DATA_List[LIFT][MDX_ITEM_BIN_DI04].Value = 0;
        MDX_DATA_List[LIFT][MDX_ITEM_BIN_DI05].Value = 0;
		_INT_LIFT_LMTOFF_ = 1;
    }
    MDX_DATA_List[LIFT][MDX_ITEM_LAG_ERR].Value = mm2inc(LIFT, MENU_20X_List[ITEM_235].Value);
    if (*pCtrlType[LIFT] == 0)      // DOG 타입
    {
        MDX_DATA_List[LIFT][MDX_ITEM_REFERENCE_OFFSET].Value = mm2inc(LIFT, MENU_4XX_List[ITEM_401].Value + MENU_10X_List[ITEM_117].Value);     // Lift_MinMm + Fork Dn Level
    }
    
    MDX_DATA_List[FORK][MDX_ITEM_LAG_ERR].Value = mm2inc(FORK, MENU_30X_List[ITEM_330].Value);
	
    MDX_DATA_List[TRAV1][MDX_ITEM_JERKTIME].Value = (int32_t)((float)MENU_25X_List[ITEM_253].Value * 10.f);
	
	MDX_DATA_List[FORK1][MDX_ITEM_JERKTIME].Value = (int32_t)((float)MENU_30X_List[ITEM_303].Value * 10.f);
	MDX_DATA_List[FORK2][MDX_ITEM_JERKTIME].Value = (int32_t)((float)MENU_30X_List[ITEM_303].Value * 10.f);

    TEMP_[9] = 2;
    if (SpdSet[TRAV1][SS_CREEP].DEC_MSEC > 9999)    
    {
        MDX_DATA_List[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CW].Value  = ROUNDOFF(SpdSet[TRAV1][SS_CREEP].DEC_MSEC, -3);
        MDX_DATA_List[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CCW].Value = ROUNDOFF(SpdSet[TRAV1][SS_CREEP].DEC_MSEC, -3);
    }
    else if (SpdSet[TRAV1][SS_CREEP].DEC_MSEC > 999)    
    {
        MDX_DATA_List[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CW].Value  = ROUNDOFF(SpdSet[TRAV1][SS_CREEP].DEC_MSEC, -2);
        MDX_DATA_List[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CCW].Value = ROUNDOFF(SpdSet[TRAV1][SS_CREEP].DEC_MSEC, -2);
    }
    else
    {
        MDX_DATA_List[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CW].Value  = ROUNDOFF(SpdSet[TRAV1][SS_CREEP].DEC_MSEC, -1);
        MDX_DATA_List[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CCW].Value = ROUNDOFF(SpdSet[TRAV1][SS_CREEP].DEC_MSEC, -1);    
    }

    if (SpdSet[TRAV1][SS_EMG].DEC_MSEC > 9999)
    {
        MDX_DATA_List[TRAV1][MDX_ITEM_STOP_RAMP_T13].Value     = ROUNDOFF(SpdSet[TRAV1][SS_EMG].DEC_MSEC, -3);
        MDX_DATA_List[TRAV1][MDX_ITEM_EMG_RAMP_T14].Value      = ROUNDOFF(SpdSet[TRAV1][SS_EMG].DEC_MSEC, -3);
    }
    else if (SpdSet[TRAV1][SS_EMG].DEC_MSEC > 999)
    {
        MDX_DATA_List[TRAV1][MDX_ITEM_STOP_RAMP_T13].Value     = ROUNDOFF(SpdSet[TRAV1][SS_EMG].DEC_MSEC, -2);
        MDX_DATA_List[TRAV1][MDX_ITEM_EMG_RAMP_T14].Value      = ROUNDOFF(SpdSet[TRAV1][SS_EMG].DEC_MSEC, -2);
    }
    else
    {
        MDX_DATA_List[TRAV1][MDX_ITEM_STOP_RAMP_T13].Value     = ROUNDOFF(SpdSet[TRAV1][SS_EMG].DEC_MSEC, -1);
        MDX_DATA_List[TRAV1][MDX_ITEM_EMG_RAMP_T14].Value      = ROUNDOFF(SpdSet[TRAV1][SS_EMG].DEC_MSEC, -1);
    }
    MDX_DATA_List[TRAV1][MDX_ITEM_SW_LIMIT_CCW].Value = mm2inc(TRAV1, MENU_25X_List[ITEM_282].Value);
    MDX_DATA_List[TRAV1][MDX_ITEM_SW_LIMIT_CW].Value  = mm2inc(TRAV1, MENU_25X_List[ITEM_283].Value);
    MDX_DATA_List[TRAV1][MDX_ITEM_POS_WINDOW].Value   = mm2inc(TRAV1, MENU_25X_List[ITEM_284].Value);
    MDX_DATA_List[TRAV1][MDX_ITEM_POS_OFFSET].Value   = mm2inc(TRAV1, MENU_25X_List[ITEM_293].Value);
    //RHS20200217
    MDX_DATA_List[TRAV1][MDX_ITEM_BIN_DI04].Value = 0xC;//RHS191231
    if ((*pLmtSwFlt) & 0x2)
    {
        MDX_DATA_List[TRAV1][MDX_ITEM_BIN_DI05].Value = 0xB;
		_INT_TRAV1_LMTOFF_ = 0;
    }
    else
    {
//        MDX_DATA_List[TRAV1][MDX_ITEM_BIN_DI04].Value = 0;
        MDX_DATA_List[TRAV1][MDX_ITEM_BIN_DI05].Value = 0;
		_INT_TRAV1_LMTOFF_ = 1;
    }
    MDX_DATA_List[TRAV1][MDX_ITEM_LAG_ERR].Value = mm2inc(TRAV1, MENU_25X_List[ITEM_285].Value);
    TEMP_[9] = 3;
    /*if (*pCtrlType[LIFT] == 1)//RHS190502
    {   
		TEMP_[9] = 4;		
        InvParameterReadAccess(POS_OFFSET, ID_INV1, READ_PARA_4BYTE);
        TEMP_[9] = 5;
		InvParameterWriteAccess (POS_OFFSET, ID_INV1, MDX_DATA_List[LIFT][MDX_ITEM_POS_OFFSET].Value, WRITE_PARA_VLT_4BYTE);//LIFT
        TEMP_[9] = 6;
		InvParameterReadAccess(POS_OFFSET, ID_INV1, READ_PARA_4BYTE);
        TEMP_[9] = 7;
		InvParameterWriteAccess (POS_OFFSET, ID_INV1, MDX_DATA_List[LIFT][MDX_ITEM_POS_OFFSET].Value, WRITE_PARA_VLT_4BYTE);//LIFT
        TEMP_[9] = 8;
		InvParameterReadAccess(POS_OFFSET, ID_INV1, READ_PARA_4BYTE);
		TEMP_[9] = 9;
    }
    if (*pCtrlType[TRAV1] == 1)//RHS190502
    {   
		TEMP_[9] = 10;	
        InvParameterReadAccess(POS_OFFSET, ID_INV2, READ_PARA_4BYTE);
        TEMP_[9] = 11;
		InvParameterWriteAccess (POS_OFFSET, ID_INV2, MDX_DATA_List[TRAV1][MDX_ITEM_POS_OFFSET].Value, WRITE_PARA_VLT_4BYTE);//TRAV1
        TEMP_[9] = 12;
		InvParameterReadAccess(POS_OFFSET, ID_INV2, READ_PARA_4BYTE);
        TEMP_[9] = 13;
		InvParameterWriteAccess (POS_OFFSET, ID_INV2, MDX_DATA_List[TRAV1][MDX_ITEM_POS_OFFSET].Value, WRITE_PARA_VLT_4BYTE);//TRAV1
        TEMP_[9] = 14;
		InvParameterReadAccess(POS_OFFSET, ID_INV2, READ_PARA_4BYTE);
		TEMP_[9] = 15;
    }
*/
    
}


int32_t inc2mm (int32_t INV_TYPE, int32_t INC)
{
    float IncMm;
    
    IncMm = fRpmMpm[INV_TYPE] * 0.001f * (float)ENC_PPR * 4.f;

    return (int32_t)((float)INC / IncMm + 0.5f);    
}


int32_t mm2inc (int32_t INV_TYPE, int32_t MM)
{
    float IncMm;
    
    IncMm = fRpmMpm[INV_TYPE] * 0.001f * (float)ENC_PPR * 4.f;

    return (int32_t)((float)MM * IncMm + 0.5f);
}

uint32_t ChkMdxModbusData (void){						// ChkMdxData 대체 ,  값 확인 후 Write 실행
	paraTypeArray[TRAV1][MDX_ITEM_JERKTIME].wParaVal = MDX_DATA_List[TRAV1][MDX_ITEM_JERKTIME].Value;
	paraTypeArray[TRAV1][MDX_ITEM_JERKTIME].writeChk = true;						// Read 후 체크하여 다르면 Write 명령 실행 되도록
	paraTypeArray[TRAV1][MDX_ITEM_JERKTIME].flgParaReq = 1;
	paraTypeArray[TRAV1][MDX_ITEM_JERKTIME].retryCnt = 5;
	
	paraTypeArray[TRAV1][MDX_ITEM_POS_OFFSET].wParaVal = MDX_DATA_List[TRAV1][MDX_ITEM_POS_OFFSET].Value;
	paraTypeArray[TRAV1][MDX_ITEM_POS_OFFSET].writeChk = true;						
	paraTypeArray[TRAV1][MDX_ITEM_POS_OFFSET].flgParaReq = 1;
	paraTypeArray[TRAV1][MDX_ITEM_POS_OFFSET].retryCnt = 5;
	
	paraTypeArray[TRAV1][MDX_ITEM_SW_LIMIT_CCW].wParaVal = MDX_DATA_List[TRAV1][MDX_ITEM_SW_LIMIT_CCW].Value;
	paraTypeArray[TRAV1][MDX_ITEM_SW_LIMIT_CCW].writeChk = true;						
	paraTypeArray[TRAV1][MDX_ITEM_SW_LIMIT_CCW].flgParaReq = 1;
	paraTypeArray[TRAV1][MDX_ITEM_SW_LIMIT_CCW].retryCnt = 5;
	
	paraTypeArray[TRAV1][MDX_ITEM_SW_LIMIT_CW].wParaVal = MDX_DATA_List[TRAV1][MDX_ITEM_SW_LIMIT_CW].Value;
	paraTypeArray[TRAV1][MDX_ITEM_SW_LIMIT_CW].writeChk = true;						
	paraTypeArray[TRAV1][MDX_ITEM_SW_LIMIT_CW].flgParaReq = 1;
	paraTypeArray[TRAV1][MDX_ITEM_SW_LIMIT_CW].retryCnt = 5;
	
	paraTypeArray[TRAV1][MDX_ITEM_POS_WINDOW].wParaVal = MDX_DATA_List[TRAV1][MDX_ITEM_POS_WINDOW].Value;
	paraTypeArray[TRAV1][MDX_ITEM_POS_WINDOW].writeChk = true;						
	paraTypeArray[TRAV1][MDX_ITEM_POS_WINDOW].flgParaReq = 1;
	paraTypeArray[TRAV1][MDX_ITEM_POS_WINDOW].retryCnt = 5;
	
	paraTypeArray[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CW].wParaVal = MDX_DATA_List[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CW].Value;
	paraTypeArray[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CW].writeChk = true;						
	paraTypeArray[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CW].flgParaReq = 1;
	paraTypeArray[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CW].retryCnt = 5;
	
	paraTypeArray[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CCW].wParaVal = MDX_DATA_List[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CCW].Value;
	paraTypeArray[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CCW].writeChk = true;						
	paraTypeArray[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CCW].flgParaReq = 1;
	paraTypeArray[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CCW].retryCnt = 5;
	
	paraTypeArray[TRAV1][MDX_ITEM_STOP_RAMP_T13].wParaVal = MDX_DATA_List[TRAV1][MDX_ITEM_STOP_RAMP_T13].Value;
	paraTypeArray[TRAV1][MDX_ITEM_STOP_RAMP_T13].writeChk = true;					
	paraTypeArray[TRAV1][MDX_ITEM_STOP_RAMP_T13].flgParaReq = 1;
	paraTypeArray[TRAV1][MDX_ITEM_STOP_RAMP_T13].retryCnt = 5;
	
	paraTypeArray[TRAV1][MDX_ITEM_EMG_RAMP_T14].wParaVal = MDX_DATA_List[TRAV1][MDX_ITEM_EMG_RAMP_T14].Value;
	paraTypeArray[TRAV1][MDX_ITEM_EMG_RAMP_T14].writeChk = true;						
	paraTypeArray[TRAV1][MDX_ITEM_EMG_RAMP_T14].flgParaReq = 1;
	paraTypeArray[TRAV1][MDX_ITEM_EMG_RAMP_T14].retryCnt = 5;
	
	paraTypeArray[TRAV1][MDX_ITEM_LAG_ERR].wParaVal = MDX_DATA_List[TRAV1][MDX_ITEM_LAG_ERR].Value;
	paraTypeArray[TRAV1][MDX_ITEM_LAG_ERR].writeChk = true;						
	paraTypeArray[TRAV1][MDX_ITEM_LAG_ERR].flgParaReq = 1;
	paraTypeArray[TRAV1][MDX_ITEM_LAG_ERR].retryCnt = 5;
	
	
	return 0;
}

uint32_t ChkMdxData (void)
{

    // TRAV JERK TIME
	TEMP_[9] = 16;
    if (MDX_DATA_List[TRAV1][MDX_ITEM_JERKTIME].Value != InvParameterReadAccess(JERKTIME, ID_INV2, READ_PARA_4BYTE))
    {
    //    InvParameterWriteVerify(JERKTIME, ID_INV2, MDX_DATA_List[TRAV1][MDX_ITEM_JERKTIME].Value, WRITE_PARA_4BYTE);
        FaultRaise(94, 71);     // FLT94-71
        return MDX_ITEM_JERKTIME;
    }
	TEMP_[9] = 17;
    // LIMIT FAULT

    // TRAV POSITION OFFSET
    if (MDX_DATA_List[TRAV1][MDX_ITEM_POS_OFFSET].Value != InvParameterReadAccess(POS_OFFSET, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise(94, 72);     // FLT94-72
        return MDX_ITEM_POS_OFFSET;
    }
    TEMP_[9] = 18;
    // TRAV SW LIMIT CCW
    if (MDX_DATA_List[TRAV1][MDX_ITEM_SW_LIMIT_CCW].Value != InvParameterReadAccess(SW_LIMIT_CCW, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 73);    // FLT94-73
        return MDX_ITEM_SW_LIMIT_CCW;
    }
    TEMP_[9] = 19;
    // TRAV SW LIMIT CW
    if (MDX_DATA_List[TRAV1][MDX_ITEM_SW_LIMIT_CW].Value != InvParameterReadAccess(SW_LIMIT_CW, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 74);    // FLT94-74
        return MDX_ITEM_SW_LIMIT_CW;
    }
	TEMP_[9] = 20;
    // TRAV POS WINDOW
    if (MDX_DATA_List[TRAV1][MDX_ITEM_POS_WINDOW].Value != InvParameterReadAccess(POS_WINDOW, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 75);    // FLT94-75
        return MDX_ITEM_POS_WINDOW;
    }    
	TEMP_[9] = 21;
    // TRAV RAMP_T11_DOWN_CW
    if (MDX_DATA_List[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CW].Value != InvParameterReadAccess(RAMP_T11_DOWN_CW, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 76);    // FLT94-76
        return MDX_ITEM_RAMP_T11_DOWN_CW;
    }
    TEMP_[9] = 22;
    // TRAV RAMP_T11_DOWN_CCW
    if (MDX_DATA_List[TRAV1][MDX_ITEM_RAMP_T11_DOWN_CCW].Value != InvParameterReadAccess(RAMP_T11_DOWN_CCW, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 77);    // FLT94-77
        return MDX_ITEM_RAMP_T11_DOWN_CCW;
    }
    TEMP_[9] = 23;
    // TRAV STOP_RAMP_T13
    if (MDX_DATA_List[TRAV1][MDX_ITEM_STOP_RAMP_T13].Value != InvParameterReadAccess(STOP_RAMP_T13, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 78);    // FLT94-78
        return MDX_ITEM_STOP_RAMP_T13;
    }
    TEMP_[9] = 24;
    // TRAV EMG_RAMP_T14
    if (MDX_DATA_List[TRAV1][MDX_ITEM_EMG_RAMP_T14].Value != InvParameterReadAccess(EMG_RAMP_T14, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 79);    // FLT94-79
        return MDX_ITEM_EMG_RAMP_T14;
    }
    TEMP_[9] = 25;
    // TRAV LAG ERROR
    if (MDX_DATA_List[TRAV1][MDX_ITEM_LAG_ERR].Value != InvParameterReadAccess(LAG_ERR, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 80);    // FLT94-80
        return MDX_ITEM_LAG_ERR;
    }
	TEMP_[9] = 26;
#ifdef  __USE_MDX_FK
    // TRAV RAMP_T21_UP_CW
/*    if (MDX_DATA_List[TRAV1][MDX_ITEM_RAMP_T21_UP_CW].Value != InvParameterReadAccess(RAMP_T21_UP_CW, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 81);    // FLT94-81
        return MDX_ITEM_RAMP_T21_UP_CW;
    }    
    
    // TRAV RAMP_T21_DOWN_CW
    if (MDX_DATA_List[TRAV1][MDX_ITEM_RAMP_T21_DOWN_CW].Value != InvParameterReadAccess(RAMP_T21_DOWN_CW, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 82);    // FLT94-82
        return MDX_ITEM_RAMP_T21_DOWN_CW;
    }      
    
    // TRAV RAMP_T21_UP_CCW
    if (MDX_DATA_List[TRAV1][MDX_ITEM_RAMP_T21_UP_CCW].Value != InvParameterReadAccess(RAMP_T21_UP_CCW, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 83);    // FLT94-83
        return MDX_ITEM_RAMP_T21_UP_CCW;
    }     
    
    // TRAV RAMP_T21_DOWN_CCW
    if (MDX_DATA_List[TRAV1][MDX_ITEM_RAMP_T21_DOWN_CCW].Value != InvParameterReadAccess(RAMP_T21_DOWN_CCW, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 84);    // FLT94-84
        return MDX_ITEM_RAMP_T21_DOWN_CCW;
    }
    
    // TRAV RAMP_T22_UPDOWN
    if (MDX_DATA_List[TRAV1][MDX_ITEM_RAMP_T22_UPDOWN].Value != InvParameterReadAccess(RAMP_T22_UPDOWN, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 85);    // FLT94-85
        return MDX_ITEM_RAMP_T22_UPDOWN;
    }
    
    // TRAV STOP_RAMP_T23
    if (MDX_DATA_List[TRAV1][MDX_ITEM_STOP_RAMP_T23].Value != InvParameterReadAccess(STOP_RAMP_T23, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 86);    // FLT94-86
        return MDX_ITEM_STOP_RAMP_T23;
    }
    
    // TRAV EMG_RAMP_T24
    if (MDX_DATA_List[TRAV1][MDX_ITEM_EMG_RAMP_T24].Value != InvParameterReadAccess(EMG_RAMP_T24, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 87);    // FLT94-87
        return MDX_ITEM_EMG_RAMP_T24;
    } 
    
    // TRAV SETPOINT_N11
    if (MDX_DATA_List[TRAV1][MDX_ITEM_SETPOINT_N11].Value != InvParameterReadAccess(SETPOINT_N11, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 88);    // FLT94-88
        return MDX_ITEM_SETPOINT_N11;
    }
    
    // TRAV SETPOINT_N12
    if (MDX_DATA_List[TRAV1][MDX_ITEM_SETPOINT_N12].Value != InvParameterReadAccess(SETPOINT_N12, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 89);    // FLT94-89
        return MDX_ITEM_SETPOINT_N12;
    }
    
    // TRAV SETPOINT_N13
    if (MDX_DATA_List[TRAV1][MDX_ITEM_SETPOINT_N13].Value != InvParameterReadAccess(SETPOINT_N13, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 90);    // FLT94-90
        return MDX_ITEM_SETPOINT_N13;
    }
    
    // TRAV SETPOINT_N21
    if (MDX_DATA_List[TRAV1][MDX_ITEM_SETPOINT_N21].Value != InvParameterReadAccess(SETPOINT_N21, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 91);    // FLT94-91
        return MDX_ITEM_SETPOINT_N21;
    }    
    
    // TRAV SETPOINT_N22
    if (MDX_DATA_List[TRAV1][MDX_ITEM_SETPOINT_N22].Value != InvParameterReadAccess(SETPOINT_N22, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 92);    // FLT94-92
        return MDX_ITEM_SETPOINT_N22;
    }    
    
    // TRAV SETPOINT_N23
    if (MDX_DATA_List[TRAV1][MDX_ITEM_SETPOINT_N23].Value != InvParameterReadAccess(SETPOINT_N23, ID_INV2, READ_PARA_4BYTE))
    {
        FaultRaise (94, 93);    // FLT94-93
        return MDX_ITEM_SETPOINT_N23;
    }    
   */ 
#endif    
    return 0;
}

void CalibOperation_Mdx (void)
{
    static uint32_t flgLtPosOut = 0;
    static uint32_t flgLtStnOut = 0;
    static int32_t  LtSen1 = 0;
    static int32_t  LtSen2 = 0;
    static int32_t  LtPosMm;
    //static int32_t  LtStnNum;

    
    if ((*pCalibCmd[LIFT] == 1) || TsData.TunningCmd.bit.LTTUNNING || (LtCalibStep >= 90))
    {
        if (*pCtrlType[LIFT] == 0)      // 도그타입
        {
            switch (LtCalibStep)
            {
                case    0 : 
                    if (ST_LHP && ST_LDD && ST_LSU && !ST_LSD)
                    {
                        if (ST_FCLR12)
                        {    
                            SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
                            _INV_LIFT_MODESEL_ = LIFT_JOG_MODE;
                            TsData.STAT3.bit.L_INI = 1;
                            _INV_LIFT_MTSEL_ = 1;
                            LevNum = 1;
                            LtSenMm = 0;                        
                            LtPosMm = 0;
                            LtSen1 = 0;
                            LtSen2 = 0;
                            flgLtPosOut = 0;
                            flgLtStnOut = 0;
                            
                            MENU_60X_List[ITEM_601].Value = 0;      // TOTAL STN LEV
                            MENU_60X_List[ITEM_602].Value = 0;      // STN LEV 1
                            MENU_60X_List[ITEM_603].Value = 0;      // STN LEV 2
                            MENU_60X_List[ITEM_604].Value = 0;      // STN LEV 3
                            MENU_60X_List[ITEM_605].Value = 0;      // STN LEV 4
                            MENU_60X_List[ITEM_606].Value = 0;      // STN LEV 5
                            MENU_60X_List[ITEM_607].Value = 0;      // STN LEV 6
                            MENU_60X_List[ITEM_608].Value = 0;      // STN LEV 7
                            MENU_60X_List[ITEM_609].Value = 0;      // STN LEV 8
                            
                            if (ST_SSU && !ST_SSD)
                            {
                                MENU_60X_List[ITEM_602 + MENU_60X_List[ITEM_601].Value].Value = POSI_MM[LIFT][1];//POS_STATE[LIFT];
                                MENU_60X_List[ITEM_601].Value++;
                            }
                            LtCalibStep = 1;
                        }
                        else
                        {
                            LtCalibStep = 0;
                            FaultRaise(33, 18);     // FLT33-18
                        }
                    }
                    else
                    {
                        SC_STATE = INIT;	*pflgAbnormalInit = 0;
                    }
                    break;
                                    
                case    1 :
                    _INV_LIFT_JOGP_ = 1;
                    _INV_LIFT_STOP_ = 1;
                    LtCalibStep = 2;
                    break;
                
                case    2 :
                    if (LtSenMm == 0)   // 승강 센서 간격 측정
                    {
                        if (ST_LSD && !ST_LSU && (LtSen1 == 0))
                            LtSen1 = POS_STATE[LIFT];
                        if (!ST_LSU && !ST_LSD && (LtSen2 == 0))
                        {
                            LtSen2 = POS_STATE[LIFT];
                            LtSenMm = LtSen2 - LtSen1;
                        }
                    }
                    
                    if (!ST_LSU && !ST_LSD)
                        flgLtPosOut = 1;
                    
                    if (flgLtPosOut && ST_LSU && ST_LSD)
                    {
                        _INV_LIFT_JOGP_ = 0;
                        _INV_LIFT_STOP_ = 0;
                        flgLtPosOut = 0;
                        LtPosMm = POS_STATE[LIFT];
                    }
                    
                    if (!ST_SSU && !ST_SSD)
                        flgLtStnOut = 1;
                    
                    if (flgLtStnOut && ST_SSU && ST_SSD)
                    {
                        
                        flgLtStnOut = 0;
                        MENU_60X_List[ITEM_602 + MENU_60X_List[ITEM_601].Value].Value = POS_STATE[LIFT] - (LtSenMm >> 1) - *pLift_DnPosMm;
                        MENU_60X_List[ITEM_601].Value++;                  
                    }
                    
                    if (!_INV_LIFT_MTTN_ && !_INV_LIFT_JOGP_)
                    {
                        _INV_LIFT_STOP_ = 0;
                        LevNum++;
                        POSI_MM[LIFT][LevNum] = LtPosMm - (LtSenMm >> 1) - *pLift_DnPosMm;
                        MENU_4XX_List[LevNum].Value = POSI_MM[LIFT][LevNum];
                        LCD_SaveSprom(MENU_4XX, LevNum, MENU_4XX_List[LevNum].Value);    
                        
                        if (*pPosiNumMax[LIFT] <= LevNum)
                        {
                            LtCalibStep = 90;       // 완료, 홈복귀
                            
                            for (int32_t i = ITEM_601 ; i <= ITEM_609 ; i++)
                            {
                                LCD_SaveSprom(MENU_60X, i, MENU_60X_List[i].Value);
                            }
                            
                            *pCalibCmd[LIFT] = 2;
                            LCD_SaveSprom(MENU_10X, ITEM_106, MENU_10X_List[ITEM_106].Value);
                            TsData.STAT3.bit.L_INI = 0;
                            TsData.STAT3.bit.L_INIOK = 1;                        
                            TsData.TunningCmd.bit.LTTUNNING = 0;                                        
                        }
                        else
                        {
                            LtCalibStep = 1;       // 출발
                        }                
                    }
                    break;
                
                case    90 :    // 홈복귀
                    LtHomeStep = 1;
                    LtCalibStep = 91;
                    break;
                    
                case    91 :
                    HomeOperation_Lift_DogType();
                    if ((LtHomeStep == 0) && (HpChk[LIFT] == 1))
                        LtCalibStep = 99;
                    break;
                
                case    99 :
                    LtCalibStep = 0;
                    RACK_Create();
                    STN_Create();
                    SC_STATE = INIT;	*pflgAbnormalInit = 0;
                    break;
            }
        }
        else
        {
            TsData.STAT3.bit.L_INIOK = 1;
            *pCalibCmd[LIFT] = 2;
            LCD_SaveSprom(MENU_10X, ITEM_106, MENU_10X_List[ITEM_106].Value); 
            TsData.TunningCmd.bit.LTTUNNING = 0;
            SC_STATE = INIT;	*pflgAbnormalInit = 0;
        }        
    }
    
    if ((*pCalibCmd[TRAV1] == 1) || TsData.TunningCmd.bit.TRTUNNING)
    {
        if (*pCtrlType[TRAV1] == 0)     // 도그타입
        {    
            switch (TrCalibStep)
            {
                case    0 :
                    TsData.STAT3.bit.T_INI = 1;
                    LCD_SaveSprom(MENU_10X, ITEM_107, 0);
                    TrCalibStep = 1;
                    break;
                    
                case    1 :
                    TrCalibStep = 2;
                    break;
                    
                case    2 :
                    TrCalibStep = 0;
                    TsData.STAT3.bit.T_INI = 0;
                    TsData.STAT3.bit.T_INIOK = 1;
                    *pCalibCmd[TRAV1] = 2;
                    LCD_SaveSprom(MENU_10X, ITEM_107, MENU_10X_List[ITEM_107].Value); 
                    TsData.TunningCmd.bit.TRTUNNING = 0;
                    SC_STATE = INIT;	*pflgAbnormalInit = 0;
                    break;
            }
        }
        else                           //  POSITION 센서타입
        {
            TsData.STAT3.bit.T_INIOK = 1;
            *pCalibCmd[TRAV1] = 2;
            LCD_SaveSprom(MENU_10X, ITEM_107, MENU_10X_List[ITEM_107].Value); 
            TsData.TunningCmd.bit.TRTUNNING = 0;
            SC_STATE = INIT;	*pflgAbnormalInit = 0;
        }
    }
    
    if (TsData.TsFuncKey.bit.RESET || RHS2.bit.RESET || RDC.bit.RESET)
    {
        RDC.bit.RESET = 0;
        RHS2.bit.RESET = 0;
        TsData.TsFuncKey.bit.RESET = 0;
                
        _INV_LIFT_MODESEL_ = LIFT_JOG_MODE;
        _INV_LIFT_STOP_ = 0;
        _INV_LIFT_RPDSTOP_ = 0;
        _INV_LIFT_START_ = 0;
        *pCalibCmd[LIFT] = 0;
        TsData.TunningCmd.bit.LTTUNNING = 0;
                
        _INV_TRAV1_MODESEL_ = TRAV1_JOG_MODE;
        _INV_TRAV1_STOP_ = 0;
        _INV_TRAV1_RPDSTOP_ = 0;
        _INV_TRAV1_START_ = 0;
        *pCalibCmd[TRAV1] = 0;
        TsData.TunningCmd.bit.TRTUNNING = 0;
         
        _INV_FORK1_MODESEL_ = FORK1_JOG_MODE;	
		_INV_FORK1_RPDSTOP_ = 0;
		_INV_FORK1_STOP_ = 0;
		_INV_FORK1_JOGN_ = 0;
		_INV_FORK1_START_ = 0;   

        _INV_FORK2_MODESEL_ = FORK1_JOG_MODE;
		_INV_FORK2_RPDSTOP_ = 0;
		_INV_FORK2_STOP_ = 0;
		_INV_FORK2_JOGN_ = 0;
		_INV_FORK2_START_ = 0;   
		
        SC_STATE = SETUP_MODE;
    } 
}


void LtMdxDogProc (void)
{
    static int32_t LtMdxDogProcStep;
    static int32_t StartMm;
    static int32_t EndMm;
    static int32_t MoveDir;
    static int32_t SpdChgMm;
    static int32_t MoveMm;
    //static int32_t SpdChgSpd1;
    //static int32_t SpdChgSpd2;
//    static uint32_t StopSenMask;
//    static uint32_t StopSenStat;
    
    if (LtMdxDogProcStart)
    {
        switch (LtMdxDogProcStep)
        {
            case 0 :
                StartMm = POS_STATE[LIFT];      //MDX61B.STATE1[LIFT].part.POSITION;
                EndMm = POS_CONTROL[LIFT];      //MDX61B.CONTROL1[LIFT].part.POSITION;
                if (StartMm < EndMm)    MoveDir = 0;
                else                    MoveDir = 1;
                MoveMm = labs(StartMm - EndMm);
                SpdChgMm = (MoveMm - *pCreepMm[LIFT]) >> 1;
				cntLtCrpStop = 0;
                LtCrpStartMm = 0;
                LtCrpEndMm = 0;
				LtOverrunCnt = 0;
                
                if (_INV_LIFT_STN_)         // 스테이션
                {
                    /*
                    StopSenMask = 0x0300;                   // 임시프로그램 CJ스테이션 도그 위치 오류
                    if (_INV_LIFT_LSUD_)    // 상위치
                        StopSenStat = 0x0200;
                    else                    // 하위치
                        StopSenStat = 0x0100;
                    */

                    StopSenMask = 0x6000;
                    if (_INV_LIFT_LSUD_)    // 상위치
                        StopSenStat = 0x4000;
                    else                    // 하위치
                        StopSenStat = 0x2000;
                    

                }
                else                        // 랙
                {
                    StopSenMask = 0x0300;
                    if (_INV_LIFT_LSUD_)    // 상위치
                        StopSenStat = 0x0200;
                    else                    // 하위치
                        StopSenStat = 0x0100;
                }

                if (MoveDir == 0)   // 상승방향
                {
                    if (MoveMm > (*pCreepMm[LIFT] + *pCreepMm[LIFT]))
                    {
                        POS_CONTROL[LIFT] -= *pCreepMm[LIFT];
                        if (SpdData[LIFT].SPEED > SpdSet[LIFT][SS_CREEP].SPEED)
                        {
                            SpdChgSpd1 = (int16_t)((float)SpdData[LIFT].SPEED * 0.9f);       //hsh171109
                            SpdChgSpd2 = (int16_t)((SpdData[LIFT].SPEED - SpdSet[LIFT][SS_CREEP].SPEED) >> 1) + SpdSet[LIFT][SS_CREEP].SPEED;
                            if (SpdChgSpd1 < SpdChgSpd2)
                            {
                                SpdChgSpd1 = SpdChgSpd2;
                            }
                            LtMdxDogProcStep = 9;
                        }
                        else
                        {
                            SpdData[LIFT].SPEED = SpdSet[LIFT][SS_CREEP].SPEED;
                            LtMdxDogProcStep = 10;
                        }
                    }
                    else    // 
                    {
                        SpdData[LIFT].SPEED = SpdSet[LIFT][SS_CREEP].SPEED;
                        POS_CONTROL[LIFT] += *pCreepMm[LIFT];
                        LtMdxDogProcStep = 10;
                    }
                }
                else                // 하강방향
                {
                    if (MoveMm > (*pCreepMm[LIFT] + *pCreepMm[LIFT]))
                    {
                        POS_CONTROL[LIFT] += *pCreepMm[LIFT];
                        if (SpdData[LIFT].SPEED > SpdSet[LIFT][SS_CREEP].SPEED)
                        {
                            SpdChgSpd1 = (int16_t)((float)SpdData[LIFT].SPEED * 0.8f);       //hsh171109
                            SpdChgSpd2 = (int16_t)((SpdData[LIFT].SPEED - SpdSet[LIFT][SS_CREEP].SPEED) >> 1) + SpdSet[LIFT][SS_CREEP].SPEED;
                            if (SpdChgSpd1 < SpdChgSpd2)
                            {
                                SpdChgSpd1 = SpdChgSpd2;
                            }
                            LtMdxDogProcStep = 9;
                        }
                        else
                        {
                            SpdData[LIFT].SPEED = SpdSet[LIFT][SS_CREEP].SPEED;
                            LtMdxDogProcStep = 10;
                        }
                    }
                    else
                    {
                        SpdData[LIFT].SPEED = SpdSet[LIFT][SS_CREEP].SPEED;
                        POS_CONTROL[LIFT] -= *pCreepMm[LIFT];
                        LtMdxDogProcStep = 10;
                    }
                }
                
                //_INV_LIFT_START_ = 1;
                //_INV_LIFT_STOP_ = 1;  
                
                break;
            case 9 :
                _INV_LIFT_START_ = 1;
                _INV_LIFT_STOP_ = 1; 
                LtMdxDogProcStep = 1;
                break;
            
            case 10 :   // Creep 속도로 시작
                _INV_LIFT_START_ = 1;
                _INV_LIFT_STOP_ = 1;
                LtMdxDogProcStep = 2;            
                break;
            
            case 1 :
                if (MoveDir == 0) // 상승방향   // 이동중
                {
                    if (POS_STATE[LIFT] >= (StartMm + SpdChgMm))
                    {
                        //if ((SpdData[LIFT].SPEED - 3) > _INV_LIFT_STESPD1_)
                        if (SpdChgSpd1 > _INV_LIFT_STESPD1_)         //hsh171109
                        {
                            //SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
                            SpdData[LIFT].SPEED = SpdSet[LIFT][SS_CREEP].SPEED;
                            POS_CONTROL[LIFT] = EndMm + *pCreepMm[LIFT];
							
                            LtMdxDogProcStep = 2;
                            break;
                        }
                    }
                    
                    /*
                    if (ST_LDU)
                    {
                        if ((MDX61B.STATE2[LIFT].part.SPEED) > (int16_t)((float)SpdSet[LIFT][SS_AT_H].SPEED * 0.9f))
                        {
                            SpdData[LIFT].SPEED = SpdSet[LIFT][SS_HOME2].SPEED;
                        }
                    }
					*/
                }
                else // 하강방향
                {
                    if (POS_STATE[LIFT] <= (StartMm - SpdChgMm))
                    {
                        //if ((SpdData[LIFT].SPEED - 3) > labs(_INV_LIFT_STESPD1_))
                        if (SpdChgSpd1 > labs(_INV_LIFT_STESPD1_))    
                        {
                            //SpdData[LIFT] = SpdSet[LIFT][SS_CREEP];
                            SpdData[LIFT].SPEED = SpdSet[LIFT][SS_CREEP].SPEED;
                            POS_CONTROL[LIFT] = EndMm - *pCreepMm[LIFT];
                            LtMdxDogProcStep = 2;
                            break;
                        }
                    }
                    /*
                    if (ST_LDD)
                    {
                        if ((MDX61B.STATE2[LIFT].part.SPEED) < (int16_t)(-(float)SpdSet[LIFT][SS_AT_H].SPEED * 0.9f))
                        {
                            SpdData[LIFT].SPEED = SpdSet[LIFT][SS_HOME2].SPEED;
                        }
                    }
					*/
                }
                break;
                
            case 2 :
                if ((ST18.part.X16_X31 & StopSenMask) == StopSenStat)
                {
                    if (labs(POS_CONTROL[LIFT] - POS_STATE[LIFT]) < (*pCreepMm[LIFT] + *pCreepMm[LIFT]))
                    {
                        if (MoveDir == 0) // 상승방향
                        {
                            //POS_CONTROL[LIFT] = POS_STATE[LIFT] + 25;   // 승강센서 간
                            if (cntLtCrpStop++ > *pLtCreepStopDly)
                            {
                                _INV_LIFT_START_ = 0;   
                                _INV_LIFT_STOP_ = 0; 
                                cntLtCrpStop = 0;
                                LtMdxDogProcStep = 3;
                            }                 
                        }
                        else
                        {
                            //POS_CONTROL[LIFT] = POS_STATE[LIFT] - 25;
                            if (cntLtCrpStop++ > *pLtCreepStopDly)
                            {
                                _INV_LIFT_START_ = 0;
                                _INV_LIFT_STOP_ = 0; 
                                cntLtCrpStop = 0;
                                LtMdxDogProcStep = 3;
                            }
                        }
                    }
                }
                                    
                if (MoveDir == 0) // 상승방향
                {
                    if (POS_STATE[LIFT] >= (EndMm + *pCreepMm[LIFT]))
                    {
                        FaultRaise (74, 10);    // FLT74-10
                    }
                }
                else // 하강방향
                {
                    if (POS_STATE[LIFT] <= (EndMm - *pCreepMm[LIFT]))
                    {
                        FaultRaise (74, 11);    // FLT74-11
                    }
                }
                
                if (LtCrpStartMm == 0)      // hsh171108
                {
                    if (_INV_LIFT_STESPD1_ < (SpdSet[LIFT][SS_CREEP].SPEED + 3))
                    {
                        LtCrpStartMm = POS_STATE[LIFT];
                    }
                }
                
                break;
            case    3 :
                if (!_INV_LIFT_MTTN_)
                {
                    _INV_LIFT_START_ = 0;
                    _INV_LIFT_STOP_ = 0;
                    POS_CONTROL[LIFT] = EndMm;
                    LtCrpEndMm = POS_STATE[LIFT];   // hsh171108
                    LtMdxDogProcStep = 0;
                    LtMdxDogProcStart = 0;
                    
                    if (((_INV_LIFT_STN_ == 0) && (_INV_LIFT_LSUD_ == 0) && ST_LSU && !ST_LSD)   // 하위치
                     || ((_INV_LIFT_STN_ == 0) && (_INV_LIFT_LSUD_ == 1) && !ST_LSU && ST_LSD)
                     || ((_INV_LIFT_STN_ == 1) && (_INV_LIFT_LSUD_ == 0) && ST_SSU && !ST_SSD)   // 하위치
                     || ((_INV_LIFT_STN_ == 1) && (_INV_LIFT_LSUD_ == 1) && !ST_SSU && ST_SSD))
                    {
                        if ((POS_STATE[LIFT] <= (POS_CONTROL[LIFT] + (*pCreepMm[LIFT] >> 1)))
                         && (POS_STATE[LIFT] >= (POS_CONTROL[LIFT] - (*pCreepMm[LIFT] >> 1))))
                        {
                            MdxDogPosiOffset[LIFT] += POS_STATE[LIFT] - POS_CONTROL[LIFT];
                        }
                        else
                        {
                            FaultRaise (74, 12);    // FLT74-12
                            break;
                        }
                    }
                    else
                    {
                        if (LtOverrunCnt++ >= 3)
                        {
                            FaultRaise (74, 13);
                            break;
                        }
                        else
                        {
                            LtMdxDogProcStart = 1;
                            LtMdxDogProcStep = 20;
                        }
                    }
                }                
                break;
                
            // OVERRUN
            case    20 :
                if (_INV_LIFT_STN_)     // STATION
                {
                    StopSenMask = 0x6000;
                    if (_INV_LIFT_LSUD_)    // 상위치
                        StopSenStat = 0x4000;
                    else                    // 하위치
                        StopSenStat = 0x2000;
                    
                    if (((_INV_LIFT_LSUD_ == 0) && (!ST_SSU && !ST_SSD))                                // 상승방향
                     || ((_INV_LIFT_LSUD_ == 1) && ((ST_SSU && ST_SSD) || (ST_SSU && !ST_SSD))))    
                    {
                        MoveDir = 0;
                        SpdData[LIFT].SPEED = SpdSet[LIFT][SS_CREEP].SPEED;
                        POS_CONTROL[LIFT] += *pCreepMm[LIFT];
                        LtMdxDogProcStep = 10;
                    }
                    else if (((_INV_LIFT_LSUD_ == 0) && ((ST_SSU && ST_SSD) || (!ST_SSU && ST_SSD)))    // 하강방향
                          || ((_INV_LIFT_LSUD_ == 1) && (!ST_SSU && !ST_SSD)))
                    {
                        MoveDir = 1;
                        SpdData[LIFT].SPEED = SpdSet[LIFT][SS_CREEP].SPEED;
                        POS_CONTROL[LIFT] -= *pCreepMm[LIFT];
                        LtMdxDogProcStep = 10;
                    }
                    else
                    {
                        FaultRaise (74, 14);    // FLT74-14
                        break;
                    }
                }
                else        // RACK  
                {
                    StopSenMask = 0x0300;
                    if (_INV_LIFT_LSUD_)    // 상위치
                        StopSenStat = 0x0200;
                    else                    // 하위치
                        StopSenStat = 0x0100;
                    
                    if (((_INV_LIFT_LSUD_ == 0) && (!ST_LSU && !ST_LSD))                                // 상승방향
                     || ((_INV_LIFT_LSUD_ == 1) && ((ST_LSU && ST_LSD) || (ST_LSU && !ST_LSD))))    
                    {
                        MoveDir = 0;
                        SpdData[LIFT].SPEED = SpdSet[LIFT][SS_CREEP].SPEED;

                        POS_CONTROL[LIFT] += *pCreepMm[LIFT];
                        LtMdxDogProcStep = 10;
                    }
                    else if (((_INV_LIFT_LSUD_ == 0) && ((ST_LSU && ST_LSD) || (!ST_LSU && ST_LSD)))    // 하강방향
                          || ((_INV_LIFT_LSUD_ == 1) && (!ST_LSU && !ST_LSD)))
                    {
                        MoveDir = 1;
                        SpdData[LIFT].SPEED = SpdSet[LIFT][SS_CREEP].SPEED;
                        POS_CONTROL[LIFT] -= *pCreepMm[LIFT];
                        LtMdxDogProcStep = 10;

                    }
                    else
                    {
                        FaultRaise (74, 15);    // FLT74-15
                        break;
                    }
                }

                break;
        }   
    }
    else
    {
        LtMdxDogProcStep = 0;
        MDX61B.CONTROL1[LIFT].bit.START = 0;
        MDX61B.CONTROL1[LIFT].bit.STOP = 0;
    }
}
#endif


