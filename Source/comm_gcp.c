				 
#include	"base.h"


uint8_t	GcpTxBuf[GCPTXBUF_SIZE];
uint8_t GcpRxBuf[GCPRXBUF_SIZE];

// Modbus Receive Packet --------------------------
uint8_t GcpRxBuf2[GCPRXBUF_SIZE];
uint8_t GcpTxBuf2[GCPRXBUF_SIZE];

// Touch Screen Packet
uint8_t TsTxBuf[GCPRXBUF_SIZE];
uint8_t TsRxBuf[GCPRXBUF_SIZE];

uint8_t flgOldFunc;

ParaChange_TypeDef paraTypeArray[5][100];

uint16_t mbReadStartAddr;
uint16_t mbWriteStartAddr;
uint16_t mbReadWordCount;
uint16_t mbWriteWordCount;

int32_t SetModbusParaStep;

uint16_t LiftCnt;
uint16_t Trav1Cnt;
uint16_t Trav2Cnt;
uint16_t Fork1Cnt;
uint16_t Fork2Cnt;

int32_t	pOldPosiOffset[2] = {-1,-1};				// Position Offset Old Value Save

int32_t	pOldPosiGain[2] = {-1,-1};					// Position Gain Old Value Save


bool flgChangeOffset[2];
bool oldChangeOffset[2];

//--------------------------------------------------

// Control Receive Packet --------------------------
uint8_t ContRxBuf[GCPRXBUF_SIZE];
uint8_t ContTxBuf[GCPRXBUF_SIZE];
uint32_t 	flgContRx;
uint32_t  cntContRx;
uint32_t  curContRx;

static const unsigned short crc16tab[256]= {
	0x0000,0x1021,0x2042,0x3063,0x4084,0x50a5,0x60c6,0x70e7,
	0x8108,0x9129,0xa14a,0xb16b,0xc18c,0xd1ad,0xe1ce,0xf1ef,
	0x1231,0x0210,0x3273,0x2252,0x52b5,0x4294,0x72f7,0x62d6,
	0x9339,0x8318,0xb37b,0xa35a,0xd3bd,0xc39c,0xf3ff,0xe3de,
	0x2462,0x3443,0x0420,0x1401,0x64e6,0x74c7,0x44a4,0x5485,
	0xa56a,0xb54b,0x8528,0x9509,0xe5ee,0xf5cf,0xc5ac,0xd58d,
	0x3653,0x2672,0x1611,0x0630,0x76d7,0x66f6,0x5695,0x46b4,
	0xb75b,0xa77a,0x9719,0x8738,0xf7df,0xe7fe,0xd79d,0xc7bc,
	0x48c4,0x58e5,0x6886,0x78a7,0x0840,0x1861,0x2802,0x3823,
	0xc9cc,0xd9ed,0xe98e,0xf9af,0x8948,0x9969,0xa90a,0xb92b,
	0x5af5,0x4ad4,0x7ab7,0x6a96,0x1a71,0x0a50,0x3a33,0x2a12,
	0xdbfd,0xcbdc,0xfbbf,0xeb9e,0x9b79,0x8b58,0xbb3b,0xab1a,
	0x6ca6,0x7c87,0x4ce4,0x5cc5,0x2c22,0x3c03,0x0c60,0x1c41,
	0xedae,0xfd8f,0xcdec,0xddcd,0xad2a,0xbd0b,0x8d68,0x9d49,
	0x7e97,0x6eb6,0x5ed5,0x4ef4,0x3e13,0x2e32,0x1e51,0x0e70,
	0xff9f,0xefbe,0xdfdd,0xcffc,0xbf1b,0xaf3a,0x9f59,0x8f78,
	0x9188,0x81a9,0xb1ca,0xa1eb,0xd10c,0xc12d,0xf14e,0xe16f,
	0x1080,0x00a1,0x30c2,0x20e3,0x5004,0x4025,0x7046,0x6067,
	0x83b9,0x9398,0xa3fb,0xb3da,0xc33d,0xd31c,0xe37f,0xf35e,
	0x02b1,0x1290,0x22f3,0x32d2,0x4235,0x5214,0x6277,0x7256,
	0xb5ea,0xa5cb,0x95a8,0x8589,0xf56e,0xe54f,0xd52c,0xc50d,
	0x34e2,0x24c3,0x14a0,0x0481,0x7466,0x6447,0x5424,0x4405,
	0xa7db,0xb7fa,0x8799,0x97b8,0xe75f,0xf77e,0xc71d,0xd73c,
	0x26d3,0x36f2,0x0691,0x16b0,0x6657,0x7676,0x4615,0x5634,
	0xd94c,0xc96d,0xf90e,0xe92f,0x99c8,0x89e9,0xb98a,0xa9ab,
	0x5844,0x4865,0x7806,0x6827,0x18c0,0x08e1,0x3882,0x28a3,
	0xcb7d,0xdb5c,0xeb3f,0xfb1e,0x8bf9,0x9bd8,0xabbb,0xbb9a,
	0x4a75,0x5a54,0x6a37,0x7a16,0x0af1,0x1ad0,0x2ab3,0x3a92,
	0xfd2e,0xed0f,0xdd6c,0xcd4d,0xbdaa,0xad8b,0x9de8,0x8dc9,
	0x7c26,0x6c07,0x5c64,0x4c45,0x3ca2,0x2c83,0x1ce0,0x0cc1,
	0xef1f,0xff3e,0xcf5d,0xdf7c,0xaf9b,0xbfba,0x8fd9,0x9ff8,
	0x6e17,0x7e36,0x4e55,0x5e74,0x2e93,0x3eb2,0x0ed1,0x1ef0
};


uint8_t SendSeqNo[3];
uint32_t SeqNo, SeqNo_Old;

uint32_t GcpRspCode;
uint32_t NitH, NitT, NitO;

uint32_t flgGcpRx;
uint32_t cntGcpRx;
uint32_t cntGcpTx;
uint32_t SCCmd;

uint32_t flgInvWrite = 0;

RxHostStat1			RHS1;
RxHostStat2			RHS2;
RxDCmd              RDC;
uint16_t Comm_State = 0x1;
uint8_t ASC2HEX(uint8_t ASC)
{
	if((ASC >= '0') && (ASC <= '9'))        return (ASC - '0');
	else if((ASC >= 'A') && (ASC <= 'F'))   return (ASC - 'A' + 0x0a);
	else if((ASC >= 'a') && (ASC <= 'f'))   return (ASC - 'a' + 0x0a);
	else return ASC_HEX_ERR;
}


uint8_t HEX2ASC(uint8_t HEX)
{
	HEX = HEX & 0x0F;
	if(HEX <= 9)    return ('0' + HEX);
	else            return ('A' + HEX - 0x0A);
}


void Dec_Calculation(int32_t DEC)
{
	NitH = (int32_t) ((DEC / 100) % 10);	// 100자리
	NitT = (int32_t) ((DEC / 10) % 10);	    // 10자리	
	NitO = (int32_t) (DEC % 10);			// 1자리
}
void CmdDirChg()    //RHS200218
{
    uint16_t i;        

    if(*pChk_AT_FK_DIR)//RHS190318
    {
        //SD        3 // 4 => 1 // 2
        if((*pflg_FkType == SD_SINGLE) || (*pflg_FkType == SD_TWIN))
        {
            for (i = 0 ; i < 4 ; i++)
            {
                if(RxInstruction[i].ROW == 3)               RxInstruction[i].ROW = 1;
                else if(RxInstruction[i].ROW == 4)          RxInstruction[i].ROW = 2;
            }
        }
        //DD        1,3 // 4,6=> 1,2 // 3,4
        else if((*pflg_FkType == DD_SINGLE) || (*pflg_FkType == DD_TWIN))
        {
            for (i = 0 ; i < 4 ; i++)
            {
                if(RxInstruction[i].ROW == 1)               RxInstruction[i].ROW = 1;
                else if(RxInstruction[i].ROW == 3)          RxInstruction[i].ROW = 2;
                else if(RxInstruction[i].ROW == 4)          RxInstruction[i].ROW = 3;
                else if(RxInstruction[i].ROW == 6)          RxInstruction[i].ROW = 4;
            }            
        }
        //3POS
        else
        {        
            
        }
    }      
}

void GcpBuf_Init(void)
{
	uint32_t i;
	
    for(i = 0 ; i < GCPRXBUF_SIZE ; i++)
        GcpRxBuf[i] = 0;
    
    for(i = 0 ; i < GCPTXBUF_SIZE ; i++)
        GcpTxBuf[i] = 0;
}


void	Gcp_Create(void)
{
	TsData.STAT1.all = 0;
	
	TsData.ROW = 0;
	TsData.BAY = 0;
	TsData.LEV = 0;

	TsData.TsCmd.all = 0;
	TsData.SCCmd.all = 0;
    SCCmd = 0;

	TsData.STAT2.all = 0;
	
	TsData.STAT3.bit.SCErr = 0;
	TsData.STAT3.bit.SCSauto = 0;
	TsData.STAT3.bit.SCOnLine = 0;
	TsData.STAT3.bit.SCManu = 0;

	RHS1.RxHostStatus1 = 0;
	RHS2.RxHostStatus2 = 1;
	
	GcpBuf_Init();
}


void CmdB1Execute(void)
{
    RxInstruction[0].FKNUM = 1;
    RxInstruction[0].STN = 0;
    RxInstruction[0].ROW = 0;
    RxInstruction[0].BAY = (ASC2HEX(GcpRxBuf[11]) * 100) 
                         + (ASC2HEX(GcpRxBuf[12]) * 10)
                         + (ASC2HEX(GcpRxBuf[13]));
    RxInstruction[0].LEV = (ASC2HEX(GcpRxBuf[14]) * 10)
                         + (ASC2HEX(GcpRxBuf[15]));
    RxInstruction[0].LOAD = 0;
	
	if((RxInstruction[0].BAY == 0) || (RxInstruction[0].LEV == 0))
	{
		FaultRaise (66, 10);		//FLT66-10
	}
	
    flg_RXCom = 1;
}


void CmdB2Execute(void)	//입고
{
    uint32_t i = 0;
    
	if(*pflg_FkType & 0x1)		//트윈
	{
		if((((ASC2HEX(GcpRxBuf[7]) * 10) + (ASC2HEX(GcpRxBuf[8]))) !=0) && (((ASC2HEX(GcpRxBuf[18]) * 10) + (ASC2HEX(GcpRxBuf[19]))) ==0))
		{
											 
										  
			RxInstruction[0].FKNUM = ASC2HEX(GcpRxBuf[6]);
			RxInstruction[0].STN = (ASC2HEX(GcpRxBuf[7]) * 10)
								 + (ASC2HEX(GcpRxBuf[8]));
			RxInstruction[0].ROW = 0;
			RxInstruction[0].BAY = 0;
			RxInstruction[0].LEV = 0;
			RxInstruction[0].LOAD = 1;
			
			RxInstruction[1].FKNUM = ASC2HEX(GcpRxBuf[6]);
			RxInstruction[1].STN = 0;
										  
			RxInstruction[1].ROW = (ASC2HEX(GcpRxBuf[9]) * 10)
								 + (ASC2HEX(GcpRxBuf[10]));
			RxInstruction[1].BAY = (ASC2HEX(GcpRxBuf[11]) * 100) 
								 + (ASC2HEX(GcpRxBuf[12]) * 10)
								 + (ASC2HEX(GcpRxBuf[13]));
			RxInstruction[1].LEV = (ASC2HEX(GcpRxBuf[14]) * 10)
								 + (ASC2HEX(GcpRxBuf[15]));
			RxInstruction[1].LOAD = 2;
			
			for(uint16_t j = 2; j<4;j++)
			{
				RxInstruction[j].FKNUM = 0;
				RxInstruction[j].STN = 0;
				RxInstruction[j].ROW = 0;
				RxInstruction[j].BAY = 0;
				RxInstruction[j].LEV = 0;
				RxInstruction[j].LOAD = 0;	
			}
			if((RxInstruction[0].STN == 0) || (RxInstruction[1].ROW == 0) || (RxInstruction[1].BAY == 0) || (RxInstruction[1].LEV == 0))
			{
				FaultRaise (66, 11);		//FLT66-11		RHS221124
			}
		}
		else if((((ASC2HEX(GcpRxBuf[7]) * 10) + (ASC2HEX(GcpRxBuf[8]))) ==0) && (((ASC2HEX(GcpRxBuf[18]) * 10) + (ASC2HEX(GcpRxBuf[19]))) !=0))
		{
			i = 0;
			RxInstruction[0 + i].FKNUM = ASC2HEX(GcpRxBuf[17]);
			RxInstruction[0 + i].STN = (ASC2HEX(GcpRxBuf[18]) * 10)
									 + (ASC2HEX(GcpRxBuf[19]));
			RxInstruction[0 + i].ROW = 0;
			RxInstruction[0 + i].BAY = 0;
			RxInstruction[0 + i].LEV = 0;
			RxInstruction[0 + i].LOAD = 1;
			
			RxInstruction[1 + i].FKNUM = ASC2HEX(GcpRxBuf[17]);
			RxInstruction[1 + i].STN = 0;
			RxInstruction[1 + i].ROW = (ASC2HEX(GcpRxBuf[20]) * 10)
									 + (ASC2HEX(GcpRxBuf[21]));
			RxInstruction[1 + i].BAY = (ASC2HEX(GcpRxBuf[22]) * 100) 
									 + (ASC2HEX(GcpRxBuf[23]) * 10)
									 + (ASC2HEX(GcpRxBuf[24]));
			RxInstruction[1 + i].LEV = (ASC2HEX(GcpRxBuf[25]) * 10)
									 + (ASC2HEX(GcpRxBuf[26]));
								   						 
		 
			RxInstruction[1 + i].LOAD = 2;                       
			for(uint16_t j = 2; j<4;j++)
			{
								  

				RxInstruction[j].FKNUM = 0;
				RxInstruction[j].STN = 0;
				RxInstruction[j].ROW = 0;
				RxInstruction[j].BAY = 0;
				RxInstruction[j].LEV = 0;
				RxInstruction[j].LOAD = 0;	
			}
			if((RxInstruction[0].STN == 0) || (RxInstruction[1].ROW == 0) || (RxInstruction[1].BAY == 0) || (RxInstruction[1].LEV == 0))
			{
				FaultRaise (66, 12);		//FLT66-12
			}
		}
		else if((((ASC2HEX(GcpRxBuf[7]) * 10) + (ASC2HEX(GcpRxBuf[8]))) !=0) && (((ASC2HEX(GcpRxBuf[18]) * 10) + (ASC2HEX(GcpRxBuf[19]))) !=0))
		{

			RxInstruction[0].FKNUM = ASC2HEX(GcpRxBuf[6]);
			RxInstruction[0].STN = (ASC2HEX(GcpRxBuf[7]) * 10)
								 + (ASC2HEX(GcpRxBuf[8]));
			RxInstruction[0].ROW = 0;
			RxInstruction[0].BAY = 0;
			RxInstruction[0].LEV = 0;
			RxInstruction[0].LOAD = 1;
			i = 1;
											   
			RxInstruction[0 + i].FKNUM = ASC2HEX(GcpRxBuf[17]);
											 
											 
											 
			RxInstruction[0 + i].STN = (ASC2HEX(GcpRxBuf[18]) * 10)
									 + (ASC2HEX(GcpRxBuf[19]));
								   
								 
			RxInstruction[0 + i].ROW = 0;
			RxInstruction[0 + i].BAY = 0;
			RxInstruction[0 + i].LEV = 0;
			RxInstruction[0 + i].LOAD = 1;
			
			RxInstruction[2].FKNUM = ASC2HEX(GcpRxBuf[6]);
			RxInstruction[2].STN = 0;
			RxInstruction[2].ROW = (ASC2HEX(GcpRxBuf[9]) * 10)
								 + (ASC2HEX(GcpRxBuf[10]));
			RxInstruction[2].BAY = (ASC2HEX(GcpRxBuf[11]) * 100) 
								 + (ASC2HEX(GcpRxBuf[12]) * 10)
								 + (ASC2HEX(GcpRxBuf[13]));
			RxInstruction[2].LEV = (ASC2HEX(GcpRxBuf[14]) * 10)
								 + (ASC2HEX(GcpRxBuf[15]));
			RxInstruction[2].LOAD = 2;
			i = 2;
			RxInstruction[1 + i].FKNUM = ASC2HEX(GcpRxBuf[17]);
			RxInstruction[1 + i].STN = 0;
			RxInstruction[1 + i].ROW = (ASC2HEX(GcpRxBuf[20]) * 10)
									 + (ASC2HEX(GcpRxBuf[21]));
								   
								   
		
			RxInstruction[1 + i].BAY = (ASC2HEX(GcpRxBuf[22]) * 100) 
									 + (ASC2HEX(GcpRxBuf[23]) * 10)
									 + (ASC2HEX(GcpRxBuf[24]));
			RxInstruction[1 + i].LEV = (ASC2HEX(GcpRxBuf[25]) * 10)
									 + (ASC2HEX(GcpRxBuf[26]));
								   
			RxInstruction[1 + i].LOAD = 2;               
			
			if(((RxInstruction[0].STN == 0) || (RxInstruction[2].ROW == 0) || (RxInstruction[2].BAY == 0) || (RxInstruction[2].LEV == 0))
				|| ((RxInstruction[1].STN == 0) || (RxInstruction[3].ROW == 0) || (RxInstruction[3].BAY == 0) || (RxInstruction[3].LEV == 0)))
			{
				FaultRaise (66, 13);		//FLT66-13			RHS221124
			}
		}
	}
	else						//싱글
	{
	    RxInstruction[0].FKNUM = ASC2HEX(GcpRxBuf[6]);
        RxInstruction[0].STN = (ASC2HEX(GcpRxBuf[7]) * 10)
                             + (ASC2HEX(GcpRxBuf[8]));
        RxInstruction[0].ROW = 0;
        RxInstruction[0].BAY = 0;
        RxInstruction[0].LEV = 0;
        RxInstruction[0].LOAD = 1;
        
        RxInstruction[1].FKNUM = ASC2HEX(GcpRxBuf[6]);
        RxInstruction[1].STN = 0;
        RxInstruction[1].ROW = (ASC2HEX(GcpRxBuf[9]) * 10)
                             + (ASC2HEX(GcpRxBuf[10]));
        RxInstruction[1].BAY = (ASC2HEX(GcpRxBuf[11]) * 100) 
                             + (ASC2HEX(GcpRxBuf[12]) * 10)
                             + (ASC2HEX(GcpRxBuf[13]));
        RxInstruction[1].LEV = (ASC2HEX(GcpRxBuf[14]) * 10)
                             + (ASC2HEX(GcpRxBuf[15]));
        RxInstruction[1].LOAD = 2;
		for(uint16_t j = 2; j<4;j++)
		{
			RxInstruction[j].FKNUM = 0;
			RxInstruction[j].STN = 0;
			RxInstruction[j].ROW = 0;
			RxInstruction[j].BAY = 0;
			RxInstruction[j].LEV = 0;
			RxInstruction[j].LOAD = 0;	
		}
		
		if((RxInstruction[0].STN == 0) || (RxInstruction[1].ROW == 0) || (RxInstruction[1].BAY == 0) || (RxInstruction[1].LEV == 0))
		{
			FaultRaise (66, 14);		//FLT66-14			RHS221124
		}
    }
    
    flg_RXCom = 1;
}
                

