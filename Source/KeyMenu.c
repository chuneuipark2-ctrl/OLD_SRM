#include    "base.h"
#include    <stdlib.h>
#include    <math.h>

#define	SIGN_POS						5
#define	LAST_POS						13	//	Sign + 5 + Point, 1 + 5 + 1

int32_t Init_MENU_10X[MENU_10X_ITEM_MAX + 1];
int32_t Init_MENU_15X[MENU_15X_ITEM_MAX + 1];
int32_t Init_MENU_20X[MENU_20X_ITEM_MAX + 1];
int32_t Init_MENU_25X[MENU_25X_ITEM_MAX + 1];
int32_t Init_MENU_30X[MENU_30X_ITEM_MAX + 1];
int32_t Init_MENU_35X[MENU_35X_ITEM_MAX + 1];
int32_t Init_MENU_4XX[MENU_4XX_ITEM_MAX + 1];
int32_t Init_MENU_5XX[MENU_5XX_ITEM_MAX + 1];
int32_t Init_MENU_6XX[MENU_6XX_ITEM_MAX + 1];
int32_t Init_MENU_60X[MENU_60X_ITEM_MAX + 1];
int32_t Init_MENU_61X[MENU_61X_ITEM_MAX + 1];
int32_t Init_MENU_61Y[MENU_61Y_ITEM_MAX + 1];
int32_t Init_MENU_62X[MENU_62X_ITEM_MAX + 1];
int32_t Init_MENU_62Y[MENU_62Y_ITEM_MAX + 1];
int32_t Init_MENU_63X[MENU_63X_ITEM_MAX + 1];
int32_t Init_MENU_63Y[MENU_63Y_ITEM_MAX + 1];
int32_t Init_MENU_64X[MENU_64X_ITEM_MAX + 1];
int32_t Init_MENU_64Y[MENU_64Y_ITEM_MAX + 1];
int32_t Init_MENU_65X[MENU_65X_ITEM_MAX + 1];
int32_t Init_MENU_65Y[MENU_65Y_ITEM_MAX + 1];
int32_t Init_MENU_66X[MENU_66X_ITEM_MAX + 1];
int32_t Init_MENU_66Y[MENU_66Y_ITEM_MAX + 1];
int32_t Init_MENU_67X[MENU_67X_ITEM_MAX + 1];
int32_t Init_MENU_67Y[MENU_67Y_ITEM_MAX + 1];
int32_t Init_MENU_68X[MENU_68X_ITEM_MAX + 1];
int32_t Init_MENU_68Y[MENU_68Y_ITEM_MAX + 1];
int32_t Init_MENU_69X[MENU_69X_ITEM_MAX + 1];
int32_t Init_MENU_69Y[MENU_69Y_ITEM_MAX + 1];
int32_t Init_MENU_7XX[MENU_7XX_ITEM_MAX + 1];
int32_t Init_MENU_8XX[MENU_8XX_ITEM_MAX + 1];
int32_t Init_MENU_9XX[MENU_9XX_ITEM_MAX + 1];

uint32_t    LCD_Update;
volatile	ItemType	*pItem;
DIGIT_Type	Digit;

char    hsh_test_str[30];
uint32_t    *menu_name_add;

// Inverter Parameter Control         ksh230116  -----------------------------------------------
uint16_t paraMenuIdx = 0;											// HHT MENU930 - Select Menu Index   0: Para Addr Menu,  1: Write Parameter Value Menu 
int16_t paraAddrIdx = -1;												// Para Addr Menu - Address Index Var
int16_t paraOldIdx = -1;												// Para Addr Select Change Check Var
uint8_t hht_paraReq = 0;												// HHT Change and Enter Menu - Check Var
uint8_t cnt_reqTimeout = 0;												// HHT Change and Enter Menu - Check Var
bool editCursor = false;													// Blink Current Cursor Position Check Var

uint16_t cnt_offsetTimeout[2] = {0,0};                     // Offset Change Wait Count
extern uint16_t initMon;
typedef enum _HHT_PARA_LIST_
{
    LIFT_P_GAIN = 0,   LIFT_I_GAIN, 
		TRAV1_P_GAIN,   TRAV1_I_GAIN,
		FORK1_P_GAIN,   FORK1_I_GAIN,
		LIFT_TRQ_BOOST, TRAV1_TRQ_BOOST, FORK1_TRQ_BOOST,
		LIFT_LAG_ERROR,  TRAV1_LAG_ERROR, FORK1_LAG_ERROR,
		LIFT_DI0, LIFT_DI1, //LIFT_DI2, LIFT_DI3, LIFT_DI4, LIFT_DI5, LIFT_DI6, LIFT_DI7,
		TRAV1_DI0, TRAV1_DI1, //TRAV1_DI2, TRAV1_DI3, TRAV1_DI4, TRAV1_DI5, TRAV1_DI6, TRAV1_DI7,
		FORK1_DI0, FORK1_DI1, //FORK1_DI2, FORK1_DI3, FORK1_DI4, FORK1_DI5, FORK1_DI6, FORK1_DI7,
		LIFT_DO0, LIFT_DO1, //LIFT_DO2, LIFT_DO3, LIFT_DO4, LIFT_DO5, LIFT_DO6, LIFT_DO7,
		TRAV1_DO0, TRAV1_DO1, //TRAV1_DO2, TRAV1_DO3, TRAV1_DO4, TRAV1_DO5, TRAV1_DO6, TRAV1_DO7,
		FORK1_DO0, FORK1_DO1, //FORK1_DO2, FORK1_DO3, FORK1_DO4, FORK1_DO5, FORK1_DO6, FORK1_DO7,
        LIFT_POSWIN, TRAV1_POSWIN,
	  HHT_PARA_CNT
}	HHT_PARA_LIST;


// Struct HHT Parameter Reference
typedef struct
{
	char pStrInvParameter[13];									// HHT Display String Array - Max 13 char
	ParaChange_TypeDef* pReqParaStruct;	// Parameter Request Struct Mapping Pointer
} HHT_ReqStruct;

HHT_ReqStruct HHT_ParaRequest[HHT_PARA_CNT];

//-------------------------------------------------------------------------------------
 

LCD_Type	Current, Previous;
uint32_t    CursorX, CursorY;
int32_t     CurrentValue;
uint32_t    LCD_ErrorUpdate;
uint32_t    LCD_FaultResetUpdate;

uint32_t    flg_SetDateTime;
extern uint16_t	flgFIN_FkHome;
extern uint16_t	Fk1Step,Fk2Step;

// HHT Inverter Read/Write Parameter Reference Init Function            Need to Defined After Parameter Init Function  (InitParameteReference)
void InitHparameterReference(){
	
	// Vel P/I Gain
	sprintf(HHT_ParaRequest[LIFT_P_GAIN].pStrInvParameter,"LIFT P GAIN  ");									// Text 자릿수 13자리로 맞춰줘야함
	HHT_ParaRequest[LIFT_P_GAIN].pReqParaStruct = &paraTypeArray[LIFT][29];						// InitParameteReference 에 정의된 파라미터 인덱스랑 맞춰야함
	sprintf(HHT_ParaRequest[LIFT_I_GAIN].pStrInvParameter,"LIFT I GAIN  ");
	HHT_ParaRequest[LIFT_I_GAIN].pReqParaStruct = &paraTypeArray[LIFT][30];
	
	sprintf(HHT_ParaRequest[TRAV1_P_GAIN].pStrInvParameter,"TRAV1 P GAIN ");
	HHT_ParaRequest[TRAV1_P_GAIN].pReqParaStruct = &paraTypeArray[TRAV1][29];
	sprintf(HHT_ParaRequest[TRAV1_I_GAIN].pStrInvParameter,"TRAV1 I GAIN ");
	HHT_ParaRequest[TRAV1_I_GAIN].pReqParaStruct = &paraTypeArray[TRAV1][30];
	
	sprintf(HHT_ParaRequest[FORK1_P_GAIN].pStrInvParameter,"FORK1 P GAIN ");
	HHT_ParaRequest[FORK1_P_GAIN].pReqParaStruct = &paraTypeArray[FORK1][2];
	sprintf(HHT_ParaRequest[FORK1_I_GAIN].pStrInvParameter,"FORK1 I GAIN ");
	HHT_ParaRequest[FORK1_I_GAIN].pReqParaStruct = &paraTypeArray[FORK1][3];
	
	// Torque Boost
	sprintf(HHT_ParaRequest[LIFT_TRQ_BOOST].pStrInvParameter,"LIFT TRQ BST ");
	HHT_ParaRequest[LIFT_TRQ_BOOST].pReqParaStruct = &paraTypeArray[LIFT][31];
	
	sprintf(HHT_ParaRequest[TRAV1_TRQ_BOOST].pStrInvParameter,"TRAV1 TRQ BST");
	HHT_ParaRequest[TRAV1_TRQ_BOOST].pReqParaStruct = &paraTypeArray[TRAV1][31];
	
	sprintf(HHT_ParaRequest[FORK1_TRQ_BOOST].pStrInvParameter,"FORK1 TRQ BST");
	HHT_ParaRequest[FORK1_TRQ_BOOST].pReqParaStruct = &paraTypeArray[FORK1][5];
	
	// Lag Error
	sprintf(HHT_ParaRequest[LIFT_LAG_ERROR].pStrInvParameter,"LIFT LAG ERR ");
	HHT_ParaRequest[LIFT_LAG_ERROR].pReqParaStruct = &paraTypeArray[LIFT][12];
	sprintf(HHT_ParaRequest[TRAV1_LAG_ERROR].pStrInvParameter,"TRAV1 LAG ERR");
	HHT_ParaRequest[TRAV1_LAG_ERROR].pReqParaStruct = &paraTypeArray[TRAV1][12];
	sprintf(HHT_ParaRequest[FORK1_LAG_ERROR].pStrInvParameter,"FORK1 LAG ERR");
	HHT_ParaRequest[FORK1_LAG_ERROR].pReqParaStruct = &paraTypeArray[FORK1][4];
	
	// Digital Input 
	sprintf(HHT_ParaRequest[LIFT_DI0].pStrInvParameter,"LIFT DI 0    ");
	HHT_ParaRequest[LIFT_DI0].pReqParaStruct = &paraTypeArray[LIFT][32];
	sprintf(HHT_ParaRequest[LIFT_DI1].pStrInvParameter,"LIFT DI 1    ");
	HHT_ParaRequest[LIFT_DI1].pReqParaStruct = &paraTypeArray[LIFT][33];
	
	sprintf(HHT_ParaRequest[TRAV1_DI0].pStrInvParameter,"TRAV1 DI 0   ");
	HHT_ParaRequest[TRAV1_DI0].pReqParaStruct = &paraTypeArray[TRAV1][32];      
	sprintf(HHT_ParaRequest[TRAV1_DI1].pStrInvParameter,"TRAV1 DI 1   ");
	HHT_ParaRequest[TRAV1_DI1].pReqParaStruct = &paraTypeArray[TRAV1][33];
	
	sprintf(HHT_ParaRequest[FORK1_DI0].pStrInvParameter,"FORK1 DI 0   ");
	HHT_ParaRequest[FORK1_DI0].pReqParaStruct = &paraTypeArray[FORK1][6];
	sprintf(HHT_ParaRequest[FORK1_DI1].pStrInvParameter,"FORK1 DI 1   ");
	HHT_ParaRequest[FORK1_DI1].pReqParaStruct = &paraTypeArray[FORK1][7];
	
	// Digital Output 
	sprintf(HHT_ParaRequest[LIFT_DO0].pStrInvParameter,"LIFT DO 0    ");
	HHT_ParaRequest[LIFT_DO0].pReqParaStruct = &paraTypeArray[LIFT][34];
	sprintf(HHT_ParaRequest[LIFT_DO1].pStrInvParameter,"LIFT DO 1    ");
	HHT_ParaRequest[LIFT_DO1].pReqParaStruct = &paraTypeArray[LIFT][35];
	
	sprintf(HHT_ParaRequest[TRAV1_DO0].pStrInvParameter,"TRAV1 DO 0   ");
	HHT_ParaRequest[TRAV1_DO0].pReqParaStruct = &paraTypeArray[TRAV1][34];
	sprintf(HHT_ParaRequest[TRAV1_DO1].pStrInvParameter,"TRAV1 DO 1   ");
	HHT_ParaRequest[TRAV1_DO1].pReqParaStruct = &paraTypeArray[TRAV1][35];
	
	sprintf(HHT_ParaRequest[FORK1_DO0].pStrInvParameter,"FORK1 DO 0   ");
	HHT_ParaRequest[FORK1_DO0].pReqParaStruct = &paraTypeArray[FORK1][8];
	sprintf(HHT_ParaRequest[FORK1_DO1].pStrInvParameter,"FORK1 DO 1   ");
	HHT_ParaRequest[FORK1_DO1].pReqParaStruct = &paraTypeArray[FORK1][9];
    
    sprintf(HHT_ParaRequest[LIFT_POSWIN].pStrInvParameter,"LIFT POSWIN  ");
	HHT_ParaRequest[LIFT_POSWIN].pReqParaStruct = &paraTypeArray[LIFT][8];
	sprintf(HHT_ParaRequest[TRAV1_POSWIN].pStrInvParameter,"TRAV1 POSWIN ");
	HHT_ParaRequest[TRAV1_POSWIN].pReqParaStruct = &paraTypeArray[TRAV1][8];
}


uint16_t ValueChangeCheck(int32_t Value)
{
	int32_t	a;
	
	switch ( Current.Menu )
	{
		case MENU_10X :
			switch ( Current.Item )
			{	
				//	Change No Check	 
                case ITEM_100 :     // SC ID
                case ITEM_123 :     // GROUP NUM
                case ITEM_126 :     // PROJEC NUM
                    return 0;   				
				default       :	a = Init_MENU_10X[Current.Item];    break;
			}
			break;
            
        case MENU_15X :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_15X[Current.Item];    break;
			}
			break;
            
        case MENU_20X :
			switch ( Current.Item )
			{	
				//	Change No Check
                case ITEM_236 :     // LT MIN MM
                case ITEM_237 :     // LT MAX MM
                case ITEM_238 :     // LT TOTAL MM
                case ITEM_239 :     // LT DEC MM (AT-H)
                case ITEM_240 :     // LT DEC MM (AT-M)
                case ITEM_241 :     // LT DEC MM (EMG-H)
                case ITEM_242 :     // LT DEC MM (EMG-M)
                    return 0;
				default       :	a = Init_MENU_20X[Current.Item];    break;
			}
			break;
            
        case MENU_25X :
			switch ( Current.Item )
			{	
				//	Change No Check
                case ITEM_286 :     // TR MIN MM
                case ITEM_287 :     // TR MAX MM
                case ITEM_288 :     // TR TOTAL MM
                case ITEM_289 :     // TR DEC MM (AT-H)
                case ITEM_290 :     // TR DEC MM (AT-M)
                case ITEM_291 :     // TR DEC MM (EMG-H)
                case ITEM_292 :     // TR DEC MM (EMG-M) 
                    return 0;
				default       :	a = Init_MENU_25X[Current.Item];    break;
			}
			break;
            
        case MENU_30X :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_30X[Current.Item];    break;
			}
			break;
            
        case MENU_35X :
			switch ( Current.Item )
			{	
				//	Change No Check
                //case ITEM_350 : return 0;		break;
				default       :	a = Init_MENU_35X[Current.Item];    break;
			}
			break;
            
        case MENU_4XX :
			switch ( Current.Item )
			{	
				//	Change No Check
                //case ITEM_400 : return 0;		break;
				default       :	a = Init_MENU_4XX[Current.Item];    break;
			}
			break;
            
        case MENU_5XX :
			switch ( Current.Item )
			{	
				//	Change No Check
                //case ITEM_500 : return 0;		break;
				default       :	a = Init_MENU_5XX[Current.Item];    break;
			}
			break;

        case MENU_60X :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_60X[Current.Item];    break;
			}
			break;
            
        case MENU_61X :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_61X[Current.Item];    break;
			}
			break;
            
        case MENU_61Y :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_61Y[Current.Item];    break;
			}
			break;   

        case MENU_62X :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_62X[Current.Item];    break;
			}
			break;
            
        case MENU_62Y :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_62Y[Current.Item];    break;
			}
			break;   

        case MENU_63X :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_63X[Current.Item];    break;
			}
			break;
            
        case MENU_63Y :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_63Y[Current.Item];    break;
			}
			break;   

        case MENU_64X :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_64X[Current.Item];    break;
			}
			break;
            
        case MENU_64Y :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_64Y[Current.Item];    break;
			}
			break;   

        case MENU_65X :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_65X[Current.Item];    break;
			}
			break;
            
        case MENU_65Y :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_65Y[Current.Item];    break;
			}
			break;   

        case MENU_66X :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_66X[Current.Item];    break;
			}
			break;
            
        case MENU_66Y :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_66Y[Current.Item];    break;
			}
			break;   

        case MENU_67X :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_67X[Current.Item];    break;
			}
			break;
            
        case MENU_67Y :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_67Y[Current.Item];    break;
			}
			break;   

        case MENU_68X :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_68X[Current.Item];    break;
			}
			break;
            
        case MENU_68Y :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_68Y[Current.Item];    break;
			}
			break;   

        case MENU_69X :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_69X[Current.Item];    break;
			}
			break;
            
        case MENU_69Y :
			switch ( Current.Item )
			{	
				//	Change No Check
				default       :	a = Init_MENU_69Y[Current.Item];    break;
			}
			break;               
            
        case MENU_7XX :
			switch ( Current.Item )
			{	
				//	Change No Check
                //case ITEM_700 : return 0;		break;
				default       :	a = Init_MENU_7XX[Current.Item];    break;
			}
			break;
            
        case MENU_8XX :
			switch ( Current.Item )
			{	
				//	Change No Check
                //case ITEM_800 : return 0;		break;
				default       :	a = Init_MENU_8XX[Current.Item];    break;
			}
			break;
            
        case MENU_9XX :
			switch ( Current.Item )
			{	
				//	Change No Check
                //case ITEM_900 : return 0;		break;
				default       :	a = Init_MENU_9XX[Current.Item];    break;
			}
			break;
            
		default : return 0;
	}
	
	if (a == Value)	a = 0;
	else			a = 1;
	
	return	a;
}


void	LCD_DisplayInt(uint32_t a)
{
    //char    temp_str[10];
    
    if((Current.Menu == MENU_4XX) || (Current.Menu == MENU_5XX) || (Current.Menu == MENU_7XX)
    || (Current.Menu == MENU_8XX) || (Current.Menu == MENU_9XX))
	{
        //sprintf(temp_str, "[%.3d]", a);
        GotoXY(0,0);
        printf("%.3d_", a);
	}
	else 
	{
        //sprintf(temp_str, "[%.2d] ", a);
        GotoXY(0,0);
        printf("%.2d_ ", a);
	}
    
    //printf(temp_str);
    
}


void    LCD_DisplayError (void)
{
    int32_t    temp_int;
    char*    tempchar;
    static int32_t  ErrNum;
    
    
    if (Current.Menu == MENU_05X)
    {
        temp_int = Current.Item - CursorY + 2;   
        if (temp_int <= 0)  temp_int += ItemLimit[Current.Menu] + 1;
        ErrNum = temp_int;
        
        GotoXY(0,0);
        printf("%s               ", pStrMENU_05X);
        for (uint16_t i = 1 ; i <= 3 ; i++)
        {
            GotoXY(0, i);
            if (temp_int > ItemLimit[Current.Menu] + 1) temp_int = 1;
            // ERROR NAME 표시
            //tempchar = pStrFltName[FaultState[temp_int][0]];
            //printf(" [%.2d] %s", temp_int++, tempchar);
            
            // ERROR CODE 표시
            if (FaultState[temp_int][0] == 0)
                printf(" [%.2d] NONE          ", temp_int);
            else
                printf(" [%.2d] ERROR %.2d-%.2d   ", temp_int, FaultState[temp_int][0], FaultState[temp_int][1]);
            temp_int++;
        }
    
        GotoXY(0,CursorY);
        printf("~");
        ErrNum += (CursorY - 1);
        if (ErrNum > (ItemLimit[Current.Menu] + 1)) ErrNum -= (ItemLimit[Current.Menu] + 1);
    }
    else
    {
        GotoXY(0,0);
        printf("ERROR CODE %.2d-%.2d", FaultState[ErrNum][0], FaultState[ErrNum][1]);
        
        for (uint32_t i = 0 ; i < 3 ; i++)
        {
            GotoXY(0, i + 1);
        
            //  에러 상세내역 갯수 : MENU_050_059_ITEM_MAX
            if ((Current.Item + i) <= MENU_050_059_ITEM_MAX)
            {
                switch (Current.Item + i)
                {
                    case 0 :    // FLT NAME
                        tempchar = pStrFltName[FaultState[ErrNum][0]];
                        printf("%s", tempchar);
                    case 1 :    // FLT DATE/TIME
                        printf("20%0.2d/%0.2d/%0.2d ",(FaultState[ErrNum][2] >> 16) & 0xFF, (FaultState[ErrNum][2] >> 8) & 0xFF, FaultState[ErrNum][2] & 0xFF);
                        printf("%0.2d:%0.2d:%0.2d ",   (FaultState[ErrNum][3] >> 16) & 0xFF, (FaultState[ErrNum][3] >> 8) & 0xFF, FaultState[ErrNum][3] & 0xFF);
                        break;
                    case 2 :
                        printf("MCU I/O :0x%.8x ", FaultState[ErrNum][4]);    break;
                    case 3 :
                        printf("STS1 I/O:0x%.8x ", FaultState[ErrNum][5]);    break;
                    case 4 :
                        printf("STS2 I/O:0x%.8x ", FaultState[ErrNum][6]);    break;
                    case 5 :
                        printf("SC STATE:0x%.8x ", FaultState[ErrNum][7]);    break;
					
					case 6 :
                        printf("ProcStep:%10d ", FaultState[ErrNum][8]);    break;
					case 7 :
                        printf("ProcNum :%10d ", FaultState[ErrNum][9]);    break;
					case 8 :
                        printf("Temp_[9]:%10d ", FaultState[ErrNum][10]);    break;
					case 9 :
                        printf("MDX FDIR:%10d ", FaultState[ErrNum][11]);    break;
					case 10 :
                        printf("T1FSPC  :%10d ", FaultState[ErrNum][12]);    break;
					case 11 :
                        printf("FORK1DIR:%10d ", FaultState[ErrNum][13]);    break;
                    
                    case 12 :
                        printf("LT_INV01:%10d ", FaultState[ErrNum][14]);    break;
                    case 13 :
                        printf("LT_INV02:%10d ", FaultState[ErrNum][15]);    break;
                    case 14 :
                        printf("LT_INV03:%10d ", FaultState[ErrNum][16]);    break;
                    case 15 :
                        printf("LT_INV04:%10d ", FaultState[ErrNum][17]);    break;
                    case 16 :
                        printf("LT_INV05:%10d ", FaultState[ErrNum][18]);    break;
                    case 17 :
                        printf("LT_INV06:%10d ", FaultState[ErrNum][19]);    break;
                    case 18 :
                        printf("LT_INV07:%10d ", FaultState[ErrNum][20]);    break;
                    case 19 :
                        printf("LT_INV08:%10d ", FaultState[ErrNum][21]);    break;
                    case 20 :
                        printf("LT_INV09:%10d ", FaultState[ErrNum][22]);    break;
                    case 21 :
                        printf("MC STATE:%10d ", FaultState[ErrNum][25]);   break;//RHS180920
                    case 22 :
                        printf("POS STAT:%10d ", FaultState[ErrNum][26]);   break;
                    case 23 :
                        printf("LTCRPSMM:%10d ", FaultState[ErrNum][27]);   break;
                    case 24 :
                        printf("LTCRPEMM:%10d ", FaultState[ErrNum][28]);   break;
                    case 25 :
                        printf("LTPOSOFF:%10d ", FaultState[ErrNum][29]);   break;
					
					/*
                    case 6 :
                        printf("CTRL POS:%10d ",   FaultState[ErrNum][15]);    break;  // CONTROL POSITION
                    case 7 :
                        printf("CTRL SPD:%10d ",   FaultState[ErrNum][16]);    break;  // CONTROL SPEED
                    case 8 :
                        printf("STAT POS:%10d ",   FaultState[ErrNum][21]);    break;  // STATE POSITION
                    case 9 :
                        printf("STAT SPD:%10d ",   FaultState[ErrNum][22]);    break;// STATE SPEED
					*/
                    default :
                        printf("        :0x%.8x ", FaultState[0][0]);    break;
                        //printf("%.2d:0x%.8x       ", Current.Item + i, FaultState[ErrNum][Current.Item + i]);
                }
            }
            else    printf("                    ");
        }
    }
}


void	LCD_DisplayMenu(void)
{
    int32_t    temp_int;
    uint16_t    IndexType = 0;
    volatile ItemType    *pTempItem;
    
    temp_int = Current.Item - CursorY + 2;   
    pTempItem = pItem - CursorY + 1;
    
    if (temp_int <= 0)
    {
        temp_int += ItemLimit[Current.Menu] + 1;
        pTempItem += ItemLimit[Current.Menu] + 1; 
    }
           
    if ((Current.Menu == MENU_4XX) || (Current.Menu == MENU_5XX) || (Current.Menu == MENU_7XX)
        || (Current.Menu == MENU_8XX) || (Current.Menu == MENU_9XX))   IndexType = 1;
    GotoXY(0, 0);      
        
    switch (Current.Menu)
    {
        case    MENU_TOP : printf("%s      ", pStrTopmenu);  break;
        case    MENU_0XX : printf("%s      ", pStrMENU_0XX); break;
        case    MENU_6XX : printf("%s      ", pStrMENU_6XX); break;    
    }
   
    for (uint16_t i = 1 ; i <= 3 ; i++)
    {
        GotoXY(0, i);
        if (temp_int > ItemLimit[Current.Menu] + 1)	
        {
            temp_int = 1;
            pTempItem -= ItemLimit[Current.Menu] + 1;
        }
        if(IndexType)   printf(" [%.3d]%s" , temp_int++, (pTempItem++)->pStringAddress);
        else            printf(" [%.2d] %s", temp_int++, (pTempItem++)->pStringAddress);    
    }
    
    GotoXY(0,CursorY);
    printf("~");
}

