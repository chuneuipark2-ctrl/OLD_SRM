#ifndef	_COMM_GCP_H_
#define	COMM_GCP_H_

#include    "base.h"

#define GCPTXBUF_SIZE           1024    //hsh180702
#define GCPRXBUF_SIZE           256

#define	ASC_HEX_ERR			    0xFF

#define GCP_NORMAL_RESPONSE     0
#define GCP_HEADER_ERR          1
#define GCP_UNACCEPTABLE        2
#define GCP_TEXT_OVER           3
#define GCP_DUPLICATE           8
#define GCP_SEQNUM_ERR          9
#define GCP_CMDRANGE_ERR        10
#define GCP_CMDMSG_ERR          11


#define PARA_UNLOCK_FORCEMODE     0
#define PARA_LOCK_FORCEMODE          1


#define CMD_CA                  0x4341  
#define CMD_B1                  0x4231  
#define CMD_B2                  0x4232
#define CMD_B3                  0x4233
#define CMD_B4                  0x4234
#define CMD_B5                  0x4235
#define CMD_B6                  0x4236
#define CMD_B7                  0x4237
#define CMD_C1                  0x4331
#define CMD_C2                  0x4332
#define CMD_C3                  0x4333
#define CMD_C4                  0x4334
#define CMD_C5                  0x4335
#define CMD_D1                  0x4431
#define CMD_D2                  0x4432
#define CMD_D3                  0x4433
#define CMD_D4                  0x4434
#define CMD_D5                  0x4435
#define CMD_D6                  0x4436
#define CMD_D7                  0x4437	//RHS220227
typedef union
{
	uint16_t RxHostStatus1;
	struct {
		uint16_t ManuSel		:1;		// 상위 호스트(지상반) 수동 KEY 선택
		uint16_t SautoSel		:1;		// 상위 호스트(지상반) 반자동 KEY 선택
		uint16_t OnLineSel  	:1;		// 상위 호스트(지상반) ON_LINE KEY 선택
	} bit;
} RxHostStat1;

typedef union
{
	uint16_t RxHostStatus2;
	struct {
		uint16_t EMS            :1;		// 상위 호스트(지상반) 비상 정지
		uint16_t RESET		    :1;		// 상위 호스트(지상반) 이상 리셋
		uint16_t BSTOP		    :1;		// 상위 호스트(지상반) 부저 정지	
		uint16_t SPON		    :1;		// 안전 플러그 동작
	} bit;
} RxHostStat2;

typedef union
{
    uint16_t RxDCommand;
    struct {
        uint16_t START          : 1;
        uint16_t DELETE         : 2;
        uint16_t GoHOME         : 1;
        uint16_t RESET          : 1;
		uint16_t FkGoHOME		: 1;	//RHS220227
    } bit;
} RxDCmd;


uint8_t ASC2HEX(uint8_t ASC);
uint8_t HEX2ASC(uint8_t HEX);
void    Dec_Calculation(int32_t Dec);
void    Gcp_Create(void);

void    CmdB1Execute(void);
void    CmdB2Execute(void);
void CmdB3Execute(void);
void CmdB4Execute(void);
void CmdB5Execute(void);
void CmdB6Execute(void);
void CmdB7Execute(void);
void CmdCAExecute(void);
void CmdC1Execute(void);
void CmdC2Execute(void);
void CmdC4Execute(void);
void CmdC5Execute(void);
void CmdD1Execute(void);
void CmdD2Execute(void);
void CmdD3Execute(void);
void CmdD4Execute(void);
void CmdD5Execute(void);
void CmdD6Execute(void);
void CmdD7Execute(void);		//RHS220227
void IhbRackCancle(void);
void IhbRackSet(void);
void SRackCancle(void);
void SRackSet(void);
void GcpResponse(uint32_t TYPE);
void CommGcpProc(void);
void CommContProc(void);
uint16_t crc16_ccitt(uint8_t *buf, int len);

//---- Modbus Function Define ------------------
uint16_t ModbusSendProc(uint8_t type, uint8_t paraNum);
void ModbusParseProc(void);
void InitParameteReference(void);
void SetParameterReference(uint8_t type, uint16_t idx, uint32_t idxAddress);
void SetModbusParameter (uint32_t INV, uint32_t ITEM);
extern uint16_t mbReadStartAddr;
extern uint16_t mbWriteStartAddr;
extern uint16_t mbReadWordCount;
extern uint16_t mbWriteWordCount;

extern  uint8_t   SendSeqNo[3];
extern	uint8_t		GcpTxBuf[GCPTXBUF_SIZE];
extern  uint8_t   GcpRxBuf[GCPRXBUF_SIZE];

extern  uint8_t   GcpRxBuf2[GCPRXBUF_SIZE];
extern 	uint8_t 	GcpTxBuf2[GCPRXBUF_SIZE];

extern uint8_t TsTxBuf[GCPRXBUF_SIZE];
extern uint8_t TsRxBuf[GCPRXBUF_SIZE];

extern  uint8_t 	ContRxBuf[GCPRXBUF_SIZE];
extern  uint8_t 	ContTxBuf[GCPRXBUF_SIZE];
extern uint32_t flgContRx;
extern  uint32_t    cntContRx;
extern  uint32_t    curContRx;

typedef struct
{
	uint8_t flgParaReq;			// Parameter Request Flag
	uint8_t  opType;
	bool writeChk;
	uint8_t  retryCnt;			// 동작 재시도 카운트
	uint16_t idxMainPara;			// Parameter Main Index
	uint16_t idxSubPara;			// Parameter Sub Index
	uint32_t wParaVal;			// Parameter Write Value
	uint32_t rParaVal;			// Parameter Read Value
} ParaChange_TypeDef;

extern int32_t	pOldPosiOffset[2];

extern bool flgChangeOffset[2];
extern bool oldChangeOffset[2];

extern ParaChange_TypeDef paraTypeArray[5][100];

extern  uint32_t    NitH, NitT, NitO;
extern  uint32_t    SeqNo, SeqNo_Old;
extern  uint32_t    GcpRspCode;
extern  uint32_t    flgGcpRx;
extern  uint32_t    cntGcpRx;

extern  uint32_t    cntGcpTx;
extern  uint32_t    SCCmd;
extern  RxHostStat1 RHS1;
extern  RxHostStat2	RHS2;
extern  RxDCmd      RDC;
extern 	uint16_t Comm_State;

extern  uint32_t    flgInvWrite;



#endif