void CmdB3Execute(void)	//출고
{
    uint32_t i = 0;

	if(*pflg_FkType & 0x1)		//트윈
	{
		if((((ASC2HEX(GcpRxBuf[7]) * 10) + (ASC2HEX(GcpRxBuf[8]))) !=0) && (((ASC2HEX(GcpRxBuf[18]) * 10) + (ASC2HEX(GcpRxBuf[19]))) ==0))
		{
			RxInstruction[1].FKNUM = ASC2HEX(GcpRxBuf[6]);
			RxInstruction[1].STN = (ASC2HEX(GcpRxBuf[7]) * 10)
								 + (ASC2HEX(GcpRxBuf[8]));
			RxInstruction[1].ROW = 0;
			RxInstruction[1].BAY = 0;
			RxInstruction[1].LEV = 0;
			RxInstruction[1].LOAD = 2;
			
			RxInstruction[0].FKNUM = ASC2HEX(GcpRxBuf[6]);
			RxInstruction[0].STN = 0;
			RxInstruction[0].ROW = (ASC2HEX(GcpRxBuf[9]) * 10)
								 + (ASC2HEX(GcpRxBuf[10]));
			RxInstruction[0].BAY = (ASC2HEX(GcpRxBuf[11]) * 100) 
								 + (ASC2HEX(GcpRxBuf[12]) * 10)
								 + (ASC2HEX(GcpRxBuf[13]));
			RxInstruction[0].LEV = (ASC2HEX(GcpRxBuf[14]) * 10)
								 + (ASC2HEX(GcpRxBuf[15]));
			RxInstruction[0].LOAD = 1;
			for(uint16_t j = 2; j<4;j++)
			{
				RxInstruction[j].FKNUM = 0;
				RxInstruction[j].STN = 0;
				RxInstruction[j].ROW = 0;
				RxInstruction[j].BAY = 0;
				RxInstruction[j].LEV = 0;
				RxInstruction[j].LOAD = 0;	
			}
			if((RxInstruction[1].STN == 0) || (RxInstruction[0].ROW == 0) || (RxInstruction[0].BAY == 0) || (RxInstruction[0].LEV == 0))
			{
				FaultRaise (66, 15);		//FLT66-15
			}
		}
		else if((((ASC2HEX(GcpRxBuf[7]) * 10) + (ASC2HEX(GcpRxBuf[8]))) ==0) && (((ASC2HEX(GcpRxBuf[18]) * 10) + (ASC2HEX(GcpRxBuf[19]))) !=0))
		{
			i = 0;
			RxInstruction[1 + i].FKNUM = ASC2HEX(GcpRxBuf[17]);
			RxInstruction[1 + i].STN = (ASC2HEX(GcpRxBuf[18]) * 10)
									 + (ASC2HEX(GcpRxBuf[19]));
			RxInstruction[1 + i].ROW = 0;
			RxInstruction[1 + i].BAY = 0;
			RxInstruction[1 + i].LEV = 0;
			RxInstruction[1 + i].LOAD = 2;
			
			RxInstruction[0 + i].FKNUM = ASC2HEX(GcpRxBuf[17]);
			RxInstruction[0 + i].STN = 0;
			RxInstruction[0 + i].ROW = (ASC2HEX(GcpRxBuf[20]) * 10)
									 + (ASC2HEX(GcpRxBuf[21]));
			RxInstruction[0 + i].BAY = (ASC2HEX(GcpRxBuf[22]) * 100) 
									 + (ASC2HEX(GcpRxBuf[23]) * 10)
									 + (ASC2HEX(GcpRxBuf[24]));
			RxInstruction[0 + i].LEV = (ASC2HEX(GcpRxBuf[25]) * 10)
									 + (ASC2HEX(GcpRxBuf[26]));
			RxInstruction[0 + i].LOAD = 1;                       
			for(uint16_t j = 2; j<4;j++)
			{
				RxInstruction[j].FKNUM = 0;
				RxInstruction[j].STN = 0;
				RxInstruction[j].ROW = 0;
				RxInstruction[j].BAY = 0;
				RxInstruction[j].LEV = 0;
				RxInstruction[j].LOAD = 0;	
			}
			if((RxInstruction[1].STN == 0) || (RxInstruction[0].ROW == 0) || (RxInstruction[0].BAY == 0) || (RxInstruction[0].LEV == 0))
			{
				FaultRaise (66, 16);		//FLT66-16
			}
		}
		else if((((ASC2HEX(GcpRxBuf[7]) * 10) + (ASC2HEX(GcpRxBuf[8]))) !=0) && (((ASC2HEX(GcpRxBuf[18]) * 10) + (ASC2HEX(GcpRxBuf[19]))) !=0))
		{
			RxInstruction[0].FKNUM = ASC2HEX(GcpRxBuf[6]);
			RxInstruction[0].STN = 0;
			RxInstruction[0].ROW = (ASC2HEX(GcpRxBuf[9]) * 10)
								 + (ASC2HEX(GcpRxBuf[10]));
			RxInstruction[0].BAY = (ASC2HEX(GcpRxBuf[11]) * 100) 
								 + (ASC2HEX(GcpRxBuf[12]) * 10)
								 + (ASC2HEX(GcpRxBuf[13]));
			RxInstruction[0].LEV = (ASC2HEX(GcpRxBuf[14]) * 10)
								 + (ASC2HEX(GcpRxBuf[15]));
			RxInstruction[0].LOAD = 1;			
			i = 1;
			RxInstruction[0 + i].FKNUM = ASC2HEX(GcpRxBuf[17]);
			RxInstruction[0 + i].STN = 0;
			RxInstruction[0 + i].ROW = (ASC2HEX(GcpRxBuf[20]) * 10)
									 + (ASC2HEX(GcpRxBuf[21]));
			RxInstruction[0 + i].BAY = (ASC2HEX(GcpRxBuf[22]) * 100) 
									 + (ASC2HEX(GcpRxBuf[23]) * 10)
									 + (ASC2HEX(GcpRxBuf[24]));
			RxInstruction[0 + i].LEV = (ASC2HEX(GcpRxBuf[25]) * 10)
									 + (ASC2HEX(GcpRxBuf[26]));
			RxInstruction[0 + i].LOAD = 1;                       
			
			RxInstruction[2].FKNUM = ASC2HEX(GcpRxBuf[6]);
			RxInstruction[2].STN = (ASC2HEX(GcpRxBuf[7]) * 10)
								 + (ASC2HEX(GcpRxBuf[8]));
			RxInstruction[2].ROW = 0;
			RxInstruction[2].BAY = 0;
			RxInstruction[2].LEV = 0;
			RxInstruction[2].LOAD = 2;
			i = 2;
			RxInstruction[1 + i].FKNUM = ASC2HEX(GcpRxBuf[17]);
			RxInstruction[1 + i].STN = (ASC2HEX(GcpRxBuf[18]) * 10)
									 + (ASC2HEX(GcpRxBuf[19]));
			RxInstruction[1 + i].ROW = 0;
			RxInstruction[1 + i].BAY = 0;
			RxInstruction[1 + i].LEV = 0;
			RxInstruction[1 + i].LOAD = 2;
			
			if(((RxInstruction[2].STN == 0) || (RxInstruction[0].ROW == 0) || (RxInstruction[0].BAY == 0) || (RxInstruction[0].LEV == 0))
				|| ((RxInstruction[3].STN == 0) || (RxInstruction[1].ROW == 0) || (RxInstruction[1].BAY == 0) || (RxInstruction[1].LEV == 0)))
			{
				FaultRaise (66, 17);		//FLT66-17
			}
		}		
	}
	else
	{
		RxInstruction[1].FKNUM = ASC2HEX(GcpRxBuf[6]);
        RxInstruction[1].STN = (ASC2HEX(GcpRxBuf[7]) * 10)
                             + (ASC2HEX(GcpRxBuf[8]));
        RxInstruction[1].ROW = 0;
        RxInstruction[1].BAY = 0;
        RxInstruction[1].LEV = 0;
        RxInstruction[1].LOAD = 2;
        
        RxInstruction[0].FKNUM = ASC2HEX(GcpRxBuf[6]);
        RxInstruction[0].STN = 0;
        RxInstruction[0].ROW = (ASC2HEX(GcpRxBuf[9]) * 10)
                             + (ASC2HEX(GcpRxBuf[10]));
        RxInstruction[0].BAY = (ASC2HEX(GcpRxBuf[11]) * 100) 
                             + (ASC2HEX(GcpRxBuf[12]) * 10)
                             + (ASC2HEX(GcpRxBuf[13]));
        RxInstruction[0].LEV = (ASC2HEX(GcpRxBuf[14]) * 10)
                             + (ASC2HEX(GcpRxBuf[15]));
        RxInstruction[0].LOAD = 1;
		for(uint16_t j = 2; j<4;j++)
		{
			RxInstruction[j].FKNUM = 0;
			RxInstruction[j].STN = 0;
			RxInstruction[j].ROW = 0;
			RxInstruction[j].BAY = 0;
			RxInstruction[j].LEV = 0;
			RxInstruction[j].LOAD = 0;	
		}
		if((RxInstruction[1].STN == 0) || (RxInstruction[0].ROW == 0) || (RxInstruction[0].BAY == 0) || (RxInstruction[0].LEV == 0))
		{
			FaultRaise (66, 18);		//FLT66-18
		}
	}
	
    flg_RXCom = 1;
}
                

void CmdB4Execute(void)
{
    uint32_t i = 0;
    
	if(*pflg_FkType & 0x1)//트윈포크 
	{
		if(((ASC2HEX(GcpRxBuf[9]) * 10) + (ASC2HEX(GcpRxBuf[10])) !=0) 		//포크1만 작업
			&& ((ASC2HEX(GcpRxBuf[31]) * 10) + (ASC2HEX(GcpRxBuf[32]))==0))
		{
			RxInstruction[0].FKNUM = ASC2HEX(GcpRxBuf[6]);
			RxInstruction[0].STN = 0;
			RxInstruction[0].ROW = (ASC2HEX(GcpRxBuf[9]) * 10)
								 + (ASC2HEX(GcpRxBuf[10]));
			RxInstruction[0].BAY = (ASC2HEX(GcpRxBuf[11]) * 100) 
								 + (ASC2HEX(GcpRxBuf[12]) * 10)
								 + (ASC2HEX(GcpRxBuf[13]));
			RxInstruction[0].LEV = (ASC2HEX(GcpRxBuf[14]) * 10)
								 + (ASC2HEX(GcpRxBuf[15]));
			RxInstruction[0].LOAD = 1;
			
			RxInstruction[1].FKNUM = ASC2HEX(GcpRxBuf[17]);
			RxInstruction[1].STN = 0;
			RxInstruction[1].ROW = (ASC2HEX(GcpRxBuf[20]) * 10)
								 + (ASC2HEX(GcpRxBuf[21]));
			RxInstruction[1].BAY = (ASC2HEX(GcpRxBuf[22]) * 100) 
								 + (ASC2HEX(GcpRxBuf[23]) * 10)
								 + (ASC2HEX(GcpRxBuf[24]));
			RxInstruction[1].LEV = (ASC2HEX(GcpRxBuf[25]) * 10)
								 + (ASC2HEX(GcpRxBuf[26]));
			RxInstruction[1].LOAD = 2;	
			for(uint16_t j = 2; j<4;j++)
			{
				RxInstruction[j].FKNUM = 0;
				RxInstruction[j].STN = 0;
				RxInstruction[j].ROW = 0;
				RxInstruction[j].BAY = 0;
				RxInstruction[j].LEV = 0;
				RxInstruction[j].LOAD = 0;	
			}
		}
		else if(((ASC2HEX(GcpRxBuf[9]) * 10) + (ASC2HEX(GcpRxBuf[10])) ==0) 		//포크2만 작업
			&& ((ASC2HEX(GcpRxBuf[31]) * 10) + (ASC2HEX(GcpRxBuf[32]))!=0))
		{			
			RxInstruction[0 + i].FKNUM = ASC2HEX(GcpRxBuf[28]);
			RxInstruction[0 + i].STN = 0;
			RxInstruction[0 + i].ROW = (ASC2HEX(GcpRxBuf[31]) * 10)
									 + (ASC2HEX(GcpRxBuf[32]));
			RxInstruction[0 + i].BAY = (ASC2HEX(GcpRxBuf[33]) * 100) 
									 + (ASC2HEX(GcpRxBuf[34]) * 10)
									 + (ASC2HEX(GcpRxBuf[35]));
			RxInstruction[0 + i].LEV = (ASC2HEX(GcpRxBuf[36]) * 10)
									 + (ASC2HEX(GcpRxBuf[37]));
			RxInstruction[0 + i].LOAD = 1;
			
			RxInstruction[1 + i].FKNUM = ASC2HEX(GcpRxBuf[39]);
			RxInstruction[1 + i].STN = 0;
			RxInstruction[1 + i].ROW = (ASC2HEX(GcpRxBuf[42]) * 10)
									 + (ASC2HEX(GcpRxBuf[43]));
			RxInstruction[1 + i].BAY = (ASC2HEX(GcpRxBuf[44]) * 100) 
									 + (ASC2HEX(GcpRxBuf[45]) * 10)
									 + (ASC2HEX(GcpRxBuf[46]));
			RxInstruction[1 + i].LEV = (ASC2HEX(GcpRxBuf[47]) * 10)
									 + (ASC2HEX(GcpRxBuf[48]));
			RxInstruction[1 + i].LOAD = 2;              
			for(uint16_t j = 2; j<4;j++)
			{
				RxInstruction[j].FKNUM = 0;
				RxInstruction[j].STN = 0;
				RxInstruction[j].ROW = 0;
				
				RxInstruction[j].BAY = 0;
				 
				
				RxInstruction[j].LEV = 0;
				
				RxInstruction[j].LOAD = 0;	
			}
		}
		else if(((ASC2HEX(GcpRxBuf[9]) * 10) + (ASC2HEX(GcpRxBuf[10])) !=0) 		//포크1,2 작업
			&& ((ASC2HEX(GcpRxBuf[31]) * 10) + (ASC2HEX(GcpRxBuf[32]))!=0))
		{			
			RxInstruction[0].FKNUM = ASC2HEX(GcpRxBuf[6]);
			RxInstruction[0].STN = 0;
			RxInstruction[0].ROW = (ASC2HEX(GcpRxBuf[9]) * 10)
								 + (ASC2HEX(GcpRxBuf[10]));
			RxInstruction[0].BAY = (ASC2HEX(GcpRxBuf[11]) * 100) 
								 + (ASC2HEX(GcpRxBuf[12]) * 10)
								 + (ASC2HEX(GcpRxBuf[13]));
			RxInstruction[0].LEV = (ASC2HEX(GcpRxBuf[14]) * 10)
								 + (ASC2HEX(GcpRxBuf[15]));
			RxInstruction[0].LOAD = 1;
			
			i = 1;
			RxInstruction[0 + i].FKNUM = ASC2HEX(GcpRxBuf[28]);
			RxInstruction[0 + i].STN = 0;
			RxInstruction[0 + i].ROW = (ASC2HEX(GcpRxBuf[31]) * 10)
									 + (ASC2HEX(GcpRxBuf[32]));
			RxInstruction[0 + i].BAY = (ASC2HEX(GcpRxBuf[33]) * 100) 
									 + (ASC2HEX(GcpRxBuf[34]) * 10)
									 + (ASC2HEX(GcpRxBuf[35]));
			RxInstruction[0 + i].LEV = (ASC2HEX(GcpRxBuf[36]) * 10)
									 + (ASC2HEX(GcpRxBuf[37]));
			RxInstruction[0 + i].LOAD = 1;

			RxInstruction[2].FKNUM = ASC2HEX(GcpRxBuf[17]);
			RxInstruction[2].STN = 0;
			RxInstruction[2].ROW = (ASC2HEX(GcpRxBuf[20]) * 10)
								 + (ASC2HEX(GcpRxBuf[21]));
								 
			RxInstruction[2].BAY = (ASC2HEX(GcpRxBuf[22]) * 100) 
								 + (ASC2HEX(GcpRxBuf[23]) * 10)
								 + (ASC2HEX(GcpRxBuf[24]));
			RxInstruction[2].LEV = (ASC2HEX(GcpRxBuf[25]) * 10)
								 + (ASC2HEX(GcpRxBuf[26]));
			RxInstruction[2].LOAD = 2;		
			
			RxInstruction[2].FKNUM = ASC2HEX(GcpRxBuf[17]);
			RxInstruction[2].STN = 0;
			RxInstruction[2].ROW = (ASC2HEX(GcpRxBuf[20]) * 10)
								 + (ASC2HEX(GcpRxBuf[21]));
			RxInstruction[2].BAY = (ASC2HEX(GcpRxBuf[22]) * 100) 
								 + (ASC2HEX(GcpRxBuf[23]) * 10)
								 + (ASC2HEX(GcpRxBuf[24]));
			RxInstruction[2].LEV = (ASC2HEX(GcpRxBuf[25]) * 10)
								 + (ASC2HEX(GcpRxBuf[26]));
			RxInstruction[2].LOAD = 2;		
			i = 2;
			RxInstruction[1 + i].FKNUM = ASC2HEX(GcpRxBuf[39]);
			RxInstruction[1 + i].STN = 0;
			RxInstruction[1 + i].ROW = (ASC2HEX(GcpRxBuf[42]) * 10)
									 + (ASC2HEX(GcpRxBuf[43]));
			RxInstruction[1 + i].BAY = (ASC2HEX(GcpRxBuf[44]) * 100) 
									 + (ASC2HEX(GcpRxBuf[45]) * 10)
									 + (ASC2HEX(GcpRxBuf[46]));
			RxInstruction[1 + i].LEV = (ASC2HEX(GcpRxBuf[47]) * 10)
									 + (ASC2HEX(GcpRxBuf[48]));
			RxInstruction[1 + i].LOAD = 2;              

		}
	}
	else
	{
        RxInstruction[0].FKNUM = ASC2HEX(GcpRxBuf[6]);
        RxInstruction[0].STN = 0;
        RxInstruction[0].ROW = (ASC2HEX(GcpRxBuf[9]) * 10)
                             + (ASC2HEX(GcpRxBuf[10]));
        RxInstruction[0].BAY = (ASC2HEX(GcpRxBuf[11]) * 100) 
                             + (ASC2HEX(GcpRxBuf[12]) * 10)
                             + (ASC2HEX(GcpRxBuf[13]));
        RxInstruction[0].LEV = (ASC2HEX(GcpRxBuf[14]) * 10)
                             + (ASC2HEX(GcpRxBuf[15]));
        RxInstruction[0].LOAD = 1;
        
        RxInstruction[1].FKNUM = ASC2HEX(GcpRxBuf[17]);
        RxInstruction[1].STN = 0;
        RxInstruction[1].ROW = (ASC2HEX(GcpRxBuf[20]) * 10)
                             + (ASC2HEX(GcpRxBuf[21]));
        RxInstruction[1].BAY = (ASC2HEX(GcpRxBuf[22]) * 100) 
                             + (ASC2HEX(GcpRxBuf[23]) * 10)
                             + (ASC2HEX(GcpRxBuf[24]));
        RxInstruction[1].LEV = (ASC2HEX(GcpRxBuf[25]) * 10)
                             + (ASC2HEX(GcpRxBuf[26]));
        RxInstruction[1].LOAD = 2;		
    }
	 
    flg_RXCom = 1;
    flg_ReAutoProc = 1;
}
                                
				
void CmdB5Execute(void)
{
    
	uint32_t    j = 0;
    uint16_t    k = 0;
    uint16_t	b_cmd00,b_cmd02,b_cmd04,b_cmd07,b_cmd09;
    uint16_t	b_cmd11,b_cmd13,b_cmd15,b_cmd18,b_cmd20;
    
	//FK1
	b_cmd00 = ASC2HEX(GcpRxBuf[6]);	
    b_cmd02 = (ASC2HEX(GcpRxBuf[7]) * 10) + (ASC2HEX(GcpRxBuf[8]));		//STN NUM							 
    b_cmd04 = (ASC2HEX(GcpRxBuf[9]) * 10) + (ASC2HEX(GcpRxBuf[10]));	//ROW
    b_cmd07 = (ASC2HEX(GcpRxBuf[11]) * 100) + (ASC2HEX(GcpRxBuf[12]) * 10) + (ASC2HEX(GcpRxBuf[13]));		//BAY
								  
    b_cmd09 = (ASC2HEX(GcpRxBuf[14]) * 10) + (ASC2HEX(GcpRxBuf[15]));	//LEV
	//FK2
	b_cmd11 = ASC2HEX(GcpRxBuf[17]);	
    b_cmd13 = (ASC2HEX(GcpRxBuf[18]) * 10) + (ASC2HEX(GcpRxBuf[19]));	//STN NUM
										  
    b_cmd15 = (ASC2HEX(GcpRxBuf[20]) * 10) + (ASC2HEX(GcpRxBuf[21]));	//ROW
    b_cmd18 = (ASC2HEX(GcpRxBuf[22]) * 100) + (ASC2HEX(GcpRxBuf[23]) * 10) + (ASC2HEX(GcpRxBuf[24]));		//BAY
					  
    b_cmd20 = (ASC2HEX(GcpRxBuf[25]) * 10) + (ASC2HEX(GcpRxBuf[26]));	//LEV
	
	if(b_cmd00 && b_cmd11 && b_cmd04 && b_cmd15)		//TWIN																										
	{
		RxInstruction[j].FKNUM = b_cmd00;
        if (b_cmd02 != 0)
        {					 
            RxInstruction[j].STN = b_cmd02;		   
            RxInstruction[j].ROW = 0;   
            RxInstruction[j].BAY = 0;				   
            RxInstruction[j].LEV = 0;
        }
        else
        {									 
            RxInstruction[j].STN = 0;					   
            RxInstruction[j].ROW = b_cmd04;				   
            RxInstruction[j].BAY = b_cmd07;					   
            RxInstruction[j].LEV = b_cmd09;
        }			   
        RxInstruction[j].LOAD = 2;    
        RxInstruction[j+1].FKNUM = b_cmd11;
        if (b_cmd13 != 0)
        {
            RxInstruction[j+1].STN = b_cmd13;
            RxInstruction[j+1].ROW = 0;
            RxInstruction[j+1].BAY = 0;
            RxInstruction[j+1].LEV = 0;
        }
        else
        {
            RxInstruction[j+1].STN = 0;
            RxInstruction[j+1].ROW = b_cmd15;
            RxInstruction[j+1].BAY = b_cmd18;
            RxInstruction[j+1].LEV = b_cmd20;
        }
        RxInstruction[j+1].LOAD = 2;					
        
        RxInstruction[j+2].FKNUM = 0;
        RxInstruction[j+2].STN = 0;
        RxInstruction[j+2].ROW = 0;
        RxInstruction[j+2].BAY = 0;
        RxInstruction[j+2].LEV = 0;
        RxInstruction[j+2].LOAD = 0;
        
        RxInstruction[j+3].FKNUM = 0;
        RxInstruction[j+3].STN = 0;
        RxInstruction[j+3].ROW = 0;
        RxInstruction[j+3].BAY = 0;
        RxInstruction[j+3].LEV = 0;
        RxInstruction[j+3].LOAD = 0;
	} 
	else if((b_cmd00 && b_cmd04) && !(b_cmd11 && b_cmd15))		//개별 포크 변경
	{
		RxInstruction[k].FKNUM = b_cmd00;
		if (b_cmd02 != 0)
		{
			RxInstruction[k].STN = b_cmd02;
			RxInstruction[k].ROW = 0;
			RxInstruction[k].BAY = 0;
			RxInstruction[k].LEV = 0;
		}
		else
		{
			RxInstruction[k].STN = 0;
			RxInstruction[k].ROW = b_cmd04;
			RxInstruction[k].BAY = b_cmd07;
			RxInstruction[k].LEV = b_cmd09;
		}
		RxInstruction[k].LOAD = 2;
		k++;
		
		for( ; k <4 ; k++)
        {
            RxInstruction[k].FKNUM = 0;
            RxInstruction[k].STN = 0;
            RxInstruction[k].ROW = 0;
            RxInstruction[k].BAY = 0;
            RxInstruction[k].LEV = 0;
            RxInstruction[k].LOAD = 0;
        } 
	}
	else if(!(b_cmd00 && b_cmd04) && (b_cmd11 && b_cmd15))		//개별 포크 변경
	{
		RxInstruction[k].FKNUM = b_cmd11;
		if (b_cmd13 != 0)
		{
			RxInstruction[k].STN = b_cmd13;
			RxInstruction[k].ROW = 0;
			RxInstruction[k].BAY = 0;
			RxInstruction[k].LEV = 0;
		}
		else
		{
			RxInstruction[k].STN = 0;
			RxInstruction[k].ROW = b_cmd15;
			RxInstruction[k].BAY = b_cmd18;
			RxInstruction[k].LEV = b_cmd20;
		}
		RxInstruction[k].LOAD = 2;
		k++;
		
		for( ; k <4 ; k++)
        {
            RxInstruction[k].FKNUM = 0;
            RxInstruction[k].STN = 0;
            RxInstruction[k].ROW = 0;
            RxInstruction[k].BAY = 0;
            RxInstruction[k].LEV = 0;
            RxInstruction[k].LOAD = 0;
        } 
	}
    
    flg_RXCom = 1;
    flg_ReAutoProc = 1;
}