void	LCD_DisplayIndex( void )
{
	LCD_DisplayInt( Current.Item + 1 );
	//printf(" ");
    if((Current.Menu == MENU_4XX) || (Current.Menu == MENU_5XX) || (Current.Menu == MENU_7XX)
    || (Current.Menu == MENU_8XX) || (Current.Menu == MENU_9XX))
    {
        WriteStringXY( 4, 0, pItem->pStringAddress );
    }
    else
    {
        WriteStringXY( 3, 0, pItem->pStringAddress );
    }
}

void	LCD_DisplayValueNum(int32_t a)
{

	int32_t	b;
	int16_t	X;
	int32_t	Decimal;

	LCD_DisplayIndex();
	
	Decimal = 1000000;

    GotoXY(0, 1);
    printf("  ");
	if ( a < 0 )
	{
        //printf("     -");
        WriteStringXY(3, 1, "  -");
		a = abs(a);
	}
	else    WriteStringXY(3, 1, "  +"); //printf("     +");
	
	for ( X = SIGN_POS+1; X <= LAST_POS; X++)
	{
		if ( X == (LAST_POS - pItem->Point) )
		{
			printf(".");
		}
		else
		{
			b = ((int32_t) a / Decimal) % 10;
            printf("%d" , b);
			Decimal /= 10;
		}
	}
    printf("      ");
    WriteStringXY(0, 2, "                    ");
    
    if (Current.Status == DISPLAY_EDIT)
    {
        WriteStringXY(SIGN_POS + Digit.Pos, 2, "^");
    }

    if (*pflg_SetupMode)
    {
        GotoXY(0, 3);
        switch (Current.Menu)
		{
			case	MENU_20X : 	// LIFT DATA
				if (Current.Item == ITEM_243)   // TOTAL LEV 제외
                {
                    printf("%7d %7d [MM]", pOldPosiOffset[LIFT], POS_STATE[LIFT]);
                }
				else if(Current.Item == ITEM_234)   // POSITION GAIN
				{
					printf("      %7d [MM]  ", invPosiTolerance[LIFT]);
				}
				else if(Current.Item == ITEM_249)   // POSITION GAIN
				{
					printf("      %7.3f [1/s] ", ((float)(invPosiGain[LIFT])*0.001));
				}
                else     WriteStringXY(0, 3, "                    ");
				break;
			case	MENU_25X : 	// TRAV1 DATA
				if (Current.Item == ITEM_293)   // TOTAL LEV 제외
                {
                    printf("%7d %7d [MM]", pOldPosiOffset[TRAV1], POS_STATE[TRAV1]);
                }
				else if(Current.Item == ITEM_284)	//POSI TOLERANCE 
				{
                    printf("      %7d [MM]  ", POS_STATE[TRAV1]);					
				}
				else if(Current.Item == ITEM_299)   // POSITION GAIN
				{
					printf("      %7.3f [1/s] ", ((float)(invPosiGain[TRAV1])*0.001));
				}
                else     WriteStringXY(0, 3, "                    ");			
				break;
			
			case	MENU_30X : 	// FORK1 DATA
				if (Current.Item == ITEM_349)   // TOTAL LEV 제외
                {
					printf("      %7.3f [1/s] ", ((float)(invPosiGain[FORK])*0.001));
				}
				else if(Current.Item == ITEM_333)	//POSI TOLERANCE 
				{
                    printf("      %7d [MM]  ", POS_STATE[FORK]);					
				}
                else     WriteStringXY(0, 3, "                    ");			
				break;	
				
				
            case	MENU_4XX :  // LEV DATA
                if (Current.Item != ITEM_400)   // TOTAL LEV 제외
                {
                    printf("      %7d [MM]  ", POS_STATE[LIFT]);
                }
                else     WriteStringXY(0, 3, "                    ");
                break;
            
            case    MENU_5XX :  // BAY DATA
                if (Current.Item != ITEM_500)   // TOTAL BAY 제외
                {
                    printf("      %7d [MM]  ", POS_STATE[TRAV1]);
                }
                else     WriteStringXY(0, 3, "                    ");
                break;

            case    MENU_61X :  // STN#1
            case    MENU_61Y :  // STN#2
            case    MENU_62X :  // STN#3
            case    MENU_62Y :  // STN#4
            case    MENU_63X :  // STN#5
            case    MENU_63Y :  // STN#6
            case    MENU_64X :  // STN#7
            case    MENU_64Y :  // STN#8
            case    MENU_65X :  // STN#9
            case    MENU_65Y :  // STN#10
            case    MENU_66X :  // STN#11
            case    MENU_66Y :  // STN#12
            case    MENU_67X :  // STN#13
            case    MENU_67Y :  // STN#14
            case    MENU_68X :  // STN#15
            case    MENU_68Y :  // STN#16
            case    MENU_69X :  // STN#17
            case    MENU_69Y :  // STN#18
                switch (Current.Item)
                {
                    case    2 :      // STNxx-LIFT
                        printf("      %7d [MM]  ", POS_STATE[LIFT]);
                        break;
                    case    3 :      // STNxx-TRAV
                        printf("      %7d [MM]  ", POS_STATE[TRAV1]);
                        break;
                    default :
                        WriteStringXY(0, 3, "                    ");
                        break;
                }
                break;
            
            default :
                WriteStringXY(0, 3, "                    ");
                break;
        }
    }
    else    WriteStringXY(0, 3, "                    ");
    
}


void	LCD_DisplayLogo(void)
{
    WriteStringXY(0,0,pStrLogo1);
    WriteStringXY(0,1,pStrLogo2);
    WriteStringXY(0,2,pStrLogo3);
    //WriteStringXY(0,3,pStrLogo4);
    GotoXY(0,3);
    RTC_DateTimeShow();
    
    printf("20%0.2d/%0.2d/%0.2d  ",RTC_DateStructure.RTC_Year, RTC_DateStructure.RTC_Month, RTC_DateStructure.RTC_Date);
    printf("%0.2d:%0.2d:%0.2d",RTC_TimeStructure.RTC_Hours, RTC_TimeStructure.RTC_Minutes, RTC_TimeStructure.RTC_Seconds);
}

void LCD_DisplayIO (void)
{   
    LCD_DisplayIndex();
    
    switch (Current.Menu)
    {
        case MENU_00X :
            switch (Current.Item)
            {
                case ITEM_000 :
                    WriteStringXY(0,1,"IN :");
                    if (MCU_DI.all & BIT00_SET) printf("|");    else    printf("_");
                    if (MCU_DI.all & BIT01_SET) printf("|");    else    printf("_");
                    if (MCU_DI.all & BIT02_SET) printf("|");    else    printf("_");
                    if (MCU_DI.all & BIT03_SET) printf("|");    else    printf("_");
                    if (MCU_DI.all & BIT04_SET) printf("|");    else    printf("_");
                    if (MCU_DI.all & BIT05_SET) printf("|");    else    printf("_");
                    if (MCU_DI.all & BIT06_SET) printf("|");    else    printf("_");
                    if (MCU_DI.all & BIT07_SET) printf("|");    else    printf("_");
                    if (MCU_DI.all & BIT08_SET) printf("|");    else    printf("_");
                    if (MCU_DI.all & BIT09_SET) printf("|");    else    printf("_");
                    if (MCU_DI.all & BIT10_SET) printf("|");    else    printf("_");
                    if (MCU_DI.all & BIT11_SET) printf("|");    else    printf("_");
                    if (MCU_DI.all & BIT12_SET) printf("|");    else    printf("_");
                    if (MCU_DI.all & BIT13_SET) printf("|");    else    printf("_");
                    if (MCU_DI.all & BIT14_SET) printf("|");    else    printf("_");
                    if (MCU_DI.all & BIT15_SET) printf("|");    else    printf("_");
        
                    WriteStringXY(0,2,"OUT:");
                    if (MCU_DO.all & BIT00_SET) printf("|");    else    printf("_");
                    if (MCU_DO.all & BIT01_SET) printf("|");    else    printf("_");
                    if (MCU_DO.all & BIT02_SET) printf("|");    else    printf("_");
                    if (MCU_DO.all & BIT03_SET) printf("|");    else    printf("_");
                    if (MCU_DO.all & BIT04_SET) printf("|");    else    printf("_");
                    if (MCU_DO.all & BIT05_SET) printf("|");    else    printf("_");
                    if (MCU_DO.all & BIT06_SET) printf("|");    else    printf("_");
                    if (MCU_DO.all & BIT07_SET) printf("|");    else    printf("_");
                    if (MCU_DO.all & BIT08_SET) printf("|");    else    printf("_");
                    if (MCU_DO.all & BIT09_SET) printf("|");    else    printf("_");
                    if (MCU_DO.all & BIT10_SET) printf("|");    else    printf("_");
                    if (MCU_DO.all & BIT11_SET) printf("|");    else    printf("_");
                    if (MCU_DO.all & BIT12_SET) printf("|");    else    printf("_");
                    if (MCU_DO.all & BIT13_SET) printf("|");    else    printf("_");
                    if (MCU_DO.all & BIT14_SET) printf("|");    else    printf("_");
                    if (MCU_DO.all & BIT15_SET) printf("|");    else    printf("_");
                    WriteStringXY(0, 3, "    0123456789ABCDEF");
                    break;
            
                case ITEM_001 : // MCU S/W & LED
                    WriteStringXY(0,1,"SW2:");
                    if (ModeDIPSW.all & BIT00_SET) printf("|");    else    printf("_");
                    if (ModeDIPSW.all & BIT01_SET) printf("|");    else    printf("_");
                    if (ModeDIPSW.all & BIT02_SET) printf("|");    else    printf("_");
                    if (ModeDIPSW.all & BIT03_SET) printf("|");    else    printf("_");
                    if (ModeDIPSW.all & BIT04_SET) printf("|");    else    printf("_");
                    if (ModeDIPSW.all & BIT05_SET) printf("|");    else    printf("_");
                    if (ModeDIPSW.all & BIT06_SET) printf("|");    else    printf("_");
                    if (ModeDIPSW.all & BIT07_SET) printf("|");    else    printf("_");
                    printf("        ");
        
                    WriteStringXY(0,2,"UART:");
                    if (UART1_SEL) printf("RS-422 /");    else    printf("RS-232C/");
                    if (UART5_SEL) printf("RS-422 ");    else    printf("RS-232C");
                    WriteStringXY(0, 3, "                    ");
                    break;
                
                case ITEM_002 : // LIFT INV I/O
#ifdef  __USE_STMC  
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
#elif   __USE_MDX_FK
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
#elif   __USE_HIMC              
                    WriteStringXY(0,1,"IN :");
                    if (HIMC[LIFT].STATE1.bit.MX00) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MX01) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MX02) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MX03) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MX04) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MX05) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MX06) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MX07) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MX08) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MX09) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MX10) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MX11) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MX12) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MX13) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MX14) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MX15) printf("|");    else    printf("_");
                    WriteStringXY(0,2,"OUT:");
                    if (HIMC[LIFT].STATE1.bit.MY00) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MY01) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MY02) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MY03) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MY04) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MY05) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MY06) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MY07) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MY08) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MY09) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MY10) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MY11) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MY12) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MY13) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MY14) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE1.bit.MY15) printf("|");    else    printf("_");
                    WriteStringXY(0, 3, "    0123456789ABCDEF");
#endif  
                    break;
                    
                case ITEM_003 : // TRAV1 INV I/O
#ifdef  __USE_STMC  
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
#elif   __USE_MDX_FK
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
#elif   __USE_HIMC              
                    WriteStringXY(0,1,"IN :");
                    if (HIMC[TRAV1].STATE1.bit.MX00) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MX01) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MX02) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MX03) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MX04) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MX05) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MX06) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MX07) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MX08) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MX09) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MX10) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MX11) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MX12) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MX13) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MX14) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MX15) printf("|");    else    printf("_");
                    WriteStringXY(0,2,"OUT:");
                    if (HIMC[TRAV1].STATE1.bit.MY00) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MY01) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MY02) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MY03) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MY04) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MY05) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MY06) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MY07) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MY08) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MY09) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MY10) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MY11) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MY12) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MY13) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MY14) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE1.bit.MY15) printf("|");    else    printf("_");
                    WriteStringXY(0, 3, "    0123456789ABCDEF");
#endif  
                    break;
                    
                case ITEM_004 : // TRAV2 INV I/O
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
                    break;
                    
                case ITEM_005 : // STMC I/O
#ifdef  __USE_STMC                    
                    WriteStringXY(0,1,"IN :");
                    if (STMC_DI.all & BIT00_SET) printf("|");    else    printf("_");
                    if (STMC_DI.all & BIT01_SET) printf("|");    else    printf("_");
                    if (STMC_DI.all & BIT02_SET) printf("|");    else    printf("_");
                    if (STMC_DI.all & BIT03_SET) printf("|");    else    printf("_");
                    if (STMC_DI.all & BIT04_SET) printf("|");    else    printf("_");
                    if (STMC_DI.all & BIT05_SET) printf("|");    else    printf("_");
                    if (STMC_DI.all & BIT06_SET) printf("|");    else    printf("_");
                    if (STMC_DI.all & BIT07_SET) printf("|");    else    printf("_");
                    printf("        ");
        
                    WriteStringXY(0,2,"OUT:");
                    if (STMC_DO.all & BIT00_SET) printf("|");    else    printf("_");
                    if (STMC_DO.all & BIT01_SET) printf("|");    else    printf("_");
                    if (STMC_DO.all & BIT02_SET) printf("|");    else    printf("_");
                    if (STMC_DO.all & BIT03_SET) printf("|");    else    printf("_");
                    if (STMC_DO.all & BIT04_SET) printf("|");    else    printf("_");
                    if (STMC_DO.all & BIT05_SET) printf("|");    else    printf("_");
                    if (STMC_DO.all & BIT06_SET) printf("|");    else    printf("_");
                    if (STMC_DO.all & BIT07_SET) printf("|");    else    printf("_");
                    printf("        ");
                    if ((CuReadBit64(MKY43.REG.MFR) >> SA_STMC) & 0x1)  WriteStringXY(0, 3, "   (Connceted)      ");
                    else                                                WriteStringXY(0, 3, "   (Not Connected)  ");
                    break;
#else                  
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
                    break;
#endif
                    
                    
                case ITEM_006 :     //STS1
                    WriteStringXY(0,1,"IN1:");
                    if (MKY43.GM[SA_STS1][0] & BIT00_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][0] & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][0] & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][0] & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][0] & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][0] & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][0] & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][0] & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][0] & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][0] & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][0] & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][0] & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][0] & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][0] & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][0] & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][0] & BIT15_SET) printf("|");    else    printf("_");
        
                    WriteStringXY(0,2,"IN2:");
                    if (MKY43.GM[SA_STS1][1] & BIT00_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][1] & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][1] & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][1] & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][1] & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][1] & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][1] & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][1] & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][1] & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][1] & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][1] & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][1] & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][1] & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][1] & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][1] & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS1][1] & BIT15_SET) printf("|");    else    printf("_");
                    
                    if ((CuReadBit64(MKY43.REG.MFR) >> SA_STS1) & 0x1)  WriteStringXY(0, 3, "   (Connceted)      ");
                    else                                                WriteStringXY(0, 3, "   (Not Connected)  ");

                    break;
                    
                case ITEM_007 :     //STS2
                    WriteStringXY(0,1,"IN :");
                    if (MKY43.GM[SA_STS2][0] & BIT00_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS2][0] & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS2][0] & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS2][0] & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS2][0] & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS2][0] & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS2][0] & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS2][0] & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS2][0] & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS2][0] & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS2][0] & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS2][0] & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS2][0] & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS2][0] & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS2][0] & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS2][0] & BIT15_SET) printf("|");    else    printf("_");
        
                    WriteStringXY(0,2,"OUT:");
                    if (MKY43.GM[0][1] & BIT00_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[0][1] & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[0][1] & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[0][1] & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[0][1] & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[0][1] & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[0][1] & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[0][1] & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[0][1] & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[0][1] & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[0][1] & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[0][1] & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[0][1] & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[0][1] & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[0][1] & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[0][1] & BIT15_SET) printf("|");    else    printf("_");
                    
                    if ((CuReadBit64(MKY43.REG.MFR) >> SA_STS2) & 0x1)  WriteStringXY(0, 3, "   (Connceted)      ");
                    else                                                WriteStringXY(0, 3, "   (Not Connected)  ");
                    
                    break;
                    
                case ITEM_008:     //STS3
                    WriteStringXY(0,1,"IN1:");
                    if (MKY43.GM[SA_STS3][0] & BIT00_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][0] & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][0] & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][0] & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][0] & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][0] & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][0] & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][0] & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][0] & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][0] & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][0] & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][0] & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][0] & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][0] & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][0] & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][0] & BIT15_SET) printf("|");    else    printf("_");
        
                    WriteStringXY(0,2,"IN2:");
                    if (MKY43.GM[SA_STS3][1] & BIT00_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][1] & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][1] & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][1] & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][1] & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][1] & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][1] & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][1] & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][1] & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][1] & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][1] & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][1] & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][1] & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][1] & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][1] & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS3][1] & BIT15_SET) printf("|");    else    printf("_");
                    
                    if ((CuReadBit64(MKY43.REG.MFR) >> SA_STS3) & 0x1)  WriteStringXY(0, 3, "   (Connceted)      ");
                    else                                                WriteStringXY(0, 3, "   (Not Connected)  ");
                    
                    break;
                    
                case ITEM_009:     //STS4
                    WriteStringXY(0,1,"IN1:");
                    if (MKY43.GM[SA_STS4][0] & BIT00_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][0] & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][0] & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][0] & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][0] & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][0] & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][0] & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][0] & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][0] & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][0] & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][0] & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][0] & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][0] & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][0] & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][0] & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][0] & BIT15_SET) printf("|");    else    printf("_");
        
                    WriteStringXY(0,2,"IN2:");
                    if (MKY43.GM[SA_STS4][1] & BIT00_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][1] & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][1] & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][1] & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][1] & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][1] & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][1] & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][1] & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][1] & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][1] & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][1] & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][1] & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][1] & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][1] & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][1] & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.GM[SA_STS4][1] & BIT15_SET) printf("|");    else    printf("_");
                    
                    if ((CuReadBit64(MKY43.REG.MFR) >> SA_STS4) & 0x1)  WriteStringXY(0, 3, "   (Connceted)      ");
                    else                                                WriteStringXY(0, 3, "   (Not Connected)  ");
                    

                    break;
            }
            break;
            
        case MENU_01X :     // LIFT INV
            switch (Current.Item)
            {
                case ITEM_010 :     // LIFT INV CTRL 1
#ifdef  __USE_MDX                    
                    WriteStringXY(0, 1,"CTRL BIT 1:");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT07_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT06_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT05_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT04_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT03_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT02_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT01_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT00_SET) printf("| ");   else    printf("_ ");
                    WriteStringXY(0, 2,"CTRL BIT 2:");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT15_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT14_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT13_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT12_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT11_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT10_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT09_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[LIFT].part.CONTROL & BIT08_SET) printf("| ");   else    printf("_ ");
                    WriteStringXY(0, 3, "                    ");
#else
                    WriteStringXY(0, 1,"CTRL BIT:");
                    if (HIMC[LIFT].CONTROL1.part.CONTROL & BIT00_SET) printf("|");    else    printf("_");
                    if (HIMC[LIFT].CONTROL1.part.CONTROL & BIT01_SET) printf("|");    else    printf("_");
                    if (HIMC[LIFT].CONTROL1.part.CONTROL & BIT02_SET) printf("|");    else    printf("_");
                    if (HIMC[LIFT].CONTROL1.part.CONTROL & BIT03_SET) printf("|");    else    printf("_");
                    if (HIMC[LIFT].CONTROL1.part.CONTROL & BIT04_SET) printf("|");    else    printf("_");
                    if (HIMC[LIFT].CONTROL1.part.CONTROL & BIT05_SET) printf("|");    else    printf("_");
                    if (HIMC[LIFT].CONTROL1.part.CONTROL & BIT06_SET) printf("|");    else    printf("_");
                    if (HIMC[LIFT].CONTROL1.part.CONTROL & BIT07_SET) printf("|   "); else    printf("_   ");
                    //WriteStringXY(0,2,"MODE SEL : ");
                    //printf("%8d ", HIMC[LIFT].CONTROL1.bit.MODE_SEL);
                    //WriteStringXY(0,3,"MT SEL   : ");
                    //printf("%8d ", _INV_LIFT_MTSEL_);
                    WriteStringXY(0,2,"MD SEL:");
                    printf("%1d, ", HIMC[LIFT].CONTROL1.bit.MODE_SEL);
                    WriteStringXY(10,2,"LSUD:");
                    printf("%1d    ", _INV_LIFT_LSUD_);
                    WriteStringXY(0,3,"MT SEL:");
                    printf("%1d            ", _INV_LIFT_MTSEL_);
#endif
                    break;
            
                case ITEM_011 :     // LIFT INV CTRL 2
#ifdef  __USE_MDX                    
                    WriteStringXY(0,1,"POSI :");
                    printf("%9d[MM] ", MDX61B.CONTROL1[LIFT].part.POSITION);
                    WriteStringXY(0,2,"SPEED:");
                    printf("%9d[MPM]", MDX61B.CONTROL2[LIFT].part.SPEED);
                    WriteStringXY(0,3,"RAMP :");
                    printf("%4d/%4d[MS] ",MDX61B.CONTROL2[LIFT].part.ACC_MSEC,MDX61B.CONTROL2[LIFT].part.DEC_MSEC);
#else
                    WriteStringXY(0,1,"POS1:");
                    printf("%9d[MM]  ", HIMC[LIFT].CONTROL1.part.POS_M1);
                    WriteStringXY(0,2,"SPD1:");
                    printf("%9d[MPM] ", HIMC[LIFT].CONTROL1.part.SPD_M1);
                    WriteStringXY(0,3,"A/D1:");
                    printf("%4.2f/%4.2f[MPS2]",((float)(HIMC[LIFT].CONTROL2.part.ACC_M1 / 100.f)),((float)(HIMC[LIFT].CONTROL2.part.DEC_M1 / 100.f)));
#endif                
                    break;
                
                case ITEM_012 :     // LIFT INV CTRL 3
#ifdef  __USE_MDX
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
#else
                    WriteStringXY(0,1,"JKT1:");
                    printf("%4.2f/%4.2f[SEC] ",((float)(HIMC[LIFT].CONTROL2.part.JT_ACC_M1 / 100.f)),((float)(HIMC[LIFT].CONTROL2.part.JT_DEC_M1 / 100.f)));
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
#endif                
                    break;
                case ITEM_013 :     // LIFT INV CTRL 4
#ifdef  __USE_MDX 
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
#else
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
#endif                     
                    break;
                    
                case ITEM_014 :     // LIFT INV STAT 1
#ifdef  __USE_MDX
                    WriteStringXY(0,1,"STATE BIT :");
                    if (MDX61B.STATE1[LIFT].part.STATE & BIT15_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[LIFT].part.STATE & BIT14_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[LIFT].part.STATE & BIT13_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[LIFT].part.STATE & BIT12_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[LIFT].part.STATE & BIT11_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[LIFT].part.STATE & BIT10_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[LIFT].part.STATE & BIT09_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[LIFT].part.STATE & BIT08_SET) printf("| ");   else    printf("_ ");
                    WriteStringXY(0,2,"STATE CODE:");
                    printf("%-9d" , MDX61B.STATE1[LIFT].bit.INVST);
                    WriteStringXY(0,3,"                    ");
#else
                    WriteStringXY(0, 1,"STAT BIT : ");
                    if (HIMC[LIFT].STATE3.part.STATE & BIT00_SET) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE3.part.STATE & BIT01_SET) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE3.part.STATE & BIT02_SET) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE3.part.STATE & BIT03_SET) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE3.part.STATE & BIT04_SET) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE3.part.STATE & BIT05_SET) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE3.part.STATE & BIT06_SET) printf("|");    else    printf("_");
                    if (HIMC[LIFT].STATE3.part.STATE & BIT07_SET) printf("| ");   else    printf("_ ");
                    WriteStringXY(0,2,"INV STAT : ");
                    printf("%8d ", HIMC[LIFT].STATE1.part.INV_STATE);
                    WriteStringXY(0,3,"                    ");
#endif
                    break;
                    
                case ITEM_015 :     // LIFT INV STAT 2
#ifdef  __USE_MDX
                    WriteStringXY(0,1,"POSI :");
                    printf("%9d[MM] ", MDX61B.STATE1[LIFT].part.POSITION);
                    WriteStringXY(0,2,"SPEED:");
                    printf("%9d[MPM]", MDX61B.STATE2[LIFT].part.SPEED);
                    WriteStringXY(0,3,"CURRENT:");
                    printf("%7.1f[%%]  ", ((float)((int16_t)MDX61B.STATE2[LIFT].part.CURRENT)/10));
