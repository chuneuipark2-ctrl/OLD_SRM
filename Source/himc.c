#include    "base.h"


#ifdef __USE_HIMC

void CalibOperation_Himc (void)
{
    if ((*pCalibCmd[LIFT] == 1) || TsData.TunningCmd.bit.LTTUNNING)
    {
        switch (LtCalibStep)
        {
            case    0 :                
                if ((HIMC[LIFT].STATE1.part.INV_STATE & 0x00FF) != 0x0003)
                {
                    _INV_LIFT_MTSEL_ = 1;
                    _INV_LIFT_MODESEL_ = LIFT_CALIB_MODE;
					TsData.STAT3.bit.L_INI = 1;
                    LCD_SaveSprom(MENU_10X, ITEM_106, 0); 
                    LtCalibStep = 1;
                }

                break;
                
            case    1 :
                if (HIMC[LIFT].STATE1.part.INV_STATE == 0x0903)     // Calibration 완료
                {
                    LtCalibStep = 2;
                }
                break;
                
            case    2 :
                if (RxMailPosiData(LIFT))
                {
                    LtCalibStep = 0;
                    TsData.STAT3.bit.L_INI = 0;
                    TsData.STAT3.bit.L_INIOK = 1;
                    *pCalibCmd[LIFT] = 2;
                    LCD_SaveSprom(MENU_10X, ITEM_106, MENU_10X_List[ITEM_106].Value); 
                            
                    TsData.TunningCmd.bit.LTTUNNING = 0;
                    HpChk[LIFT] = 0;
                    LtHomeStep = 1;
                    SC_STATE = HOME_MODE;
                }
                break;
        }
    }
    
    if ((*pCalibCmd[TRAV1] == 1) || TsData.TunningCmd.bit.TRTUNNING)
    {
        switch (TrCalibStep)
        {
            case    0 :
                if ((HIMC[TRAV1].STATE1.part.INV_STATE & 0x00FF) != 0x0003)
                {
                    _INV_TRAV1_MTSEL_ = 1;
                    _INV_TRAV1_MODESEL_ = TRAV1_CALIB_MODE;
					TsData.STAT3.bit.T_INI = 1;
                    LCD_SaveSprom(MENU_10X, ITEM_107, 0);
                    TrCalibStep = 1;
                }

                break;
                
            case    1 :
                if (HIMC[TRAV1].STATE1.part.INV_STATE == 0x0903)     // Calibration 완료
                {
                    TrCalibStep = 2;
                }
                break;
                
            case    2 :
                if (RxMailPosiData(TRAV1))
                {
                    TrCalibStep = 0;
                    TsData.STAT3.bit.T_INI = 0;
                    TsData.STAT3.bit.T_INIOK = 1;
                    *pCalibCmd[TRAV1] = 2;
                    LCD_SaveSprom(MENU_10X, ITEM_107, MENU_10X_List[ITEM_107].Value); 
                    TsData.TunningCmd.bit.TRTUNNING = 0;
                    HpChk[TRAV1] = 0;
                    TrHomeStep = 1;
                    SC_STATE = HOME_MODE;
                }
                break;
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
                
        SC_STATE = SETUP_MODE;
    } 
}


void ChkMailData(void)
{
    static uint32_t cntMailChksum[2] = {0,0};
    static uint32_t cntInitMailRetry[2] = {0,0};

    // H-NET MAIL CHKSUM 확인
    if (HIMC[LIFT].STATE1.bit.MAIL_CHKSUM != MailChksum[LIFT])
    {
        flgMailData[LIFT] = 0;
        
        if (HIMC[LIFT].STATE3.bit.INV_RD)
        {     
            if (cntInitMailRetry[LIFT] >= 5)
            {
                FaultRaise (95, 1);     //FLT95-1 
                cntInitMailRetry[LIFT] = 0;
            }
            if (cntMailChksum[LIFT]++ > 10)
            {
                TxMailInvData(LIFT);
                cntMailChksum[LIFT] = 0;
                cntInitMailRetry[LIFT]++;
            }   
        }
    }
    else
    {
        flgMailData[LIFT] = 1;
        cntMailChksum[LIFT] = 0;
        cntInitMailRetry[LIFT] = 0;
    }
        
    if (HIMC[TRAV1].STATE1.bit.MAIL_CHKSUM != MailChksum[TRAV1])
    {
        flgMailData[TRAV1] = 0;
        
        if (HIMC[TRAV1].STATE3.bit.INV_RD)
        {
            if (cntInitMailRetry[TRAV1] >= 5)
            {
                FaultRaise (95, 2);     //FLT95-2
                cntInitMailRetry[TRAV1] = 0;
            }
            if (cntMailChksum[TRAV1]++ > 10)
            {
                TxMailInvData(TRAV1);
                cntMailChksum[TRAV1] = 0;
                cntInitMailRetry[TRAV1]++;
            }
        }
    }
    else
    {
        flgMailData[TRAV1] = 1;
        cntMailChksum[TRAV1] = 0;
        cntInitMailRetry[TRAV1] = 0;
    }
}

#endif