void CmdB6Execute(void)
{    
	if(*pflg_FkType & 0x1)	//트윈 
	{
		if((((ASC2HEX(GcpRxBuf[7]) * 10) + (ASC2HEX(GcpRxBuf[8])))!=0) && (((ASC2HEX(GcpRxBuf[18]) * 10) + (ASC2HEX(GcpRxBuf[19])))==0))
		{				  
			RxInstruction[0].FKNUM = ASC2HEX(GcpRxBuf[6]);
			RxInstruction[0].STN = (ASC2HEX(GcpRxBuf[7]) * 10) + (ASC2HEX(GcpRxBuf[8]));
			RxInstruction[0].ROW = 0;
			RxInstruction[0].BAY = 0;
			RxInstruction[0].LEV = 0;
			RxInstruction[0].LOAD = 1;

			RxInstruction[1].FKNUM = ASC2HEX(GcpRxBuf[17]);
			RxInstruction[1].STN = (ASC2HEX(GcpRxBuf[18]) * 10) + (ASC2HEX(GcpRxBuf[19]));
			RxInstruction[1].ROW = 0;
			RxInstruction[1].BAY = 0;
			RxInstruction[1].LEV = 0;
								 					 
			RxInstruction[1].LOAD = 1;

			for(uint16_t j = 2; j<4;j++)
			{				 
				RxInstruction[j].FKNUM = 0;			   
				RxInstruction[j].STN = 0;
				RxInstruction[j].ROW = 0;
				RxInstruction[j].BAY = 0;
				RxInstruction[j].LEV = 0;
				RxInstruction[j].LOAD = 0;	
			}
			if((RxInstruction[0].STN == 0) || (RxInstruction[1].STN == 0) )
			{
				FaultRaise (66, 19);		//FLT66-19
			}
		}
		else if((((ASC2HEX(GcpRxBuf[7]) * 10) + (ASC2HEX(GcpRxBuf[8])))==0) && (((ASC2HEX(GcpRxBuf[18]) * 10) + (ASC2HEX(GcpRxBuf[19])))!=0))
		{
			RxInstruction[0].FKNUM = ASC2HEX(GcpRxBuf[6]);
			RxInstruction[0].STN = (ASC2HEX(GcpRxBuf[14]) * 10) + (ASC2HEX(GcpRxBuf[15]));
	 
			RxInstruction[0].ROW = 0;
					 
			RxInstruction[0].BAY = 0;
			RxInstruction[0].LEV = 0;
			RxInstruction[0].LOAD = 2;

			RxInstruction[1].FKNUM = ASC2HEX(GcpRxBuf[17]);
			RxInstruction[1].STN = (ASC2HEX(GcpRxBuf[25]) * 10) + (ASC2HEX(GcpRxBuf[26]));
			RxInstruction[1].ROW = 0;
			RxInstruction[1].BAY = 0;
			RxInstruction[1].LEV = 0;
			RxInstruction[1].LOAD = 2;                    

			for(uint16_t j = 2; j<4;j++)
			{
				RxInstruction[j].FKNUM = 0;
				RxInstruction[j].STN = 0;
				RxInstruction[j].ROW = 0;
				RxInstruction[j].BAY = 0;
				RxInstruction[j].LEV = 0;
				RxInstruction[j].LOAD = 0;	
			}
			
			if((RxInstruction[0].STN == 0) || (RxInstruction[1].STN == 0) )
			{
				FaultRaise (66, 20);		//FLT66-20
			}
		}
		else if((((ASC2HEX(GcpRxBuf[7]) * 10) + (ASC2HEX(GcpRxBuf[8])))!=0) && (((ASC2HEX(GcpRxBuf[18]) * 10) + (ASC2HEX(GcpRxBuf[19])))!=0))
		{
			RxInstruction[0].FKNUM = ASC2HEX(GcpRxBuf[6]);
			RxInstruction[0].STN = (ASC2HEX(GcpRxBuf[7]) * 10) + (ASC2HEX(GcpRxBuf[8]));
			RxInstruction[0].ROW = 0;
			RxInstruction[0].BAY = 0;
			RxInstruction[0].LEV = 0;
			RxInstruction[0].LOAD = 1;

			RxInstruction[1].FKNUM = ASC2HEX(GcpRxBuf[17]);
			RxInstruction[1].STN = (ASC2HEX(GcpRxBuf[18]) * 10) + (ASC2HEX(GcpRxBuf[19]));
			RxInstruction[1].ROW = 0;
			RxInstruction[1].BAY = 0;
			RxInstruction[1].LEV = 0;
			RxInstruction[1].LOAD = 1;

			RxInstruction[2].FKNUM = ASC2HEX(GcpRxBuf[6]);
			RxInstruction[2].STN = (ASC2HEX(GcpRxBuf[14]) * 10) + (ASC2HEX(GcpRxBuf[15]));
			RxInstruction[2].ROW = 0;
			RxInstruction[2].BAY = 0;
			RxInstruction[2].LEV = 0;
			RxInstruction[2].LOAD = 2;

			RxInstruction[3].FKNUM = ASC2HEX(GcpRxBuf[17]);
			RxInstruction[3].STN = (ASC2HEX(GcpRxBuf[25]) * 10) + (ASC2HEX(GcpRxBuf[26]));
			RxInstruction[3].ROW = 0;
			RxInstruction[3].BAY = 0;
			RxInstruction[3].LEV = 0;
			RxInstruction[3].LOAD = 2;    
			
			if((RxInstruction[0].STN == 0) || (RxInstruction[1].STN == 0) ||(RxInstruction[2].STN == 0) || (RxInstruction[3].STN == 0))
			{
				FaultRaise (66, 21);		//FLT66-21
			}
		}
	}
	else					//싱글
	{
        RxInstruction[0].FKNUM = ASC2HEX(GcpRxBuf[6]);
        RxInstruction[0].STN = (ASC2HEX(GcpRxBuf[7]) * 10)
                             + (ASC2HEX(GcpRxBuf[8]));
        RxInstruction[0].ROW = 0;
        RxInstruction[0].BAY = 0;
        RxInstruction[0].LEV = 0;
        RxInstruction[0].LOAD = 1;
        
        RxInstruction[1].FKNUM = ASC2HEX(GcpRxBuf[6]);
        RxInstruction[1].STN = (ASC2HEX(GcpRxBuf[14]) * 10)
                             + (ASC2HEX(GcpRxBuf[15]));
        RxInstruction[1].ROW = 0;
        RxInstruction[1].BAY = 0;
        RxInstruction[1].LEV = 0;
        RxInstruction[1].LOAD = 2;
		if((RxInstruction[0].STN == 0) || (RxInstruction[1].STN == 0))
		{
			FaultRaise (66, 22);		//FLT66-22
		}
	}
	 
    flg_RXCom = 1;
    flg_ReAutoProc = 1;
}


void CmdB7Execute(void)
{
    uint32_t i = 0;
	
    if (GcpRxBuf[6] != 0)
    {
        RxInstruction[0].FKNUM = ASC2HEX(GcpRxBuf[6]);
        RxInstruction[0].STN = (ASC2HEX(GcpRxBuf[7]) * 10)
                             + (ASC2HEX(GcpRxBuf[8]));
        RxInstruction[0].ROW = 0;
        RxInstruction[0].BAY = 0;
        RxInstruction[0].LEV = 0;
        RxInstruction[0].LOAD = 2;
				 
        i = 1;
						  
    }
    if ((GcpRxBuf[17] != 0) && (*pflg_FkType & 0x1))
														 
    {
        RxInstruction[0 + i].FKNUM = ASC2HEX(GcpRxBuf[17]);
        RxInstruction[0 + i].STN = (ASC2HEX(GcpRxBuf[18]) * 10)
                                 + (ASC2HEX(GcpRxBuf[19]));
					 
        RxInstruction[0 + i].ROW = 0;
				 
        RxInstruction[0 + i].BAY = 0;

        RxInstruction[0 + i].LEV = 0;
						 
        RxInstruction[0 + i].LOAD = 2;                  
    }
			   
    flg_RXCom = 1;
    flg_ReAutoProc = 1;	
}


void CmdCAExecute(void)
{
    RHS1.RxHostStatus1 = ASC2HEX(GcpRxBuf[6]);
    RHS2.RxHostStatus2 = ASC2HEX(GcpRxBuf[7]);
}

void CmdC1Execute(void)
{  
    SCCmd = (ASC2HEX(GcpRxBuf[6]) << 12) | (ASC2HEX(GcpRxBuf[7]) << 8)
          | (ASC2HEX(GcpRxBuf[8]) << 4)  | (ASC2HEX(GcpRxBuf[9]));
}

void CmdC2Execute(void)
{
    if (MCU_DI.bit.KEY_AUTO && (SETUP_MODE == SETUP_MODE))
    {
        if(ASC2HEX(GcpRxBuf[6]))    TsData.TunningCmd.bit.LTTUNNING = 1;
        else			            TsData.TunningCmd.bit.LTTUNNING = 0;
        if(ASC2HEX(GcpRxBuf[6]))	TsData.TunningCmd.bit.TRTUNNING = 1;
        else			            TsData.TunningCmd.bit.TRTUNNING = 0;
    }
    else
    {
        TsData.TunningCmd.bit.LTTUNNING = 0;
        TsData.TunningCmd.bit.TRTUNNING = 0;
    }    
}

void CmdC4Execute(void)
{
    uint32_t StnNum = (ASC2HEX(GcpRxBuf[6]) * 10) + (ASC2HEX(GcpRxBuf[7]));
    
    STN_INFO[StnNum].ROW = (ASC2HEX(GcpRxBuf[8]) * 10) + (ASC2HEX(GcpRxBuf[9]));
    //STN_INFO[StnNum].BAY = (ASC2HEX(GcpRxBuf[10]) * 100) + (ASC2HEX(GcpRxBuf[11]) * 10) + (ASC2HEX(GcpRxBuf[12]));
    //STN_INFO[StnNum].LEV = (ASC2HEX(GcpRxBuf[13]) * 10) + (ASC2HEX(GcpRxBuf[14]));
    STN_INFO[StnNum].TYPE = ASC2HEX(GcpRxBuf[15]);
	
    // 승강, 주행 값은 [MM]로 세팅해야 해서 MCU에서 직접 설정
	
	LCD_SaveSprom( MENU_61X + StnNum - 1, 0, STN_INFO[StnNum].TYPE );
    LCD_SaveSprom( MENU_61X + StnNum - 1, 0, STN_INFO[StnNum].ROW );
}

void CmdC5Execute(void)
{
	uint32_t OpCode = (ASC2HEX(GcpRxBuf[6]) << 4) + (ASC2HEX(GcpRxBuf[7]));
    
    switch(OpCode)
	{
		case 0x00	:	IhbRackCancle();	    break;		// 금지랙 해지
		case 0x01	:	IhbRackSet();           break;		// 금지랙 설정
		case 0x02	:	SRackCancle();  	    break;		// Special Rack 해지
		case 0x03	:   SRackSet();	            break;		// Special Rack 설정
	}
}

void CmdD1Execute(void)
{
    RDC.bit.START = 1;
}


void CmdD2Execute(void)
{
    RxInstructionClear(3);
    ProcClear(3);    
    mcu_ready_set();
    RDC.bit.DELETE = 3;
}


void CmdD3Execute(void)
{
    RDC.bit.GoHOME = 1;
								 
}
void CmdD7Execute(void)
{
	RDC.bit.FkGoHOME = 1;
}
void CmdD4Execute(void)
{
    RDC.bit.RESET = 1;
}


void CmdD5Execute(void)
{
//    CmdD2Execute();//RHS180712
	if(!*pflg_REQUEST)
	{
		RxInstructionClear(1);
		ProcClear(1);    
					
		RDC.bit.DELETE = 1;
	}
}


void CmdD6Execute(void)
{
//    CmdD2Execute();//RHS180712
	if(!*pflg_REQUEST)
	{
		RxInstructionClear(2);
		ProcClear(2);    
					
		RDC.bit.DELETE = 2;
	}
}


void IhbRackCancle(void)
{    
    uint32_t i, j;
    uint32_t IhbRow = (ASC2HEX(GcpRxBuf[8]) * 10) + (ASC2HEX(GcpRxBuf[9]));
    uint32_t IhbBay = (ASC2HEX(GcpRxBuf[10]) * 100) + (ASC2HEX(GcpRxBuf[11]) * 10) + (ASC2HEX(GcpRxBuf[12]));
    uint32_t IhbLev = (ASC2HEX(GcpRxBuf[13]) * 10) + (ASC2HEX(GcpRxBuf[14]));
    
    for(i = 0 ; i < *pINHRACK_MAX ; i++)
    {
        if(MENU_7XX_List[ITEM_701 + i].Value == (IhbRow * 1000000) + (IhbBay * 1000) + IhbLev)
        {
            for (j = i ; j < *pINHRACK_MAX ; j++)
            {
                MENU_7XX_List[ITEM_701 + j].Value = MENU_7XX_List[ITEM_701 + j + 1].Value;
                LCD_SaveSprom(MENU_7XX, (ITEM_701 + j), MENU_7XX_List[ITEM_701 + j].Value); 
            }
            (*pINHRACK_MAX)--;
            LCD_SaveSprom(MENU_7XX, ITEM_700, *pINHRACK_MAX);
            return;
        }
    }
}


void IhbRackSet(void)
{
	uint32_t i;
    uint32_t IhbRow = (ASC2HEX(GcpRxBuf[8]) * 10) + (ASC2HEX(GcpRxBuf[9]));
    uint32_t IhbBay = (ASC2HEX(GcpRxBuf[10]) * 100) + (ASC2HEX(GcpRxBuf[11]) * 10) + (ASC2HEX(GcpRxBuf[12]));
    uint32_t IhbLev = (ASC2HEX(GcpRxBuf[13]) * 10) + (ASC2HEX(GcpRxBuf[14]));
    
    for (i = 0 ; i < *pINHRACK_MAX ; i++)
    {
        if (MENU_7XX_List[ITEM_701 + i].Value == (IhbRow * 1000000) + (IhbBay * 1000) + IhbLev)
            return;
    }
    
    (*pINHRACK_MAX)++;
    LCD_SaveSprom(MENU_7XX, ITEM_700, *pINHRACK_MAX);
 	
 	MENU_7XX_List[ITEM_700 + *pINHRACK_MAX].Value = (IhbRow * 1000000) + (IhbBay * 1000) + IhbLev;      //hsh180702
 	LCD_SaveSprom(MENU_7XX, (ITEM_700 + *pINHRACK_MAX), MENU_7XX_List[ITEM_700 + *pINHRACK_MAX].Value); //hsh180702
}


void SRackCancle(void)
{
    uint32_t i, j;
    uint32_t SType = ASC2HEX(GcpRxBuf[8]);
    uint32_t SRow = (ASC2HEX(GcpRxBuf[9]) * 10) + (ASC2HEX(GcpRxBuf[10]));
    uint32_t SVal = (ASC2HEX(GcpRxBuf[11]) * 100) + (ASC2HEX(GcpRxBuf[12]) * 10) + (ASC2HEX(GcpRxBuf[13]));
    
 	for(i = 0 ; i < *pSRACK_MAX ; i++)			
 	{
 		if(MENU_8XX_List[ITEM_801 + i].Value == (SType * 1000000) + (SRow * 1000) + SVal)
 		{
            for (j = i ; j < *pSRACK_MAX ; j++)
            {
                MENU_8XX_List[ITEM_801 + j].Value = MENU_8XX_List[ITEM_801 + j + 1].Value;
                LCD_SaveSprom(MENU_8XX, (ITEM_801 + j), MENU_8XX_List[ITEM_801 + j].Value); 
            }
            (*pSRACK_MAX)--;
            LCD_SaveSprom(MENU_8XX, ITEM_800, *pSRACK_MAX);
            return;
 		}
 	}
}