#else
                    WriteStringXY(0,1,"POS1:");
                    printf("%9d[MM]  ", HIMC[LIFT].STATE3.part.POS_M1);
                    WriteStringXY(0,2,"SPD1:");
                    printf("%9d[MPM] ", HIMC[LIFT].STATE3.part.SPD_M1);
                    WriteStringXY(0,3,"RPM :");
                    printf("%9d[RPM] ", HIMC[LIFT].STATE4.part.MT_RPM);
#endif
                    break;
                    
                case ITEM_016:      // LIFT INV STAT 3
#ifdef  __USE_MDX                       
//                    WriteStringXY(0,1,"UTILISATION:");//RHS190829
//                    printf("%3d[%%]  ", (int32_t)((float)MDX61B.STATE2[LIFT].part.CURRENT / 10.f));
					WriteStringXY(0,1,"UTILISATION: xxxxxxx");//RHS190829
                    WriteStringXY(0,2,"                    ");
                    WriteStringXY(0,3,"                    ");
#else
                    WriteStringXY(0,1,"POS2:");
                    //printf("%9d[MM]  ", HIMC[LIFT].STATE4.part.POS_M2);
                    WriteStringXY(0,2,"SPD2:");
                    printf("%9d[MPM] ", HIMC[LIFT].STATE4.part.SPD_M2);
                    WriteStringXY(0, 3, "                    ");
#endif
                    break;
                    
                case ITEM_017:
                case ITEM_018:
                case ITEM_019:
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
                    break;
            }
            break;
            
        case MENU_02X :     // TRAV INV
            switch (Current.Item)
            {
                case ITEM_020 :     // TRAV INV1 CTRL 1
#ifdef  __USE_MDX
                    WriteStringXY(0, 1,"CTRL BIT 1:");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT07_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT06_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT05_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT04_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT03_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT02_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT01_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT00_SET) printf("| ");   else    printf("_ ");
                    WriteStringXY(0, 2,"CTRL BIT 2:");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT15_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT14_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT13_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT12_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT11_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT10_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT09_SET) printf("|");    else    printf("_");
                    if (MDX61B.CONTROL1[TRAV1].part.CONTROL & BIT08_SET) printf("| ");   else    printf("_ ");
                    WriteStringXY(0,3,"MT SEL   : ");
                    printf("%8d ", _INV_TRAV1_MTSEL_);
#else
                    WriteStringXY(0, 1,"CTRL BIT : ");
                    if (HIMC[TRAV1].CONTROL1.part.CONTROL & BIT00_SET) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].CONTROL1.part.CONTROL & BIT01_SET) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].CONTROL1.part.CONTROL & BIT02_SET) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].CONTROL1.part.CONTROL & BIT03_SET) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].CONTROL1.part.CONTROL & BIT04_SET) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].CONTROL1.part.CONTROL & BIT05_SET) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].CONTROL1.part.CONTROL & BIT06_SET) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].CONTROL1.part.CONTROL & BIT07_SET) printf("| ");   else    printf("_ ");
                    WriteStringXY(0,2,"MODE SEL : ");
                    printf("%8d ", HIMC[TRAV1].CONTROL1.bit.MODE_SEL);
                    WriteStringXY(0,3,"MT SEL   : ");
                    printf("%8d ", _INV_TRAV1_MTSEL_);
#endif
                    break;
            
                case ITEM_021 :     //TRAV INV1 CTRL 2
#ifdef  __USE_MDX
                    WriteStringXY(0,1,"POSI :");
                    printf("%9d[MM] ", MDX61B.CONTROL1[TRAV1].part.POSITION);
                    WriteStringXY(0,2,"SPEED:");
                    printf("%9d[MPM]", MDX61B.CONTROL2[TRAV1].part.SPEED);
                    WriteStringXY(0,3,"RAMP :");
                    printf("%4d/%4d[MS] ",MDX61B.CONTROL2[TRAV1].part.ACC_MSEC, MDX61B.CONTROL2[TRAV1].part.DEC_MSEC);
#else
WriteStringXY(0,1,"POS1:");
                    printf("%9d[MM]  ", HIMC[TRAV1].CONTROL1.part.POS_M1);
                    WriteStringXY(0,2,"SPD1:");
                    printf("%9d[MPM] ", HIMC[TRAV1].CONTROL1.part.SPD_M1);
                    WriteStringXY(0,3,"A/D1:");
                    printf("%4.2f/%4.2f[MPS2]",((float)(HIMC[TRAV1].CONTROL2.part.ACC_M1 / 100.f)),((float)(HIMC[TRAV1].CONTROL2.part.DEC_M1 / 100.f)));
#endif
                    break;
                
                case ITEM_022 :     // TRAV INV1 CTRL 3
#ifdef  __USE_MDX
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
#else                
                    WriteStringXY(0,1,"JKT1:");
                    printf("%4.2f/%4.2f[SEC] ",((float)(HIMC[TRAV1].CONTROL2.part.JT_ACC_M1 / 100.f)),((float)(HIMC[TRAV1].CONTROL2.part.JT_DEC_M1 / 100.f)));
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
#endif
                    break;
                
                case ITEM_023 :     // TRAV INV1 CTRL 4
#ifdef  __USE_MDX 
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
#else
                    WriteStringXY(0,1,"POS2:");
//                    printf("%9d[MM]  ", HIMC[TRAV1].CONTROL3.part.POS_M2);
                    WriteStringXY(0,2,"SPD2:");
//                    printf("%9d[MPM] ", HIMC[TRAV1].CONTROL3.part.SPD_M2);
                    WriteStringXY(0,3,"A/D2:");
//                    printf("%4.2f/%4.2f[MPS2]",((float)(HIMC[TRAV1].CONTROL3.part.ACC_M2 / 100.f)),((float)(HIMC[TRAV1].CONTROL3.part.DEC_M2 / 100.f)));
                    
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
#endif                    
                    break;
                
                case ITEM_024 :     // TRAV INV1 STAT 1
#ifdef  __USE_MDX
                    WriteStringXY(0,1,"STATE BIT :");
                    if (MDX61B.STATE1[TRAV1].part.STATE & BIT15_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[TRAV1].part.STATE & BIT14_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[TRAV1].part.STATE & BIT13_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[TRAV1].part.STATE & BIT12_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[TRAV1].part.STATE & BIT11_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[TRAV1].part.STATE & BIT10_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[TRAV1].part.STATE & BIT09_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[TRAV1].part.STATE & BIT08_SET) printf("| ");   else    printf("_ ");
                    WriteStringXY(0,2,"STATE CODE:");
                    printf("%-9d" , MDX61B.STATE1[TRAV1].bit.INVST);
                    WriteStringXY(0,3,"                    ");
#else
                    WriteStringXY(0, 1,"STAT BIT : ");
                    if (HIMC[TRAV1].STATE3.part.STATE & BIT00_SET) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE3.part.STATE & BIT01_SET) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE3.part.STATE & BIT02_SET) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE3.part.STATE & BIT03_SET) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE3.part.STATE & BIT04_SET) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE3.part.STATE & BIT05_SET) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE3.part.STATE & BIT06_SET) printf("|");    else    printf("_");
                    if (HIMC[TRAV1].STATE3.part.STATE & BIT07_SET) printf("| ");   else    printf("_ ");
                    WriteStringXY(0,2,"INV STAT : ");
                    printf("%8d ", HIMC[TRAV1].STATE1.part.INV_STATE);
                    WriteStringXY(0,3,"                    ");
#endif
                    break;
                    
                case ITEM_025 :     // TRAV INV1 STAT 2
#ifdef  __USE_MDX
                    WriteStringXY(0,1,"POSI :");
                    printf("%9d[MM] ", MDX61B.STATE1[TRAV1].part.POSITION);
                    WriteStringXY(0,2,"SPEED:");
                    printf("%9d[MPM]", MDX61B.STATE2[TRAV1].part.SPEED);
                    WriteStringXY(0,3,"CURRENT:");
                    printf("%7.1f[%%]  ", ((float)((int16_t)MDX61B.STATE2[TRAV1].part.CURRENT)/10));
#else
                    WriteStringXY(0,1,"POS1:");
                    printf("%9d[MM]  ", HIMC[TRAV1].STATE3.part.POS_M1);
                    WriteStringXY(0,2,"SPD1:");
                    printf("%9d[MPM] ", HIMC[TRAV1].STATE3.part.SPD_M1);
                    WriteStringXY(0,3,"RPM :");
                    printf("%9d[RPM] ", HIMC[TRAV1].STATE4.part.MT_RPM);
#endif
                    break;
                    
                case ITEM_026:      // TRAV INV1 STAT 3
#ifdef  __USE_MDX
                    //WriteStringXY(0,1,"UTILISATION:");
                    WriteStringXY(0,1,"UTILISATION: xxxxxxx");//RHS190829
//                    printf("%3d[%%]  ", (int32_t)((float)MDX61B.STATE2[TRAV1].part.UTILISATION / 10.f));
                    WriteStringXY(0,2,"                    ");
                    WriteStringXY(0,3,"                    ");
#else
                    WriteStringXY(0,1,"POS2:");
//                    printf("%9d[MM]  ", HIMC[TRAV1].STATE4.part.POS_M2);
                    WriteStringXY(0,2,"SPD2:");
                    printf("%9d[MPM] ", HIMC[TRAV1].STATE4.part.SPD_M2);
                    WriteStringXY(0, 3, "                    ");
#endif
                    break;
                    
                case ITEM_027:      // TRAV INV2 STAT 1    
#ifdef  __USE_MDX
                    WriteStringXY(0,1,"STATE BIT :");
                    if (MDX61B.STATE1[TRAV2].part.STATE & BIT15_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[TRAV2].part.STATE & BIT14_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[TRAV2].part.STATE & BIT13_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[TRAV2].part.STATE & BIT12_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[TRAV2].part.STATE & BIT11_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[TRAV2].part.STATE & BIT10_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[TRAV2].part.STATE & BIT09_SET) printf("|");    else    printf("_");
                    if (MDX61B.STATE1[TRAV2].part.STATE & BIT08_SET) printf("| ");   else    printf("_ ");
                    WriteStringXY(0,2,"STATE CODE:");
                    printf("%-9d" , MDX61B.STATE1[TRAV2].bit.INVST);
                    WriteStringXY(0,3,"                    ");
#else
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
#endif                
                    break;
                
                case ITEM_028:      // TRAV INV2 STAT 2
#ifdef  __USE_MDX
                    WriteStringXY(0,1,"POSI :");
                    printf("%9d[MM] ", MDX61B.STATE1[TRAV2].part.POSITION);
                    WriteStringXY(0,2,"SPEED:");
                    printf("%9d[MPM]", MDX61B.STATE2[TRAV2].part.SPEED);
                    WriteStringXY(0,3,"CURRENT:");
								  
                    printf("%7d[%%]  ", MDX61B.STATE2[TRAV2].part.CURRENT);
#else
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
#endif
                    break;                       
                
                case ITEM_029:      // TRAV INV2 STAT 3   
#ifdef  __USE_MDX
                    //WriteStringXY(0,1,"UTILISATION:");
                    WriteStringXY(0,1,"UTILISATION: xxxxxxx");//RHS190829
//                    printf("%3d[%%]  ", MDX61B.STATE2[TRAV2].part.UTILISATION);
                    WriteStringXY(0,2,"                    ");
                    WriteStringXY(0,3,"                    ");
#else
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
#endif
                    break; 
            }
            break;
            
        case MENU_03X :
            switch (Current.Item)
            {
                case ITEM_030 : //H-NET STATE 1
                    WriteStringXY(0,1,"CCR:");
                    if ((MKY43.REG.CCR[0] == 0x4B4D) && (MKY43.REG.CCR[1] == 0x3459)
                        && (MKY43.REG.CCR[2] == 0x5F33) && (MKY43.REG.CCR[3] == 0x3076)) printf("MKY43_v0        ");
                    else printf("Unknown         ");
                    WriteStringXY(0,2,"SCR:");
                    if (MKY43.REG.SCR & BIT15_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SCR & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SCR & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SCR & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SCR & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SCR & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SCR & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SCR & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SCR & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SCR & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SCR & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SCR & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SCR & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SCR & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SCR & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SCR & BIT00_SET) printf("|");    else    printf("_");
        
                    WriteStringXY(0,3,"BCR:");
                    if (MKY43.REG.BCR & BIT15_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.BCR & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.BCR & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.BCR & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.BCR & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.BCR & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.BCR & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.BCR & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.BCR & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.BCR & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.BCR & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.BCR & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.BCR & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.BCR & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.BCR & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.BCR & BIT00_SET) printf("|");    else    printf("_");
                    break;
                    
               case ITEM_031 : //H-NET STATE 2
                    WriteStringXY(0,1,"SSR:");
                    if (MKY43.REG.SSR & BIT15_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SSR & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SSR & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SSR & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SSR & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SSR & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SSR & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SSR & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SSR & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SSR & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SSR & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SSR & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SSR & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SSR & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SSR & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.SSR & BIT00_SET) printf("|");    else    printf("_"); 

                    WriteStringXY(0,2,"MFR:");
                    if (MKY43.REG.MFR[0] & BIT15_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[0] & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[0] & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[0] & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[0] & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[0] & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[0] & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[0] & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[0] & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[0] & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[0] & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[0] & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[0] & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[0] & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[0] & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[0] & BIT00_SET) printf("|");    else    printf("_");
                    WriteStringXY(0,3,"    ");
                    if (MKY43.REG.MFR[1] & BIT15_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[1] & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[1] & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[1] & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[1] & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[1] & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[1] & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[1] & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[1] & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[1] & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[1] & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[1] & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[1] & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[1] & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[1] & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MFR[1] & BIT00_SET) printf("|");    else    printf("_");
                    break;
                    
                case ITEM_032:
                    WriteStringXY(0,1,"LCC:");
                    printf("%-6d",(MKY43.REG.CCTR & 0xFF));
                    WriteStringXY(10,1,"MCC:");
                    printf("%-6d",((MKY43.REG.CCTR >> 8) & 0xFF));
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
                    break;
                
                case ITEM_033:
                    WriteStringXY(0,1,"MR0:");
                    if (MKY43.REG.MR0CR & BIT15_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR0CR & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR0CR & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR0CR & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR0CR & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR0CR & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR0CR & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR0CR & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR0CR & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR0CR & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR0CR & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR0CR & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR0CR & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR0CR & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR0CR & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR0CR & BIT00_SET) printf("|");    else    printf("_");
                    WriteStringXY(0,2,"MR1:");
                    if (MKY43.REG.MR1CR & BIT15_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR1CR & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR1CR & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR1CR & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR1CR & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR1CR & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR1CR & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR1CR & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR1CR & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR1CR & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR1CR & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR1CR & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR1CR & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR1CR & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR1CR & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MR1CR & BIT00_SET) printf("|");    else    printf("_");
                    WriteStringXY(0,3,"MSC:");  // Mail Send Control Register
                    if (MKY43.REG.MSCR & BIT15_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSCR & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSCR & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSCR & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSCR & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSCR & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSCR & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSCR & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSCR & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSCR & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSCR & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSCR & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSCR & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSCR & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSCR & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSCR & BIT00_SET) printf("|");    else    printf("_");
                    break;
                    
                case ITEM_034:
                    WriteStringXY(0,1,"MES:");  // Mail Error Status Register
                    if (MKY43.REG.MESR & BIT15_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MESR & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MESR & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MESR & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MESR & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MESR & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MESR & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MESR & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MESR & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MESR & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MESR & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MESR & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MESR & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MESR & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MESR & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MESR & BIT00_SET) printf("|");    else    printf("_");
                    WriteStringXY(0,2,"MSL:");  // Mail Send Limit time Register
                    if (MKY43.REG.MSLR & BIT15_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSLR & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSLR & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSLR & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSLR & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSLR & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSLR & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSLR & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSLR & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSLR & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSLR & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSLR & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSLR & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSLR & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSLR & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSLR & BIT00_SET) printf("|");    else    printf("_");
                    WriteStringXY(0,3,"MSR:");  // Mail Send Result Register
                    if (MKY43.REG.MSRR & BIT15_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSRR & BIT14_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSRR & BIT13_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSRR & BIT12_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSRR & BIT11_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSRR & BIT10_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSRR & BIT09_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSRR & BIT08_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSRR & BIT07_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSRR & BIT06_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSRR & BIT05_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSRR & BIT04_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSRR & BIT03_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSRR & BIT02_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSRR & BIT01_SET) printf("|");    else    printf("_");
                    if (MKY43.REG.MSRR & BIT00_SET) printf("|");    else    printf("_");
                    break;
                    
                case ITEM_035:
                case ITEM_036:
                case ITEM_037:
                case ITEM_038:
                case ITEM_039:
                    WriteStringXY(0, 1, "                    ");
                    WriteStringXY(0, 2, "                    ");
                    WriteStringXY(0, 3, "                    ");
                    break;
                
                }
            break;
                
        case MENU_04X : //  S/C STATE
            switch (Current.Item)
            {
                case ITEM_040 :
                    WriteStringXY(0,1,"T.POS :");
                    printf("%8d[MM] ", POS_CONTROL[LIFT]);
                    WriteStringXY(0,2,"C.POS :");
                    printf("%8d[MM] ", POS_STATE[LIFT]);
                    WriteStringXY(0,3,"SPD :");
                    printf("%4d /", _INV_LIFT_CTLSPD1_);
                    printf("%4d[MPM]", _INV_LIFT_STESPD1_);
                    break;
                
                case ITEM_041 :
                    WriteStringXY(0,1,"T.POS :");
                    printf("%8d[MM] ", POS_CONTROL[TRAV1]);
                    WriteStringXY(0,2,"C.POS :");
                    printf("%8d[MM] ", POS_STATE[TRAV1]);
                    WriteStringXY(0,3,"SPD :");
                    printf("%4d /", _INV_TRAV1_CTLSPD1_);
                    printf("%4d[MPM]", _INV_TRAV1_STESPD1_);
             /*       WriteStringXY(0,1,"SPD1 :");
                    printf("%8f[MM] ", fRpmMpm[TRAV1]);
                    WriteStringXY(0,2,"SPD2 :");
                    printf("%8d[MM] ", _INV_TRAV1_STESPD1_);
                    WriteStringXY(0,3,"SPD3 :");
                    printf("%8.2f[RPM]", (_INV_TRAV1_STESPD1_/fRpmMpm[TRAV1]));*/
                    break;
                
                case ITEM_042 :
                    WriteStringXY(0, 1, "PROC_NUM/STEP:");
                    printf("%1d/%02d  ", ProcNum, ProcStep);
                    WriteStringXY(0, 2, "P[0]:");
                    printf("F%01dS%02dR%01dB%02dL%02dC%01d", Proc[0].FKNUM, Proc[0].STN, Proc[0].ROW, Proc[0].BAY, Proc[0].LEV, Proc[0].LOAD);
                    WriteStringXY(0, 3, "P[1]:");
                    printf("F%01dS%02dR%01dB%02dL%02dC%01d", Proc[1].FKNUM, Proc[1].STN, Proc[1].ROW, Proc[1].BAY, Proc[1].LEV, Proc[1].LOAD);
                    break;     
                case ITEM_043:
				    WriteStringXY(0, 1, "P[2]:");
                    printf("F%01dS%02dR%01dB%02dL%02dC%01d", Proc[2].FKNUM, Proc[2].STN, Proc[2].ROW, Proc[2].BAY, Proc[2].LEV, Proc[2].LOAD);
                    WriteStringXY(0, 2, "P[3]:");
                    //printf("F%01dS%02dR%01dB%02dL%02dC%01d", Proc[3].FKNUM, Proc[3].STN, Proc[3].ROW, Proc[3].BAY, Proc[3].LEV, Proc[3].LOAD);
					printf("F%01dS%02dR%01dB%02dL%02dC%01d", _INV_LIFT_START_, _INV_TRAV1_START_, Stamp_FState[0], Proc[3].BAY, Proc[3].LEV, Proc[3].LOAD);
                    //WriteStringXY(0, 3, "                    ");
					WriteStringXY(0, 3, "FK STEP/STATE:");
                    printf("%1d/%02d  ", FkManuStep, FK_STATE);
				
                    break; 
                case ITEM_044:
                    WriteStringXY(0,1,"F1ENCDATA :");
                    printf("%9d", Fk1EncData);
                    WriteStringXY(0,2,"F1ENCMM   :");
                    printf("%9.3f", Fk1EncMm);
                    WriteStringXY(0,3,"F1ENCPOS  : ");
                    printf("%.8x", Fk1EncPos);
                    break;
				//version BM0 : 엔코더 전용
				//version BM1 : 더블, 트윈 다 되도록 내용 수정.
				//Version BM3 : 포크 프로그램 수정
				//Version BM5 : 베리언트 쪽 수정
				//Version BM6 : 베리언트 동작 확인
				//Version BM7 : 이중입고 센서 추가
				//Version BM8 : 금지랙 에러 수정
				//Version BM9 : 자동모드 스테이션 Up/Dn Level 추가	RHS220329
				//Version BM10 : 터치 표시 내용 일부 수정
				//Version BM11 : 랙변경 관련 오타 수정
				//Version BM12 : 포크2 스테이션 작업 가능 //RHS220627
				//Version BM13 : SA21 보드 가변 설정 RHS220819 
				//Version BM14 : menam special 관련 RHS220916
				//Version BM15 : 금지랙 조건 수정 //RHS221006
				//Version BM16 : 포크 동작 테스트 RHS221024
				//Version BM17 : 승강 수동동작 리미트, 금지랙 추가 RHS221124
				//Version BM18 : 트윈포크의 스테이션 명령 처리 수정 RHS221202
                //Version BS20 : MoviC Modbus TCP 통신 적용 프로그램 ksh
                // Version BS21: ITEM 304 Fork1 Jerk Time 추가
                // Version BS22: ITEM 313 포크 센터 정지 딜레이 추가  - 효과없음
                // Version BS23: 포크 수동 버튼 OFF 시 Stop/Enable 끄기
                case ITEM_049:
                    WriteStringXY(0, 1, " VERSION : BS23     ");
                    WriteStringXY(0, 2, " DATE : 240702      ");
                    //WriteStringXY(0, 3, "                    ");
					
                    if(*pSelfTestMode){
						WriteStringXY(0, 3, " *COUNT  : ");
						printf("%4d/%4d", *pSelfTestCnt,SelfTestCnt);
					}
					else
						WriteStringXY(0, 3, "                    ");
                    break;

                case ITEM_045:
                    WriteStringXY(0,1,"FKHOMESTEP:");
                    //printf("%9d", FkHomeStep);
					printf("%3d/%3d/%01d", FkHomeStep,Temp_FK_MODE,HpChkFk);
					printf("%2d/%2d/%3d", FkHomeStep,Temp_FK_MODE,cannotMoveFk);	
				
				
                    //WriteStringXY(0,2,"FORKSEL   :");
                    //printf("%9d", ForkSel);
                
                    WriteStringXY(0,2,"F1/F2/F3/F4:");
                    printf("%02d%02d%02d%02d", flgFIN_FkHome,MDX61B.CONTROL1[FORK2].bit.STOP,Fk1Step,Fk2Step);
                
                    WriteStringXY(0,3,"DIR/SPD/M:");
                    printf("%1d/", _INV_FORK1_STOP_);
                    printf("%1d/", MDX61B.CONTROL1[FORK1].bit.JOG_P);
                    printf("%1d/", MDX61B.CONTROL1[FORK1].bit.JOG_N);
                    printf("%1d/", TsData.TsCmd.bit.FKMODE_F);				
					printf("%2d", TsData.TsCmd.bit.FKMODE);
					
                    break;
                case ITEM_046:
					WriteStringXY(0,1,"FK T.POS  :");
                    printf("%9d", POS_CONTROL[FORK1]);
					WriteStringXY(0,2,"FK C.POS  :");
                    printf("%9d", POS_STATE[FORK1]);
                    WriteStringXY(0,3,"MD/ST/RST/STT:");		//	3						0						PRDSTOP
                    printf("%01d%02d%02d%01d", _INV_FORK1_MODESEL_,_INV_FORK1_STOP_,_INV_FORK1_RPDSTOP_,_INV_FORK1_START_);
					break;
				case ITEM_047:
					WriteStringXY(0,1,"FK T.POS  :");
                    printf("%9d", POS_CONTROL[FORK2]);
					WriteStringXY(0,2,"FK C.POS  :");
                    printf("%9d", POS_STATE[FORK2]);
                    WriteStringXY(0,3,"MD/ST/RST/STT:");
                    printf("%01d%02d%02d%01d", _INV_FORK2_MODESEL_,_INV_FORK2_STOP_,_INV_FORK2_RPDSTOP_,_INV_FORK2_START_);
					break;
				
                case ITEM_048:
                //case ITEM_049:
                    WriteStringXY(0,1,"FK CONACC :");
                    printf("%4d/%4d", MDX61B.CONTROL2[FORK1].part.ACC_MSEC,SpdData[FORK1].ACC_MSEC);
					WriteStringXY(0,2,"INIT MON :");
                    printf("%1d/%1d/%1d/%1d/%2d", _INV_LIFT_INVRD_,_INV_TRAV1_INVRD_,_INV_FORK1_INVRD_,_INV_FORK2_INVRD_,initMon);
				
                    WriteStringXY(0, 3,"COMM STATE: ");
				    //printf("%7d", (int32_t)Comm_State);
					if (Comm_State & 0x01)      	printf("|");    else    printf("_");
                    if (Comm_State & 0x02)    		printf("|");    else    printf("_");
                    if (Comm_State & 0x04)        	printf("|");    else    printf("_");
                    if (Comm_State & 0x08)     		printf("|");    else    printf("_");
                    if (Comm_State & 0x10)			printf("|");    else    printf("_");
                    if (Comm_State & 0x20)    		printf("|");    else    printf("_");
                    if (Comm_State & 0x40)      	printf("|");    else    printf("_");
                    if (Comm_State & 0x80)      	printf("|");    else    printf("_");				
                    break;
                case ITEM_060:                                                                      // 231211 ksh  승강 - 수동조작 에러 모니터링 기능 추가
					WriteStringXY(0,1,"LIFT ACC  :");
                    printf("%4d/%4d", MDX61B.CONTROL2[LIFT].part.ACC_MSEC, MDX61B.CONTROL2[LIFT].part.DEC_MSEC);
					WriteStringXY(0,2,"MAN BTN ST: "); 
                    printf("%08x", NewManCmd.part.MOVEKEY);
                    WriteStringXY(0,3,"MD/AP/RP/ST: ");
                    printf("%01d %01d %01d %01d", _INV_LIFT_MODESEL_,_INV_LIFT_STOP_,_INV_LIFT_RPDSTOP_,_INV_LIFT_START_);
					break;
                }
            break;
    }
}

void    LCD_DisplayRACK (void)
{
    int32_t a;
    int32_t	b;
    int16_t	X;
    int32_t	Decimal;
    uint16_t cx;
    
    if (Current.Status == DISPLAY_EDIT)     a = CurrentValue;
    else									a = pItem->Value;       

    LCD_DisplayIndex();
	
    Decimal = 1000000;

    GotoXY(0, 1);
    
    printf("      ");
    
    // ROW 출력
    b = ((int32_t) a / Decimal) % 10;
    printf("%d" , b);
    Decimal /= 10;
    
    printf("  ");
	
    // LEV 출력
    for ( X = 0 ; X < 3 ; X++)
    {
        b = ((int32_t) a / Decimal) % 10;
        printf("%d" , b);
        Decimal /= 10;
    }
    
    printf("  ");
	
    // BAY 출력
    for ( X = 0 ; X < 3 ; X++)
    {
        b = ((int32_t) a / Decimal) % 10;
        printf("%d" , b);
        Decimal /= 10;
    }
    
    printf("   ");
    
    if (Digit.Pos == 1) cx = 6;                                         // ROW
    else if (Digit.Pos <= 4 && Digit.Pos >= 2) cx = 7 + Digit.Pos;      // LEV
    else if (Digit.Pos <= 7 && Digit.Pos >= 5) cx = 9 + Digit.Pos;      // BAY

    switch (Current.Menu)
    {
        case MENU_7XX : // 금지랙
            if (Current.Status == DISPLAY_EDIT)
            {
                WriteStringXY(0, 2, "                    ");
                WriteStringXY(cx, 2, "^");
                WriteStringXY(0, 3, "   [ROW][BAY][LEV]  ");
            }
            else
            {
                WriteStringXY(0, 2, "   [ROW][BAY][LEV]  ");
                WriteStringXY(0, 3, "                    ");
            }
            break;
            
        case MENU_8XX : // 스페셜 랙
            if (Current.Status == DISPLAY_EDIT)
            {
                WriteStringXY(0, 2, "                    ");
                WriteStringXY(cx, 2, "^");
                WriteStringXY(0, 3, "   [B/L][ROW][VAL]  ");
            }
            else
            {
                WriteStringXY(0, 2, "   [B/L][ROW][VAL]  ");
                WriteStringXY(0, 3, "   1:BAY, 2:LEV     ");
            }
            break;
    }    
}

void    LCD_DisplaySRACK (void)//RHS190509
{
    int32_t a;
    int32_t	b;
    int16_t	X;
    int32_t	Decimal;
    uint16_t cx;
    
    if (Current.Status == DISPLAY_EDIT)     a = CurrentValue;
    else									a = pItem->Value;       

    LCD_DisplayIndex();
	
    Decimal = 10000000;

    GotoXY(0, 1);
    
    printf("     ");
    
    // RACK TYPE 
    b = ((int32_t) a / Decimal) % 10;
    printf("%d" , b);
    Decimal /= 10;
    
    printf("  ");


    // BAY or LEV 선택
    b = ((int32_t) a / Decimal) % 10;
    printf("%d" , b);
    Decimal /= 10;
    
    printf("  ");
	
    // ROW 
    for ( X = 0 ; X < 3 ; X++)
    {
        b = ((int32_t) a / Decimal) % 10;
        printf("%d" , b);
        Decimal /= 10;
    }
    
    printf(" ");
	
    // VAL 
    for ( X = 0 ; X < 3 ; X++)
    {
        b = ((int32_t) a / Decimal) % 10;
        printf("%d" , b);
        Decimal /= 10;
    }
    
    printf("   ");
/*    
    if (Digit.Pos == 1) cx = 6;                                         // ROW
    else if (Digit.Pos <= 4 && Digit.Pos >= 2) cx = 7 + Digit.Pos;      // LEV
    else if (Digit.Pos <= 7 && Digit.Pos >= 5) cx = 9 + Digit.Pos;      // BAY
*/
    if (Digit.Pos == 1) cx = 5;                                         // ROW
    if (Digit.Pos == 2) cx = 8;                      
    else if (Digit.Pos <= 5 && Digit.Pos >= 3) cx = 8 + Digit.Pos;      // LEV
    else if (Digit.Pos <= 8 && Digit.Pos >= 6) cx = 9 + Digit.Pos;      // BAY
    
    
    switch (Current.Menu)
    {
        case MENU_7XX : // 금지랙
            if (Current.Status == DISPLAY_EDIT)
            {
                WriteStringXY(0, 2, "                    ");
                WriteStringXY(cx, 2, "^");
                WriteStringXY(0, 3, "   [ROW][BAY][LEV]  ");
            }
            else
            {
                WriteStringXY(0, 2, "   [ROW][BAY][LEV]  ");
                WriteStringXY(0, 3, "                    ");
            }
            break;
            
        case MENU_8XX : // 스페셜 랙
            if (Current.Status == DISPLAY_EDIT)
            {
                WriteStringXY(0, 2, "                    ");
                WriteStringXY(cx, 2, "^");
            //    WriteStringXY(0, 3, "   [B/L][ROW][VAL]  ");//RHS190116
                WriteStringXY(0, 3, "  [TYP B/L ROW VAL] ");//RHS190116
            }
            else
            {
                //WriteStringXY(0, 2, "   [B/L][ROW][VAL]  ");
                WriteStringXY(0, 2, "  [TYP B/L ROW VAL] ");    //RHS190116
                WriteStringXY(0, 3, "   1:BAY, 2:LEV     ");
            }
            break;
    }    
}


void    LCD_DisplayTime (void)
{
    int32_t	    b;
    uint16_t    cx;
    uint32_t    Date;
    uint32_t    Time;
    
    if ((Current.Status == DISPLAY_ITEM) && !flg_SetDateTime)  
    {
        RTC_DateTimeShow();
    }
    
    flg_SetDateTime = 0;

    Date = RTC_DateStructure.RTC_Year * 10000 + RTC_DateStructure.RTC_Month * 100 + RTC_DateStructure.RTC_Date;
    Time = RTC_TimeStructure.RTC_Hours * 10000 + RTC_TimeStructure.RTC_Minutes * 100 + RTC_TimeStructure.RTC_Seconds;
        
    LCD_DisplayIndex();
	
    GotoXY(0, 1);
    printf(" ");
        
    // 년 출력
    b = ((int32_t) Date / 10000) % 100;
    printf("20%.2d/" , b);
	
    // 월 출력
    b = ((int32_t) Date / 100) % 100;
    printf("%.2d/" , b);

    // 일 출력
    b = ((int32_t) Date) % 100;
    printf("%.2d" , b);
    
    printf(" ");
    
    // 시 출력
    b = ((int32_t) Time / 10000) % 100;
    printf("%.2d:" , b);
	
    // 분 출력
    b = ((int32_t) Time / 100) % 100;
    printf("%.2d:" , b);

    // 초 출력
    b = ((int32_t) Time) % 100;
    printf("%.2d " , b);
    
    if (Digit.Pos == 7) cx = 19;                                         // 초
    if (Digit.Pos == 6) cx = 16;                                         // 분
    if (Digit.Pos == 5) cx = 13;                                         // 시

    if (Digit.Pos == 4) cx = 10;                                         // 일
    if (Digit.Pos == 3) cx = 7;                                          // 월
    if (Digit.Pos == 2) cx = 4;                                          // 년

    if (Current.Status == DISPLAY_EDIT)
    {
        WriteStringXY(0, 2, "                    ");
        WriteStringXY(cx, 2, "^");
        WriteStringXY(0, 3, "                    ");
    }
    else
    {
        WriteStringXY(0, 2, "                    ");
        WriteStringXY(0, 3, "                    ");
    }
  
}


void    LCD_DisplayEthaddr(void)
{
    uint32_t a;
    int32_t	b;
    int16_t	X;
    int32_t	Decimal;
    uint16_t cx;
    uint32_t    Addr[4];
    
    if (Current.Status == DISPLAY_EDIT)     a = CurrentValue;// + 0x80000000;
    else									a = (pItem->Value);// + 0x80000000;       

    Addr[3] = a & 0xFF;
    Addr[2] = (a >> 8) & 0xFF;
    Addr[1] = (a >> 16) & 0xFF;
    Addr[0] = (a >> 24) & 0xFF;
    
    
    LCD_DisplayIndex();
    GotoXY(0, 1);
    
    printf("    ");
    
    Decimal = 100;
    for ( X = 0 ; X < 3 ; X++)
    {
        b = ((int32_t) Addr[0] / Decimal) % 10;
        printf("%d" , b);
        Decimal /= 10;
    }
    printf(".");
	

    Decimal = 100;
    for ( X = 0 ; X < 3 ; X++)
    {
        b = ((int32_t) Addr[1] / Decimal) % 10;
        printf("%d" , b);
        Decimal /= 10;
    }
    printf(".");
	
    Decimal = 100;
    for ( X = 0 ; X < 3 ; X++)
    {
        b = ((int32_t) Addr[2] / Decimal) % 10;
        printf("%d" , b);
        Decimal /= 10;
    }
    printf(".");
    Decimal = 100;
    for ( X = 0 ; X < 3 ; X++)
    {
        b = ((int32_t) Addr[3] / Decimal) % 10;
        printf("%d" , b);
        Decimal /= 10;
    }
    printf(" ");
    
    if      (Digit.Pos <=3 && Digit.Pos >= 1)       cx = 3 + Digit.Pos;                                         
    else if (Digit.Pos <= 6 && Digit.Pos >= 4)      cx = 4 + Digit.Pos;      
    else if (Digit.Pos <= 9 && Digit.Pos >= 7)      cx = 5 + Digit.Pos;      
    else if (Digit.Pos <= 12 && Digit.Pos >= 10)    cx = 6 + Digit.Pos;      

    if (Current.Status == DISPLAY_EDIT)
    {
        WriteStringXY(0, 2, "                    ");
        WriteStringXY(cx, 2, "^");
        WriteStringXY(0, 3, "                    ");
    }
    else
    {
        WriteStringXY(0, 2, "                    ");
        WriteStringXY(0, 3, "                    ");
    }   
}


void	KEY_UP_Action( void )
{
	uint32_t    tempVal;
    uint32_t    tempPos;
    
    LCD_Update = 1;
	switch ( Current.Status )
	{
		
        case	DISPLAY_EDIT	:	//	Value Increment
			if ((pItem->DisplayType != D_NUM) && (pItem->DisplayType != D_RACK) && (pItem->DisplayType != D_TIME)
             && (pItem->DisplayType != D_PROJ) && (pItem->DisplayType != D_ETHADDR) && (pItem->DisplayType != D_SRACK) && (pItem->DisplayType != D_PARA)
            && (pItem->DisplayType != D_OFFSET)) //RHS190116
			{
				CurrentValue++;
				if ( CurrentValue > pItem->Max )	CurrentValue = pItem->Min;
				return;
			}
            
            switch (pItem->DisplayType)
            {
                case    D_ETHADDR :
                    tempVal = (CurrentValue >> (Digit.Step << 3)) & 0xFF;
                    tempPos = Digit.Pos - (9 - (Digit.Step * 3));
                
                    if (tempPos == 3)
                    {
                        if ((tempVal % 10) == 9)    tempVal -= 9;
                        else                        tempVal += 1;
                    }
                    else if (tempPos == 2)
                    {
                        if ((tempVal % 100) / 10 == 9)  tempVal -= 90;
                        else                            tempVal += 10;
                    }
                    else if (tempPos == 1)
                    {
                        if ((tempVal % 1000) / 100 == 9)    tempVal -= 900;
                        else                                tempVal += 100;
                    }
                    
                    if (tempVal > 0xFF)     tempVal = 0xFF;
                    CurrentValue = (CurrentValue & (~(0xFF << (Digit.Step << 3)))) | (tempVal << (Digit.Step << 3));    // 24, 16, 8
                    break;
                
                case    D_PROJ :
                    switch (Digit.Pos)
                    {
                        case    7 :
                            if ((CurrentValue & 0xF) == 0x9) CurrentValue &= 0xFFFFFF0;
                            else CurrentValue += 0x1;
                            break;
                        case    6 :
                            if (((CurrentValue >> 4) & 0xF) == 0x9) CurrentValue &= 0xFFFFF0F;
                            else CurrentValue += 0x10;
                            break;
                        case    5 :
                            if (((CurrentValue >> 8) & 0xF) == 0x9) CurrentValue &= 0xFFFF0FF;
                            else CurrentValue += 0x100;
                            break;
                        case    4 :
                            if (((CurrentValue >> 12) & 0xF) == 0x9) CurrentValue &= 0xFFF0FFF;
                            else CurrentValue += 0x1000;
                            break;
                        case    3 :
                            if (((CurrentValue >> 16) & 0xF) == 0x9) CurrentValue &= 0xFF0FFFF;
                            else CurrentValue += 0x10000;
                            break;
                        case    2 :
                            if (((CurrentValue >> 20) & 0xFF) == 0) CurrentValue |= 0x3000000;  // 초기화
                            else if (((CurrentValue >> 20) & 0xFF) == 0x39) // 9
                            {
                                CurrentValue &= 0x00FFFFF;
                                CurrentValue |= 0x4100000;
                            }
                            else if (((CurrentValue >> 20) & 0xFF) == 0x5A) // Z
                            {
                                CurrentValue &= 0x00FFFFF;
                                CurrentValue |= 0x3000000; 
                            }
                            else    CurrentValue += 0x100000;
                    }
                    break;
                
                case    D_TIME :        
                    switch (Digit.Pos)
                    {
                        case 7  :
                            if (++RTC_TimeStructure.RTC_Seconds > 59)	RTC_TimeStructure.RTC_Seconds = 0;   // 초
                            break;
                        case 6  :
                            if (++RTC_TimeStructure.RTC_Minutes > 59)	RTC_TimeStructure.RTC_Minutes = 0;   // 분
                            break;
                        case 5  :
                            if (++RTC_TimeStructure.RTC_Hours > 23)	    RTC_TimeStructure.RTC_Hours = 0;   // 시
                            break;
                        case 4  :
                            if (++RTC_DateStructure.RTC_Date > 31)      RTC_DateStructure.RTC_Date = 1;   // 일
                            break;
                        case 3  :
                            if (++RTC_DateStructure.RTC_Month > 12)	    RTC_DateStructure.RTC_Month = 1;   // 월
                            break;  
                        case 2  :
                            if (++RTC_DateStructure.RTC_Year > 99)	    RTC_DateStructure.RTC_Year = 14;   // 년
                            break;
                    }
                    break;
								case    D_PARA :
									if(hht_paraReq == 0){
										if(paraMenuIdx == 0){			// Select Para Changed
										paraAddrIdx--;
										if(paraAddrIdx < 0) paraAddrIdx = HHT_PARA_CNT-1;
										CurrentValue = 0;
										}
										else if(paraMenuIdx == 1){		// Write Val Changed
											if ( Digit.Step )
											{
													Digit.Decimal = Digit.Value / Digit.Step;
													Digit.Decimal = ( Digit.Decimal % 10 ) * Digit.Step;
													Digit.Remainder = Digit.Value - Digit.Decimal;
													if ( Digit.Step == 1000000 )
													{
															if ( Digit.Decimal == 9000000 )	Digit.Decimal = 0;
															else	Digit.Decimal += Digit.Step;
													}
													else	Digit.Decimal = ( Digit.Decimal + Digit.Step ) % ( 10 * Digit.Step );
													Digit.Value = Digit.Remainder + Digit.Decimal;
											}
											else	Digit.Sign = (Digit.Sign + 1) & 0x0001;
							
											if (Digit.Sign) CurrentValue = -Digit.Value;
											else	        CurrentValue = Digit.Value;
										}
									}
									
									break;
                default :
                    if ( Digit.Step )
                    {
                        Digit.Decimal = Digit.Value / Digit.Step;
                        Digit.Decimal = ( Digit.Decimal % 10 ) * Digit.Step;
                        Digit.Remainder = Digit.Value - Digit.Decimal;
                        if ( Digit.Step == 1000000 )
                        {
                            if ( Digit.Decimal == 9000000 )	Digit.Decimal = 0;
                            else	Digit.Decimal += Digit.Step;
                        }
                        else	Digit.Decimal = ( Digit.Decimal + Digit.Step ) % ( 10 * Digit.Step );
                        Digit.Value = Digit.Remainder + Digit.Decimal;
                    }
                    else	Digit.Sign = (Digit.Sign + 1) & 0x0001;
            
                    if (Digit.Sign) CurrentValue = -Digit.Value;
                    else	        CurrentValue = Digit.Value;
                    break;
            }
			break;
                   
		case	DISPLAY_ITEM	:	//	Item Decrement
		case	DISPLAY_MENU	:	//	Menu Decrement
			Current.Item--;
			if ( Current.Item < 0 )		Current.Item = ItemLimit[Current.Menu];
			if ( ( ( Current.Menu == MENU_8XX ) || ( Current.Status == DISPLAY_MENU ) )	&& ( CursorY > 1 ) )    // 테스트
			CursorY--;
			ITEM_Update();
			break;
	}
}


void	KEY_DN_Action( void )
{
	uint32_t    tempVal;
    uint32_t    tempPos;
    
	LCD_Update = 1;
	switch ( Current.Status )
	{
		case	DISPLAY_EDIT	:	//	Value Decrement
            if ((pItem->DisplayType != D_NUM) && (pItem->DisplayType != D_RACK) && (pItem->DisplayType != D_TIME)
             && (pItem->DisplayType != D_PROJ) && (pItem->DisplayType != D_ETHADDR) && (pItem->DisplayType != D_SRACK) && (pItem->DisplayType != D_PARA)
            && (pItem->DisplayType != D_OFFSET)) //RHS190509
			{
				CurrentValue--;
				if ( CurrentValue < pItem->Min )		CurrentValue = pItem->Max;
				return;
			}
            
            switch (pItem->DisplayType)
            {
                case    D_ETHADDR :
                    tempVal = (CurrentValue >> (Digit.Step << 3)) & 0xFF;
                    tempPos = Digit.Pos - (9 - (Digit.Step * 3));
                
                    if (tempPos == 3)
                    {
                        if ((tempVal % 10) == 0)    tempVal += 9;
                        else                        tempVal -= 1;
                    }
                    else if (tempPos == 2)
                    {
                        if ((tempVal % 100) / 10 == 0)  tempVal += 90;
                        else                            tempVal -= 10;
                    }    
                    else if (tempPos == 1)
                    {
                        if ((tempVal % 1000) / 100 == 0)    tempVal += 900;
                        else                                tempVal -= 100;
                    }
                    
                    if (tempVal > 0xFF)    tempVal = 0x0;
                    CurrentValue = (CurrentValue & (~(0xFF << (Digit.Step << 3)))) | (tempVal << (Digit.Step << 3));    // 24, 16, 8
                    break;
                    
                case    D_PROJ :
                    switch (Digit.Pos)
                    {
                        case    7 :
                            if ((CurrentValue & 0xF) == 0) CurrentValue |= 0x9;
                            else CurrentValue -= 0x1;
                            break;
                        case    6 :
                            if (((CurrentValue >> 4) & 0xF) == 0) CurrentValue |= 0x90;
                            else CurrentValue -= 0x10;
                            break;
                        case    5 :
                            if (((CurrentValue >> 8) & 0xF) == 0) CurrentValue |= 0x900;
                            else CurrentValue -= 0x100;
                            break;
                        case    4 :
                            if (((CurrentValue >> 12) & 0xF) == 0) CurrentValue |= 0x9000;
                            else CurrentValue -= 0x1000;
                            break;
                        case    3 :
                            if (((CurrentValue >> 16) & 0xF) == 0) CurrentValue |= 0x90000;
                            else CurrentValue -= 0x10000;
                            break;
                        case    2 :
                            if (((CurrentValue >> 20) & 0xFF) == 0) CurrentValue |= 0x3000000;  // 초기화
                            else if (((CurrentValue >> 20) & 0xFF) == 0x30) // 0
                            {
                                CurrentValue &= 0x00FFFFF;
                                CurrentValue |= 0x5A00000;
                            }
                            else if (((CurrentValue >> 20) & 0xFF) == 0x41) // A
                            {
                                CurrentValue &= 0x00FFFFF;
                                CurrentValue |= 0x3900000; 
                            }
                            else    CurrentValue -= 0x100000;
                    }
                    break;
                
                case    D_TIME :
                    switch (Digit.Pos)
                    {
                        case 7  :
                            if (RTC_TimeStructure.RTC_Seconds-- == 0) 	RTC_TimeStructure.RTC_Seconds = 59;   // 초
                            break;
                        case 6  :
                            if (RTC_TimeStructure.RTC_Minutes-- == 0)	RTC_TimeStructure.RTC_Minutes = 59;   // 분
                            break;
                        case 5  :
                            if (RTC_TimeStructure.RTC_Hours-- == 0)	    RTC_TimeStructure.RTC_Hours = 23;   // 시
                            break;
                        case 4  :
                            if (RTC_DateStructure.RTC_Date-- == 1)      RTC_DateStructure.RTC_Date = 31;   // 일
                            break;
                        case 3  :
                            if (RTC_DateStructure.RTC_Month-- == 1)	    RTC_DateStructure.RTC_Month = 12;   // 월
                            break;  
                        case 2  :
                            if (RTC_DateStructure.RTC_Year-- == 14)	    RTC_DateStructure.RTC_Year = 99;   // 년
                            break;
                    }
                    break;    
                case    D_PARA :
									if(hht_paraReq == 0){
										if(paraMenuIdx == 0){			// Select Para Changed
										paraAddrIdx++;
										if(paraAddrIdx >= HHT_PARA_CNT) paraAddrIdx = 0;
										CurrentValue = 0;
										}
										else if(paraMenuIdx == 1){		// Write Val Changed
											if ( Digit.Step )
											{
													Digit.Decimal = Digit.Value / Digit.Step;
													Digit.Decimal = ( Digit.Decimal % 10 ) * Digit.Step;
													Digit.Remainder = Digit.Value - Digit.Decimal;
													Digit.Decimal -= Digit.Step;
													if ( Digit.Decimal < 0 )
													{
															if ( Digit.Step == 1000000 )	Digit.Decimal = 9000000;
															else	Digit.Decimal = 9 * Digit.Step;
													}
													Digit.Value = Digit.Remainder + Digit.Decimal;
											}   // 부호
											else	Digit.Sign = (Digit.Sign + 1 ) & 0x0001;
																					
											if ( Digit.Sign )	CurrentValue = -Digit.Value;
											else	CurrentValue = Digit.Value;
											break;
										}
										else{
											paraMenuIdx = 0;
										}
									}
									break;
                default :
                    if ( Digit.Step )
                    {
                        Digit.Decimal = Digit.Value / Digit.Step;
                        Digit.Decimal = ( Digit.Decimal % 10 ) * Digit.Step;
                        Digit.Remainder = Digit.Value - Digit.Decimal;
                        Digit.Decimal -= Digit.Step;
                        if ( Digit.Decimal < 0 )
                        {
                            if ( Digit.Step == 1000000 )	Digit.Decimal = 9000000;
                            else	Digit.Decimal = 9 * Digit.Step;
                        }
                        Digit.Value = Digit.Remainder + Digit.Decimal;
                    }   // 부호
                    else	Digit.Sign = (Digit.Sign + 1 ) & 0x0001;
                                        
                    if ( Digit.Sign )	CurrentValue = -Digit.Value;
                    else	CurrentValue = Digit.Value;
                    break;
            }
            break;
            
		case	DISPLAY_ITEM	:	//	Item Increment
		case	DISPLAY_MENU	:	//	Menu Increment
			Current.Item++;
			if ( Current.Item > ItemLimit[Current.Menu] )	Current.Item = 0;
			if ( ( ( Current.Menu == MENU_8XX ) || ( Current.Status == DISPLAY_MENU ) )&& ( CursorY < 3 ) )     // 테스트
			CursorY++;
			ITEM_Update();
			break;
	}
}