void SRackSet(void)
{
    uint32_t i;
    uint32_t SType = ASC2HEX(GcpRxBuf[8]);
    uint32_t SRow = (ASC2HEX(GcpRxBuf[9]) * 10) + (ASC2HEX(GcpRxBuf[10]));
    uint32_t SVal = (ASC2HEX(GcpRxBuf[11]) * 100) + (ASC2HEX(GcpRxBuf[12]) * 10) + (ASC2HEX(GcpRxBuf[13]));
    
    for (i = 0 ; i < *pSRACK_MAX ; i++)
    {
        if (MENU_8XX_List[ITEM_801 + i].Value == (SType * 1000000) + (SRow * 1000) + SVal)
            return;
    }
    
    (*pSRACK_MAX)++;
    LCD_SaveSprom(MENU_8XX, ITEM_800, *pSRACK_MAX);
 	
 	MENU_8XX_List[ITEM_801 + *pSRACK_MAX].Value = (SType * 1000000) + (SRow * 1000) + SVal;   
 	LCD_SaveSprom(MENU_8XX, (ITEM_801 + *pSRACK_MAX), MENU_8XX_List[ITEM_801 + *pSRACK_MAX].Value);
}


int32_t StnArr (int32_t TYPE, int32_t STN_NUM)
{
    uint16_t STN_Total = MENU_60X_List[ITEM_600].Value;
    int32_t tempdata[18+1] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
    int32_t i = 1, j = 1, k = 1;
    int32_t l = 0;
    int32_t result = 1;
        
    switch (TYPE)
    {
        case    LIFT :
            for (i = 1 ; i <= STN_Total; i++)
            {
                if ((STN_INFO[STN_NUM].LIFT_MM > STN_INFO[i].LIFT_MM) && (STN_INFO[STN_NUM].ROW == STN_INFO[i].ROW))
                {
                    l = 0;
                    for (j = 1 ; j < k ; j++)
                    {
                        if (STN_INFO[i].LIFT_MM == tempdata[j]) l++;
                        
                    }
                    if (l == 0)  
                    {
                        tempdata[k++] = STN_INFO[i].LIFT_MM;
                        result++;
                    }
                }
            }
            break;
            
        case    TRAV1 :
            for (i = 1 ; i <= STN_Total; i++)
            {
                if ((STN_INFO[STN_NUM].TRAV_MM > STN_INFO[i].TRAV_MM) && (STN_INFO[STN_NUM].ROW == STN_INFO[i].ROW))
                {
                    l = 0;
                    for (j = 1 ; j < k ; j++)
                    {
                        if (STN_INFO[i].TRAV_MM == tempdata[j]) l++;
                        
                    }
                    if (l == 0)  
                    {
                        tempdata[k++] = STN_INFO[i].TRAV_MM;
                        result++;
                    }
                }
            }
            break;
    }                        
    return result;
}


uint8_t MakeBcc(uint32_t CNT)
{
	uint8_t bcc = 0;
	
	for(uint32_t i = 1 ; i < CNT ; i++)
    {
        bcc = bcc ^ GcpTxBuf[i];
    }
    
	return (uint8_t) bcc;
}


void GcpResponse(uint32_t TYPE)
{
    int32_t temp;
    cntGcpTx = 0;
    
    GcpTxBuf[cntGcpTx++] = 0x02;                                          // 1 STX
    
    GcpTxBuf[cntGcpTx++] = SendSeqNo[0];                                  // 2 SEQ No.
    GcpTxBuf[cntGcpTx++] = SendSeqNo[1];                                  // 3 SEQ No.
    GcpTxBuf[cntGcpTx++] = SendSeqNo[2];                                  // 4 SEQ No.
         
    Dec_Calculation(GcpRspCode);
    GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);                                 // 5 RspCode
    GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);                                 // 6 RspCode
    
    switch (TYPE & 0xFFFF)
    {
        case    CMD_CA :
            // < 크레인 상태 정보 : FFFF(4BYTE) >
            if (*pflg_FkType & 0x6)		//DD
            {
                temp = ((TsData.STAT1.all) >> 12) & 0xF;
                if (ST_FHL1 || ST_FHR1) temp |= 0x4;
                if (ST_FML1 || ST_FMR1) temp |= 0x8;
                GcpTxBuf[cntGcpTx++] = HEX2ASC(temp);	    // 7
            }
            else
            {
                GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.STAT1.all) >> 12) & 0xF);	    // 7
            }
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.STAT1.all) >> 8)  & 0xF);	    // 8
        
            if (*pflg_FkType & 0x6)//RHS180710
            {
                temp = 0;
                if (ST_FEL1 || ST_FHL1 || ST_FML1)         		temp = 0x1;
                else if (ST_FER1 || ST_FHR1 || ST_FMR1 )    	temp = 0x2;
            
                if (ST_FEL2 || ST_FHL2 || ST_FML2)         		temp |= 0x4;
                else if (ST_FER2 || ST_FHR2 || ST_FMR2 )    	temp |= 0x8; 
                
                GcpTxBuf[cntGcpTx++] = HEX2ASC(temp);                                   // 9    
            }
            else
            {
                GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.STAT1.all) >> 4)  & 0xF);	  // 9
            }
			
			temp = 0;
			if(TsData.IOSTAT1.bit.GOX1)	temp |= 0x1;
			if(TsData.STAT1.bit.FK1W)	temp |= 0x2;
			if(TsData.IOSTAT1.bit.GOX2)	temp |= 0x4;
			if(TsData.STAT1.bit.FK2W)	temp |= 0x8;
            GcpTxBuf[cntGcpTx++] = HEX2ASC(temp);		// 10	
			
//            GcpTxBuf[cntGcpTx++] = HEX2ASC((TsData.STAT1.all)         & 0xF);		// 10

            // < 크레인 상태 이상 코드 및 위치 정보 : FF FF FF FF FF FF FFF FF(17BYTE) >
            Dec_Calculation(TsData.ERR_CODE);
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);                                 // 11
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);                                 // 12
            
            if(TsData.ERR_SCODE > 99)																					//hsh171017
				Dec_Calculation(TsData.ERR_SCODE - 100);
			else
				Dec_Calculation(TsData.ERR_SCODE);
						
						//Dec_Calculation(TsData.ERR_SCODE);
						
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);                                 // 13
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);                                 // 14
            
            
            
           // 231221 ksh Inv Fb ErrorCode send 
            if(TsData.ERR_SCODE == 0){                                                  // 서브코드가 0이고
                uint16_t tmpFB = 0;
                if(TsData.ERR_CODE == 46){
                    tmpFB = MDX61B.STATE3[TRAV1].part.FB_ERRCODE;
                }
                else if(TsData.ERR_CODE == 47){
                    tmpFB = MDX61B.STATE3[LIFT].part.FB_ERRCODE;
                }
                else if(TsData.ERR_CODE == 48){
                    tmpFB = MDX61B.STATE3[FORK1].part.FB_ERRCODE;
                }
                
                if(tmpFB == 0){                                                                     
                    GcpTxBuf[cntGcpTx++] = HEX2ASC(0/*RX_LT_STE*/);		                    // 15 승강 인버터 상태
                    GcpTxBuf[cntGcpTx++] = HEX2ASC(0/*RX_TR_STE*/);		                    // 16 주행 인버터 상태                
                }
                else{                                                                                                   // FB에러코드가 0이 아니면
                    GcpTxBuf[cntGcpTx-2] = HEX2ASC((tmpFB >> 12) & 0xF);         // 13
                    GcpTxBuf[cntGcpTx-1] = HEX2ASC((tmpFB >> 8) & 0xF);          // 14
                    GcpTxBuf[cntGcpTx++] = HEX2ASC((tmpFB >> 4) & 0xF);          // 15
                    GcpTxBuf[cntGcpTx++] = HEX2ASC(tmpFB & 0xF);                  // 16
                }
            }
            
            
            Dec_Calculation(TsData.FK1ERR);
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);                                 // 17
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);                                 // 18
            
            Dec_Calculation(TsData.FK2ERR);
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);                                 // 19
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);                                 // 20
            
            Dec_Calculation(TsData.ROW);
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);                                 // 21
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);                                 // 22
            
            Dec_Calculation(TsData.BAY);
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitH);                                 // 23
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);                                 // 24
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);                                 // 25
            
            Dec_Calculation(TsData.LEV);
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);                                 // 26
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);                                 // 27
            
            // < 크레인 상태 주행 및 승강 포크 정보 : FFFF(4BYTE) > 
            
            if(MDX61B.STATE1[FORK1].bit.MT_TN){                 // MDX  Inv Running check  231101 ksh
                TsData.STAT2.bit.F1RUN = 1;
            }
            if(MDX61B.STATE1[FORK2].bit.MT_TN){
                TsData.STAT2.bit.F2RUN = 1;
            }
            if(MDX61B.STATE1[LIFT].bit.MT_TN){
                TsData.STAT2.bit.LtRUN = 1;
            }
            if(MDX61B.STATE1[TRAV1].bit.MT_TN){
                TsData.STAT2.bit.TrRUN = 1;
            }
            
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.STAT2.all) >> 12) & 0xF);     // 28
            
            //RHS200815
			if (*pflg_FkType & 0x6)
            {
                temp = 0;
                if (ST_FCL2 && ST_FCR2)         
                    temp = 0x2;
                else
                {
                    if (ST_FEL2 || ST_FHL2 || ST_FML2)
                        temp = 0x1;
                    else if (ST_FER2 || ST_FHR2 || ST_FMR2)    
                        temp = 0x4;
                    
                    //if (TsData.STAT2.bit.FKCHKHOME) temp |= 0x8;
					if (ST_FEL1 || ST_FER1) temp |= 0x8;
                }
                GcpTxBuf[cntGcpTx++] = HEX2ASC(temp);                               // 29
                
                temp = 0;
                if (ST_FCL1 && ST_FCR1)         
                    temp = 0x2;
                else
                {
                    if (ST_FEL1 || ST_FHL1 || ST_FML1)
                        temp = 0x1;
                    else if (ST_FER1 || ST_FHR1 || ST_FMR1)    
                        temp = 0x4;
                    //if (TsData.STAT2.bit.LTCHKHOME) temp |= 0x8;
					if (ST_FHL1 || ST_FHR1) temp |= 0x8;
									
                }
                GcpTxBuf[cntGcpTx++] = HEX2ASC(temp);                               // 30
            }
            else
            {
                GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.STAT2.all) >> 8)  & 0xF);   // 29
                GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.STAT2.all) >> 4)  & 0xF);   // 30
            }
            
            GcpTxBuf[cntGcpTx++] = HEX2ASC((TsData.STAT2.all)         & 0xF);     	// 31

            // < 크레인 운전 상태 : FFFF(4BYTE) >
            			
			//RHS200818
			/*if (*pflg_FkType & 0x2)
            {
                temp = ((TsData.STAT3.all) >> 12) & 0xF;
                if (ST_FHL2 || ST_FHR2) temp |= 0x8;
                GcpTxBuf[cntGcpTx++] = HEX2ASC(temp);	    // 32
            }
            else
            {
                GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.STAT3.all) >> 12) & 0xF);	    // 32 주행 승강 튜닝 완료
            }*/
			
			GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.STAT3.all) >> 12) & 0xF);	    // 32 주행 승강 튜닝 완료
			/*
			//RHS200818
			if (*pflg_FkType & 0x2)
            {
                temp = ((TsData.STAT3.all) >> 8) & 0xF;
                if (ST_FHL2 || ST_FHR2) temp |= 0x8;
                GcpTxBuf[cntGcpTx++] = HEX2ASC(temp);	    // 33
            }
            else
            {
                GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.STAT3.all) >> 8) & 0xF);	    // 33 주행 승강 튜닝 중
            }*/
			GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.STAT3.all) >> 8) & 0xF);	    // 33 주행 승강 튜닝 중
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.STAT3.all) >> 4)  & 0xF);	    // 34 S/C Key Auto, 강제모드
            GcpTxBuf[cntGcpTx++] = HEX2ASC((TsData.STAT3.all)         & 0xF);		// 35 0x0001 : S/C 이상
                                                                                // 35 0x0002 : S/C 반자동(S/C 자동 + 상위 호스트(지상반)자동)Start 버튼 후
                                                                                // 35 0x0004 : S/C ON_LINE(S/C자동 + 상위 호스트(지상반)자동)Start 버튼 후
                                                                                // 35 0x0008 : S/C 수동(기상반 자동 + 상위 호스트(지상반)수동)
            
            //	< 크레인 상태 I/O 정보 : FFFFFFFFFFFFFFFFFFFFFFFF(BYTE) >
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT1.all) >> 12) & 0xF);   // 36 승강, 주행 비상정지(L/S)
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT1.all) >> 8)  & 0xF);	// 37 승강 단 상하 위치
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT1.all) >> 4)  & 0xF);	// 38 화물높이세로폭이탈(앞뒤좌우)
            GcpTxBuf[cntGcpTx++] = HEX2ASC((TsData.IOSTAT1.all)         & 0xF);	// 39 포크 #1,2 화물유무확인
            
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT2.all) >> 12) & 0xF);	// 40 승강,주행원점확인
			
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT2.all) >> 8)  & 0xF);	// 41 주행 정위치(홈, END)
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT2.all) >> 4)  & 0xF);	// 42 승강 상하 감속
            GcpTxBuf[cntGcpTx++] = HEX2ASC((TsData.IOSTAT2.all)         & 0xF);	// 43 주행 전,후진 방향 1차 감속

            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT3.all) >> 12) & 0xF);	// 44 포크 #1,2 이중 입고(좌우)
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT3.all) >> 8)  & 0xF);	// 45 Spare - 포크 #1,2 포크 끝단센서(좌우)
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT3.all) >> 4)  & 0xF);	// 46 화물 높이 이탈(좌우), 포크 #1,2 화물 높이 감지																	
            GcpTxBuf[cntGcpTx++] = HEX2ASC((TsData.IOSTAT3.all)         & 0xF);	// 47 포크 #2 화물 세로 폭 이탈(앞뒤좌우)
            
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT4.all) >> 12) & 0xF);	// 48 포크 #1 화물 세로 폭 이탈(앞뒤좌우)	
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT4.all) >> 8)  & 0xF);	// 49 포크 #2 좌우 END, 중심 1,2
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT4.all) >> 4)  & 0xF);	// 50 포크 #1 좌우 END, 중심 1,2
            GcpTxBuf[cntGcpTx++] = HEX2ASC((TsData.IOSTAT4.all)         & 0xF);	// 51 CHAIN TENSION(좌,우), 비상정지, 부저정지(기상반)
			
		    Dec_Calculation(ProcStep);
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);                                 // 52
            GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);                                 // 53
			//RHS210519	GcpTxBuf[cntGcpTx++] = HEX2ASC((TsData.IOSTAT7.bit.SEN_CVNO1L)|((TsData.IOSTAT7.bit.SEN_CVNO1R)<<1)|((TsData.IOSTAT7.bit.SEN_CVNO3L)<<2)|((TsData.IOSTAT7.bit.SEN_CVNO3R)<<3));       // 포크#1,2 4Bit 좌우 구동금지 출력
            //RHS210519	GcpTxBuf[cntGcpTx++] = HEX2ASC((TsData.IOSTAT7.bit.SEN_CVOK1L)|((TsData.IOSTAT7.bit.SEN_CVOK1R)<<1)|((TsData.IOSTAT7.bit.SEN_CVOK3L)<<2)|((TsData.IOSTAT7.bit.SEN_CVOK3R)<<3));							// 포크#1,2 4Bit 좌우 허가 입력
            //GcpTxBuf[cntGcpTx++] = HEX2ASC(0);                                    // 52
            //GcpTxBuf[cntGcpTx++] = HEX2ASC(0);                                    // 53
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT5.all) >> 4) & 0xF);	// 54 승강, 포크 #1 모터, 브레이크 운전 상태
            GcpTxBuf[cntGcpTx++] = HEX2ASC((TsData.IOSTAT5.all)        & 0xF);	// 55 포크#2 화물 이탈(좌우)
            
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT6.all) >> 12) & 0xF);	// 56 포크#1 화물 이탈(좌우)
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT6.all) >> 8)  & 0xF);	// 57 광모뎀 이상 수동,자동 KEY/SW(기상반)
            GcpTxBuf[cntGcpTx++] = HEX2ASC(((TsData.IOSTAT6.all) >> 4)  & 0xF);	// 58 램프(적색, 황색, 녹색, 버저)
            //RHS210519	GcpTxBuf[cntGcpTx++] = HEX2ASC((TsData.IOSTAT6.all)         & 0xF);	// 59 주행, 포크 #2 모터, 브레이크 운전상태
			GcpTxBuf[cntGcpTx++] = HEX2ASC(ProcNum);   								//59;
			
            break;
            
        case    CMD_C3 :
            switch (TYPE >> 16)
            {
				case 0x00 :		// Station 사용 설정 문의
					Dec_Calculation(*pSTN_MAX);
					GcpTxBuf[cntGcpTx++] = 0x30;
					GcpTxBuf[cntGcpTx++] = HEX2ASC(NitH);
					GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);
					GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);
					
					for(int32_t i = 1; i <= *pSTN_MAX; i++)
					{
						Dec_Calculation(i);			                // Station Number
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);
						
						Dec_Calculation(STN_INFO[i].TYPE);		    // Station Use
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);
						
						Dec_Calculation(STN_INFO[i].ROW);		    // Station Row
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);
					                        
						Dec_Calculation(StnArr(TRAV1, i));         	// Station Bay
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitH);
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);
						
						Dec_Calculation(StnArr(LIFT, i)); 	        // Station Level
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);						
					}
					break;
					
				case 0x01 :		// 금지랙 설정 문의
					Dec_Calculation(*pINHRACK_MAX);
					GcpTxBuf[cntGcpTx++] = 0x30;
					GcpTxBuf[cntGcpTx++] = HEX2ASC(NitH);
					GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);
					GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);
					
					for(int32_t i = 0; i < *pINHRACK_MAX; i++)
					{
						Dec_Calculation(MENU_7XX_List[ITEM_701 + i].Value / 1000000);	        // Inhibit Rack Row
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);
						
                        Dec_Calculation((MENU_7XX_List[ITEM_701 + i].Value % 1000000) / 1000);  // Inhibit Rack Bay
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitH);
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);
						
						Dec_Calculation(MENU_7XX_List[ITEM_701 + i].Value % 1000);		        // Inhibit Rack Level
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);
					}
					break;
					
				case 0x02	:		// 스페셜 랙 설정 문의
					Dec_Calculation(*pSRACK_MAX);
					GcpTxBuf[cntGcpTx++] = 0x30;
					GcpTxBuf[cntGcpTx++] = HEX2ASC(NitH);
					GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);
					GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);
				
					for(int32_t i = 0; i < *pSRACK_MAX; i++)
					{
						Dec_Calculation(MENU_8XX_List[ITEM_801 + i].Value / 1000000);           	// Special Rack Infomation
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);
						
						Dec_Calculation((MENU_8XX_List[ITEM_801 + i].Value % 1000000) / 1000);      // Special Rack Row
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);
						
						Dec_Calculation(MENU_8XX_List[ITEM_801 + i].Value % 1000);	            	// Special Rack Bay or Level
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitH);
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitT);
						GcpTxBuf[cntGcpTx++] = HEX2ASC(NitO);
					}	
					break;
            }
            break;
    }    
    
    GcpTxBuf[cntGcpTx++] = 0x03;                                          // 60 ETX
    
    GcpTxBuf[cntGcpTx++] = MakeBcc(cntGcpTx);                             // 61 BCC
    
    GcpTxBuf[cntGcpTx++] = 0x0D;                                          // 62 터미네이터
    GcpTxBuf[cntGcpTx++] = 0x0A;                                          // 63 터미네이터
    
    if (*pGcpCommType == 0)
    {
        UART1_GCP_TX_START(cntGcpTx);       // UART통신 (CN3, CN7)
    }
    else
    {
        ETH_GCP_TX_START(cntGcpTx);         // ETHERNET 통신 (CN15)
    }
}

																							  