void	KEY_ENT_Action( void )
{ 
	LCD_Update = 1;
    
	switch ( Current.Status )
	{
		case	DISPLAY_EDIT	:	//	Save Value
			CursorX = 2;
			CursorY = 0;
			Current.Status = DISPLAY_ITEM;
            if (pItem->DisplayType == D_ETHADDR)
            {
                CurrentValue = BOUND(CurrentValue, (uint32_t)pItem->Max, (uint32_t)pItem->Min);
            }
            else
            {
                CurrentValue = BOUND(CurrentValue, pItem->Max, pItem->Min);
            }
		
			//	Sprom No Save
			//	Password Check
			if ( Current.Menu == MENU_PW )
			{
				if ( CurrentValue == SECRET_PASSWORD )	
				{
					Current.Menu = MENU_9XX;
					Current.Item = 0;
					Current.Status = DISPLAY_ITEM;
				}
				else
				{
					Current.Menu = MENU_TOP;
					Current.Item = ITEM_9XX;
					Current.Status = DISPLAY_MENU;
				}
				ITEM_Update();
				return;
			}
			
			//	While Inverter Run, No Save Item
//			if (CP_CmdRun)	break;
			
			
			switch ( Current.Menu )
			{
				case	MENU_10X		:
					switch ( Current.Item )
					{
						case	ITEM_106    :   // LT CALIBRATION	
                            //if (!(ST_LHP && ST_LSU && !ST_LSD))     return;
							pItem->Value = CurrentValue;
							return;               
						case	ITEM_107    :   // TR CALIBRATION
							//if (!(ST_THP && ST_TSF && ST_TSR))      return;
							pItem->Value = CurrentValue;
							return;
					}
					break;
                    
				case    MENU_20X :  // LIFT DATA
                     switch (Current.Item)
                     {
                         case   ITEM_243 :
                            if(!b_Connected){
                                CurrentValue = pItem->Value;
                            }
                            pItem->DisplayType = D_OFFSET;
                            break;
//                         case    ITEM_227 :  // LT CHK POS OFFSET
//                             if (CurrentValue == 1)
//                             {
//                                 LCD_SaveSprom(MENU_20X, ITEM_226, LTINV_PositionOffset);
//                                 NVIC_SystemReset();
//                             }
//                             else	CurrentValue = 0;
//                             return;
                     }
					break;
                case    MENU_25X :
                    switch (Current.Item)
                     {
                         case   ITEM_293 :
                            if(!b_Connected){
                                CurrentValue = pItem->Value;
                            }
                            pItem->DisplayType = D_OFFSET;
                            break;
                    }
                    break;
				case    MENU_4XX :      // LEV DATA
					if (*pflg_SetupMode)
					{
							if ((Current.Item != ITEM_400) && (CurrentValue == 0))  // 현재위치 자동입력 기능
							{
									CurrentValue = POS_STATE[LIFT];
							}
					}
					break;
				case    MENU_5XX :      // BAY DATA
					if (*pflg_SetupMode)
					{
							if ((Current.Item != ITEM_500) && (CurrentValue == 0))  // 현재위치 자동입력 기능
							{
									CurrentValue = POS_STATE[TRAV1];
							}
					}
					break;
                                        
				case    MENU_61X :      // STN#1
				case    MENU_61Y :      // STN#2
				case    MENU_62X :      // STN#3
				case    MENU_62Y :      // STN#4
				case    MENU_63X :      // STN#5
				case    MENU_63Y :      // STN#6
				case    MENU_64X :      // STN#7
				case    MENU_64Y :      // STN#8
				case    MENU_65X :      // STN#9
				case    MENU_65Y :      // STN#10
				case    MENU_66X :      // STN#11
				case    MENU_66Y :      // STN#12
				case    MENU_67X :      // STN#13
				case    MENU_67Y :      // STN#14
				case    MENU_68X :      // STN#15
				case    MENU_68Y :      // STN#16
				case    MENU_69X :      // STN#17
				case    MENU_69Y :      // STN#18
					if ((Current.Item == 2) && (CurrentValue == 0))         // STNxx-LIFT
					{
							CurrentValue = _INV_LIFT_STEPOS1_;
					}
					else if ((Current.Item == 3) && (CurrentValue == 0))    // STNxx-TRAV
					{
							CurrentValue = _INV_TRAV1_STEPOS1_;
					}
					break; 

				case	MENU_9XX :
					switch	(Current.Item)
					{
						case    ITEM_900 :  //  ERROR_INIT
                            if (CurrentValue == 1)  LCD_ErrorErase();
                            else    pItem->Value = 0;
                            return;
                        
                        case	ITEM_901 :	//	SPROM_INIT
							if (CurrentValue)
							{
								LCD_LoadRomTable(CurrentValue); 		//	Init Data -> WorkSpace
								LCD_SaveAllSprom(CurrentValue);			//	WorkSpace -> Sprom
								//LCD_VersionSaveSprom( ROM_VERSION );	//	Version -> Sprom Save
                                if (CurrentValue == 1)  LCD_ErrorErase();   // Init All
                                NVIC_SystemReset();
							}
							else	CurrentValue = 0;
							return;
						case    ITEM_903 :  // Setup Mode
								pItem->Value = CurrentValue;
								LCD_SaveSprom(Current.Menu, Current.Item, CurrentValue);
								NVIC_SystemReset();
								return;
						
						case    ITEM_906 :  // USB
								if (CurrentValue == 1)
										UsbDataWrite = 1;
								else if (CurrentValue == 2)
										UsbDataRead = 1;
								return;
						
						case    ITEM_908 :  // ETHERNET
								pItem->Value = CurrentValue;
								LCD_SaveSprom(Current.Menu, Current.Item, CurrentValue);
								NVIC_SystemReset();
								return;
						
						case    ITEM_911 :
								flgPDT = CurrentValue;
								return;
						
						case    ITEM_912 :  // OUTPUT TEST MODE
								flgOutTestMode = CurrentValue;
								pItem->Value = CurrentValue;
								return;
						
						case    ITEM_913 :  //  MDX INIT
#ifdef  __USE_MDX                            
								if (CurrentValue == 1)  
								{
										//InitMdxRxPdo();       //hsh180703
										flgInitMdxRxPdo = 1;    //hsh180703
								}
								else if (CurrentValue == 2)
								{
										InitMdxData();
										SetMdxParaInv = LIFT;
										SetMdxParaItem = 0xFFFF;
										
								}
								else if (CurrentValue == 3)
								{
										InitMdxData();
										SetMdxParaInv = TRAV1;
										SetMdxParaItem = 0xFFFF;
								}
								else if (CurrentValue == 4)
								{
										InitMdxData();
										SetMdxParaInv = 0xF;
										SetMdxParaItem = 0xFFFF;
								}		
								else    pItem->Value = 0;
#endif                        
								return;
						case    ITEM_930 :  // OUTPUT TEST MODE
							if(paraAddrIdx > -1){
								if(paraMenuIdx == 0 && paraOldIdx != paraAddrIdx){			// Select Para Changed
								// Read Para Test
								//paraTypeArray[FORK1][2].wParaVal = 4321;
								
                                    HHT_ParaRequest[paraAddrIdx].pReqParaStruct->flgParaReq = 1;
                                    HHT_ParaRequest[paraAddrIdx].pReqParaStruct->retryCnt = 5;
                                    cnt_reqTimeout = 0;
                                    hht_paraReq = 1;				// Read
                                    //paraOldIdx = paraAddrIdx;
								//paraTypeArray[FORK1][2].flgParaReq = 1;			// Read
								//paraTypeArray[FORK1][2].retryCnt = 5;
								}
								else if(paraMenuIdx == 1 &&  HHT_ParaRequest[paraAddrIdx].pReqParaStruct->rParaVal != CurrentValue){		// Write Val Changed
									paraTypeArray[FORK1][2].wParaVal = 4321;
									paraTypeArray[FORK1][2].flgParaReq = 2;			// Write
									paraTypeArray[FORK1][2].retryCnt = 5;
									
									HHT_ParaRequest[paraAddrIdx].pReqParaStruct->flgParaReq = 2;
									HHT_ParaRequest[paraAddrIdx].pReqParaStruct->wParaVal = CurrentValue;
									HHT_ParaRequest[paraAddrIdx].pReqParaStruct->retryCnt = 5;
                                    
                                    cnt_reqTimeout = 0;
									hht_paraReq = 2;				// Write
								}
							}
							paraMenuIdx = -1;
							return;
					}
					break;
			}
		
			//	Sprom Save
			pItem->Value = CurrentValue;
			LCD_SaveSprom(Current.Menu, Current.Item, CurrentValue);
			LCD_Action();
			break;

		case	DISPLAY_ITEM	:	//	Mode Change
			switch ( Current.Menu )	//	No Edit List
			{
				case	MENU_00X		:
				case	MENU_01X		:
				case	MENU_02X		:
                case	MENU_03X		:
                case	MENU_04X		:
                case	MENU_05X		:   // ERROR
                case    MENU_050        :
                case    MENU_051        :
                case    MENU_052        :
                case    MENU_053        :
                case    MENU_054        :
                case    MENU_055        :
                case    MENU_056        :
                case    MENU_057        :
                case    MENU_058        :
                case    MENU_059        :
                case	MENU_06X		:
                case	MENU_07X		:
                case	MENU_08X		:
                case	MENU_09X		:
					return;
				case	MENU_10X    	:
					switch	( Current.Item )
					{	//	No Edit List
						case	ITEM_104	:           return;
                        case    ITEM_106    :
                        case    ITEM_107    :
                            if (!(*pflg_SetupMode))     return;
					}
					break;
                case    MENU_20X :
                    switch (Current.Item)
                    {
                        case ITEM_236 :     // LT MIN MM
                        case ITEM_237 :     // LT MAX MM
                        case ITEM_238 :     // LT TOTAL MM
                        case ITEM_239 :     // LT DEC MM (AT-H)
                        case ITEM_240 :     // LT DEC MM (AT-M)
                        case ITEM_241 :     // LT DEC MM (EMG-H)
                        case ITEM_242 :     // LT DEC MM (EMG-M)
                            return;
                        case ITEM_243 :
                            pItem->DisplayType = D_OFFSET;
                            if(flgChangeOffset[LIFT]){
                                return;
                            }
                            break;
                    }
                    break;
                    
                case    MENU_25X :
                    switch (Current.Item)
                    {
                        case ITEM_286 :     // TR MIN MM
                        case ITEM_287 :     // TR MAX MM
                        case ITEM_288 :     // TR TOTAL MM
                        case ITEM_289 :     // TR DEC MM (AT-H)
                        case ITEM_290 :     // TR DEC MM (AT-M)
                        case ITEM_291 :     // TR DEC MM (EMG-H)
                        case ITEM_292 :     // TR DEC MM (EMG-M)
                            return;
                        case ITEM_293 :
                            pItem->DisplayType = D_OFFSET;
                            if(flgChangeOffset[LIFT]){
                                return;
                            }
                            break;
                    }
                    break;
                
                case    MENU_30X :
                    switch (Current.Item)
                    {
                        //case ITEM_324 :     // CMX
                        //case ITEM_325 :     // CDV
                        //    return;
                    }
                    break;
                case    MENU_35X :
                    switch (Current.Item)
                    {
                        case ITEM_351 :     //CMD NUM
                        case ITEM_352 :
                        case ITEM_353 :
                        case ITEM_354 :
                        case ITEM_355 :
                        case ITEM_356 :
                        case ITEM_357 :
                        case ITEM_358 :
                        case ITEM_359 :
                        case ITEM_360 :
                        case ITEM_361 :
                        case ITEM_362 :
                        case ITEM_363 :
                        case ITEM_364 :
                        case ITEM_365 :
                        case ITEM_366 :
                        case ITEM_367 :
                        case ITEM_368 :
                        case ITEM_369 :
                        case ITEM_370 :
                        case ITEM_371 :
                        case ITEM_372 :
                        case ITEM_373 :
                        case ITEM_374 :
                        case ITEM_375 :
                            return;
                    }
                    break;
                
                case    MENU_4XX :
                case    MENU_5XX :
                case    MENU_60X :
                case    MENU_61X :
                case    MENU_61Y :
                case    MENU_62X :
                case    MENU_62Y :
                case    MENU_63X :
                case    MENU_63Y :
                case    MENU_64X :
                case    MENU_64Y :
                case    MENU_65X :
                case    MENU_65Y :
                case    MENU_66X :
                case    MENU_66Y :
                case    MENU_67X :
                case    MENU_67Y :
                case    MENU_68X :
                case    MENU_68Y :
                case    MENU_69X :
                case    MENU_69Y :
                case    MENU_7XX :
                case    MENU_8XX :
                    if (!(*pflg_SetupMode))  return;
                    break;
                case    MENU_9XX :
                    switch (Current.Item)
                    {
                        case ITEM_906 :     // USB
                            if (USBH_USR_ApplicationState != USH_USR_FS_WAIT)   return;
                            break;
                        case ITEM_911 :     // POS DATA TRANSFER
                            if (!(*pflg_SetupMode))     return;
												case ITEM_930 :     // PARAMETER READ/WRITE MODE
														paraMenuIdx = 0;
                            break;
                    }
                    break;
			}
			
			Digit.Step = 1;
                        
			switch (pItem->DisplayType)
			{
					case    D_ETHADDR :
							Digit.Pos = 12;
							Digit.Step = 0;
							break;
					case    D_SRACK :       //RHS190116
							Digit.Pos = 8;
							break;
					default :
							if ( pItem->Point )	Digit.Pos = 8;
							else	Digit.Pos = 7;
							break;
			}						
			
			CursorX = SIGN_POS + Digit.Pos;		
			CursorY = 2;

			CurrentValue = pItem->Value;
			if ( CurrentValue < 0 )						
			{
				Digit.Value = abs(CurrentValue);
				Digit.Sign = 1;
			}
			else
			{
				Digit.Value = CurrentValue;
				Digit.Sign = 0;
			}
			Current.Status = DISPLAY_EDIT;
			break;

		case	DISPLAY_MENU	:	//	Mode Change
			switch ( Current.Menu )
			{
				case	MENU_TOP	:
					switch ( Current.Item )
					{
						case ITEM_0XX :	Current.Menu = MENU_0XX;	break;
						case ITEM_10X :	Current.Menu = MENU_10X;	Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_15X :	Current.Menu = MENU_15X;	Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_20X :	Current.Menu = MENU_20X;    Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_25X :	Current.Menu = MENU_25X;	Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_30X :	Current.Menu = MENU_30X;	Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_35X :	Current.Menu = MENU_35X;	Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_4XX :	Current.Menu = MENU_4XX;	Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_5XX :	Current.Menu = MENU_5XX;	Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_6XX :	Current.Menu = MENU_6XX;	break;
                        case ITEM_7XX :	Current.Menu = MENU_7XX;	Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_8XX :	Current.Menu = MENU_8XX;	Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_9XX :	Current.Menu = MENU_9XX;	Current.Status = DISPLAY_ITEM;  break;
					}
                    break;
				
				case	MENU_0XX	:
					switch ( Current.Item )
					{
						case ITEM_00X :	Current.Menu = MENU_00X;	Current.Status = DISPLAY_ITEM;  break;
						case ITEM_01X :	Current.Menu = MENU_01X;	Current.Status = DISPLAY_ITEM;  break;
						case ITEM_02X :	Current.Menu = MENU_02X;    Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_03X :	Current.Menu = MENU_03X;    Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_04X :	Current.Menu = MENU_04X;    Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_05X :	Current.Menu = MENU_05X;    break;
                        case ITEM_06X :	Current.Menu = MENU_06X;    Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_07X :	Current.Menu = MENU_07X;    Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_08X :	Current.Menu = MENU_08X;    Current.Status = DISPLAY_ITEM;  break;
                        case ITEM_09X :	Current.Menu = MENU_09X;    Current.Status = DISPLAY_ITEM;  break;
					}
                    break;
                 
                case    MENU_05X    :
                    switch ( Current.Item)
                    {
                        case ITEM_050 : Current.Menu = MENU_050;    break;
                        case ITEM_051 : Current.Menu = MENU_051;    break;
                        case ITEM_052 : Current.Menu = MENU_052;    break;
                        case ITEM_053 : Current.Menu = MENU_053;    break; 
                        case ITEM_054 : Current.Menu = MENU_054;    break;
                        case ITEM_055 : Current.Menu = MENU_055;    break; 
                        case ITEM_056 : Current.Menu = MENU_056;    break;
                        case ITEM_057 : Current.Menu = MENU_057;    break; 
                        case ITEM_058 : Current.Menu = MENU_058;    break;
                        case ITEM_059 : Current.Menu = MENU_059;    break; 
                    }
                    Current.Status = DISPLAY_ITEM;
                    break;
				
				case	MENU_6XX	:
					switch ( Current.Item )
					{
						case ITEM_60X : Current.Menu = MENU_60X;    break;
                        case ITEM_61X : Current.Menu = MENU_61X;    break;
                        case ITEM_61Y : Current.Menu = MENU_61Y;    break;
                        case ITEM_62X : Current.Menu = MENU_62X;    break;
                        case ITEM_62Y : Current.Menu = MENU_62Y;    break;
                        case ITEM_63X : Current.Menu = MENU_63X;    break;
                        case ITEM_63Y : Current.Menu = MENU_63Y;    break;
                        case ITEM_64X : Current.Menu = MENU_64X;    break;
                        case ITEM_64Y : Current.Menu = MENU_64Y;    break;
                        case ITEM_65X : Current.Menu = MENU_65X;    break;
                        case ITEM_65Y : Current.Menu = MENU_65Y;    break;
                        case ITEM_66X : Current.Menu = MENU_66X;    break;
                        case ITEM_66Y : Current.Menu = MENU_66Y;    break;
                        case ITEM_67X : Current.Menu = MENU_67X;    break;
                        case ITEM_67Y : Current.Menu = MENU_67Y;    break;
                        case ITEM_68X : Current.Menu = MENU_68X;    break;
                        case ITEM_68Y : Current.Menu = MENU_68Y;    break;
                        case ITEM_69X : Current.Menu = MENU_69X;    break;
                        case ITEM_69Y : Current.Menu = MENU_69Y;    break;
					}
                    Current.Status = DISPLAY_ITEM;
                    break;
			}
			Current.Item = 0;
			CursorY = 1;
			ITEM_Update();
		break;
		
		case	DISPLAY_LOGO	:
			Current.Menu = MENU_TOP;
			Current.Item = 0;
			Current.Status = DISPLAY_MENU;
			CursorY = 1;
			ITEM_Update();
		break;
	}
}


void	KEY_ESC_Action( void )
{
	switch ( Current.Status )
	{
		case	DISPLAY_LOGO	:
//			Current.Status = DISPLAY_ITEM;
//			Current.Menu = MENU_BASIC;
//			Current.Item = 0;
//			ITEM_Update();
			break;
		case	DISPLAY_EDIT	:	//	No Save Value
			switch ( Current.Menu )
			{
				case	MENU_PW		:
						Current.Status = DISPLAY_MENU;
						Current.Item = ITEM_8XX;
						Current.Menu = MENU_TOP;
						ITEM_Update();
						break;
				case	MENU_9XX	:
						if(Current.Item == 30){
								paraMenuIdx = -1;
						}
						Current.Status = DISPLAY_ITEM;
						break;
				default:
						Current.Status = DISPLAY_ITEM;
						break;
			}
			break;
		case	DISPLAY_ITEM	:	//	Mode Change, DISPLAY_MENU
		case	DISPLAY_MENU	:	//	Mode Change, DISPLAY_ITEM
			Current.Status = DISPLAY_MENU;
			switch ( Current.Menu )
			{
                case	MENU_TOP		:
					Current.Item = 0;
					Current.Menu = MENU_LOGO;
					break;
                case	MENU_0XX    :
					Current.Item = ITEM_0XX;
					Current.Menu = MENU_TOP;
					break;
				case	MENU_00X    :
					Current.Item = ITEM_00X;
					Current.Menu = MENU_0XX;
					break;                
				case	MENU_01X	:
					Current.Item = ITEM_01X;
					Current.Menu = MENU_0XX;
					break;
				case	MENU_02X	:
					Current.Item = ITEM_02X;
					Current.Menu = MENU_0XX;
					break;
				case	MENU_03X	:
					Current.Item = ITEM_03X;
					Current.Menu = MENU_0XX;
					break;
				case	MENU_04X	:
					Current.Item = ITEM_04X;
					Current.Menu = MENU_0XX;
					break;
				case	MENU_05X	:   // ERROR
                    if (LCD_FaultResetUpdate)
                    {
                        Current.Item = Previous.Item;
                        Current.Menu = Previous.Menu;
                        Current.Status = Previous.Status;
                        LCD_FaultResetUpdate = 0;
                    }
                    else
                    {
                        Current.Item = ITEM_05X;
                        Current.Menu = MENU_0XX;
                    }
					break;
				case	MENU_050	:
					Current.Item = ITEM_050;
					Current.Menu = MENU_05X;
					break;  
				case	MENU_051	:
					Current.Item = ITEM_051;
					Current.Menu = MENU_05X;
					break; 
				case	MENU_052	:
					Current.Item = ITEM_052;
					Current.Menu = MENU_05X;
					break; 
				case	MENU_053	:
					Current.Item = ITEM_053;
					Current.Menu = MENU_05X;
					break; 
				case	MENU_054	:
					Current.Item = ITEM_054;
					Current.Menu = MENU_05X;
					break; 
				case	MENU_055	:
					Current.Item = ITEM_055;
					Current.Menu = MENU_05X;
					break; 
				case	MENU_056	:
					Current.Item = ITEM_056;
					Current.Menu = MENU_05X;
					break; 
				case	MENU_057	:
					Current.Item = ITEM_057;
					Current.Menu = MENU_05X;
					break; 
				case	MENU_058	:
					Current.Item = ITEM_058;
					Current.Menu = MENU_05X;
					break; 
				case	MENU_059	:
					Current.Item = ITEM_059;
					Current.Menu = MENU_05X;
					break;                 
				case	MENU_06X	:
					Current.Item = ITEM_06X;
					Current.Menu = MENU_0XX;
					break; 
				case	MENU_07X	:
					Current.Item = ITEM_07X;
					Current.Menu = MENU_0XX;
					break; 
				case	MENU_08X	:
					Current.Item = ITEM_08X;
					Current.Menu = MENU_0XX;
					break; 
				case	MENU_09X	:
					Current.Item = ITEM_09X;
					Current.Menu = MENU_0XX;
					break;
				case	MENU_10X	:
					Current.Item = ITEM_10X;
					Current.Menu = MENU_TOP;
					break;
               	case	MENU_15X	:
					Current.Item = ITEM_15X;
					Current.Menu = MENU_TOP;
					break; 
				case	MENU_20X	:
					Current.Item = ITEM_20X;
					Current.Menu = MENU_TOP;
					break;
               	case	MENU_25X	:
					Current.Item = ITEM_25X;
					Current.Menu = MENU_TOP;
					break; 
				case	MENU_30X	:
					Current.Item = ITEM_30X;
					Current.Menu = MENU_TOP;
					break;
               	case	MENU_35X	:
					Current.Item = ITEM_35X;
					Current.Menu = MENU_TOP;
					break; 
				case	MENU_4XX	:
					Current.Item = ITEM_4XX;
					Current.Menu = MENU_TOP;
					break;  
				case	MENU_5XX	:
					Current.Item = ITEM_5XX;
					Current.Menu = MENU_TOP;
					break;  
				case	MENU_6XX	:
					Current.Item = ITEM_6XX;
					Current.Menu = MENU_TOP;
                    break; 
				case	MENU_60X    :
					Current.Item = ITEM_60X;
					Current.Menu = MENU_6XX;
					break;                
				case	MENU_61X	:
					Current.Item = ITEM_61X;
					Current.Menu = MENU_6XX;
					break;
				case	MENU_61Y	:
					Current.Item = ITEM_61Y;
					Current.Menu = MENU_6XX;
					break;
				case	MENU_62X	:
					Current.Item = ITEM_62X;
					Current.Menu = MENU_6XX;
					break;
				case	MENU_62Y	:
					Current.Item = ITEM_62Y;
					Current.Menu = MENU_6XX;
					break;
				case	MENU_63X	:
					Current.Item = ITEM_63X;
					Current.Menu = MENU_6XX;
					break; 
				case	MENU_63Y	:
					Current.Item = ITEM_63Y;
					Current.Menu = MENU_6XX;
					break; 
				case	MENU_64X	:
					Current.Item = ITEM_64X;
					Current.Menu = MENU_6XX;
					break; 
				case	MENU_64Y	:
					Current.Item = ITEM_64Y;
					Current.Menu = MENU_6XX;
					break; 
				case	MENU_65X	:
					Current.Item = ITEM_65X;
					Current.Menu = MENU_6XX;
					break;
				case	MENU_65Y	:
					Current.Item = ITEM_65Y;
					Current.Menu = MENU_6XX;
					break;
				case	MENU_66X	:
					Current.Item = ITEM_66X;
					Current.Menu = MENU_6XX;
					break;
				case	MENU_66Y	:
					Current.Item = ITEM_66Y;
					Current.Menu = MENU_6XX;
					break;
				case	MENU_67X	:
					Current.Item = ITEM_67X;
					Current.Menu = MENU_6XX;
					break; 
				case	MENU_67Y	:
					Current.Item = ITEM_67Y;
					Current.Menu = MENU_6XX;
					break; 
				case	MENU_68X	:
					Current.Item = ITEM_68X;
					Current.Menu = MENU_6XX;
					break; 
				case	MENU_68Y	:
					Current.Item = ITEM_68Y;
					Current.Menu = MENU_6XX;
					break;                
				case	MENU_69X	:
					Current.Item = ITEM_69X;
					Current.Menu = MENU_6XX;
					break; 
				case	MENU_69Y	:
					Current.Item = ITEM_69Y;
					Current.Menu = MENU_6XX;
					break;                  
				case	MENU_7XX	:
					Current.Item = ITEM_7XX;
					Current.Menu = MENU_TOP;
					break;                              
				case	MENU_8XX	:
					Current.Item = ITEM_8XX;
					Current.Menu = MENU_TOP;
					break; 
				case	MENU_9XX	:
					Current.Item = ITEM_9XX;
					Current.Menu = MENU_TOP;
					break;                 
                
/*				case	MENU_ERROR		:
					if ( LCD_FaultResetUpdate )
					{
						Current.Item = Previous.Item;
						Current.Menu = Previous.Menu;
						Current.Status = Previous.Status;
						LCD_FaultResetUpdate = 0;
					}
					else
					{
						Current.Item = ITEM_ERROR;
						Current.Menu = MENU_MONITOR;
					}
					break;*/
			}
			ITEM_Update();
			break;
	}
	CursorX = 2;
	CursorY = 1;
	LCD_Update = 1;
}