void CommGcpProc(void)
{
    uint32_t i;
    uint8_t  GcpCommBcc = 0;
    
    GcpRspCode = GCP_NORMAL_RESPONSE;
    
    for (i = 1 ; i < cntGcpRx ; i++)
    {
        GcpCommBcc ^= GcpRxBuf[i];
    }
    
    if (cntGcpRx > 256)
    {
        GcpRspCode = GCP_TEXT_OVER;
    }
    else if ((GcpRxBuf[0] != 0x02) || (GcpRxBuf[cntGcpRx - 1] != 0x03))
    {
        GcpRspCode = GCP_HEADER_ERR;
    }
    else if (GcpRxBuf[cntGcpRx] != GcpCommBcc)
	{
        GcpRspCode = GCP_CMDMSG_ERR;
    }
    
	Comm_State = Comm_State << 1;
	if(Comm_State > 0x00FF)		Comm_State = 1;
	
    SeqNo = (ASC2HEX(GcpRxBuf[1]) * 100) + (ASC2HEX(GcpRxBuf[2]) * 10) + ASC2HEX(GcpRxBuf[3]);
    SendSeqNo[0] = GcpRxBuf[1];
    SendSeqNo[1] = GcpRxBuf[2];
    SendSeqNo[2] = GcpRxBuf[3];
    
    if (SeqNo != 0) 
    {
        if (SeqNo == SeqNo_Old)  // 이전 시퀀스번호와 동일
        {
            GcpRspCode = GCP_DUPLICATE;
        }
        else if ((SeqNo == (SeqNo_Old + 1)) || ((SeqNo == 1) && (SeqNo_Old == 255)))
        {                          
            SeqNo_Old = SeqNo;
        }
        else                                // 시퀀스 번호 수신 이상
        {
            GcpRspCode = GCP_SEQNUM_ERR;
        }
            
        if (GcpRspCode == GCP_NORMAL_RESPONSE)
        {
            switch ((GcpRxBuf[4] << 8) | GcpRxBuf[5])
            {
                case    CMD_CA :   // CA 상태문의
                    CmdCAExecute();
                    GcpResponse(CMD_CA);
                    break;
                
                case    CMD_B1 :    // B1 이동
                    CmdB1Execute();
                    GcpResponse(CMD_B1);
                    break;
                
                case    CMD_B2 :    // B2 입고
                    CmdB2Execute();
                    GcpResponse(CMD_B2);
					CmdDirChg();        //RHS200218  
                    break;
                    
                case    CMD_B3 :    // B3 출고                    
                    CmdB3Execute();
                    GcpResponse(CMD_B3);
					CmdDirChg();        //RHS200218  
                    break;   

                case    CMD_B4 :    // B4 랙간이동
                    CmdB4Execute();
                    GcpResponse(CMD_B4);
                    CmdDirChg();        //RHS200218  
					break; 

                case    CMD_B5 :    // B5 랙간 목적지 변경
                    CmdB5Execute();
                    GcpResponse(CMD_B5);
					CmdDirChg();        //RHS200218  
                    break;                     

                case    CMD_B6 :    // B6 ST/간 반송
                    CmdB6Execute();
                    GcpResponse(CMD_B6);
                    break; 
                    
                case    CMD_B7 :    // B7 ST/간 목적지 변경
                    CmdB7Execute();
                    GcpResponse(CMD_B7);
                    break;
                    
                case    CMD_C1 :    // 수동명령
                    CmdC1Execute();
                    GcpResponse(CMD_C1);
                    break;
                
                case    CMD_C2 :    // 튜닝명령
                    CmdC2Execute();
                    GcpResponse(CMD_C2);
                    break;
                
                case    CMD_C3 :    // 크레인 설정문의         
                    GcpResponse(CMD_C3 | (((ASC2HEX(GcpRxBuf[6]) * 10) + (ASC2HEX(GcpRxBuf[7]))) << 16));
                    break;
                
                case    CMD_C4 :    // STN 설정문의
                    CmdC4Execute();
                    GcpResponse(CMD_C4);
                    break;
                
                case    CMD_C5 :    // 금지랙/스페셜랙 설정
                    CmdC5Execute();
                    GcpResponse(CMD_C5);
                    break;
                
                case    CMD_D1 :    // 시작 명령
                    CmdD1Execute();
                    GcpResponse(CMD_D1);
                    break;
                
                case    CMD_D2 :    // 작업 삭제 명령
                    CmdD2Execute();
                    GcpResponse(CMD_D2);
                    break;
                
                case    CMD_D3 :    // 홈복귀 명령
                    CmdD3Execute();
                    GcpResponse(CMD_D3);
                    break;
                
                case    CMD_D4 :    // 이상 리셋 명령
                    CmdD4Execute();
                    GcpResponse(CMD_D4);
                    break;
                
                case    CMD_D5 :    // FK1 작업 삭제 명령
                    CmdD5Execute();
                    GcpResponse(CMD_D5);
                    break;
                
                case    CMD_D6 :    // FK2 작업 삭제 명령
                    CmdD6Execute();
                    GcpResponse(CMD_D6);
                    break;
                case    CMD_D7 :    // 포크홈복귀 명령
                    CmdD7Execute();
                    GcpResponse(CMD_D7);
                    break;
            }
        }
        else    // 전송중 이상
        {
            GcpResponse(0xFFFF);
        }
    }
    else    // SeqNum 초기화
    {
        SeqNo_Old = 0;
        GcpResponse(1);
    }
    
    for (uint32_t   i = 0; i < 255 ; i++)
    {
        GcpRxBuf[i] = 0;
    }
    
    flgGcpRx = 0;
}


// ------------------------------Modbus Inverter Protocol Parse-------------------------------------------
void InitParameteReference(void){
	LiftCnt = 0;
	SetParameterReference(LIFT,LiftCnt++, 		0);		// Dummy
	SetParameterReference(LIFT,LiftCnt++, 		JERKTIME);		// 인덱스 번호 순서대로 중복이 없도록 - ENUM 으로 파라미터 구분 수정필요
	SetParameterReference(LIFT,LiftCnt++, 			RAMP_T11_DOWN_CW);
	SetParameterReference(LIFT,LiftCnt++, 			RAMP_T11_DOWN_CCW);
	SetParameterReference(LIFT,LiftCnt++, 			STOP_RAMP_T13);
	SetParameterReference(LIFT,LiftCnt++, 			EMG_RAMP_T14);
	SetParameterReference(LIFT,LiftCnt++, 			SW_LIMIT_CCW);
	SetParameterReference(LIFT,LiftCnt++, 			SW_LIMIT_CW);
	SetParameterReference(LIFT,LiftCnt++, 			POS_WINDOW);  // 8
	SetParameterReference(LIFT,LiftCnt++, 			POS_OFFSET);  //
	SetParameterReference(LIFT,LiftCnt++, 			BIN_DI04);
	SetParameterReference(LIFT,LiftCnt++, 		BIN_DI05);
	SetParameterReference(LIFT,LiftCnt++, 		LAG_ERR);
	SetParameterReference(LIFT,LiftCnt++, 		JERKTIME);
	SetParameterReference(LIFT,LiftCnt++, 		RAMP_T21_UP_CW);
	SetParameterReference(LIFT,LiftCnt++, 		RAMP_T21_DOWN_CW);
	SetParameterReference(LIFT,LiftCnt++, 		RAMP_T21_UP_CCW);
	SetParameterReference(LIFT,LiftCnt++, 		RAMP_T21_DOWN_CCW);
	SetParameterReference(LIFT,LiftCnt++, 		RAMP_T22_UPDOWN);
	SetParameterReference(LIFT,LiftCnt++, 		STOP_RAMP_T23);
	SetParameterReference(LIFT,LiftCnt++, 		EMG_RAMP_T24);
	SetParameterReference(LIFT,LiftCnt++, 		SETPOINT_N11);
	SetParameterReference(LIFT,LiftCnt++, 		SETPOINT_N12);
	SetParameterReference(LIFT,LiftCnt++, 		SETPOINT_N13);
	SetParameterReference(LIFT,LiftCnt++, 		SETPOINT_N21);
	SetParameterReference(LIFT,LiftCnt++, 		SETPOINT_N22);
	SetParameterReference(LIFT,LiftCnt++, 		SETPOINT_N23);
	SetParameterReference(LIFT,LiftCnt++, 		REFERENCE_OFFSET);  // 27
	SetParameterReference(LIFT,LiftCnt++, 		OPERATION_MODE);
	SetParameterReference(LIFT,LiftCnt++, 		VEL_PGAIN);				/// 29
	SetParameterReference(LIFT,LiftCnt++, 		VEL_IGAIN);
	SetParameterReference(LIFT,LiftCnt++, 		TORQUE_BOOST);		// 31
	SetParameterReference(LIFT,LiftCnt++, 		D_INPUT0);		// 32
	SetParameterReference(LIFT,LiftCnt++, 		D_INPUT1);		// 33
	SetParameterReference(LIFT,LiftCnt++, 		D_OUTPUT0);		
	SetParameterReference(LIFT,LiftCnt++, 		D_OUTPUT1);		// 35
	
	Trav1Cnt = 0;
	SetParameterReference(TRAV1,Trav1Cnt++, 		0);		// Dummy
	SetParameterReference(TRAV1,Trav1Cnt++, 		JERKTIME);		// 인덱스 번호 순서대로 중복이 없도록 - ENUM 으로 파라미터 구분 수정필요
	SetParameterReference(TRAV1,Trav1Cnt++, 			RAMP_T11_DOWN_CW);   // 2
	SetParameterReference(TRAV1,Trav1Cnt++, 			RAMP_T11_DOWN_CCW);
	SetParameterReference(TRAV1,Trav1Cnt++, 			STOP_RAMP_T13);  // 4
	SetParameterReference(TRAV1,Trav1Cnt++, 			EMG_RAMP_T14);
	SetParameterReference(TRAV1,Trav1Cnt++, 			SW_LIMIT_CCW);  // 6
	SetParameterReference(TRAV1,Trav1Cnt++, 			SW_LIMIT_CW);  // 7
	SetParameterReference(TRAV1,Trav1Cnt++, 			POS_WINDOW);  // 8
	SetParameterReference(TRAV1,Trav1Cnt++, 			POS_OFFSET);
	SetParameterReference(TRAV1,Trav1Cnt++, 			BIN_DI04);
	SetParameterReference(TRAV1,Trav1Cnt++, 		BIN_DI05);
	SetParameterReference(TRAV1,Trav1Cnt++, 		LAG_ERR);
	SetParameterReference(TRAV1,Trav1Cnt++, 		JERKTIME);
	SetParameterReference(TRAV1,Trav1Cnt++, 		RAMP_T21_UP_CW);
	SetParameterReference(TRAV1,Trav1Cnt++, 		RAMP_T21_DOWN_CW);
	SetParameterReference(TRAV1,Trav1Cnt++, 		RAMP_T21_UP_CCW);
	SetParameterReference(TRAV1,Trav1Cnt++, 		RAMP_T21_DOWN_CCW);
	SetParameterReference(TRAV1,Trav1Cnt++, 		RAMP_T22_UPDOWN);
	SetParameterReference(TRAV1,Trav1Cnt++, 		STOP_RAMP_T23);
	SetParameterReference(TRAV1,Trav1Cnt++, 		EMG_RAMP_T24);
	SetParameterReference(TRAV1,Trav1Cnt++, 		SETPOINT_N11);
	SetParameterReference(TRAV1,Trav1Cnt++, 		SETPOINT_N12);
	SetParameterReference(TRAV1,Trav1Cnt++, 		SETPOINT_N13);
	SetParameterReference(TRAV1,Trav1Cnt++, 		SETPOINT_N21);
	SetParameterReference(TRAV1,Trav1Cnt++, 		SETPOINT_N22);
	SetParameterReference(TRAV1,Trav1Cnt++, 		SETPOINT_N23);
	SetParameterReference(TRAV1,Trav1Cnt++, 		REFERENCE_OFFSET);  // 27
	SetParameterReference(TRAV1,Trav1Cnt++, 		OPERATION_MODE);
	SetParameterReference(TRAV1,Trav1Cnt++, 		VEL_PGAIN);
	SetParameterReference(TRAV1,Trav1Cnt++, 		VEL_IGAIN);
	SetParameterReference(TRAV1,Trav1Cnt++, 		TORQUE_BOOST);		// 31
	SetParameterReference(TRAV1,Trav1Cnt++, 		D_INPUT0);		// 32
	SetParameterReference(TRAV1,Trav1Cnt++, 		D_INPUT1);		// 33
	SetParameterReference(TRAV1,Trav1Cnt++, 		D_OUTPUT0);		
	SetParameterReference(TRAV1,Trav1Cnt++, 		D_OUTPUT1);		// 35
	
	Trav2Cnt = 0;
	SetParameterReference(TRAV2,Trav2Cnt++, 		0);		// Dummy
	SetParameterReference(TRAV2,Trav2Cnt++, 		JERKTIME);		// 인덱스 번호 순서대로 중복이 없도록 - ENUM 으로 파라미터 구분 수정필요
	SetParameterReference(TRAV2,Trav2Cnt++, 		VEL_PGAIN);
	SetParameterReference(TRAV2,Trav2Cnt++, 		VEL_IGAIN);
	SetParameterReference(TRAV2,Trav2Cnt++, 		LAG_ERR);
	SetParameterReference(TRAV2,Trav2Cnt++, 		TORQUE_BOOST);		// 5
	SetParameterReference(TRAV2,Trav2Cnt++, 		D_INPUT0);		// 6
	SetParameterReference(TRAV2,Trav2Cnt++, 		D_INPUT1);		// 7
	SetParameterReference(TRAV2,Trav2Cnt++, 		D_OUTPUT0);		
	SetParameterReference(TRAV2,Trav2Cnt++, 		D_OUTPUT1);		// 9
	
	Fork1Cnt = 0;
	SetParameterReference(FORK1,Fork1Cnt++, 		0);		// Dummy
	SetParameterReference(FORK1,Fork1Cnt++, 		JERKTIME);		// 인덱스 번호 순서대로 중복이 없도록 - ENUM 으로 파라미터 구분 수정필요
	SetParameterReference(FORK1,Fork1Cnt++, 		VEL_PGAIN);
	SetParameterReference(FORK1,Fork1Cnt++, 		VEL_IGAIN);
	SetParameterReference(FORK1,Fork1Cnt++, 		LAG_ERR);
	SetParameterReference(FORK1,Fork1Cnt++, 		TORQUE_BOOST);		// 5
	SetParameterReference(FORK1,Fork1Cnt++, 		D_INPUT0);		// 6
	SetParameterReference(FORK1,Fork1Cnt++, 		D_INPUT1);		// 7
	SetParameterReference(FORK1,Fork1Cnt++, 		D_OUTPUT0);		
	SetParameterReference(FORK1,Fork1Cnt++, 		D_OUTPUT1);		// 9
	
	Fork2Cnt = 0;
	SetParameterReference(FORK2,Fork2Cnt++, 		0);		// Dummy
	SetParameterReference(FORK2,Fork2Cnt++, 		JERKTIME);		// 인덱스 번호 순서대로 중복이 없도록 - ENUM 으로 파라미터 구분 수정필요
	SetParameterReference(FORK2,Fork2Cnt++, 		VEL_PGAIN);
	SetParameterReference(FORK2,Fork2Cnt++, 		VEL_IGAIN);
	SetParameterReference(FORK2,Fork2Cnt++, 		LAG_ERR);
	SetParameterReference(FORK2,Fork2Cnt++, 		TORQUE_BOOST);		// 5
	SetParameterReference(FORK2,Fork2Cnt++, 		D_INPUT0);		// 6
	SetParameterReference(FORK2,Fork2Cnt++, 		D_INPUT1);		// 7
	SetParameterReference(FORK2,Fork2Cnt++, 		D_OUTPUT0);		
	SetParameterReference(FORK2,Fork2Cnt++, 		D_OUTPUT1);		// 9
	
	
	
	flg_Trav1ParaChg = 0;
	flg_LiftParaChg = 0;
	flg_Fork1ParaChg = 0;
	flg_Fork2ParaChg = 0;
	
	flg_Trav1ParaState = 0;
	flg_LiftParaState = 0;
	flg_Fork1ParaState = 0;
	flg_Fork2ParaState = 0;
	
	
	mbReadStartAddr = 4;                   
	//mbWriteStartAddr = 0;
	mbWriteStartAddr = 4;					// Modbus Slave
	//mbWriteStartAddr = 100;					// For Test
	
	mbReadWordCount = 16 * 3;
	mbWriteWordCount = 16 * 3;
	
	//test
	//SetMdxParaInv = 0xF;
	//SetMdxParaItem = 0xFFFF;
	
	// Reference Bit Always ON
	MDX61B.CONTROL1[LIFT].bit.reserved3 = 1;
	MDX61B.CONTROL1[TRAV1].bit.reserved3 = 1;
	MDX61B.CONTROL1[FORK1].bit.reserved3 = 1;
}

void SetParameterReference(uint8_t type, uint16_t idx, uint32_t idxAddress){
			paraTypeArray[type][idx].flgParaReq = false;
			paraTypeArray[type][idx].writeChk = false;
			paraTypeArray[type][idx].retryCnt = 0;
			paraTypeArray[type][idx].idxMainPara = idxAddress >> 8;
			paraTypeArray[type][idx].idxSubPara = idxAddress & 0xF;
}


void ModbusParseProc(void){
	
	if(GcpRxBuf2[2] != 0x00){
			// Protocol Iden Error
	}
	else if(GcpRxBuf2[3] != 0x00){
		// Protocol Iden Error
	}
	// 통신 앞 비트 예외처리 추가 필요
	
	uint8_t readFlag = 0;
	uint16_t tempVal = 0;
	uint32_t tempLval = 0;
	int16_t idx = -1;
	uint16_t start_id = 9;		//시작 어드레스가 4가 맞는지 확인 필요 RHS221213

// LIFT 상태값 업데이트
	uint16_t idn = start_id;		
	
	
	MDX61B.STATE1[LIFT].part.STATE = ((uint16_t) GcpRxBuf2[idn] << 8) | ((uint16_t) GcpRxBuf2[idn+1]);
	MDX61B.STATE1[LIFT].part.POSITION = ((uint32_t) GcpRxBuf2[idn+2]<< 24) | ((uint32_t) GcpRxBuf2[idn+3] << 16) | ((uint32_t) GcpRxBuf2[idn+4] << 8) | (uint32_t) GcpRxBuf2[idn+5];
				
	POS_STATE[LIFT] = MDX61B.STATE1[LIFT].part.POSITION - MdxDogPosiOffset[LIFT];    // -OFFSET
				
	MDX61B.STATE2[LIFT].part.SPEED = ((uint16_t) GcpRxBuf2[idn+6] << 8) | ((uint16_t) GcpRxBuf2[idn+7]);
	MDX61B.STATE2[LIFT].part.CURRENT = ((uint16_t) GcpRxBuf2[idn+8] << 8)| ((uint16_t) GcpRxBuf2[idn+9]);
	MDX61B.STATE2[LIFT].part.PAR_READING = ((uint32_t) GcpRxBuf2[idn+10] << 24) | ((uint32_t) GcpRxBuf2[idn+11] << 16) | ((uint32_t) GcpRxBuf2[idn+12] << 8) | (uint32_t) GcpRxBuf2[idn+13];
	
	MDX61B.STATE3[LIFT].part.MAIN_ERRCODE = ((uint16_t) GcpRxBuf2[idn+14] << 8) | ((uint16_t) GcpRxBuf2[idn+15]);
	MDX61B.STATE3[LIFT].part.SUB_ERRCODE = ((uint16_t) GcpRxBuf2[idn+16] << 8) | ((uint16_t) GcpRxBuf2[idn+17]);
	MDX61B.STATE3[LIFT].part.FB_ERRCODE = ((uint16_t) GcpRxBuf2[idn+18] << 8) | ((uint16_t) GcpRxBuf2[idn+19]);
	
	invPosiGain[LIFT] = (float)(((uint32_t) GcpRxBuf2[35] << 24) | ((uint32_t) GcpRxBuf2[36] << 16) | ((uint32_t) GcpRxBuf2[37] << 8) | (uint32_t) GcpRxBuf2[38]);
	invPosiTolerance[LIFT] = (((uint32_t) GcpRxBuf2[39] << 8) | (uint32_t) GcpRxBuf2[40]);
	idn = 29            ;
	// 외부엔코더 1 Word 추가
	idn += 2;
	
	tempLval = ((uint32_t) GcpRxBuf2[idn] << 24) | ((uint32_t) GcpRxBuf2[idn+1] << 16) | ((uint32_t) GcpRxBuf2[idn+2] << 8) | (uint32_t) GcpRxBuf2[idn+3];
	if(tempLval > 0){
		pOldPosiOffset[LIFT] = tempLval;
	}
	// Check Change Offset Step
	if(flgChangeOffset[LIFT]){
		if(POS_STATE[LIFT] == *pPosiOffset[LIFT]){						// 현재 위치 값 과 레퍼런스 값이 같을 때
			MDX61B.CONTROL1[LIFT].bit.MODE_SEL = LIFT_AUTO_MODE;			// Operation Mode Reset    High :0, Low : 0 
			MDX61B.CONTROL1[LIFT].bit.START = 0;							// Start Bit OFF
			flgChangeOffset[LIFT] = false;
		}
        else{
            cnt_offsetTimeout[LIFT] -= 1;
            if(cnt_offsetTimeout[LIFT] < 0){
                MDX61B.CONTROL1[LIFT].bit.MODE_SEL = LIFT_AUTO_MODE;			// Operation Mode Reset    High :0, Low : 0 
                MDX61B.CONTROL1[LIFT].bit.START = 0;							// Start Bit OFF
                flgChangeOffset[LIFT] = false;
                FaultRaise(93, 31);     // FLT93-31
            }
        }
	}
	
	idn += 4;
	pOldPosiGain[LIFT] = ((uint32_t) GcpRxBuf2[idn] << 24) | ((uint32_t) GcpRxBuf2[idn+1] << 16) | ((uint32_t) GcpRxBuf2[idn+2] << 8) | (uint32_t) GcpRxBuf2[idn+3];

	// TRAV1 상태값 업데이트	
	idn = start_id + 32;		
	
	MDX61B.STATE1[TRAV1].part.STATE = (((uint16_t) GcpRxBuf2[idn] << 8) | ((uint16_t) GcpRxBuf2[idn+1]));
	MDX61B.STATE1[TRAV1].part.POSITION = ((uint32_t) GcpRxBuf2[idn+2] << 24) | ((uint32_t) GcpRxBuf2[idn+3] << 16) | ((uint32_t) GcpRxBuf2[idn+4] << 8) | (uint32_t) GcpRxBuf2[idn+5];
				
	POS_STATE[TRAV1] = MDX61B.STATE1[TRAV1].part.POSITION - MdxDogPosiOffset[TRAV1];    // -OFFSET
				
	MDX61B.STATE2[TRAV1].part.SPEED = ((uint16_t) GcpRxBuf2[idn+6] << 8) | ((uint16_t) GcpRxBuf2[idn+7]);
	MDX61B.STATE2[TRAV1].part.CURRENT = ((uint16_t) GcpRxBuf2[idn+8] << 8) | ((uint16_t) GcpRxBuf2[idn+9]);
	MDX61B.STATE2[TRAV1].part.PAR_READING = ((uint32_t) GcpRxBuf2[idn+10] << 24) | ((uint32_t) GcpRxBuf2[idn+11] << 16) | ((uint32_t) GcpRxBuf2[idn+12] << 8) | (uint32_t) GcpRxBuf2[idn+13];
	
	MDX61B.STATE3[TRAV1].part.MAIN_ERRCODE = ((uint16_t) GcpRxBuf2[idn+14] << 8) | ((uint16_t) GcpRxBuf2[idn+15]);
	MDX61B.STATE3[TRAV1].part.SUB_ERRCODE = ((uint16_t) GcpRxBuf2[idn+16] << 8) | ((uint16_t) GcpRxBuf2[idn+17]);
	MDX61B.STATE3[TRAV1].part.FB_ERRCODE = ((uint16_t) GcpRxBuf2[idn+18] << 8) | ((uint16_t) GcpRxBuf2[idn+19]);	

	invPosiGain[TRAV1] = (float)(((uint32_t) GcpRxBuf2[67] << 24) | ((uint32_t) GcpRxBuf2[68] << 16) | ((uint32_t) GcpRxBuf2[69] << 8) | (uint32_t) GcpRxBuf2[70]);
	invPosiTolerance[TRAV1] = (((uint32_t) GcpRxBuf2[71] << 8) | (uint32_t) GcpRxBuf2[72]);
	idn = 61;
	// 외부엔코더 1 Word 추가
	idn += 2;
	
	tempLval = ((uint32_t) GcpRxBuf2[idn] << 24) | ((uint32_t) GcpRxBuf2[idn+1] << 16) | ((uint32_t) GcpRxBuf2[idn+2] << 8) | (uint32_t) GcpRxBuf2[idn+3];
	if(tempLval > 0){
		pOldPosiOffset[TRAV1] = tempLval;
	}
	// Check Change Offset Step
	if(flgChangeOffset[TRAV1]){
		if(POS_STATE[TRAV1] == *pPosiOffset[TRAV1]){						// 현재 위치 값 과 레퍼런스 값이 같을 때
			MDX61B.CONTROL1[TRAV1].bit.MODE_SEL = TRAV1_AUTO_MODE;			// Operation Mode Reset    High :0, Low : 0 
			MDX61B.CONTROL1[TRAV1].bit.START = 0;							// Start Bit OFF
			flgChangeOffset[TRAV1] = false;
		}
        else{
            cnt_offsetTimeout[TRAV1] -= 1;
            if(cnt_offsetTimeout[TRAV1] < 0){
                MDX61B.CONTROL1[TRAV1].bit.MODE_SEL = TRAV1_AUTO_MODE;			// Operation Mode Reset    High :0, Low : 0 
                MDX61B.CONTROL1[TRAV1].bit.START = 0;							// Start Bit OFF
                flgChangeOffset[TRAV1] = false;
                FaultRaise(93, 32);     // FLT93-32
            }
        }
	}
	
	idn += 4;
	pOldPosiGain[TRAV1] = ((uint32_t) GcpRxBuf2[idn] << 24) | ((uint32_t) GcpRxBuf2[idn+1] << 16) | ((uint32_t) GcpRxBuf2[idn+2] << 8) | (uint32_t) GcpRxBuf2[idn+3];
	
// FORK1 상태값 업데이트	
	idn = start_id + 64;		  //   9 + 64 
	
	MDX61B.STATE1[FORK1].part.STATE = ((uint16_t) GcpRxBuf2[idn] << 8) | (uint16_t) GcpRxBuf2[idn+1];
	MDX61B.STATE1[FORK1].part.POSITION = ((uint32_t) GcpRxBuf2[idn+2] << 24) | ((uint32_t) GcpRxBuf2[idn+3] << 16) | ((uint32_t) GcpRxBuf2[idn+4] << 8) | (uint32_t) GcpRxBuf2[idn+5];

	POS_STATE[FORK1] = MDX61B.STATE1[FORK1].part.POSITION; 
				
	MDX61B.STATE2[FORK1].part.SPEED = ((uint16_t) GcpRxBuf2[idn+6] << 8) | (uint16_t) GcpRxBuf2[idn+7];
	MDX61B.STATE2[FORK1].part.CURRENT = ((uint16_t) GcpRxBuf2[idn+8] << 8) | (uint16_t) GcpRxBuf2[idn+9];
	MDX61B.STATE2[FORK1].part.PAR_READING = ((uint32_t) GcpRxBuf2[idn+10] << 24) | ((uint32_t) GcpRxBuf2[idn+11] << 16) | ((uint32_t) GcpRxBuf2[idn+12] << 8) | (uint32_t) GcpRxBuf2[idn+13];
	
	MDX61B.STATE3[FORK1].part.MAIN_ERRCODE = ((uint16_t) GcpRxBuf2[idn+14] << 8)| (uint16_t) GcpRxBuf2[idn+15];
	MDX61B.STATE3[FORK1].part.SUB_ERRCODE = ((uint16_t) GcpRxBuf2[idn+16] << 8) | (uint16_t) GcpRxBuf2[idn+17];
	MDX61B.STATE3[FORK1].part.FB_ERRCODE = ((uint16_t) GcpRxBuf2[idn+18] << 8) | (uint16_t) GcpRxBuf2[idn+19];
	
    // 92
	invPosiGain[FORK] = (float)(((uint32_t) GcpRxBuf2[99] << 24) | ((uint32_t) GcpRxBuf2[100] << 16) | ((uint32_t) GcpRxBuf2[101] << 8) | (uint32_t) GcpRxBuf2[102]);
	invPosiTolerance[FORK] = (((uint32_t) GcpRxBuf2[103] << 8) | (uint32_t) GcpRxBuf2[104]);
	// Read Test
	//ModbusSendProc(0,0);
	//return;
	
//-------------------------------LIFT Parameter Step-----------------------------------	
	if(flg_LiftParaChg){
		readFlag = GcpRxBuf2[10] & 0x40;							// Bit 6 - Lift Read Param Check
		if(flg_LiftParaState != readFlag){		
			flg_LiftParaState = readFlag;
			if(flg_LiftParaState){												// Read Sync 0 -> 1
				for(int i = 0; i < 100; i++){			// Loop ParaMeter Count
					if(paraTypeArray[LIFT][i].flgParaReq){
						// Compare Main Idx (Header 0-6, Func 7, ReadRefNo 8-9, ReadWordCnt 10-11, WriteRefNo 12-13, WriteWordCnt 14-15, ByteCnt 16, .... PO8 = 31~
						tempVal = ((uint16_t)GcpTxBuf2[31]<<8)+ GcpTxBuf2[32];		
						if(tempVal != paraTypeArray[LIFT][i].idxMainPara){
							continue;
						}
						tempVal = ((uint16_t)GcpTxBuf2[33]<<8)+ GcpTxBuf2[34];		// Compare Sub Idx
						if(tempVal != paraTypeArray[LIFT][i].idxSubPara){
							continue;
						}
						else{
							idx = i;
							break;
						}
					}
				}
				if(idx != -1){
					if(paraTypeArray[LIFT][idx].flgParaReq == 1){			// Default Operation Type = Read(0)
						paraTypeArray[LIFT][idx].flgParaReq = 0;						// Read State -> Complete State
						paraTypeArray[LIFT][idx].rParaVal = ((uint32_t)GcpRxBuf2[19]<<24)+((uint32_t)GcpRxBuf2[20]<<16)+((uint32_t)GcpRxBuf2[21]<<8)+ GcpRxBuf2[22];
						if(paraTypeArray[LIFT][idx].writeChk){		// Write Check Step							
							if(paraTypeArray[LIFT][idx].rParaVal != paraTypeArray[LIFT][idx].wParaVal){			// Write 실패 시 Retry
								paraTypeArray[LIFT][idx].flgParaReq = 2;
								paraTypeArray[LIFT][idx].retryCnt -= 1;
								if(paraTypeArray[LIFT][idx].retryCnt <= 0){
									paraTypeArray[LIFT][idx].flgParaReq = 0;
									paraTypeArray[LIFT][idx].writeChk = false;
									FaultRaise(93, 31);     // FLT93-31
								}
							}
							else{
								paraTypeArray[LIFT][idx].writeChk = false;
							}
						}
					}
					else{			// Operation Type = Write(1)
						paraTypeArray[LIFT][idx].writeChk = true;		// Write Finished -> Read Check Start
						paraTypeArray[LIFT][idx].flgParaReq = 1;				// Write State -> Read State
					}
				}
				else{		// Para Addr Not Found Error - Flag Init
				}
			}
			else{																// Read Sync 1 -> 0
				flg_LiftParaChg = false;					// Enable Next Para
			}
		}
	}
	
//-------------------------------TRAV1 Parameter Step-----------------------------------
	idx = -1;
	if(flg_Trav1ParaChg){		 
		readFlag = GcpRxBuf2[42] & 0x40;							// Bit 6 - Lift Read Param Check
		if(flg_Trav1ParaState != readFlag){		
			flg_Trav1ParaState = readFlag;
			if(flg_Trav1ParaState){							// Read Sync 0 -> 1
				for(int i = 0; i < 100; i++){			// Loop ParaMeter Count
					if(paraTypeArray[TRAV1][i].flgParaReq){
						tempVal = ((uint16_t)GcpTxBuf2[63]<<8)+ GcpTxBuf2[64];		// Compare Main Idx
						if(tempVal != paraTypeArray[TRAV1][i].idxMainPara){
							continue;
						}
						tempVal = ((uint16_t)GcpTxBuf2[65]<<8)+ GcpTxBuf2[66];		// Compare Sub Idx
						if(tempVal != paraTypeArray[TRAV1][i].idxSubPara){
							continue;
						}
						else{
							idx = i;
							break;
						}
					}
				}
				if(idx != -1){
					if(paraTypeArray[TRAV1][idx].flgParaReq == 1){			// Default Operation Type = Read(0)
						paraTypeArray[TRAV1][idx].flgParaReq = 0;
						paraTypeArray[TRAV1][idx].rParaVal = ((uint32_t)GcpRxBuf2[51]<<24)+((uint32_t)GcpRxBuf2[52]<<16)+((uint32_t)GcpRxBuf2[53]<<8)+ GcpRxBuf2[54];
						if(paraTypeArray[TRAV1][idx].writeChk){		// Write Check Step							
							if(paraTypeArray[TRAV1][idx].rParaVal != paraTypeArray[TRAV1][idx].wParaVal){			// Write 실패 시 Retry
								paraTypeArray[TRAV1][idx].flgParaReq = 2;				// Write Para Retry
								paraTypeArray[TRAV1][idx].retryCnt -= 1;
								if(paraTypeArray[TRAV1][idx].retryCnt <= 0){
									paraTypeArray[TRAV1][idx].flgParaReq = 0;
									paraTypeArray[TRAV1][idx].writeChk = false;
									FaultRaise(93, 32);     // FLT93-32
								}
							}
							else{
								paraTypeArray[TRAV1][idx].writeChk = false;
							}
						}
					} 
					else{															// Operation Type = Write(1)
						paraTypeArray[TRAV1][idx].writeChk = true;		// Write Finished -> Read Check Start
						paraTypeArray[TRAV1][idx].flgParaReq = 1;				// Read Para Try
					}
				}
				else{		// Para Addr Not Found Error - Flag Init
				}
			}
			else{																// Read Sync 1 -> 0
				flg_Trav1ParaChg = false;					// Enable Next Para
			}
		}
	}
	
//-------------------------------FORK1 Parameter Step-----------------------------------	
	idx = -1;
	if(flg_Fork1ParaChg){		 
		readFlag = GcpRxBuf2[74] & 0x40;							// Bit 6 - Fork1 Read Param Check
		if(flg_Fork1ParaState != readFlag){
			flg_Fork1ParaState = readFlag;
			if(flg_Fork1ParaState){							// Read Sync 0 -> 1
				for(int i = 0; i < 100; i++){			// Loop ParaMeter Count
					if(paraTypeArray[FORK1][i].flgParaReq){
						tempVal = ((uint16_t)GcpTxBuf2[95]<<8)+ GcpTxBuf2[96];		// Compare Main Idx
						if(tempVal != paraTypeArray[FORK1][i].idxMainPara){
							continue;
						}
						tempVal = ((uint16_t)GcpTxBuf2[97]<<8)+ GcpTxBuf2[98];		// Compare Sub Idx
						if(tempVal != paraTypeArray[FORK1][i].idxSubPara){
							continue;
						}
						else{
							idx = i;
							break;
						}
					}
				}
				if(idx != -1){
					if(paraTypeArray[FORK1][idx].flgParaReq == 1){			// Default Operation Type = Read(0)
						paraTypeArray[FORK1][idx].flgParaReq = 0;
						tempLval = ((uint32_t)GcpRxBuf2[83]<<24)+((uint32_t)GcpRxBuf2[84]<<16)+((uint32_t)GcpRxBuf2[85]<<8)+ GcpRxBuf2[86];
						if(paraTypeArray[FORK1][idx].writeChk){		// Write Check Step							
							if(tempLval != paraTypeArray[FORK1][idx].wParaVal){			// Write 실패 시 Retry
								paraTypeArray[FORK1][idx].flgParaReq = 2;				// Write Para Retry
								paraTypeArray[FORK1][idx].retryCnt -= 1;
								if(paraTypeArray[FORK1][idx].retryCnt <= 0){
									paraTypeArray[FORK1][idx].flgParaReq = 0;
									paraTypeArray[FORK1][idx].writeChk = false;
									FaultRaise(93, 33);     // FLT93-33
								}
							}
							else{
								paraTypeArray[FORK1][idx].rParaVal = tempLval;
								paraTypeArray[FORK1][idx].writeChk = false;
							}
						}
						else{
							paraTypeArray[FORK1][idx].rParaVal = tempLval;
						}
					}
					else{															// Operation Type = Write(1)
						paraTypeArray[FORK1][idx].writeChk = true;		// Write Finished -> Read Check Start
						paraTypeArray[FORK1][idx].flgParaReq = 1;				// Read Para Try
					}
				}
				else{		// Para Addr Not Found Error - Flag Init
				}
			}
			else{																// Read Sync 1 -> 0
				flg_Fork1ParaChg = false;					// Enable Next Para
			}
		}
	}
	
//-------------------------------FORK2 Parameter Step-----------------------------------	
	/*idx = -1;
	if(flg_Fork2ParaChg){		 
		readFlag = GcpRxBuf2[105] & 0x40;							// Bit 6 - Fork2 Read Param Check
		if(flg_Fork2ParaState != readFlag){		
			flg_Fork2ParaState = readFlag;
			if(flg_Fork2ParaState){							// Read Sync 0 -> 1
				for(int i = 0; i < 100; i++){				// Loop ParaMeter Count
					if(paraDef[i].flgParaReq){
						tempVal = ((uint16_t)GcpTxBuf2[127]<<8)+ GcpTxBuf2[128];		// Compare Main Idx
						if(tempVal != paraDef[i].idxMainPara){
							continue;
						}
						tempVal = ((uint16_t)GcpTxBuf2[129]<<8)+ GcpTxBuf2[130];		// Compare Sub Idx
						if(tempVal != paraDef[i].idxSubPara){
							continue;
						}
						else{
							idx = i;
							break;
						}
					}
				}
				if(idx != -1){
					if(paraDef[idx].flgParaReq == 1){			// Default Operation Type = Read(0)
						paraDef[idx].flgParaReq = 0;
						paraDef[idx].rParaVal = ((uint32_t)GcpRxBuf2[115]<<24)+((uint32_t)GcpRxBuf2[116]<<16)+((uint32_t)GcpRxBuf2[117]<<8)+ GcpRxBuf2[118];
						if(paraDef[idx].writeChk){		// Write Check Step							
							if(paraDef[idx].rParaVal != paraDef[idx].wParaVal){			// Write 실패 시 Retry
								paraDef[idx].flgParaReq = 2;				// Write Para Retry
							}
							else{
								paraDef[idx].writeChk = false;
							}
						}
					}
					else{															// Operation Type = Write(1)
						paraDef[idx].writeChk = true;		// Write Finished -> Read Check Start
						paraDef[idx].flgParaReq = 1;				// Read Para Try
					}
				}
				else{		// Para Addr Not Found Error - Flag Init
				}
			}
			else{																// Read Sync 1 -> 0
				flg_Fork2ParaChg = false;					// Enable Next Para
			}
		}
	}
	*/
	ModbusSendProc(1,0);
}