void	KEY_ESC_ENT_Action( void )
{
	if ( Current.Status == DISPLAY_EDIT )
	{	//	Cursor Shift
        
        switch (pItem->DisplayType)
        {   
            case    D_RACK  :
                if (Digit.Pos != 1)
                {
                    Digit.Pos--;
                    Digit.Step *= 10;   
                }
                else
                {
                    Digit.Pos = 7;
                    Digit.Step = 1; 
                }
                break;
            case    D_SRACK  :      //RHS190116
                if (Digit.Pos != 1)
                {
                    Digit.Pos--;
                    Digit.Step *= 10;   
                }
                else
                {
                    Digit.Pos = 8;
                    Digit.Step = 1; 
                }
                break;                
            case    D_TIME  :
                if (Digit.Pos != 2)
                {
                    Digit.Pos--;
                    Digit.Step *= 10;      
                }
                else
                {
                    Digit.Pos = 7;
                    Digit.Step = 1; 
                }
                break;
  
            case    D_PROJ  :
                if (Digit.Pos != 2)
                {
                    Digit.Pos--;
                    Digit.Step *= 10;      
                }
                else
                {
                    Digit.Pos = 7;
                    Digit.Step = 1; 
                }
                break;
                
            case    D_ETHADDR :
                if (Digit.Pos != 1) Digit.Pos--;
                else                Digit.Pos = 12;
                
                if      (Digit.Pos <=3 && Digit.Pos >= 1)       Digit.Step = 3;
                else if (Digit.Pos <= 6 && Digit.Pos >= 4)      Digit.Step = 2;
                else if (Digit.Pos <= 9 && Digit.Pos >= 7)      Digit.Step = 1;
                else if (Digit.Pos <= 12 && Digit.Pos >= 10)    Digit.Step = 0;  
                break;                
     
            default :
                if ( Digit.Pos )	//	No Sign Pos
                {
                    Digit.Pos--;
                    if ( ( (LAST_POS-SIGN_POS) - pItem->Point ) == Digit.Pos )	Digit.Pos--;
                    if ( Digit.Pos == 0 )		Digit.Step = 0;
                    else						Digit.Step *= 10;
                }
                else
                {
                    Digit.Pos = 7;	//	Sign + 5 + Point
                    if ( pItem->Point )		Digit.Pos++;
                    Digit.Step = 1;
                }
                break;
        }
		//CursorX = SIGN_POS + Digit.Pos;
		LCD_Update = 1;
	}
}

void	KEY_ESC_UP_Action( void )
{
	if ( Current.Status == DISPLAY_EDIT )
	{	//	Cursor Shift
		switch ( Current.Menu )
		{
			case	MENU_9XX    :
				if(Current.Item == 30){
					if(paraMenuIdx == 0){
						paraMenuIdx = 1;
						CurrentValue = 0;
					}
					else{
						paraMenuIdx = 0;
					}
					LCD_Update = 1;
				}
				break; 
		}		
	}
			
}


int16_t    LCD_KeyMenu (uint32_t KeyInput)
{
 	int32_t	a = 0;
    int32_t FltUpdate = 0;
    static int32_t cntLcdUpdate = 0;
	static int32_t LcdUpdateType = 0;
    
	//	while Fault, Go to Error Menu
	if ((!LCD_ErrorUpdate) && (flg_FAULT))
	{
#ifdef  __USE_MDX		 
        switch (FltCode)
        {
            case    46 :    // 주행 인버터 (MDX)
                if (_INV_TRAV1_ERR_)
                {
                    //FltSubCode = MDX61B.STATE1[TRAV1].bit.INVST;
					//FltSubCode = MDX61B.STATE3[TRAV1].part.MAIN_ERRCODE;
					//if(FltSubCode == 0)	return 0;
//                     if(MDX61B.STATE3[TRAV1].part.MAIN_ERRCODE == 0){
//                         if(MDX61B.STATE3[TRAV1].part.SUB_ERRCODE == 0){
//                           if(MDX61B.STATE3[TRAV1].part.FB_ERRCODE == 0){
//                               LCD_Update = 1;
//                                 break;
//                           }
//                         }
//                     }
					
					if(FltSubCode > 100)
						FltSubCode = ((MDX61B.STATE3[TRAV1].part.MAIN_ERRCODE)*1000 + MDX61B.STATE3[TRAV1].part.SUB_ERRCODE);
					else
						FltSubCode = ((MDX61B.STATE3[TRAV1].part.MAIN_ERRCODE)*100 + MDX61B.STATE3[TRAV1].part.SUB_ERRCODE);
                    
                    if(FltSubCode == 0){  // SW Error code    231108 ksh
                        //FltSubCode = 99;
                    }
					
					FaultState[0][1] = FltSubCode;
					FaultState[0][11] = MDX61B.STATE3[TRAV1].part.SUB_ERRCODE;
					FaultState[0][12] = MDX61B.STATE3[TRAV1].part.FB_ERRCODE;
                    FltUpdate = 1;
                }
                break;
                
            case    47 :    // 승강 인버터 (MDX)
                if (_INV_LIFT_ERR_)
                {
                    //FltSubCode = MDX61B.STATE1[LIFT].bit.INVST;
//                     if(MDX61B.STATE3[LIFT].part.MAIN_ERRCODE == 0){
//                         LCD_Update = 1;
//                         break;
//                     }
					
					if(FltSubCode > 100)
						FltSubCode = ((MDX61B.STATE3[LIFT].part.MAIN_ERRCODE)*1000 + MDX61B.STATE3[LIFT].part.SUB_ERRCODE);
					else
						FltSubCode = ((MDX61B.STATE3[LIFT].part.MAIN_ERRCODE)*100 + MDX61B.STATE3[LIFT].part.SUB_ERRCODE);
					
                    if(FltSubCode == 0){  // SW Error code    231108 ksh
                        //FltSubCode = 99;
                    }
                    
					FaultState[0][1] = FltSubCode;
					FaultState[0][11] = MDX61B.STATE3[LIFT].part.SUB_ERRCODE;
					FaultState[0][12] = MDX61B.STATE3[LIFT].part.FB_ERRCODE;
                    FltUpdate = 1;
                }
                break;
                
#ifdef  __USE_MDX_FK
            case    48 :    // 포킹 중 주행인버터 에러 (MDX)
                if (_INV_FORK1_ERR_)
                {
//					FltSubCode = MDX61B.STATE3[FORK1].part.MAIN_ERRCODE;
//					if(FltSubCode == 0)	return 0;
// 					if(MDX61B.STATE3[FORK1].part.MAIN_ERRCODE == 0){
//                         LCD_Update = 1;
//                         break;
//                     }
					
					if(FltSubCode > 100)
						FltSubCode = ((MDX61B.STATE3[FORK1].part.MAIN_ERRCODE)*1000 + MDX61B.STATE3[FORK1].part.SUB_ERRCODE);
					else
						FltSubCode = ((MDX61B.STATE3[FORK1].part.MAIN_ERRCODE)*100 + MDX61B.STATE3[FORK1].part.SUB_ERRCODE);
                    
                    if(FltSubCode == 0){  // SW Error code  231108 ksh
                        //FltSubCode = 99;
                    }
					
                    FaultState[0][1] = FltSubCode;
					FaultState[0][11] = MDX61B.STATE3[FORK1].part.SUB_ERRCODE;
					FaultState[0][12] = MDX61B.STATE3[FORK1].part.FB_ERRCODE;
                    FltUpdate = 1;
                }
                break;                
#endif
                
            default :	//hsh171017
                FltUpdate = 1;
                break;
        }
#else        
        FltUpdate = 1;
#endif        
        if (FltUpdate)
        {
            Previous.Menu = Current.Menu;
            Previous.Item = Current.Item;
            
            if (Current.Status == DISPLAY_EDIT)     Previous.Status = DISPLAY_ITEM;
            else 									Previous.Status = Current.Status;
            
            //	Error Group
            Current.Menu = MENU_05X;    // ERROR
            Current.Item = 0;
            CursorY = 1;
            
            ITEM_Update();
        
            LCD_ErrorUpdate = 1;		//	FAULT_Reset Clear
            LCD_FaultResetUpdate = 1;
            LCD_Update = 1;
            
            //	NewError + OldError -> Sprom Save
            ERROR_Get();
        }
        
	}
	
    
    /*
	if ( ( LCD_FaultResetUpdate ) && ( !LCD_ErrorUpdate ) )
	{
		Current.Menu = Previous.Menu;
		Current.Item = Previous.Item;
		Current.Status = Previous.Status;
		
		LCD_FaultResetUpdate = 0;
		
		ITEM_Update();
		LCD_Update = 1;
	}
    */
	
	//if (LCD_Update)		LCD_UpdateDisplay();
    if (LCD_Update)
    {
		if (LcdUpdateType == 0)
        {
            LCD_UpdateDisplay();
        }
        else
        {
            if (cntLcdUpdate++ > 10)
            {
                LCD_UpdateDisplay();
                cntLcdUpdate = 0;
            }
        }
    }
	
    //if ((Current.Menu != MENU_LOGO) || (Current.Menu != MENU_PW))
	if (Current.Menu >= MENU_10X)   // Monitor 메뉴 제외
    {
        if (!((Current.Menu == MENU_9XX) && (Current.Item == ITEM_904)))    // FACTORY > MCU DATA/TIME 제외
        {
            if ((Current.Status == DISPLAY_EDIT) || (Current.Status == DISPLAY_ITEM))
            {
          
                    if (Current.Status == DISPLAY_EDIT)	a = ValueChangeCheck( CurrentValue );
                    else	                            a = ValueChangeCheck( pItem->Value );
                        
                    //	Change -> 1, No Change -> 0
										 if (((Current.Menu == MENU_9XX) && (Current.Item == ITEM_930)))    // FACTORY > INVERTER PARA
										{
											if (a)  WriteStringXY(8, 3, "*");
											else    WriteStringXY(8, 3, " ");
										}
										else{
											if (a)  WriteStringXY(2, 1, "*");
											else    WriteStringXY(2, 1, " ");
										}
            }
        }
	}
    LcdUpdateType = 0;
	
	switch (KeyInput)
	{
		case	KEY_UP			:
			KEY_UP_Action();			
			break;
		case	KEY_DN			:
			KEY_DN_Action();
			break;
		case	KEY_ENT			:
			KEY_ENT_Action();	
			break;
		case	KEY_ESC			:
			KEY_ESC_Action();			
			break;
		case	KEY_UP_DN		:
			//KEY_UP_DN_Action();
            KEY_ESC_ENT_Action();		
			break;
		case	KEY_ESC_ENT	:
			KEY_ESC_ENT_Action();	
			break;
		case  KEY_ESC_UP	:
			KEY_ESC_UP_Action();	
		default						:
            LcdUpdateType = 1;
            switch ( Current.Menu )								
			{
				case	MENU_00X	:
                case	MENU_01X	:
				case	MENU_02X	:
				case    MENU_03X    :
				case		MENU_04X		:
				case		MENU_09X		:     
						LCD_Update = 1;
					break;
                case    MENU_20X    :
                    if (Current.Item == ITEM_243 && *pflg_SetupMode)   // TOTAL LEV 제외
                    {
                        LCD_Update = 1;
                    }
                    break;
                case    MENU_25X    :
                    if (Current.Item == ITEM_293 && *pflg_SetupMode)   // TOTAL LEV 제외
                    {
                        LCD_Update = 1;
                    }
                break;
				case    MENU_4XX    :
				case    MENU_5XX    :
						if (*pflg_SetupMode)    LCD_Update = 1;
						break;
				
				case    MENU_61X :      // STN#1
				case    MENU_61Y :      // STN#2
				case    MENU_62X :      // STN#3
				case    MENU_62Y :      // STN#4
				case    MENU_63X :      // STN#5
				case    MENU_63Y :      // STN#6
				case    MENU_64X :      // STN#7
				case    MENU_64Y :      // STN#8
				case    MENU_65X :      // STN#9
				case    MENU_65Y :      // STN#10
				case    MENU_66X :      // STN#11
				case    MENU_66Y :      // STN#12
				case    MENU_67X :      // STN#13
				case    MENU_67Y :      // STN#14
				case    MENU_68X :      // STN#15
				case    MENU_68Y :      // STN#16
				case    MENU_69X :      // STN#17
				case    MENU_69Y :      // STN#18
						if (*pflg_SetupMode && ((Current.Item == 2) || (Current.Item == 3)))    LCD_Update = 1;
						break;
				case	MENU_9XX	:
					if(Current.Item == 30){
						//if(paraMenuIdx == 1){
							LCD_Update = 1;
						//}
					}
					break;
			}
        break;
        }   
}


void	LCD_DisplayNum( void )
{
	if (Current.Status == DISPLAY_EDIT)     LCD_DisplayValueNum(CurrentValue);
	else									LCD_DisplayValueNum(pItem->Value);
}


void    LCD_DisplayString (uint32_t Mode)
{
    uint32_t    a;
    
    LCD_DisplayIndex();
    
    if ((Current.Menu == MENU_9XX) && (Current.Item == ITEM_906))
    {   
        WriteStringXY(0, 2, pStrUsbLog[UsbLogNum[0]]);
        WriteStringXY(0, 3, pStrUsbLog[UsbLogNum[1]]);
    }
    else
    {
        WriteStringXY(0, 2, "                    ");
        WriteStringXY(0, 3, "                    ");
    }
    
    if (Current.Status == DISPLAY_EDIT)
    {
        a = CurrentValue;
        WriteStringXY(0, 1, "    >");
    }
    else
    {
        a = pItem->Value;
        WriteStringXY(0, 1, "     ");
    }

    // 230703 ksh - Item 범위 초과 값 들어올 경우 첫번째 값으로 처리
    if(pItem->Max < a){
        a = 0;
    }
    
    switch (Mode)
    {
        case    D_ONOFF :
            WriteStringXY(5, 1, pStrOffOn[a]);
            break;
        
        case    D_STBPS :
            WriteStringXY(5, 1, pStrHnetBpsItem[a]);
            break;
            
        case    D_SPROMINIT :
            WriteStringXY(5, 1, pStrSpromInitItem[a]);
            break;
        
        case    D_FKTYPE :
            WriteStringXY(5, 1, pStrFkTypeItem[a]);
            break;
		case	D_TESTMODE :
			WriteStringXY(5, 1, pStrTestTypeItem[a]);
            break;
        //RHS221216
		case	D_GCPSTOP:
			WriteStringXY(5, 1, pStrStopTypeItem[a]);
            break;
        case    D_SENMSK :
            WriteStringXY(5, 1, pStrSenMskItem[a]);
            break;
        
        case    D_STNTYPE :
            WriteStringXY(5, 1, pStrStnTypeItem[a]);
            break;
        
        case    D_ITL :
            WriteStringXY(5, 1, pStrInterlockItem[a]);
            break;
        
        case    D_EXE :
            WriteStringXY(5, 1, pStrExeItem[a]);
            break;
        
        case    D_SETUPMODE :
            WriteStringXY(5, 1, pStrSetupModeItem[a]);
            break;
        
        case    D_TSCOM :
            WriteStringXY(5, 1, pStrTouchScreenItem[a]);
            break;
        
        case    D_HNETFLT :
            WriteStringXY(5, 1, pStrHnetFltItem[a]);
            break;
        
        case    D_PDT :
            WriteStringXY(5, 1, pStrPosDataTransItem[a]);
            break;
			
        case    D_LTTR :
            WriteStringXY(5, 1, pStrLiftTravItem[a]);
            break;
			
        case    D_ABTYPE :
            WriteStringXY(5, 1, pStrABType[a]);
            break;
			
        case    D_USB :
            WriteStringXY(5, 1, pStrUsbItem[a]);
            break;
		case	D_FKINV :								//RHS230102
			WriteStringXY(5, 1, pStrFkInvItem[a]);
            break;
		case	D_EXFLTOPT:
			WriteStringXY(5, 1, pStrExFltOptionItem[a]);
            break;
        case    D_CTLTYPE :
            WriteStringXY(5, 1, pStrCtrlTypeItem[a]);
            break;
        
        case    D_CALB :
            WriteStringXY(5, 1, pStrCalibTypeItem[a]);
            break;
		//RHS221227
        case	D_FKCONTROL :
			WriteStringXY(5, 1, pStrFkControlItem[a]);
            break;
        case    D_FOKLR :
            WriteStringXY(5, 1, pStrFoklrTypeItem[a]);
            break;

        
        case    D_MDXINIT :
            WriteStringXY(5, 1, pStrMdxInitItem[a]);
            break;
			
        case    D_DSEN :
            WriteStringXY(5, 1, pStrDecSenRespItem[a]);
            break;			
            
    }
}


void    LCD_DisplayProj (void)
{
    if (Current.Status == DISPLAY_EDIT)     LCD_DisplayProjName(CurrentValue);
	else                                    LCD_DisplayProjName(pItem->Value);
}


void	LCD_DisplayProjName(int32_t a)
{
	LCD_DisplayIndex();
	
    GotoXY(0, 1);
    printf("      ");
    printf ("%c", (a>>20)&0xFF);
    printf ("%d", (a>>16)&0xF);
    printf ("%d", (a>>12)&0xF);
    printf ("%d", (a>>8)&0xF);
    printf ("%d", (a>>4)&0xF);
    printf ("%d", (a)&0xF);
    printf("        ");
    WriteStringXY(0, 2, "                    ");
    
    if (Current.Status == DISPLAY_EDIT)
    {
        WriteStringXY(4 + Digit.Pos, 2, "^");
    }

    WriteStringXY(0, 3, "                    "); 
}

// InverTer Offset Step Display
void LCD_DisplayOffset (void){
    if(!b_Connected){
        LCD_DisplayIndex();
        WriteStringXY(1, 1, "  DISCONNECTED  ");
    }
    else{
        LCD_DisplayNum();
        if (Current.Menu == MENU_20X && Current.Item == ITEM_243){
            if(flgChangeOffset[LIFT]){
                GotoXY (2, 2);
                if(MDX61B.CONTROL1[LIFT].bit.MODE_SEL == LIFT_REF_MODE){
                    printf ("  Processing2..%d", cnt_offsetTimeout[LIFT]/100);
                }
                else{
                    printf ("  Processing1..%d", cnt_offsetTimeout[LIFT]/100);
                }
            }
        }
        else if(Current.Menu == MENU_25X && Current.Item == ITEM_293){
            if(flgChangeOffset[TRAV1]){
                GotoXY (2, 2);
                if(MDX61B.CONTROL1[TRAV1].bit.MODE_SEL == TRAV1_REF_MODE){
                    printf ("  Processing2..%d", cnt_offsetTimeout[TRAV1]/100);
                }
                else{
                    printf ("  Processing1..%d", cnt_offsetTimeout[TRAV1]/100);
                }
            }
        }
    }
}


// InverTer ParaMeter Display Function-----------------------------------
void	LCD_DisplayParaEdit (void)
{
	LCD_DisplayIndex();
    
    if(!b_Connected){
        WriteStringXY(1, 1, "  DISCONNECTED  ");
        hht_paraReq = 0;
        return;
    }
	//GotoXY(0, CursorY);
	if(paraAddrIdx < 0){
		WriteStringXY(1, 1, "ADDR: NULL    ");
		WriteStringXY(1, 2, "READ:           0  ");
	}
	else{
		GotoXY(1, 1);
		printf("ADDR: %s", HHT_ParaRequest[paraAddrIdx].pStrInvParameter);

		GotoXY(1, 2);
		if(hht_paraReq){				// Read or Write Processing
			if(HHT_ParaRequest[paraAddrIdx].pReqParaStruct->flgParaReq){			// Not Finished
                if(cnt_reqTimeout > 40){
                    printf("READ: ReqTimeout..");
                    hht_paraReq = 0;
                }
                else{
                    cnt_reqTimeout += 1;
                    printf("READ: Processing..");
                }
			}
			else{
				printf("READ:     %07d", HHT_ParaRequest[paraAddrIdx].pReqParaStruct->rParaVal);
                hht_paraReq = 0;
                pItem->Value = HHT_ParaRequest[paraAddrIdx].pReqParaStruct->rParaVal;
                paraOldIdx = paraAddrIdx;
			}
		}
        else{
            if(paraOldIdx != paraAddrIdx){			// Select Para Changed
                WriteStringXY(1, 2, "READ:           0  ");
            }
        }
	}
	
	// ParaMeter Write Value Print-----------------------------------------------
	
	int32_t	a, b;
	int16_t	X;
	int32_t	Decimal;
	a= CurrentValue;
	Decimal = 1000000;

  GotoXY(0, 3);
	
	// 부호설정
	if ( a < 0 )
	{
        //printf("     -");
        WriteStringXY(1, 3, "WRITE:   -");
		a = abs(a);
	} 
	else    WriteStringXY(1, 3, "WRITE:   +"); //printf("     +");
	
	
	for ( X = SIGN_POS+1; X <= LAST_POS; X++)
	{
		if ( X == (LAST_POS - pItem->Point) )
		{
			printf(".");
		}
		else
		{
			b = ((int32_t) a / Decimal) % 10;
            printf("%d" , b);
			Decimal /= 10;
		}
		
	}
	
	if (Current.Status == DISPLAY_EDIT)
	{
		if(paraMenuIdx == 0){
			WriteStringXY(0, 1, "~");
			WriteStringXY(0, 3, " ");
		}
		else if(paraMenuIdx == 1){
			WriteStringXY(0, 1, " ");
			WriteStringXY(0, 3, "~");
			if(editCursor){
				editCursor = false;
				WriteStringXY(10 + Digit.Pos, 3, "_");
			}
			else{
				editCursor = true;
			}
		}
	}
	else{
		WriteStringXY(0, 1, " ");
		WriteStringXY(0, 3, " ");
	}
}
//-----------------------------------------------------------------------
void	LCD_UpdateDisplay (void)
{   
	switch (pItem->DisplayType)
	{
		case	D_NUM		:	LCD_DisplayNum();			break;
		case	D_ERROR		:	LCD_DisplayError();		    break;
		case	D_VER		:	//LCD_DisplayVersion();		break;
		case	D_LOGO		:	LCD_DisplayLogo();			break;
		case	D_MENU		:	LCD_DisplayMenu();			break;
		case	D_IO		:	LCD_DisplayIO();			break;
        case    D_RACK      :   LCD_DisplayRACK();          break;
        case    D_SRACK     :   LCD_DisplaySRACK();         break;      //RHS190509
        case    D_TIME      :   LCD_DisplayTime();          break;
		case    D_PROJ      :   LCD_DisplayProj();          break;
        case    D_ETHADDR   :   LCD_DisplayEthaddr();       break;
		case 	D_PARA 	:	LCD_DisplayParaEdit();       break;										//KSH230116
        case 	D_OFFSET 	:	LCD_DisplayOffset();       break;
		default				:	LCD_DisplayString(pItem->DisplayType);		
            break;
	}
	
	LCD_Update = 0;
}