uint16_t ModbusSendProc(uint8_t type, uint8_t paraNum)
{
	uint16_t length = 0;
	uint16_t nLength = 0;
	uint16_t tempVal = 0;
	uint32_t readVal;
	
	
	uint16_t paraIdx = 0;							// Control Parameter Find Index
	uint16_t lenIdx = 0;
	
	n_trSeq += 1;
	uint16_t txcnt = 0;
	GcpTxBuf2[txcnt++] = n_trSeq >> 8;			//0		// Transaction Identifier
	GcpTxBuf2[txcnt++] = n_trSeq;				//1	
	
	GcpTxBuf2[txcnt++] = 0x00;					//2		// Protocol Identifier
	GcpTxBuf2[txcnt++] = 0x00;					//3
	
	//flgGcpRx2 = 0;
	
	switch(type){
		case 0:											// Read Default
			GcpTxBuf2[txcnt++] = 0x00;  				//4	Length
			GcpTxBuf2[txcnt++] = 0x06;					//5
			
			GcpTxBuf2[txcnt++] = 0x00;					//6 Unit Identifier
			
			GcpTxBuf2[txcnt++] = 0x03;					//7 Function code
			
			GcpTxBuf2[txcnt++] = mbReadStartAddr >> 8;  //8		// Reference Number
			GcpTxBuf2[txcnt++] = mbReadStartAddr;		//9
			
			GcpTxBuf2[txcnt++] = mbReadWordCount >> 8;  //10		// Word Count
			GcpTxBuf2[txcnt++] = mbReadWordCount;		//11
			
			length = txcnt;//12
			break;
		case 1:
			// Send Write Buf Setting FC23--------------------------------------------------------------
			//nLength = 11 + (mbWriteWordCount * 2);   // HEADER + Read Write Seq(11 byte) + 96 Write Byte Count
			//length = 6 + nLength;	
		
			lenIdx = txcnt;
			GcpTxBuf2[txcnt++] = nLength >> 8;  		//4	// Length
			GcpTxBuf2[txcnt++] = nLength;				//5
			
			GcpTxBuf2[txcnt++] = 0x00;					//6	// Unit Identifier  // 230531 ksh SEW 슬레이브 아이디설정 확인필요
			GcpTxBuf2[txcnt++] = 0x17;					//7	// Function code
			
		//---------------------Read Setting-----------------------
			GcpTxBuf2[txcnt++] = mbReadStartAddr >> 8; 		//8	// Start Address  형식적 리시브
			GcpTxBuf2[txcnt++] = mbReadStartAddr;			//9	
			
			GcpTxBuf2[txcnt++] = mbReadWordCount >> 8;  	//10 //Quantity Registers
			GcpTxBuf2[txcnt++] = mbReadWordCount;			//11
		//---------------------Write Setting----------------------
			GcpTxBuf2[txcnt++] = mbWriteStartAddr >> 8;  	//12	// Start Address  형식적 리시브
			GcpTxBuf2[txcnt++] = mbWriteStartAddr;			//13
			
			GcpTxBuf2[txcnt++] = mbWriteWordCount >> 8;  	//14	// Quantity Registers
			GcpTxBuf2[txcnt++] = mbWriteWordCount;			//15 		48 Word
			
			GcpTxBuf2[txcnt++] = mbWriteWordCount * 2;     	//16	// Byte Count
			
		//---------------------Write LIFT Parameter 16Word(32Byte)---------------
			paraIdx = txcnt;            // 모드비트 위치 저장
			txcnt +=2 ;

			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[LIFT].part.POSITION >> 24;		//19
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[LIFT].part.POSITION >> 16;
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[LIFT].part.POSITION >> 8;
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[LIFT].part.POSITION;
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[LIFT].part.SPEED >> 8;			//23
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[LIFT].part.SPEED;
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[LIFT].part.ACC_MSEC >> 8;		//25
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[LIFT].part.ACC_MSEC;
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[LIFT].part.DEC_MSEC >> 8;		//27
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[LIFT].part.DEC_MSEC;			
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[LIFT].part.JK_TIME >> 8;							//29
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[LIFT].part.JK_TIME;								//30
			
			if(flg_LiftParaChg){
				if(flg_LiftParaState){
					MDX61B.CONTROL1[LIFT].bit.RQST_READ = 0;
					MDX61B.CONTROL1[LIFT].bit.RQST_WRITE = 0;
					
					GcpTxBuf2[txcnt++] = 0;			// Para Main Index			//31
					GcpTxBuf2[txcnt++] = 0;										//32
					GcpTxBuf2[txcnt++] = 0;			// Para Sub Index			//33
					GcpTxBuf2[txcnt++] = 0;										//34
					GcpTxBuf2[txcnt++] = 0;			// Para Write Val High  	//35
					GcpTxBuf2[txcnt++] = 0;										//36
					GcpTxBuf2[txcnt++] = 0;			// Para Write Val Low 		//37
					GcpTxBuf2[txcnt++] = 0;										//38
				}
				else{
					// Continue 재전송
					txcnt += 8;
				}
			}
			else{
				txcnt += 8;
				for(int i = 0; i < 100; i++){			// Loop ParaMeter Count
					if(paraTypeArray[LIFT][i].flgParaReq){
							MDX61B.CONTROL1[LIFT].bit.RQST_READ = paraTypeArray[LIFT][i].flgParaReq ;				// 하위 
							MDX61B.CONTROL1[LIFT].bit.RQST_WRITE = paraTypeArray[LIFT][i].flgParaReq >> 1;			// 상위
							
 							GcpTxBuf2[txcnt-8] = paraTypeArray[LIFT][i].idxMainPara >> 8;	//31// Para Main Index
 							GcpTxBuf2[txcnt-7] = paraTypeArray[LIFT][i].idxMainPara;		//32
 							GcpTxBuf2[txcnt-6] = paraTypeArray[LIFT][i].idxSubPara >> 8;	//33// Para Sub Index
 							GcpTxBuf2[txcnt-5] = paraTypeArray[LIFT][i].idxSubPara;			//34
 							GcpTxBuf2[txcnt-4] = paraTypeArray[LIFT][i].wParaVal >> 24;		//35// Para Write Val High  
 							GcpTxBuf2[txcnt-3] = paraTypeArray[LIFT][i].wParaVal >> 16;		//36
 							GcpTxBuf2[txcnt-2] = paraTypeArray[LIFT][i].wParaVal >> 8;		//37		// Para Write Val Low 
 							GcpTxBuf2[txcnt-1] = paraTypeArray[LIFT][i].wParaVal;			//38
 							flg_LiftParaChg = true;
 							break;
					}
				}
			}
			
//------------------------ Reference Offset Change Step-------------------------------		
            if(flgChangeOffset[LIFT]){
                if(*pPosiOffset[LIFT] > 0){
                    if(pOldPosiOffset[LIFT] != *pPosiOffset[LIFT]){			// Lift Offset Not Equal  -- Need to Reference Write
                        MDX61B.CONTROL1[LIFT].bit.MODE_SEL = LIFT_AUTO_MODE;			// Operation Mode Reset    High :0, Low : 0 
                        MDX61B.CONTROL1[LIFT].bit.START = 0;							// Start Bit OFF    
                        GcpTxBuf2[txcnt++] = *pPosiOffset[LIFT] >> 24;						//71
                        GcpTxBuf2[txcnt++] = *pPosiOffset[LIFT] >> 16;						//
                        GcpTxBuf2[txcnt++] = *pPosiOffset[LIFT] >> 8;						//
                        GcpTxBuf2[txcnt++] = *pPosiOffset[LIFT];							//
                    }
                    else{
                        MDX61B.CONTROL1[LIFT].bit.MODE_SEL = LIFT_REF_MODE;			// Zero Operation Mode Set    High :1, Low : 0 
                        MDX61B.CONTROL1[LIFT].bit.START = 1;							// Start Bit ON
                        txcnt += 4;
    //                     GcpTxBuf2[txcnt++] = 0;						//71
    // 					GcpTxBuf2[txcnt++] = 0;						//
    // 					GcpTxBuf2[txcnt++] = 0;						//
    // 					GcpTxBuf2[txcnt++] = 0;							//
                    }
                }
                else{
                    GcpTxBuf2[txcnt++] = 0;						//71
                    GcpTxBuf2[txcnt++] = 0;						//
                    GcpTxBuf2[txcnt++] = 0;						//
                    GcpTxBuf2[txcnt++] = 0;							//
                }
            }
            else{
                GcpTxBuf2[txcnt++] = 0;						//71
                GcpTxBuf2[txcnt++] = 0;						//
                GcpTxBuf2[txcnt++] = 0;						//
                GcpTxBuf2[txcnt++] = 0;							//
            }

            
// 			if(!flgChangeOffset[LIFT]){
// 				if(pOldPosiOffset[LIFT] != *pPosiOffset[LIFT] && pOldPosiOffset[LIFT]!= -1){			// Lift Offset Not Equal  -- Need to Reference Write
// 					flgChangeOffset[LIFT] = true;
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[LIFT] >> 24;						//39
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[LIFT] >> 16;						//40
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[LIFT] >> 8;						//41
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[LIFT];							//42
// 				}
// 				else{																																			// 0 is not Write
// 					GcpTxBuf2[txcnt++] = 0;						//39
// 					GcpTxBuf2[txcnt++] = 0;						//40
// 					GcpTxBuf2[txcnt++] = 0;						//41
// 					GcpTxBuf2[txcnt++] = 0;							//42
// 				}
// 			}
// 			else{
// 				if(pOldPosiOffset[LIFT] == *pPosiOffset[LIFT]){			// Lift Offset Write Finished
// 					MDX61B.CONTROL1[LIFT].bit.MODE_SEL = LIFT_REF_MODE;			// Zero Operation Mode Set    High :1, Low : 0 
// 					MDX61B.CONTROL1[LIFT].bit.START = 1;							// Start Bit ON
// 					
// 					GcpTxBuf2[txcnt++] = 0;						//39
// 					GcpTxBuf2[txcnt++] = 0;						//40
// 					GcpTxBuf2[txcnt++] = 0;						//41
// 					GcpTxBuf2[txcnt++] = 0;							//42
// 				}
// 				else{																																														// Write Retry
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[LIFT] >> 24;						//39
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[LIFT] >> 16;						//40
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[LIFT] >> 8;						//41
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[LIFT];							//42
// 				}
// 			}
//-------------------------------------------------------------------------------------------				
			
			// 조건에 따른 컨트롤 비트 변경
			GcpTxBuf2[paraIdx] = MDX61B.CONTROL1[LIFT].part.CONTROL >> 8;	//17  컨트롤 비트 상위 8~15	
			GcpTxBuf2[paraIdx+1] = MDX61B.CONTROL1[LIFT].part.CONTROL;		//			 컨트롤 비트 하위 0~7  - 파라미터 요청 플래그 적용
			
			GcpTxBuf2[txcnt++] = *pPositionGain[LIFT] >> 24;					//43   Gain 값의 경우 0입력을 방지하기 위하여 항상 써둠
			GcpTxBuf2[txcnt++] = *pPositionGain[LIFT] >> 16;					//44
			GcpTxBuf2[txcnt++] = *pPositionGain[LIFT] >> 8;						//45
			GcpTxBuf2[txcnt++] = *pPositionGain[LIFT];
			
			GcpTxBuf2[txcnt++] = MDX_DATA_List[LIFT][MDX_ITEM_LAG_ERR].Value >> 8;//47
			GcpTxBuf2[txcnt++] = MDX_DATA_List[LIFT][MDX_ITEM_LAG_ERR].Value;		//48
			
			
		//---------------------Write TRAV1 Parameter 16Word(32Byte)---------------				
			paraIdx = txcnt;
			txcnt +=2 ;
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[TRAV1].part.POSITION >> 24;	//51
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[TRAV1].part.POSITION >> 16;	//52
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[TRAV1].part.POSITION >> 8;		//53
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[TRAV1].part.POSITION;			//54
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[TRAV1].part.SPEED >> 8;		//55
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[TRAV1].part.SPEED;
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[TRAV1].part.ACC_MSEC >> 8;		//57
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[TRAV1].part.ACC_MSEC;
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[TRAV1].part.DEC_MSEC >> 8;		//59
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[TRAV1].part.DEC_MSEC;
			//RHS230214
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[TRAV1].part.JK_TIME >> 8;		//61
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[TRAV1].part.JK_TIME;
			
			
//			GcpTxBuf2[txcnt++] = JerkTime[TRAV1] >> 8;							//61
//			GcpTxBuf2[txcnt++] = JerkTime[TRAV1];								//62
	
			if(flg_Trav1ParaChg){
				if(flg_Trav1ParaState){
					MDX61B.CONTROL1[TRAV1].bit.RQST_READ = 0;
					MDX61B.CONTROL1[TRAV1].bit.RQST_WRITE = 0;
					
					GcpTxBuf2[txcnt++] = 0;			// Para Main Index			//63
					GcpTxBuf2[txcnt++] = 0;
					GcpTxBuf2[txcnt++] = 0;			// Para Sub Index			//65
					GcpTxBuf2[txcnt++] = 0;
					GcpTxBuf2[txcnt++] = 0;			// Para Write Val High  	//67
					GcpTxBuf2[txcnt++] = 0;
					GcpTxBuf2[txcnt++] = 0;			// Para Write Val Low 		//69
					GcpTxBuf2[txcnt++] = 0;										//70
				}
				else{
					// Continue 재전송
					txcnt += 8;
				}
			}
			else{
				txcnt += 8;
				for(int i = 0; i < 100; i++){			// Loop ParaMeter Count
					if(paraTypeArray[TRAV1][i].flgParaReq){
 							MDX61B.CONTROL1[TRAV1].bit.RQST_READ = paraTypeArray[TRAV1][i].flgParaReq ;				// 하위 
							MDX61B.CONTROL1[TRAV1].bit.RQST_WRITE = paraTypeArray[TRAV1][i].flgParaReq >> 1;			// 상위
							
 							GcpTxBuf2[txcnt-8] = paraTypeArray[TRAV1][i].idxMainPara >> 8;	//63// Para Main Index
 							GcpTxBuf2[txcnt-7] = paraTypeArray[TRAV1][i].idxMainPara;		//64
 							GcpTxBuf2[txcnt-6] = paraTypeArray[TRAV1][i].idxSubPara >> 8;	//65// Para Sub Index
 							GcpTxBuf2[txcnt-5] = paraTypeArray[TRAV1][i].idxSubPara;			//66
 							GcpTxBuf2[txcnt-4] = paraTypeArray[TRAV1][i].wParaVal >> 24;		//67// Para Write Val High  
 							GcpTxBuf2[txcnt-3] = paraTypeArray[TRAV1][i].wParaVal >> 16;		//68
 							GcpTxBuf2[txcnt-2] = paraTypeArray[TRAV1][i].wParaVal >> 8;		//69		// Para Write Val Low 
 							GcpTxBuf2[txcnt-1] = paraTypeArray[TRAV1][i].wParaVal;			//70
 							flg_Trav1ParaChg = true;
 							break;
					}
				}
			}
			
//------------------------ Reference Offset Change Step-------------------------------	
            if(flgChangeOffset[TRAV1]){
                if(*pPosiOffset[TRAV1] > 0){
                    if(pOldPosiOffset[TRAV1] != *pPosiOffset[TRAV1]){			// TRAV1 Offset Not Equal  -- Need to Reference Write
                        MDX61B.CONTROL1[TRAV1].bit.MODE_SEL = TRAV1_AUTO_MODE;			// Operation Mode Reset    High :0, Low : 0 
                        MDX61B.CONTROL1[TRAV1].bit.START = 0;							// Start Bit OFF
                        GcpTxBuf2[txcnt++] = *pPosiOffset[TRAV1] >> 24;						//71
                        GcpTxBuf2[txcnt++] = *pPosiOffset[TRAV1] >> 16;						//
                        GcpTxBuf2[txcnt++] = *pPosiOffset[TRAV1] >> 8;						//
                        GcpTxBuf2[txcnt++] = *pPosiOffset[TRAV1];							//
                    }
                    else{
                        MDX61B.CONTROL1[TRAV1].bit.MODE_SEL = TRAV1_REF_MODE;			// Zero Operation Mode Set    High :1, Low : 0 
                        MDX61B.CONTROL1[TRAV1].bit.START = 1;							// Start Bit ON
                        txcnt += 4;
    //                     GcpTxBuf2[txcnt++] = 0;						//71
    // 					GcpTxBuf2[txcnt++] = 0;						//
    // 					GcpTxBuf2[txcnt++] = 0;						//
    // 					GcpTxBuf2[txcnt++] = 0;							//
                    }
                }
                else{
                    GcpTxBuf2[txcnt++] = 0;						//71
                    GcpTxBuf2[txcnt++] = 0;						//
                    GcpTxBuf2[txcnt++] = 0;						//
                    GcpTxBuf2[txcnt++] = 0;							//
                }
            }
            else{
                GcpTxBuf2[txcnt++] = 0;						//71
                GcpTxBuf2[txcnt++] = 0;						//
                GcpTxBuf2[txcnt++] = 0;						//
                GcpTxBuf2[txcnt++] = 0;							//
            }
            
// 			if(!flgChangeOffset[TRAV1]){
// 				if(pOldPosiOffset[TRAV1] != *pPosiOffset[TRAV1] && pOldPosiOffset[TRAV1]!= -1){			// Lift Offset Not Equal  -- Need to Reference Write
// 					flgChangeOffset[TRAV1] = true;
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[TRAV1] >> 24;						//71
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[TRAV1] >> 16;						//
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[TRAV1] >> 8;						//
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[TRAV1];							//
// 				}
// 				else{																																			// 0 is not Write
// 					GcpTxBuf2[txcnt++] = 0;						//71
// 					GcpTxBuf2[txcnt++] = 0;						//
// 					GcpTxBuf2[txcnt++] = 0;						//
// 					GcpTxBuf2[txcnt++] = 0;							//
// 				}
// 			}
// 			else{
// 				if(pOldPosiOffset[TRAV1] == *pPosiOffset[TRAV1]){			// Lift Offset Write Finished
// 					MDX61B.CONTROL1[TRAV1].bit.MODE_SEL = TRAV1_REF_MODE;			// Zero Operation Mode Set    High :1, Low : 0 
// 					MDX61B.CONTROL1[TRAV1].bit.START = 1;							// Start Bit ON
// 					
// 					GcpTxBuf2[txcnt++] = 0;						//71
// 					GcpTxBuf2[txcnt++] = 0;						//
// 					GcpTxBuf2[txcnt++] = 0;						//
// 					GcpTxBuf2[txcnt++] = 0;							//
// 				}
// 				else{																																														// Write Retry
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[TRAV1] >> 24;						//71
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[TRAV1] >> 16;						//
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[TRAV1] >> 8;						//
// 					GcpTxBuf2[txcnt++] = *pPosiOffset[TRAV1];							//
// 				}
// 			}
//-------------------------------------------------------------------------------------------				
			
			
			// 조건에 따른 컨트롤 비트 변경
			GcpTxBuf2[paraIdx] = MDX61B.CONTROL1[TRAV1].part.CONTROL >> 8;		//49
			GcpTxBuf2[paraIdx+1] = MDX61B.CONTROL1[TRAV1].part.CONTROL;			//50
			
		
			GcpTxBuf2[txcnt++] = *pPositionGain[TRAV1] >> 24;					//75
			GcpTxBuf2[txcnt++] = *pPositionGain[TRAV1] >> 16;					//76
			GcpTxBuf2[txcnt++] = *pPositionGain[TRAV1] >> 8;					//77
			GcpTxBuf2[txcnt++] = *pPositionGain[TRAV1];							//78
			
			GcpTxBuf2[txcnt++] = MDX_DATA_List[TRAV1][MDX_ITEM_LAG_ERR].Value >> 8;	//79
			GcpTxBuf2[txcnt++] = MDX_DATA_List[TRAV1][MDX_ITEM_LAG_ERR].Value;		//80
			
			
		//---------------------Write FORK1 Parameter 12Word(24Byte)---------------					
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[FORK1].part.CONTROL >> 8;		//81
			paraIdx = txcnt;
			txcnt++;
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[FORK1].part.POSITION >> 24;	//83
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[FORK1].part.POSITION >> 16;
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[FORK1].part.POSITION >> 8;		//85
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[FORK1].part.POSITION;
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[FORK1].part.SPEED >> 8;		//87
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[FORK1].part.SPEED;
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[FORK1].part.ACC_MSEC >> 8;		//73
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[FORK1].part.ACC_MSEC;
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[FORK1].part.DEC_MSEC >> 8;		//75
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[FORK1].part.DEC_MSEC;

			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[FORK1].part.JK_TIME >> 8;		//77
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[FORK1].part.JK_TIME;

//			GcpTxBuf2[txcnt++] = JerkTime[FORK1] >> 8;							//77
//			GcpTxBuf2[txcnt++] = JerkTime[FORK1];
			
			if(flg_Fork1ParaChg){
				if(flg_Fork1ParaState){
					MDX61B.CONTROL1[FORK1].bit.RQST_READ = 0;
					MDX61B.CONTROL1[FORK1].bit.RQST_WRITE = 0;
					
					GcpTxBuf2[txcnt++] = 0;			// Para Main Index			//81
					GcpTxBuf2[txcnt++] = 0;
					GcpTxBuf2[txcnt++] = 0;			// Para Sub Index			//83
					GcpTxBuf2[txcnt++] = 0;
					GcpTxBuf2[txcnt++] = 0;			// Para Write Val High  	//85
					GcpTxBuf2[txcnt++] = 0;
					GcpTxBuf2[txcnt++] = 0;			// Para Write Val Low 		//87
					GcpTxBuf2[txcnt++] = 0;
				}
				else{
					// Continue 재전송
					txcnt += 8;
				}
			}
			else{
				txcnt += 8;
				for(int i = 0; i < 100; i++){			// Loop ParaMeter Count
					if(paraTypeArray[FORK1][i].flgParaReq){
							MDX61B.CONTROL1[FORK1].bit.RQST_READ = paraTypeArray[FORK1][i].flgParaReq ;				// 하위 
							MDX61B.CONTROL1[FORK1].bit.RQST_WRITE = paraTypeArray[FORK1][i].flgParaReq >> 1;			// 상위
							
							GcpTxBuf2[txcnt-8] = paraTypeArray[FORK1][i].idxMainPara >> 8;		//79	// Para Main Index
							GcpTxBuf2[txcnt-7] = paraTypeArray[FORK1][i].idxMainPara;
							GcpTxBuf2[txcnt-6] = paraTypeArray[FORK1][i].idxSubPara >> 8;		//81	// Para Sub Index
							GcpTxBuf2[txcnt-5] = paraTypeArray[FORK1][i].idxSubPara;
							GcpTxBuf2[txcnt-4] = paraTypeArray[FORK1][i].wParaVal >> 24;			//83	// Para Write Val High  
							GcpTxBuf2[txcnt-3] = paraTypeArray[FORK1][i].wParaVal >> 16;
							GcpTxBuf2[txcnt-2] = paraTypeArray[FORK1][i].wParaVal >> 8;			//85	// Para Write Val Low 
							GcpTxBuf2[txcnt-1] = paraTypeArray[FORK1][i].wParaVal;
							flg_Fork1ParaChg = true;
							break;
					}
				}
			}
			
			GcpTxBuf2[paraIdx] = MDX61B.CONTROL1[FORK1].part.CONTROL;			//50
			
			GcpTxBuf2[txcnt++] = 0;						// 87    FORK REF Offset site  NONE
			GcpTxBuf2[txcnt++] = 0;						// 88
			GcpTxBuf2[txcnt++] = 0;						// 89
			GcpTxBuf2[txcnt++] = 0;						// 90
			
			GcpTxBuf2[txcnt++] = *pPositionGain[FORK] >> 24;					//91
			GcpTxBuf2[txcnt++] = *pPositionGain[FORK] >> 16;					//92
			GcpTxBuf2[txcnt++] = *pPositionGain[FORK] >> 8;					//93
			GcpTxBuf2[txcnt++] = *pPositionGain[FORK];							//94
			
			GcpTxBuf2[txcnt++] = MDX_DATA_List[FORK][MDX_ITEM_LAG_ERR].Value >> 8;	//95
			GcpTxBuf2[txcnt++] = MDX_DATA_List[FORK][MDX_ITEM_LAG_ERR].Value;		//96
			
			
		/*	
		//---------------------Write FORK2 Parameter 12Word(24Byte)---------------					
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[FORK2].part.CONTROL >> 8;			//89
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[FORK2].part.CONTROL;
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[FORK2].part.POSITION >> 24;		//91
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[FORK2].part.POSITION >> 16;
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[FORK2].part.POSITION >> 8;
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL1[FORK2].part.POSITION;
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[FORK2].part.SPEED >> 8;			//95
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[FORK2].part.SPEED;
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[FORK2].part.ACC_MSEC >> 8;			//97
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[FORK2].part.ACC_MSEC;
			
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[FORK2].part.DEC_MSEC >> 8;			//99
			GcpTxBuf2[txcnt++] = MDX61B.CONTROL2[FORK2].part.DEC_MSEC;
			
			GcpTxBuf2[txcnt++] = JerkTime[FORK2] >> 8;								//101
			GcpTxBuf2[txcnt++] = JerkTime[FORK2];

			if(flg_Fork2ParaChg){
				if(flg_Fork2ParaState){
					GcpTxBuf2[txcnt++] = 0;				// Para Request				//103
					GcpTxBuf2[txcnt++] = 0;
					GcpTxBuf2[txcnt++] = 0;				// Para Main Index			//105
					GcpTxBuf2[txcnt++] = 0;
					GcpTxBuf2[txcnt++] = 0;				// Para Sub Index			//107
					GcpTxBuf2[txcnt++] = 0;
					GcpTxBuf2[txcnt++] = 0;				// Para Write Val High  	//109
					GcpTxBuf2[txcnt++] = 0;
					GcpTxBuf2[txcnt++] = 0;				// Para Write Val Low 		//111
					GcpTxBuf2[txcnt++] = 0;											//112
				}
				else{
					// Continue 재전송
				}
			}
			else{
				for(int i = 0; i < 100; i++){			// Loop ParaMeter Count
					if(paraDef[i].flgParaReq){
						if(paraDef[i].type == FORK2){
							GcpTxBuf2[txcnt++] = 0;									//103	// Para Request			
							GcpTxBuf2[txcnt++] = paraDef[i].opType;
							GcpTxBuf2[txcnt++] = paraDef[i].idxMainPara >> 8;		//105	// Para Main Index
							GcpTxBuf2[txcnt++] = paraDef[i].idxMainPara;
							GcpTxBuf2[txcnt++] = paraDef[i].idxSubPara >> 8;		//107	// Para Sub Index
							GcpTxBuf2[txcnt++] = paraDef[i].idxSubPara;
							GcpTxBuf2[txcnt++] = paraDef[i].wParaVal >> 24;			//109	// Para Write Val High  
							GcpTxBuf2[txcnt++] = paraDef[i].wParaVal >> 16;
							GcpTxBuf2[txcnt++] = paraDef[i].wParaVal >> 8;			//111	// Para Write Val Low 
							GcpTxBuf2[txcnt++] = paraDef[i].wParaVal;				//112
							flg_Fork2ParaChg = true;
							break;
						}
					}
				}
			}
			*/
			length = txcnt;
			GcpTxBuf2[lenIdx] = (txcnt-6) >> 8;  		//4	// Length
			GcpTxBuf2[lenIdx+1] = (txcnt-6);				//5
			
			break;
	}
	
	tcp_mbSendData((void*)GcpTxBuf2, length);
	return 0;
}