void LCD_Action (void)
{  
    switch (Current.Menu)
    {
        case MENU_10X :     // CONTROL
            switch (Current.Item)
            {
                case ITEM_103 :     // H-Net BPS
                    InitMKY43();
                    break;
                
#ifdef __USE_MDX
                case ITEM_127 :     // LIMIT SW FAULT                
                    InitMdxData();
                    SetMdxParaInv = 0xB;                            //RHS20200217
                    SetMdxParaItem = MDX_ITEM_BIN_DI05;
					
                    break;
#endif      
            }
        
        case MENU_15X :     // SENSOR
            UpdateSensorMask();
            break;
        
        case MENU_20X :     // LIFT DATA
            switch (Current.Item)
            {
                case ITEM_200 :     // LT SPD (AT-H)
                case ITEM_201 :     
                case ITEM_202 :     
                    UpdateSpdset();
                    break;                    
                case ITEM_203 : 
                    UpdateSpdset();
#ifdef __USE_MDX
                    InitMdxData();
                    SetMdxParaInv = LIFT;
                    SetMdxParaItem = MDX_ITEM_JERKTIME;
#endif                
                    break;
                case ITEM_204 :     
                case ITEM_205 :     // LT SPD (AT-M)
                case ITEM_206 :     
                case ITEM_207 :     
                case ITEM_208 :     
                case ITEM_209 :     
                case ITEM_210 :     // LT SPD (MA-M)
                case ITEM_211 :     
                case ITEM_212 :     
                case ITEM_213 :     
                case ITEM_214 :     
                case ITEM_215 :     // LT SPD (AT-L)
                case ITEM_216 :
                case ITEM_217 :
                case ITEM_218 :     
                case ITEM_219 :     
                case ITEM_220 :     // LT SPD (FORCED)
                case ITEM_221 :     
                case ITEM_222 :     
                case ITEM_223 :     
                case ITEM_224 :     
                case ITEM_225 :     // LT SPD (HOME1)
                case ITEM_226 :
                case ITEM_227 :                    
                case ITEM_228 :  
                case ITEM_229 :  
                    UpdateSpdset();
                    break;
                case ITEM_230 :     // LT DEC (EMG)
                case ITEM_231 :     // LT JTDEC (EMG)                  
                    UpdateSpdset();
#ifdef  __USE_MDX
                    InitMdxData();
//                    SetMdxParaInv = LIFT;
//                    SetMdxParaItem = MDX_ITEM_STOP_RAMP_T13;   
#elif __USE_HIMC               
                    TxMailInvData(LIFT);
#endif                
                    break;           
                case ITEM_232 :     // LT SW LIMIT (HOME)
#ifdef  __USE_MDX                
                    InitMdxData();
//                    SetMdxParaInv = LIFT;
///                    SetMdxParaItem = MDX_ITEM_SW_LIMIT_CCW;   
#elif   __USE_HIMC
                    TxMailInvData(LIFT);
#endif                
                    break;
                case ITEM_233 :     // LT SW LIMIT (END)
#ifdef  __USE_MDX                     
                    InitMdxData();
//                    SetMdxParaInv = LIFT;
//                    SetMdxParaItem = MDX_ITEM_SW_LIMIT_CW; 
#elif   __USE_HIMC
                    TxMailInvData(LIFT);
#endif                
                    break;
                case ITEM_234 :     // LT POSI TOLERANCE
#ifdef  __USE_MDX
                    InitMdxData();
//                    SetMdxParaInv = LIFT;
//                    SetMdxParaItem = MDX_ITEM_POS_WINDOW; 
#elif   __USE_HIMC
                    TxMailInvData(LIFT);
#endif                
                    break;
                case ITEM_235 :     // LT LAG ERROR
#ifdef  __USE_MDX                    
                    InitMdxData();
//                    SetMdxParaInv = LIFT;
//                    SetMdxParaItem = MDX_ITEM_LAG_ERR;
#endif                
                    break;
                case ITEM_243 :     // LT POSI OFFSET
#ifdef  __USE_MDX                    
                    InitMdxData();
                    cnt_offsetTimeout[LIFT] = 600;
                    flgChangeOffset[LIFT] = true;
                    //SetMdxParaInv = LIFT;																							// KSH230102 개별 파라미터 미사용 - 프로토콜 맵에 포함 됨
                    //SetMdxParaItem = MDX_ITEM_POS_OFFSET;
#elif __USE_HIMC
                    TxMailInvData(LIFT);
#endif                
                    break;
                case ITEM_244 :     // LT CREEP SPD
                    UpdateSpdset();
#if __USE_HIMC                
                    TxMailInvData(LIFT);
#endif
                    break;
                case ITEM_245 :     // LT CREEP DEC
                    UpdateSpdset();
#ifdef __USE_MDX     
                    InitMdxData();
//                    SetMdxParaInv = LIFT;
//                    SetMdxParaItem = MDX_ITEM_RAMP_T11_DOWN_CW;
#elif    __USE_HIMC                
                    TxMailInvData(LIFT);
#endif
                    break;     
#ifdef  __USE_HIMC                
                case ITEM_246 :     // LT CREEP MM
                case ITEM_247 :     // LT ADD LOAD MM
                    TxMailInvData(LIFT);
                    break;
#endif                
                case ITEM_248 :     // LT RPM/MPM
                    UpdateSpdset();
#ifdef __USE_MDX              
										//ChkMdxModbusData();      
                    //ChkMdxData();
#endif                
                    break;              
            }
            break;
            
        case MENU_25X :     // TRAV DATA
            switch (Current.Item)
            {
                case ITEM_250 :     // TR SPD (AT-H)
                case ITEM_251 :     
                case ITEM_252 :  
                    UpdateSpdset();
                    break;                     
                case ITEM_253 :
                    UpdateSpdset();
#ifdef __USE_MDX
                    InitMdxData();
                    SetMdxParaInv = TRAV1;
                    SetMdxParaItem = MDX_ITEM_JERKTIME;
#endif
                    break;
                case ITEM_254 :     
                case ITEM_255 :     // TR SPD (AT-M)
                case ITEM_256 :     
                case ITEM_257 :     
                case ITEM_258 :     
                case ITEM_259 :     
                case ITEM_260 :     // TR SPD (MA-M)
                case ITEM_261 :     
                case ITEM_262 :     
                case ITEM_263 :     
                case ITEM_264 :     
                case ITEM_265 :     // TR SPD (AT-L)
                case ITEM_266 :
                case ITEM_267 :
                case ITEM_268 :     
                case ITEM_269 :     
                case ITEM_270 :     // TR SPD (FORCED)
                case ITEM_271 :     
                case ITEM_272 :     
                case ITEM_273 :     
                case ITEM_274 :     
                case ITEM_275 :     // TR SPD (HOME)
                case ITEM_276 :
                case ITEM_277 :                    
                case ITEM_278 :     
                case ITEM_279 :  
                    UpdateSpdset();
                    break;                
                case ITEM_280 :     // TR DEC (EMG)
                case ITEM_281 :     // TR JTDEC (EMG)                 
                    UpdateSpdset();
#ifdef  __USE_MDX
                    InitMdxData();
  //                  SetMdxParaInv = TRAV1;
  //                  SetMdxParaItem = MDX_ITEM_STOP_RAMP_T13;   
#elif  __USE_HIMC
                    TxMailInvData(TRAV1);
#endif                
                    break;      
               
                case ITEM_282 :     // TR SW LIMIT (HOME)
#ifdef  __USE_MDX                     
                    InitMdxData();
//                    SetMdxParaInv = TRAV1;
//                    SetMdxParaItem = MDX_ITEM_SW_LIMIT_CCW;   
#elif   __USE_HIMC
                    TxMailInvData(TRAV1);
#endif                
                    break;
                case ITEM_283 :     // TR SW LIMIT (END)
#ifdef  __USE_MDX                     
                    InitMdxData();
//                    SetMdxParaInv = TRAV1;
//                    SetMdxParaItem = MDX_ITEM_SW_LIMIT_CW;   
#elif   __USE_HIMC
                    TxMailInvData(TRAV1);
#endif                
                    break;
                case ITEM_284 :     // TR POSI TOLERANCE
#ifdef  __USE_MDX                     
                    InitMdxData();
//                    SetMdxParaInv = TRAV1;
//                    SetMdxParaItem = MDX_ITEM_POS_WINDOW; 
#elif	__USE_HIMC
                    TxMailInvData(TRAV1);
#endif                
                    break;
                case ITEM_285 :     // TR LAG ERROR
#ifdef  __USE_MDX                     
                    InitMdxData();
//                    SetMdxParaInv = TRAV1;
//                    SetMdxParaItem = MDX_ITEM_LAG_ERR;
#endif                
                    break;
                case ITEM_293 :     // TR POSI OFFSET
#ifdef  __USE_MDX                     
                    InitMdxData();
                    cnt_offsetTimeout[TRAV1] = 600;
                    flgChangeOffset[TRAV1] = true;
                    //SetMdxParaInv = TRAV1;																			// KSH230102 개별 파라미터 미사용 - 프로토콜 맵에 포함 됨
                    //SetMdxParaItem = MDX_ITEM_POS_OFFSET;  
#elif   __USE_HIMC
                    TxMailInvData(TRAV1);
#endif                
                    break;                
                case ITEM_294 :     // TR CREEP SPD
                    UpdateSpdset();
#if __USE_HIMC                
                    TxMailInvData(TRAV1);
#endif              
					break;
                case ITEM_295 :     // TR CREEP DEC
                    UpdateSpdset();
#ifdef __USE_MDX                      
                    InitMdxData();
//                    SetMdxParaInv = TRAV1;
//                    SetMdxParaItem = MDX_ITEM_RAMP_T11_DOWN_CW;                                          
#elif   __USE_HIMC
                    TxMailInvData(TRAV1);
#endif                
                    break;
#ifdef  __USE_HIMC
                case ITEM_296 :     // TR CREEP MM
                case ITEM_297 :     // TR ADD LOAD MM                 
                    TxMailInvData(TRAV1);
                    break;                               
#endif                
                case ITEM_298 :     // TR RPM/MPM
                    UpdateSpdset();
#ifdef  __USE_MDX 
										//ChkMdxModbusData();                
                    //ChkMdxData();
#endif                
                    break;                
            }
            break;
        case MENU_30X :
			UpdateSpdset();
            switch (Current.Item)
            {
                case ITEM_300 :
                case ITEM_301 :
                case ITEM_302 :
						break;
                case ITEM_303 :
					InitMdxData();
                    SetMdxParaInv = FORK1;
                    SetMdxParaItem = MDX_ITEM_JERKTIME;
					break;
                case ITEM_304 :
                case ITEM_305 :      
                case ITEM_306 :
                case ITEM_307 :
                case ITEM_308 :
                case ITEM_309 :
                case ITEM_310 :
                case ITEM_311 :
                case ITEM_312 :
                case ITEM_313 :
                case ITEM_314 :
                case ITEM_315 :
                case ITEM_316 :
                case ITEM_317 :
                case ITEM_318 :
                case ITEM_319 :
                case ITEM_320 :
                case ITEM_321 :
                case ITEM_322 :
                case ITEM_323 :
                case ITEM_324 :
                case ITEM_325 :
                case ITEM_326 :
#ifdef   __USE_MDX_FK
                    break;
                case ITEM_327 :     // FK RATE MPM
                case ITEM_328 :     // FK RATE RPM
                    InitMdxData();
                    SetMdxParaInv = TRAV1;
                    SetMdxParaItem = 0xFFFF;                    
					UpdateSpdset();	//RHS210414
                    break;
#else
                case ITEM_327 :     // FK RATE MPM
                case ITEM_328 :     // FK RATE RPM
#endif                
                case ITEM_329 :
                case ITEM_330 :
#ifdef  __USE_STMC                                        
                    InitMKY44_MC02A();
                    TsData.STAT1.bit.HP = 0;    // 포크 원점 확인
                    HpChkFk = 0;
#elif   __USE_HIMC
                    TxMailInvData(LIFT);
                    TxMailInvData(TRAV1);
#endif              

#ifdef  __USE_MDX                    
                    InitMdxData();
                    SetMdxParaInv = FORK;
                    SetMdxParaItem = MDX_ITEM_LAG_ERR;
#endif                				
                    break;
            }
            break;
        case MENU_4XX :
        case MENU_5XX :
        case MENU_6XX :
        case MENU_60X :
        case MENU_61X :
        case MENU_61Y :
        case MENU_62X :
        case MENU_62Y :
        case MENU_63X :
        case MENU_63Y :
        case MENU_64X :
        case MENU_64Y :
        case MENU_65X :
        case MENU_65Y :
        case MENU_66X :
        case MENU_66Y :
        case MENU_67X :
        case MENU_67Y :
        case MENU_68X :
        case MENU_68Y :
        case MENU_69X :
        case MENU_69Y :
            RACK_Create();
            STN_Create();
            break;
        case MENU_9XX :     // FACTORY
            switch (Current.Item)
            {
                case ITEM_904 :     // MCU DATE/TIME
                    RTC_SetDateTime(&RTC_DateStructure, &RTC_TimeStructure);
                    flg_SetDateTime = 1;
                    break;
                case ITEM_905 :     // FORK TYPE
                    init_PosNum();
                    break;
            }
            break;
    } 
}


void	ITEM_Update( void )
{
	switch ( Current.Menu )
	{
		case	MENU_LOGO		:
			pItem = &LogoList[Current.Item];
			Current.Status = DISPLAY_LOGO;
			break;
		case	MENU_TOP		:
			pItem = &TopList[Current.Item];
			Current.Status = DISPLAY_MENU;
			break;
 		case	MENU_0XX	:
			pItem = &MENU_0XX_List[Current.Item];
			Current.Status = DISPLAY_MENU;
			break;       
       	case	MENU_00X	:
			pItem = &MENU_00X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
		case	MENU_01X	:
			pItem = &MENU_01X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_02X	:
			pItem = &MENU_02X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
		case	MENU_03X	:
			pItem = &MENU_03X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_04X	:
			pItem = &MENU_04X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
		case	MENU_05X	:
			pItem = &MENU_05X_List[Current.Item];
			Current.Status = DISPLAY_MENU;      //테스트
			break;
		case	MENU_050	:
			//pItem = &MENU_05X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;      //테스트
			break;
		case	MENU_051	:
			//pItem = &MENU_05X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;      //테스트
			break;
		case	MENU_052	:
			//pItem = &MENU_05X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;      //테스트
			break;
		case	MENU_053	:
			//pItem = &MENU_05X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;      //테스트
			break;
		case	MENU_054	:
			//pItem = &MENU_05X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;      //테스트
			break;
		case	MENU_055	:
			//pItem = &MENU_05X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;      //테스트
			break;
		case	MENU_056	:
			//pItem = &MENU_05X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;      //테스트
			break;
		case	MENU_057	:
			//pItem = &MENU_05X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;      //테스트
			break;
		case	MENU_058	:
			//pItem = &MENU_05X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;      //테스트
			break;
		case	MENU_059	:
			//pItem = &MENU_05X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;      //테스트
			break;        
        case	MENU_06X	:
			pItem = &MENU_06X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
		case	MENU_07X	:
			pItem = &MENU_07X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_08X	:
			pItem = &MENU_08X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
		case	MENU_09X	:
			pItem = &MENU_09X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
		case	MENU_10X	    :
			pItem = &MENU_10X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_15X	    :
			pItem = &MENU_15X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
		case	MENU_20X		:
			pItem = &MENU_20X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_25X		:
			pItem = &MENU_25X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
		case	MENU_30X		:
			pItem = &MENU_30X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_35X		:
			pItem = &MENU_35X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
		case	MENU_4XX		:
			pItem = &MENU_4XX_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
		case	MENU_5XX	    :
			pItem = &MENU_5XX_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
		case	MENU_6XX	    :
			pItem = &MENU_6XX_List[Current.Item];
			Current.Status = DISPLAY_MENU;
			break;
        case	MENU_60X		:
			pItem = &MENU_60X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_61X		:
			pItem = &MENU_61X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_61Y		:
			pItem = &MENU_61Y_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_62X		:
			pItem = &MENU_62X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_62Y		:
			pItem = &MENU_62Y_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_63X		:
			pItem = &MENU_63X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_63Y		:
			pItem = &MENU_63Y_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_64X		:
			pItem = &MENU_64X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_64Y		:
			pItem = &MENU_64Y_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_65X		:
			pItem = &MENU_65X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_65Y		:
			pItem = &MENU_65Y_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_66X		:
			pItem = &MENU_66X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_66Y		:
			pItem = &MENU_66Y_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_67X		:
			pItem = &MENU_67X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_67Y		:
			pItem = &MENU_67Y_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_68X		:
			pItem = &MENU_68X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_68Y		:
			pItem = &MENU_68Y_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_69X		:
			pItem = &MENU_69X_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
        case	MENU_69Y		:
			pItem = &MENU_69Y_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;        
		case	MENU_7XX	    :
			pItem = &MENU_7XX_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;        
		case	MENU_8XX	:
			pItem = &MENU_8XX_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;
		case	MENU_9XX	:
			if(Current.Item == 30){
				//paraAddrIdx = -1;
				CurrentValue = 0;
			}
			pItem = &MENU_9XX_List[Current.Item];
			Current.Status = DISPLAY_ITEM;
			break;


	}
}


void LCD_SaveSprom (uint16_t Menu, uint16_t Item, uint32_t Data)
{
    uint16_t Addr;
    uint16_t a = 0;
    
    switch (Menu)
    {
        case MENU_10X : Menu = MENU_10X_ITEM_START;     break;
        case MENU_15X : Menu = MENU_15X_ITEM_START;     break;
        case MENU_20X : Menu = MENU_20X_ITEM_START;     break;
        case MENU_25X : Menu = MENU_25X_ITEM_START;     break;
        case MENU_30X : Menu = MENU_30X_ITEM_START;     break;
        case MENU_35X : Menu = MENU_35X_ITEM_START;     break;
        case MENU_4XX : Menu = MENU_4XX_ITEM_START;     break;
        case MENU_5XX : Menu = MENU_5XX_ITEM_START;     break;
        case MENU_60X : Menu = MENU_60X_ITEM_START;     break;
        case MENU_61X : Menu = MENU_61X_ITEM_START;     break;
        case MENU_61Y : Menu = MENU_61Y_ITEM_START;     break;
        case MENU_62X : Menu = MENU_62X_ITEM_START;     break;
        case MENU_62Y : Menu = MENU_62Y_ITEM_START;     break;
        case MENU_63X : Menu = MENU_63X_ITEM_START;     break;
        case MENU_63Y : Menu = MENU_63Y_ITEM_START;     break;
        case MENU_64X : Menu = MENU_64X_ITEM_START;     break;
        case MENU_64Y : Menu = MENU_64Y_ITEM_START;     break;   
        case MENU_65X : Menu = MENU_65X_ITEM_START;     break;
        case MENU_65Y : Menu = MENU_65Y_ITEM_START;     break;
        case MENU_66X : Menu = MENU_66X_ITEM_START;     break;
        case MENU_66Y : Menu = MENU_66Y_ITEM_START;     break;
        case MENU_67X : Menu = MENU_67X_ITEM_START;     break;
        case MENU_67Y : Menu = MENU_67Y_ITEM_START;     break;
        case MENU_68X : Menu = MENU_68X_ITEM_START;     break;
        case MENU_68Y : Menu = MENU_68Y_ITEM_START;     break;        
        case MENU_69X : Menu = MENU_69X_ITEM_START;     break;
        case MENU_69Y : Menu = MENU_69Y_ITEM_START;     break;  
        case MENU_7XX : Menu = MENU_7XX_ITEM_START;     break;
        case MENU_8XX : Menu = MENU_8XX_ITEM_START;     break;
        case MENU_9XX : Menu = MENU_9XX_ITEM_START;     break; 
    }
    Addr = (Menu + Item) << 2;
    
    do
    {
        SPI_WriteBit32(Addr, Data);
    }while ((Data != SPI_ReadBit32(Addr)) && (a++ < SPROM_SAVE_CNT));
    
    if (a >= SPROM_SAVE_CNT)
    {
        FaultRaise (93, 52);    // FLT93-52
    }
}


uint32_t LCD_ReadSprom (uint16_t Menu, uint16_t Item)
{
    uint16_t Addr;
    
    switch (Menu)
    {
        case MENU_10X : Menu = MENU_10X_ITEM_START;     break;
        case MENU_15X : Menu = MENU_15X_ITEM_START;     break;
        case MENU_20X : Menu = MENU_20X_ITEM_START;     break;
        case MENU_25X : Menu = MENU_25X_ITEM_START;     break;
        case MENU_30X : Menu = MENU_30X_ITEM_START;     break;
        case MENU_35X : Menu = MENU_35X_ITEM_START;     break;
        case MENU_4XX : Menu = MENU_4XX_ITEM_START;     break;
        case MENU_5XX : Menu = MENU_5XX_ITEM_START;     break;
        case MENU_60X : Menu = MENU_60X_ITEM_START;     break;
        case MENU_61X : Menu = MENU_61X_ITEM_START;     break;
        case MENU_61Y : Menu = MENU_61Y_ITEM_START;     break;
        case MENU_62X : Menu = MENU_62X_ITEM_START;     break;
        case MENU_62Y : Menu = MENU_62Y_ITEM_START;     break;
        case MENU_63X : Menu = MENU_63X_ITEM_START;     break;
        case MENU_63Y : Menu = MENU_63Y_ITEM_START;     break;
        case MENU_64X : Menu = MENU_64X_ITEM_START;     break;
        case MENU_64Y : Menu = MENU_64Y_ITEM_START;     break;   
        case MENU_65X : Menu = MENU_65X_ITEM_START;     break;
        case MENU_65Y : Menu = MENU_65Y_ITEM_START;     break;
        case MENU_66X : Menu = MENU_66X_ITEM_START;     break;
        case MENU_66Y : Menu = MENU_66Y_ITEM_START;     break;
        case MENU_67X : Menu = MENU_67X_ITEM_START;     break;
        case MENU_67Y : Menu = MENU_67Y_ITEM_START;     break;
        case MENU_68X : Menu = MENU_68X_ITEM_START;     break;
        case MENU_68Y : Menu = MENU_68Y_ITEM_START;     break;        
        case MENU_69X : Menu = MENU_69X_ITEM_START;     break;
        case MENU_69Y : Menu = MENU_69Y_ITEM_START;     break;  
        case MENU_7XX : Menu = MENU_7XX_ITEM_START;     break;
        case MENU_8XX : Menu = MENU_8XX_ITEM_START;     break;
        case MENU_9XX : Menu = MENU_9XX_ITEM_START;     break; 
    }
    Addr = (Menu + Item) << 2;
    
    return  SPI_ReadBit32(Addr);
}





void LCD_ErrorSaveSprom (uint16_t Item, uint32_t Data)
{
    uint16_t Addr;
    uint16_t a = 0;
    
    Addr = ERROR_START + (Item << 2);
    
    do
    {
        SPI_WriteBit32(Addr, Data);
    }while ((Data != SPI_ReadBit32(Addr)) && (a++ < SPROM_SAVE_CNT));
    
    if (a >= SPROM_SAVE_CNT)
    {
        FaultRaise (93, 51);    // FLT93-51
    }
}


uint32_t LCD_ErrorReadSprom (uint16_t Item)
{
    uint16_t Addr;
    
    Addr = ERROR_START + (Item << 2);
    
    return  SPI_ReadBit32(Addr);
}


void LCD_ErrorErase (void)
{
    int32_t    i;
    int32_t    j;
    
    
    for (i = 10 ; i >= 0; i--)   // 0~10
    {
        for (j = 0 ; j < 30 ; j++)
        {
            FaultState[i][j] = 0;
            LCD_ErrorSaveSprom((i-1)*30 + j, FaultState[i][j]);
        }
    } 
}