void SetModbusParameter (uint32_t INV, uint32_t ITEM)
{   
    switch (SetModbusParaStep)
    {
        case    0 :
            MCU_DO.bit.LIHB = 0;
            MCU_DO.bit.T1IHB = 0;
            MCU_DO.bit.T2IHB = 0;
            MCU_DO.bit.F1IHB = 0;
            MCU_DO.bit.F2IHB = 0;
		
            flg_InvParaChg = 1;
            SetModbusParaStep = 1;
            break;
        
        case    1 :
            if (ITEM == 0xFFFF)     // 전체 쓰기
            {
                switch (INV)
                {
                    case    0 :     // LIFT
                        for (int32_t i = 1; i <= 20 ; i++)          //1~20 까지 (13제외) 
                        {
													if(i != 13){ // 13번 JerkTime 2 제외  - EMG_RAMP_T24 까지
														paraTypeArray[INV][i].wParaVal = MDX_DATA_List[INV][i].Value;
														paraTypeArray[INV][i].flgParaReq = 2;
														paraTypeArray[INV][i].retryCnt = 5;
													}
                        }                   
                        // LIFT REFERENCE OFFSET    
//                         if (*pCtrlType[LIFT] == 0)
//                         {
// 													paraTypeArray[LIFT][MDX_ITEM_REFERENCE_OFFSET].wParaVal = MDX_DATA_List[LIFT][MDX_ITEM_REFERENCE_OFFSET].Value;
// 													paraTypeArray[LIFT][MDX_ITEM_REFERENCE_OFFSET].flgParaReq = 2;
// 													paraTypeArray[LIFT][MDX_ITEM_REFERENCE_OFFSET].retryCnt = 5;
//                         }
                        break;
                    case    1 :     // TRAV1
                        for (int32_t i = 1; i <= 20 ; i++)    // 
                        {
													if(i != 13){ // 13번 JerkTime 2 제외  - EMG_RAMP_T24 까지
														paraTypeArray[INV][i].wParaVal = MDX_DATA_List[INV][i].Value;
														paraTypeArray[INV][i].flgParaReq = 2;
														paraTypeArray[INV][i].retryCnt = 5;
													}
                        }
#ifdef  __USE_MDX_FK                        
                        /*RHS210610	for (int32_t i = 21; i <= 26 ; i++)
                        {
                            InvParameterWriteVerify(MDX_DATA_List[TRAV1][i].Index, (ID_INV2), MDX_DATA_List[TRAV1][i].Value, WRITE_PARA + ((MDX_DATA_List[TRAV1][i].DataLength - 1) << 4));
                        }*/
#endif                        
                        break;
                    case    0xF :   // LIFT + TRAV1
                        for (int32_t i = 1; i <= 20 ; i++)
                        {
													if(i != 13){ // 13번 JerkTime 2 제외  - EMG_RAMP_T24 까지
														paraTypeArray[LIFT][i].wParaVal = MDX_DATA_List[LIFT][i].Value;
														paraTypeArray[LIFT][i].flgParaReq = 2;
														paraTypeArray[LIFT][i].retryCnt = 5;
														
														paraTypeArray[TRAV1][i].wParaVal = MDX_DATA_List[TRAV1][i].Value;
														paraTypeArray[TRAV1][i].flgParaReq = 2;
														paraTypeArray[TRAV1][i].retryCnt = 5;
													}
                        }
#ifdef  __USE_MDX_FK                        
                        /*RHS210610 for (int32_t i = 21; i <= 26 ; i++)
                        {
                            InvParameterWriteVerify(MDX_DATA_List[TRAV1][i].Index, (ID_INV2), MDX_DATA_List[TRAV1][i].Value, WRITE_PARA + ((MDX_DATA_List[TRAV1][i].DataLength - 1) << 4));
                        }*/
#endif
                        // LIFT REFERENCE OFFSET
// 												if (*pCtrlType[LIFT] == 0)
//                         {
// 													paraTypeArray[LIFT][MDX_ITEM_REFERENCE_OFFSET].wParaVal = MDX_DATA_List[LIFT][MDX_ITEM_REFERENCE_OFFSET].Value;
// 													paraTypeArray[LIFT][MDX_ITEM_REFERENCE_OFFSET].flgParaReq = 2;
// 													paraTypeArray[LIFT][MDX_ITEM_REFERENCE_OFFSET].retryCnt = 5;
//                         }
                        break;
                }
            }
            else        // 선택 쓰기
            {
                switch (ITEM)
                {
                    
                    case    MDX_ITEM_RAMP_T11_DOWN_CW :
                    case    MDX_ITEM_RAMP_T11_DOWN_CCW :
												paraTypeArray[INV][MDX_ITEM_RAMP_T11_DOWN_CW].wParaVal = MDX_DATA_List[INV][MDX_ITEM_RAMP_T11_DOWN_CW].Value;
												paraTypeArray[INV][MDX_ITEM_RAMP_T11_DOWN_CW].flgParaReq = 2;
												paraTypeArray[INV][MDX_ITEM_RAMP_T11_DOWN_CW].retryCnt = 5;
												paraTypeArray[INV][MDX_ITEM_RAMP_T11_DOWN_CCW].wParaVal = MDX_DATA_List[INV][MDX_ITEM_RAMP_T11_DOWN_CCW].Value;
												paraTypeArray[INV][MDX_ITEM_RAMP_T11_DOWN_CCW].flgParaReq = 2;
												paraTypeArray[INV][MDX_ITEM_RAMP_T11_DOWN_CCW].retryCnt = 5;
                        break;
                    case    MDX_ITEM_STOP_RAMP_T13 :
                    case    MDX_ITEM_EMG_RAMP_T14 :
												paraTypeArray[INV][MDX_ITEM_STOP_RAMP_T13].wParaVal = MDX_DATA_List[INV][MDX_ITEM_STOP_RAMP_T13].Value;
												paraTypeArray[INV][MDX_ITEM_STOP_RAMP_T13].flgParaReq = 2;
												paraTypeArray[INV][MDX_ITEM_STOP_RAMP_T13].retryCnt = 5;
												paraTypeArray[INV][MDX_ITEM_EMG_RAMP_T14].wParaVal = MDX_DATA_List[INV][MDX_ITEM_EMG_RAMP_T14].Value;
												paraTypeArray[INV][MDX_ITEM_EMG_RAMP_T14].flgParaReq = 2;
												paraTypeArray[INV][MDX_ITEM_EMG_RAMP_T14].retryCnt = 5;
                        break;
                    case    MDX_ITEM_BIN_DI04 :
                    case    MDX_ITEM_BIN_DI05 :
												paraTypeArray[LIFT][MDX_ITEM_BIN_DI05].wParaVal = MDX_DATA_List[LIFT][MDX_ITEM_BIN_DI05].Value;
												paraTypeArray[LIFT][MDX_ITEM_BIN_DI05].flgParaReq = 2;
												paraTypeArray[LIFT][MDX_ITEM_BIN_DI05].retryCnt = 5;
												paraTypeArray[TRAV1][MDX_ITEM_BIN_DI05].wParaVal = MDX_DATA_List[TRAV1][MDX_ITEM_BIN_DI05].Value;
												paraTypeArray[TRAV1][MDX_ITEM_BIN_DI05].flgParaReq = 2;
												paraTypeArray[TRAV1][MDX_ITEM_BIN_DI05].retryCnt = 5;
                        break;
                    default :
                        if(INV == FORK1)
												{
													paraTypeArray[FORK1][ITEM].wParaVal = MDX_DATA_List[FORK1][ITEM].Value;
													paraTypeArray[FORK1][ITEM].flgParaReq = 2;
													paraTypeArray[FORK1][ITEM].retryCnt = 5;
													
													paraTypeArray[FORK2][ITEM].wParaVal = MDX_DATA_List[FORK2][ITEM].Value;
													paraTypeArray[FORK2][ITEM].flgParaReq = 2;
													paraTypeArray[FORK2][ITEM].retryCnt = 5;
												}
												else
												{
													paraTypeArray[INV][ITEM].wParaVal = MDX_DATA_List[INV][ITEM].Value;
													paraTypeArray[INV][ITEM].flgParaReq = 2;						
													paraTypeArray[INV][ITEM].retryCnt = 5;
												}					
                        break;
                }
            }
            SetModbusParaStep = 2;
            break;
        
        case    2 :    
            MCU_DO.bit.LIHB = 1;
            MCU_DO.bit.T1IHB = 1;
            MCU_DO.bit.T2IHB = 1;
			MCU_DO.bit.F1IHB = 1;	//RHS210328
			MCU_DO.bit.F2IHB = 1;
            flg_InvParaChg = 0;
            SetMdxParaItem = 0;
            SetModbusParaStep = 0;
            break;
    }
}







//-------------------------------------------Control Udp Protocol Parse------------------------------

void CommContProc(void)
{
	uint32_t i;
	uint8_t  GcpCommBcc = 0;
	
	uint16_t crc = 0;
	
	if(curContRx < 17){				// Packet Count 18개 미만일 경우 에러 (조건은 배열 index라 -1 인 것임)
		// DATA LENGTH ERROR
		return;
	}
  else if (!((ContRxBuf[0] == 0x16) && (ContRxBuf[1] == 0x16) && 
	  (ContRxBuf[2] == 0x16) &&(ContRxBuf[3] == 0x16) && (ContRxBuf[curContRx] == 0xF5)))
	{
		//GcpRspCode = GCP_HEADER_ERR;
		return;
	}
	else
	{
		crc = ((uint16_t)ContRxBuf[curContRx-2] << 8) + ContRxBuf[curContRx-1];			// CRC 2BYTE
		if(crc != crc16_ccitt(ContRxBuf+4,curContRx-6)){    // Start Byte = buf + 4(Stx Header 4byte), len = syn(4)+CRC+ETX [6 byte]
			//GcpRspCode = GCP_CMDMSG_ERR;
			return;
		}
		else{
			if(!(ContRxBuf[6] == 0x60 && ContRxBuf[7] == *pScId)){
				// DST ID ERR
				return;
			}
			else{
				ContTxBuf[0] = 0x16;    					// 0 SYN
				ContTxBuf[1] = 0x16;    					// 1 SYN
				ContTxBuf[2] = 0x16;    					// 2 SYN
				ContTxBuf[3] = 0x16;    					// 3 SYN
				ContTxBuf[4] = 0x60;							// 4 SRC ID (SC : 0x60)
				ContTxBuf[5] = (uint8_t)*pScId;		// 5 SRC ID (SC ID)
				ContTxBuf[6] = ContRxBuf[4];			// 6 DST ID 	(recv return)
				ContTxBuf[7] = ContRxBuf[5];			// 7 DST ID 	(recv return)
				ContTxBuf[8] = ContRxBuf[8];			// 8 Sequence (recv return)
				ContTxBuf[9] = ContRxBuf[9];			// 9 Bypass1 	(recv return)
				ContTxBuf[10] = ContRxBuf[10];		// 10 Bypass2 (recv return)
				ContTxBuf[11] = ContRxBuf[11] + 0x80;		// 11 Command (recv + 0x80 return)
				
				// Command Parse Step
				uint16_t length = ((uint16_t)ContRxBuf[13] << 8) + ContRxBuf[12];
				uint16_t sendCnt = 0;
				uint16_t crc = 0;
				
				switch(ContRxBuf[11]){
					case 0x01:{
						if(length != 12){
							// Data Length Error
							return;
						}
						else{
							length = 12;		// Data Length
							ContTxBuf[12] = 0x0C; // Data Length Low
							ContTxBuf[13] = 0x00; // Data Length High
							ContTxBuf[14] = 0x01; // For Test
							ContTxBuf[15] = 0x00; // For Test
							for(int i = 0; i < 10; i++){
								ContTxBuf[i+16] = 0x00;		// Reserved 
							}
							sendCnt = length+17;
							
							crc = crc16_ccitt(ContTxBuf+4,sendCnt-7);
							ContTxBuf[sendCnt-3] = crc >> 8;
							ContTxBuf[sendCnt-2] = crc;
							ContTxBuf[sendCnt-1] = 0xF5;
							udp_control_send(sendCnt);
						}
					}
						break;
// 					case 0x00:
// 						length = 12;		// Data Length
// 						break;
				}
			}
		}
	}
	
	curContRx = 0;
	flgContRx = 0;
}


uint16_t crc16_ccitt(uint8_t *buf, int len)
{
 register int counter;
 register uint16_t crc = 0;
 for( counter = 0; counter < len; counter++)
  crc = (crc<<8) ^ crc16tab[((crc>>8) ^ *buf++)&0x00FF];
 return crc;
}