void LCD_LoadRomTable (uint32_t CurVal)
{
    uint16_t Item;
    
    switch (CurVal)
    {
        case    1 :     // Load All
            for (Item = 0 ; Item <= MENU_10X_ITEM_MAX ; Item++)     MENU_10X_List[Item].Value = Init_MENU_10X[Item];
            for (Item = 0 ; Item <= MENU_15X_ITEM_MAX ; Item++)     MENU_15X_List[Item].Value = Init_MENU_15X[Item];
            for (Item = 0 ; Item <= MENU_20X_ITEM_MAX ; Item++)     MENU_20X_List[Item].Value = Init_MENU_20X[Item];
            for (Item = 0 ; Item <= MENU_25X_ITEM_MAX ; Item++)     MENU_25X_List[Item].Value = Init_MENU_25X[Item];
            for (Item = 0 ; Item <= MENU_30X_ITEM_MAX ; Item++)     MENU_30X_List[Item].Value = Init_MENU_30X[Item];
            for (Item = 0 ; Item <= MENU_35X_ITEM_MAX ; Item++)     MENU_35X_List[Item].Value = Init_MENU_35X[Item];
            for (Item = 0 ; Item <= MENU_4XX_ITEM_MAX ; Item++)     MENU_4XX_List[Item].Value = Init_MENU_4XX[Item];
            for (Item = 0 ; Item <= MENU_5XX_ITEM_MAX ; Item++)     MENU_5XX_List[Item].Value = Init_MENU_5XX[Item];
            for (Item = 0 ; Item <= MENU_60X_ITEM_MAX ; Item++)     MENU_60X_List[Item].Value = Init_MENU_60X[Item];
            for (Item = 0 ; Item <= MENU_61X_ITEM_MAX ; Item++)     MENU_61X_List[Item].Value = Init_MENU_61X[Item];
            for (Item = 0 ; Item <= MENU_61Y_ITEM_MAX ; Item++)     MENU_61Y_List[Item].Value = Init_MENU_61Y[Item];
            for (Item = 0 ; Item <= MENU_62X_ITEM_MAX ; Item++)     MENU_62X_List[Item].Value = Init_MENU_62X[Item];
            for (Item = 0 ; Item <= MENU_62Y_ITEM_MAX ; Item++)     MENU_62Y_List[Item].Value = Init_MENU_62Y[Item];
            for (Item = 0 ; Item <= MENU_63X_ITEM_MAX ; Item++)     MENU_63X_List[Item].Value = Init_MENU_63X[Item];
            for (Item = 0 ; Item <= MENU_63Y_ITEM_MAX ; Item++)     MENU_63Y_List[Item].Value = Init_MENU_63Y[Item];
            for (Item = 0 ; Item <= MENU_64X_ITEM_MAX ; Item++)     MENU_64X_List[Item].Value = Init_MENU_64X[Item];
            for (Item = 0 ; Item <= MENU_64Y_ITEM_MAX ; Item++)     MENU_64Y_List[Item].Value = Init_MENU_64Y[Item];
            for (Item = 0 ; Item <= MENU_65X_ITEM_MAX ; Item++)     MENU_65X_List[Item].Value = Init_MENU_65X[Item];
            for (Item = 0 ; Item <= MENU_65Y_ITEM_MAX ; Item++)     MENU_65Y_List[Item].Value = Init_MENU_65Y[Item];
            for (Item = 0 ; Item <= MENU_66X_ITEM_MAX ; Item++)     MENU_66X_List[Item].Value = Init_MENU_66X[Item];
            for (Item = 0 ; Item <= MENU_66Y_ITEM_MAX ; Item++)     MENU_66Y_List[Item].Value = Init_MENU_66Y[Item];
            for (Item = 0 ; Item <= MENU_67X_ITEM_MAX ; Item++)     MENU_67X_List[Item].Value = Init_MENU_67X[Item];
            for (Item = 0 ; Item <= MENU_67Y_ITEM_MAX ; Item++)     MENU_67Y_List[Item].Value = Init_MENU_67Y[Item];
            for (Item = 0 ; Item <= MENU_68X_ITEM_MAX ; Item++)     MENU_68X_List[Item].Value = Init_MENU_68X[Item];
            for (Item = 0 ; Item <= MENU_68Y_ITEM_MAX ; Item++)     MENU_68Y_List[Item].Value = Init_MENU_68Y[Item];   
            for (Item = 0 ; Item <= MENU_69X_ITEM_MAX ; Item++)     MENU_69X_List[Item].Value = Init_MENU_69X[Item];
            for (Item = 0 ; Item <= MENU_69Y_ITEM_MAX ; Item++)     MENU_69Y_List[Item].Value = Init_MENU_69Y[Item];
            for (Item = 0 ; Item <= MENU_7XX_ITEM_MAX ; Item++)     MENU_7XX_List[Item].Value = Init_MENU_7XX[Item];
            for (Item = 0 ; Item <= MENU_8XX_ITEM_MAX ; Item++)     MENU_8XX_List[Item].Value = Init_MENU_8XX[Item];
            for (Item = 0 ; Item <= MENU_9XX_ITEM_MAX ; Item++)     MENU_9XX_List[Item].Value = Init_MENU_9XX[Item];
            break;
        case    2 :     // MENU_10X (CONTROL)
            for (Item = 0 ; Item <= MENU_10X_ITEM_MAX ; Item++)     MENU_10X_List[Item].Value = Init_MENU_10X[Item];
            break;
        case    3 :     // MENU_15X (SENSOR)
            for (Item = 0 ; Item <= MENU_15X_ITEM_MAX ; Item++)     MENU_15X_List[Item].Value = Init_MENU_15X[Item];
            break;
        case    4 :     // MENU_20X (LIFT DATA)
            for (Item = 0 ; Item <= MENU_20X_ITEM_MAX ; Item++)     MENU_20X_List[Item].Value = Init_MENU_20X[Item];
            break;
        case    5 :     // MENU_25X (TRAV DATA)
            for (Item = 0 ; Item <= MENU_25X_ITEM_MAX ; Item++)     MENU_25X_List[Item].Value = Init_MENU_25X[Item];
            break;
        case    6 :     // MENU_30X (FORK DATA)
            for (Item = 0 ; Item <= MENU_30X_ITEM_MAX ; Item++)     MENU_30X_List[Item].Value = Init_MENU_30X[Item];
            break;
		case    7 :     // MENU_35X (COMMAND SET)
            for (Item = 0 ; Item <= MENU_35X_ITEM_MAX ; Item++)     MENU_35X_List[Item].Value = Init_MENU_35X[Item];
            break;
        case    8 :     // MENU_4XX (LEV DATA)
            for (Item = 0 ; Item <= MENU_4XX_ITEM_MAX ; Item++)     MENU_4XX_List[Item].Value = Init_MENU_4XX[Item];
            break;
        case    9 :     // MENU_5XX (BAY DATA)
            for (Item = 0 ; Item <= MENU_5XX_ITEM_MAX ; Item++)     MENU_5XX_List[Item].Value = Init_MENU_5XX[Item];
            break;
        case    10 :     // MENU_6XX (STN DATA)
            for (Item = 0 ; Item <= MENU_60X_ITEM_MAX ; Item++)     MENU_60X_List[Item].Value = Init_MENU_60X[Item];
            for (Item = 0 ; Item <= MENU_61X_ITEM_MAX ; Item++)     MENU_61X_List[Item].Value = Init_MENU_61X[Item];
            for (Item = 0 ; Item <= MENU_61Y_ITEM_MAX ; Item++)     MENU_61Y_List[Item].Value = Init_MENU_61Y[Item];
            for (Item = 0 ; Item <= MENU_62X_ITEM_MAX ; Item++)     MENU_62X_List[Item].Value = Init_MENU_62X[Item];
            for (Item = 0 ; Item <= MENU_62Y_ITEM_MAX ; Item++)     MENU_62Y_List[Item].Value = Init_MENU_62Y[Item];
            for (Item = 0 ; Item <= MENU_63X_ITEM_MAX ; Item++)     MENU_63X_List[Item].Value = Init_MENU_63X[Item];
            for (Item = 0 ; Item <= MENU_63Y_ITEM_MAX ; Item++)     MENU_63Y_List[Item].Value = Init_MENU_63Y[Item];
            for (Item = 0 ; Item <= MENU_64X_ITEM_MAX ; Item++)     MENU_64X_List[Item].Value = Init_MENU_64X[Item];
            for (Item = 0 ; Item <= MENU_64Y_ITEM_MAX ; Item++)     MENU_64Y_List[Item].Value = Init_MENU_64Y[Item];
            for (Item = 0 ; Item <= MENU_65X_ITEM_MAX ; Item++)     MENU_65X_List[Item].Value = Init_MENU_65X[Item];
            for (Item = 0 ; Item <= MENU_65Y_ITEM_MAX ; Item++)     MENU_65Y_List[Item].Value = Init_MENU_65Y[Item];
            for (Item = 0 ; Item <= MENU_66X_ITEM_MAX ; Item++)     MENU_66X_List[Item].Value = Init_MENU_66X[Item];
            for (Item = 0 ; Item <= MENU_66Y_ITEM_MAX ; Item++)     MENU_66Y_List[Item].Value = Init_MENU_66Y[Item];
            for (Item = 0 ; Item <= MENU_67X_ITEM_MAX ; Item++)     MENU_67X_List[Item].Value = Init_MENU_67X[Item];
            for (Item = 0 ; Item <= MENU_67Y_ITEM_MAX ; Item++)     MENU_67Y_List[Item].Value = Init_MENU_67Y[Item];
            for (Item = 0 ; Item <= MENU_68X_ITEM_MAX ; Item++)     MENU_68X_List[Item].Value = Init_MENU_68X[Item];
            for (Item = 0 ; Item <= MENU_68Y_ITEM_MAX ; Item++)     MENU_68Y_List[Item].Value = Init_MENU_68Y[Item];   
            for (Item = 0 ; Item <= MENU_69X_ITEM_MAX ; Item++)     MENU_69X_List[Item].Value = Init_MENU_69X[Item];
            for (Item = 0 ; Item <= MENU_69Y_ITEM_MAX ; Item++)     MENU_69Y_List[Item].Value = Init_MENU_69Y[Item];
            break;
        case    11 :    // MENU_7XX (INH RACK DATA)
            for (Item = 0 ; Item <= MENU_7XX_ITEM_MAX ; Item++)     MENU_7XX_List[Item].Value = Init_MENU_7XX[Item];
            break;
        case    12 :    // MENU_8XX (S RACK DATA)
            for (Item = 0 ; Item <= MENU_8XX_ITEM_MAX ; Item++)     MENU_8XX_List[Item].Value = Init_MENU_8XX[Item];
            break;
		case    13 :    // MENU_9XX (FACTORY)
            for (Item = 0 ; Item <= MENU_9XX_ITEM_MAX ; Item++)     MENU_9XX_List[Item].Value = Init_MENU_9XX[Item];
            break;

    }
}


void LCD_SaveRomTable (void)
{
    uint16_t Item;
    
    for (Item = 0 ; Item <= MENU_10X_ITEM_MAX ; Item++)     Init_MENU_10X[Item] = MENU_10X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_15X_ITEM_MAX ; Item++)     Init_MENU_15X[Item] = MENU_15X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_20X_ITEM_MAX ; Item++)     Init_MENU_20X[Item] = MENU_20X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_25X_ITEM_MAX ; Item++)     Init_MENU_25X[Item] = MENU_25X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_30X_ITEM_MAX ; Item++)     Init_MENU_30X[Item] = MENU_30X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_35X_ITEM_MAX ; Item++)     Init_MENU_35X[Item] = MENU_35X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_4XX_ITEM_MAX ; Item++)     Init_MENU_4XX[Item] = MENU_4XX_List[Item].Value;
    for (Item = 0 ; Item <= MENU_5XX_ITEM_MAX ; Item++)     Init_MENU_5XX[Item] = MENU_5XX_List[Item].Value;
    for (Item = 0 ; Item <= MENU_60X_ITEM_MAX ; Item++)     Init_MENU_60X[Item] = MENU_60X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_61X_ITEM_MAX ; Item++)     Init_MENU_61X[Item] = MENU_61X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_61Y_ITEM_MAX ; Item++)     Init_MENU_61Y[Item] = MENU_61Y_List[Item].Value;
    for (Item = 0 ; Item <= MENU_62X_ITEM_MAX ; Item++)     Init_MENU_62X[Item] = MENU_62X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_62Y_ITEM_MAX ; Item++)     Init_MENU_62Y[Item] = MENU_62Y_List[Item].Value;
    for (Item = 0 ; Item <= MENU_63X_ITEM_MAX ; Item++)     Init_MENU_63X[Item] = MENU_63X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_63Y_ITEM_MAX ; Item++)     Init_MENU_63Y[Item] = MENU_63Y_List[Item].Value;
    for (Item = 0 ; Item <= MENU_64X_ITEM_MAX ; Item++)     Init_MENU_64X[Item] = MENU_64X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_64Y_ITEM_MAX ; Item++)     Init_MENU_64Y[Item] = MENU_64Y_List[Item].Value;
    for (Item = 0 ; Item <= MENU_65X_ITEM_MAX ; Item++)     Init_MENU_65X[Item] = MENU_65X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_65Y_ITEM_MAX ; Item++)     Init_MENU_65Y[Item] = MENU_65Y_List[Item].Value;
    for (Item = 0 ; Item <= MENU_66X_ITEM_MAX ; Item++)     Init_MENU_66X[Item] = MENU_66X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_66Y_ITEM_MAX ; Item++)     Init_MENU_66Y[Item] = MENU_66Y_List[Item].Value;
    for (Item = 0 ; Item <= MENU_67X_ITEM_MAX ; Item++)     Init_MENU_67X[Item] = MENU_67X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_67Y_ITEM_MAX ; Item++)     Init_MENU_67Y[Item] = MENU_67Y_List[Item].Value;
    for (Item = 0 ; Item <= MENU_68X_ITEM_MAX ; Item++)     Init_MENU_68X[Item] = MENU_68X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_68Y_ITEM_MAX ; Item++)     Init_MENU_68Y[Item] = MENU_68Y_List[Item].Value;
    for (Item = 0 ; Item <= MENU_69X_ITEM_MAX ; Item++)     Init_MENU_69X[Item] = MENU_69X_List[Item].Value;
    for (Item = 0 ; Item <= MENU_69Y_ITEM_MAX ; Item++)     Init_MENU_69Y[Item] = MENU_69Y_List[Item].Value;
    for (Item = 0 ; Item <= MENU_7XX_ITEM_MAX ; Item++)     Init_MENU_7XX[Item] = MENU_7XX_List[Item].Value;
    for (Item = 0 ; Item <= MENU_8XX_ITEM_MAX ; Item++)     Init_MENU_8XX[Item] = MENU_8XX_List[Item].Value;
    for (Item = 0 ; Item <= MENU_9XX_ITEM_MAX ; Item++)     Init_MENU_9XX[Item] = MENU_9XX_List[Item].Value;
}


void LCD_LoadAllSprom (void)
{
    uint16_t Item;
    
    for (Item = 0 ; Item <= MENU_10X_ITEM_MAX ; Item++) MENU_10X_List[Item].Value = LCD_ReadSprom(MENU_10X, Item);
    for (Item = 0 ; Item <= MENU_15X_ITEM_MAX ; Item++) MENU_15X_List[Item].Value = LCD_ReadSprom(MENU_15X, Item);
    for (Item = 0 ; Item <= MENU_20X_ITEM_MAX ; Item++) MENU_20X_List[Item].Value = LCD_ReadSprom(MENU_20X, Item);
    for (Item = 0 ; Item <= MENU_25X_ITEM_MAX ; Item++) MENU_25X_List[Item].Value = LCD_ReadSprom(MENU_25X, Item);
    for (Item = 0 ; Item <= MENU_30X_ITEM_MAX ; Item++) MENU_30X_List[Item].Value = LCD_ReadSprom(MENU_30X, Item);
    for (Item = 0 ; Item <= MENU_35X_ITEM_MAX ; Item++) MENU_35X_List[Item].Value = LCD_ReadSprom(MENU_35X, Item);
    for (Item = 0 ; Item <= MENU_4XX_ITEM_MAX ; Item++) MENU_4XX_List[Item].Value = LCD_ReadSprom(MENU_4XX, Item);
    for (Item = 0 ; Item <= MENU_5XX_ITEM_MAX ; Item++) MENU_5XX_List[Item].Value = LCD_ReadSprom(MENU_5XX, Item);
    for (Item = 0 ; Item <= MENU_60X_ITEM_MAX ; Item++) MENU_60X_List[Item].Value = LCD_ReadSprom(MENU_60X, Item);
    for (Item = 0 ; Item <= MENU_61X_ITEM_MAX ; Item++) MENU_61X_List[Item].Value = LCD_ReadSprom(MENU_61X, Item);
    for (Item = 0 ; Item <= MENU_61Y_ITEM_MAX ; Item++) MENU_61Y_List[Item].Value = LCD_ReadSprom(MENU_61Y, Item);
    for (Item = 0 ; Item <= MENU_62X_ITEM_MAX ; Item++) MENU_62X_List[Item].Value = LCD_ReadSprom(MENU_62X, Item);
    for (Item = 0 ; Item <= MENU_62Y_ITEM_MAX ; Item++) MENU_62Y_List[Item].Value = LCD_ReadSprom(MENU_62Y, Item);
    for (Item = 0 ; Item <= MENU_63X_ITEM_MAX ; Item++) MENU_63X_List[Item].Value = LCD_ReadSprom(MENU_63X, Item);
    for (Item = 0 ; Item <= MENU_63Y_ITEM_MAX ; Item++) MENU_63Y_List[Item].Value = LCD_ReadSprom(MENU_63Y, Item);
    for (Item = 0 ; Item <= MENU_64X_ITEM_MAX ; Item++) MENU_64X_List[Item].Value = LCD_ReadSprom(MENU_64X, Item);
    for (Item = 0 ; Item <= MENU_64Y_ITEM_MAX ; Item++) MENU_64Y_List[Item].Value = LCD_ReadSprom(MENU_64Y, Item);
    for (Item = 0 ; Item <= MENU_65X_ITEM_MAX ; Item++) MENU_65X_List[Item].Value = LCD_ReadSprom(MENU_65X, Item);
    for (Item = 0 ; Item <= MENU_65Y_ITEM_MAX ; Item++) MENU_65Y_List[Item].Value = LCD_ReadSprom(MENU_65Y, Item);
    for (Item = 0 ; Item <= MENU_66X_ITEM_MAX ; Item++) MENU_66X_List[Item].Value = LCD_ReadSprom(MENU_66X, Item);
    for (Item = 0 ; Item <= MENU_66Y_ITEM_MAX ; Item++) MENU_66Y_List[Item].Value = LCD_ReadSprom(MENU_66Y, Item);
    for (Item = 0 ; Item <= MENU_67X_ITEM_MAX ; Item++) MENU_67X_List[Item].Value = LCD_ReadSprom(MENU_67X, Item);
    for (Item = 0 ; Item <= MENU_67Y_ITEM_MAX ; Item++) MENU_67Y_List[Item].Value = LCD_ReadSprom(MENU_67Y, Item);
    for (Item = 0 ; Item <= MENU_68X_ITEM_MAX ; Item++) MENU_68X_List[Item].Value = LCD_ReadSprom(MENU_68X, Item);
    for (Item = 0 ; Item <= MENU_68Y_ITEM_MAX ; Item++) MENU_68Y_List[Item].Value = LCD_ReadSprom(MENU_68Y, Item);
    for (Item = 0 ; Item <= MENU_69X_ITEM_MAX ; Item++) MENU_69X_List[Item].Value = LCD_ReadSprom(MENU_69X, Item);
    for (Item = 0 ; Item <= MENU_69Y_ITEM_MAX ; Item++) MENU_69Y_List[Item].Value = LCD_ReadSprom(MENU_69Y, Item);
    for (Item = 0 ; Item <= MENU_7XX_ITEM_MAX ; Item++) MENU_7XX_List[Item].Value = LCD_ReadSprom(MENU_7XX, Item);
    for (Item = 0 ; Item <= MENU_8XX_ITEM_MAX ; Item++) MENU_8XX_List[Item].Value = LCD_ReadSprom(MENU_8XX, Item);
    for (Item = 0 ; Item <= MENU_9XX_ITEM_MAX ; Item++) MENU_9XX_List[Item].Value = LCD_ReadSprom(MENU_9XX, Item);
}


void LCD_SaveAllSprom (uint32_t CurVal)
{
    uint16_t Item;
    
    switch (CurVal)
    {
        case    1 :       // Save Sprom All
            for (Item = 0 ; Item <= MENU_10X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_10X, Item, MENU_10X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_15X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_15X, Item, MENU_15X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_20X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_20X, Item, MENU_20X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_25X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_25X, Item, MENU_25X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_30X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_30X, Item, MENU_30X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_35X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_35X, Item, MENU_35X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_4XX_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_4XX, Item, MENU_4XX_List[Item].Value);
            for (Item = 0 ; Item <= MENU_5XX_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_5XX, Item, MENU_5XX_List[Item].Value);  
            for (Item = 0 ; Item <= MENU_60X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_60X, Item, MENU_60X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_61X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_61X, Item, MENU_61X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_61Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_61Y, Item, MENU_61Y_List[Item].Value);
            for (Item = 0 ; Item <= MENU_62X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_62X, Item, MENU_62X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_62Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_62Y, Item, MENU_62Y_List[Item].Value);
            for (Item = 0 ; Item <= MENU_63X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_63X, Item, MENU_63X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_63Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_63Y, Item, MENU_63Y_List[Item].Value);
            for (Item = 0 ; Item <= MENU_64X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_64X, Item, MENU_64X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_64Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_64Y, Item, MENU_64Y_List[Item].Value);
            for (Item = 0 ; Item <= MENU_65X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_65X, Item, MENU_65X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_65Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_65Y, Item, MENU_65Y_List[Item].Value);
            for (Item = 0 ; Item <= MENU_66X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_66X, Item, MENU_66X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_66Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_66Y, Item, MENU_66Y_List[Item].Value);
            for (Item = 0 ; Item <= MENU_67X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_67X, Item, MENU_67X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_67Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_67Y, Item, MENU_67Y_List[Item].Value);
            for (Item = 0 ; Item <= MENU_68X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_68X, Item, MENU_68X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_68Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_68Y, Item, MENU_68Y_List[Item].Value);    
            for (Item = 0 ; Item <= MENU_69X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_69X, Item, MENU_69X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_69Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_69Y, Item, MENU_69Y_List[Item].Value);    
            for (Item = 0 ; Item <= MENU_7XX_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_7XX, Item, MENU_7XX_List[Item].Value);
            for (Item = 0 ; Item <= MENU_8XX_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_8XX, Item, MENU_8XX_List[Item].Value);
            for (Item = 0 ; Item <= MENU_9XX_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_9XX, Item, MENU_9XX_List[Item].Value);
            break;
        case    2 :     // MENU_10X (CONTROL)
            for (Item = 0 ; Item <= MENU_10X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_10X, Item, MENU_10X_List[Item].Value);
            break;
        case    3 :     // MENU_15X (SENSOR)
            for (Item = 0 ; Item <= MENU_15X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_15X, Item, MENU_15X_List[Item].Value);
            break;
        case    4 :     // MENU_20X (LIFT DATA)
            for (Item = 0 ; Item <= MENU_20X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_20X, Item, MENU_20X_List[Item].Value);
            break;
        case    5 :     // MENU_25X (TRAV DATA)
            for (Item = 0 ; Item <= MENU_25X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_25X, Item, MENU_25X_List[Item].Value);
            break;
        case    6 :     // MENU_30X (FORK DATA)
            for (Item = 0 ; Item <= MENU_30X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_30X, Item, MENU_30X_List[Item].Value);
            break;
        case    7 :     // MENU_35X (COMMAND SET)
            for (Item = 0 ; Item <= MENU_35X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_35X, Item, MENU_35X_List[Item].Value);
            break;
        case    8 :     // MENU_4XX (LEV DATA)
            for (Item = 0 ; Item <= MENU_4XX_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_4XX, Item, MENU_4XX_List[Item].Value);
            break;
        case    9 :     // MENU_5XX (BAY DATA)
            for (Item = 0 ; Item <= MENU_5XX_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_5XX, Item, MENU_5XX_List[Item].Value);
            break;
        case    10 :     // MENU_6XX (STN DATA)
            for (Item = 0 ; Item <= MENU_60X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_60X, Item, MENU_60X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_61X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_61X, Item, MENU_61X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_61Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_61Y, Item, MENU_61Y_List[Item].Value);
            for (Item = 0 ; Item <= MENU_62X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_62X, Item, MENU_62X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_62Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_62Y, Item, MENU_62Y_List[Item].Value);
            for (Item = 0 ; Item <= MENU_63X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_63X, Item, MENU_63X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_63Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_63Y, Item, MENU_63Y_List[Item].Value);
            for (Item = 0 ; Item <= MENU_64X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_64X, Item, MENU_64X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_64Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_64Y, Item, MENU_64Y_List[Item].Value);
            for (Item = 0 ; Item <= MENU_65X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_65X, Item, MENU_65X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_65Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_65Y, Item, MENU_65Y_List[Item].Value);
            for (Item = 0 ; Item <= MENU_66X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_66X, Item, MENU_66X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_66Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_66Y, Item, MENU_66Y_List[Item].Value);
            for (Item = 0 ; Item <= MENU_67X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_67X, Item, MENU_67X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_67Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_67Y, Item, MENU_67Y_List[Item].Value);
            for (Item = 0 ; Item <= MENU_68X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_68X, Item, MENU_68X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_68Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_68Y, Item, MENU_68Y_List[Item].Value);    
            for (Item = 0 ; Item <= MENU_69X_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_69X, Item, MENU_69X_List[Item].Value);
            for (Item = 0 ; Item <= MENU_69Y_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_69Y, Item, MENU_69Y_List[Item].Value);    
            break;
        case    11 :    // MENU_7XX (INH RACK DATA)
            for (Item = 0 ; Item <= MENU_7XX_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_7XX, Item, MENU_7XX_List[Item].Value);
            break;
        case    12 :    // MENU_8XX (S RACK DATA)
            for (Item = 0 ; Item <= MENU_8XX_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_8XX, Item, MENU_8XX_List[Item].Value);
            break;
        case    13 :    // MENU_9XX (FACTORY)
            for (Item = 0 ; Item <= MENU_9XX_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_9XX, Item, MENU_9XX_List[Item].Value);
            break;			
        }
}


void	LCD_Create(void)
{
	//int16	a;
	
	LCD_SaveRomTable();	
	
	Current.Menu = MENU_LOGO;
	Current.Item = 0;
	CursorX = 2;
	CursorY = 0;
	
	ITEM_Update();
	LCD_Update = 1;						//	0 : No Update, 1 : Update
	
	//LCD_FaultResetUpdate = 0;
	Previous.Menu = Current.Menu;
	Previous.Item = Current.Item;
	Previous.Status = Current.Status;
    
    
    LCD_LoadAllSprom(); // TEST

	
	//	Sprom -> Error Load
//	for ( a = 0; a <= ERROR_ITEM_MAX; a++ )	
//		ErrorList[a].Value = LCD_ErrorReadSprom( a );
        
    for (uint32_t i = 10 ; i > 0; i--)   // 1~10
    {
        for (uint32_t j = 0 ; j < 30 ; j++)
        {
            FaultState[i][j] = LCD_ErrorReadSprom((i-1)*30 + j);
        }
    }
/*	
	a = LCD_VersionReadSprom();							
	
	//	Sprom Version Check
	if ( a == ROM_VERSION )									
	{
		LCD_LoadAllSprom();										
		GotoXY(0,1);	WriteChar('O');
	}
	else
	{
		FAULT_Raise( SW_VER_ERROR );			
		GotoXY(0,1);	WriteChar('X');
	}
	
	InterfaceList[I_SPROM].Value = a;	//	SPROM_Version		
    */
}

void LCD_MenuInit (void)
{
   	Current.Menu = MENU_LOGO;
	Current.Item = 0;
	
	ITEM_Update();
	LCD_Update = 1;
	
	//LCD_FaultResetUpdate = 0;
	Previous.Menu = Current.Menu;
	Previous.Item = Current.Item;
	Previous.Status = Current.Status;
}

void ERROR_Get (void)
{
    uint32_t i, j;
    
    for (i = 10 ; i > 0; i--)   // 1~10
    {
        for (j = 0 ; j < 30 ; j++)
        {
            FaultState[i][j] = FaultState[i-1][j];
            LCD_ErrorSaveSprom((i-1)*30 + j, FaultState[i][j]);
        }
    }

    for (j = 0 ; j < 30 ; j++)
    {
        FaultState[0][j] = 0;
    }

    
    
}

void UpdateHHT (void)
{
    static uint32_t    HHT_NDTR = 0;
    static uint32_t    flg_HHT_Conn = 0;
    static uint32_t    cnt_HHT_Conn = 0;

    
    if (flg_HHT_Conn)   LCD_KeyMenu(KeyScan());

    // HHT 연결상태 확인
    if (DMA1_Stream1->NDTR != HHT_NDTR)
    {
        if (!flg_HHT_Conn && (RX_HHT_KEY == KEY_NONE))
        {
            LCD_MenuInit();
            flg_HHT_Conn = 1;
        }
        cnt_HHT_Conn = 20;  // 1초
    }
    else
    {
        if (cnt_HHT_Conn-- == 0)
        {
            flg_HHT_Conn = 0;
            cnt_HHT_Conn = 0;
        }
    }
    HHT_NDTR = DMA1_Stream1->NDTR;
}
