
#ifndef     _TS_H_
#define     _TS_H_

#include    "base.h"

union   CmdReg
{
    unsigned short int    all;         //01
    struct
    {
        unsigned short int  FWDLS       : 1;
        unsigned short int  FWDMS       : 1;
        unsigned short int  REVLS       : 1;
        unsigned short int  REVMS       : 1;
        unsigned short int  DNLS        : 1;
        unsigned short int  DNMS        : 1;
        unsigned short int  UPLS        : 1;
        unsigned short int  UPMS        : 1;
        unsigned short int  FK1L        : 1;
        unsigned short int  FK1R        : 1;
        unsigned short int  FK2L        : 1;
        unsigned short int  FK2R        : 1;
        unsigned short int  FKMODE_F    : 1;
        unsigned short int  FKMODE      : 2;        //hsh180411
        unsigned short int  FORCED      : 1;     
    }bit;
};



union   TsTunningCmdReg
{
    unsigned short int    all;         //02
    struct
    {
        unsigned short int  TRTUNNING   : 1;
        unsigned short int  rsvd1       : 3;
        unsigned short int  LTTUNNING   : 1;
        unsigned short int  rsvd        : 11;
    }bit;
};

union   TsFuncKeyReg
{
    unsigned short int    all;         //03
    struct
    {
        unsigned short int  START       :   1;
        unsigned short int  DEL         :   1;
        unsigned short int  GOHOME      :   1;
        unsigned short int  RESET       :   1;
        unsigned short int  FK1DEL      :   1;
        unsigned short int  FK2DEL      :   1;
        unsigned short int  FKGOHOME    :   1;
        unsigned short int  rsvd        :   9;
      }bit;
};
union IOSTAT8BITReg
{
    unsigned short int    all;           //05
    struct
    {
		unsigned short int  CVOK1	:1;
    	unsigned short int  CVOK2	:1;
    	unsigned short int  CVOK3	:1;
		unsigned short int  CVOK4	:1;
			
    	unsigned short int  CVOK5	:1;
		unsigned short int  CVOK6	:1;
    	unsigned short int  CVOK7	:1;
    	unsigned short int  CVOK8	:1;
			
    	unsigned short int  CVNO1	:1;
    	unsigned short int  CVNO2	:1;
    	unsigned short int  CVNO3	:1;
    	unsigned short int  CVNO4	:1;
			
    	unsigned short int  CVNO5	:1;
    	unsigned short int  CVNO6	:1;
    	unsigned short int  CVNO7	:1;
    	unsigned short int  CVNO8	:1;
		}bit;
};

union ERR1Reg
{
    unsigned short int    all;          //04
    struct
    {
    	unsigned short int  GrEMS     :1;		// 지상반 비상 정지
			unsigned short int  GrSPLG    :1;		// 지상반 안전플러그 동작
    	unsigned short int  LLdLEr    :1;		// Load Limit 검출
			unsigned short int  LRTEr     :1;		// 승강 Rope Tension 이상
			
			unsigned short int  LSTEr     :1;		// 승강 비상정지 (L/S 동작)
    	unsigned short int  TSTEr     :1;		// 주행 비상정지 (L/S 동작)
    	unsigned short int  LINVOEr   :1;		// 승강 인버터 출력 이상
    	unsigned short int  TINVOEr   :1;		// 주행 인버터 출력 이상
			
    	unsigned short int  GWEr      :1;		// 화물 가로폭 이탈 이상
			unsigned short int  GDHEr     :1;		// 화물 높이 세로폭 이탈 이상
    	unsigned short int  GDEr      :1;		// 화물 세로폭 이탈 이상
    	unsigned short int  GHEr      :1;		// 화물 높이 이탈 이상
			
			unsigned short int  GSzEr     :1;		// 화물사이즈 이상
    	unsigned short int  GEr       :1;		// 화물 이상
    	unsigned short int  FEErr     :1;		// Fork 끝단 센서 이상
    	unsigned short int  LDEr      :1;		// 승강 감속 센서 이상
		}bit;
};

union ERR2Reg
{
    unsigned short int    all;           //05
    struct
    {
			unsigned short int  TDEr      :1;		// 주행 감속 센서 이상
    	unsigned short int  TINVEr    :1;		// 주행 인버터 이상
    	unsigned short int  LINVEr    :1;		// 승강 인버터 이상
			unsigned short int  FINVEr    :1;		// 포크 인버터 이상
			
    	unsigned short int  LSSEr	  	:1;		// 승강 정위치 정지 이상
			unsigned short int  TSSEr	    :1;		// 주행 정위치 정지 이상
    	unsigned short int  FCSEr		  :1;		// Fork Center 정위치 이상
    	unsigned short int  DSTLEr    :1;		// 좌측 이중입고 이상
			
    	unsigned short int  DSTREr    :1;		// 우측 이중입고 이상
    	unsigned short int  ORSEr     :1;		// 공출고 이상
    	unsigned short int  Loaded    :1;		// Loaded
    	unsigned short int  XRkEr     :1;		// 금지랙 이상
			
    	unsigned short int  LEnEr     :1;		// 승강 엔코더 이상
    	unsigned short int  TEnEr     :1;		// 주행 엔코더 이상
    	unsigned short int  F1FTOEr   :1;		// Forking 시간초과 이상
    	unsigned short int  StAlOvEr	:1;		// Station 대기시간 초과 이상
		}bit;
};

union ERR3Reg
{
    unsigned short int    all;           //06
    struct
    {
			
    	unsigned short int  CrTmEr		:1;		// 기상반 온도 이상
    	unsigned short int  CrDrOn		:1;		// 기상반 도어 열림
    	unsigned short int  CANEr		  :1;		// CAN 통신 이상
    	unsigned short int  TINVCRST	:1;		// 인버터 CPU RESET
			
    	unsigned short int  STCmEr		:1;		// ST통신 이상
    	unsigned short int  QusEr	    :1;		// 미정의 에러
    	unsigned short int  DrStEr		:1;		// S/C 운전상태 이상
			unsigned short int  OMDCtEr   :1;		// 광모뎀 차단 이상
			
    	unsigned short int  CrEMS   	:1;		// 기상반 비상정지 버튼 동작
    	unsigned short int  GrEMS		  :1;		// 비상정지(지상반)
    	unsigned short int  rsvd		  :6;		// reserved

      }bit;
};
union STAT0Reg		//hsh171016
{
    unsigned short int    all;         //19
    struct
    {
    	/*unsigned short int  FH1L		:1;		// FK1 좌 HALF
    	unsigned short int  FH1R		:1;		// FK1 우 HALF
    	unsigned short int  FH2L	    :1;		// FK2 좌 HALF
        unsigned short int  FH2R		:1;		// FK2 우 HALF

		unsigned short int  GOXH1		:1;		// FK2 우 HALF
        unsigned short int  STNP		:1;		// 스테이션 작업 표시       //RHS181123
			
		unsigned short int  rsvd 	:1;		// 11*/
		unsigned short int  FH1L		:1;		// FK1 좌 HALF
    	unsigned short int  FH1R		:1;		// FK1 우 HALF
    	unsigned short int  FH2L	    :1;		// FK2 좌 HALF
        unsigned short int  FH2R		:1;		// FK2 우 HALF

		unsigned short int  GOXH1		:1;		// 2종 화물유무
        unsigned short int  STNP		:1;		// 스테이션 작업 표시       //RHS181123
		unsigned short int  LIFTRACKLV 	:2;		// varient type 랙 High level 	
		
        unsigned short int  rsvd 	    :8;		// 

      }bit;
};


union STAT1Reg
{
    unsigned short int    all;         //20
    struct
    {
    	unsigned short int  FK1GOX		:1;		// No.1 적재
    	unsigned short int  FK1W		:1;		// No.1 작업유
    	unsigned short int  FK2GOX		:1;		// No.2 적재
    	unsigned short int  FK2W		:1;		// No.2 작업유
			
    	unsigned short int  FK1L		:1;		// No.1 왼쪽 위치
    	unsigned short int  FK1R		:1;		// No.1 오른쪽 위치
    	unsigned short int  FK2L		:1;		// No.2 왼쪽 위치
    	unsigned short int  FK2R		:1;		// No.2 오른쪽 위치   

    	unsigned short int  OnLine		:1;		// Crane On-line
    	unsigned short int  Request		:1;		// Crane request
    	unsigned short int  Error		:1;		// Crane Error
    	unsigned short int  RecErr		:1;		// Recoverable error
			
    	unsigned short int  HP   		:1;		// Crane at H.P
    	unsigned short int  RdyOnline	:1;		// On-Line 준비 
    	unsigned short int  Fk1Half		:1;		// spare2
    	unsigned short int  Fk2Half 	:1;		// spare3

      }bit;
};

union STAT2Reg
{
    unsigned short int    all;          //27
    struct
    {
    	unsigned short int  TRC				:1;		// 주행 - 정위치
    	unsigned short int  LSD				:1;		// 승강 - 하강 정위치
    	unsigned short int  LSU				:1;		// 승강 - 상승 정위치
    	unsigned short int  TRCHKHOME     	:1;		// 주행 원점 확인
			
    	unsigned short int  Fk1L		  	:1;		// 포크 No.1 - 좌 정위치
    	unsigned short int  Fk1C			:1;		// 포크 No.1 - 중심 정위치
    	unsigned short int  Fk1R			:1;		// 포크 No.1 - 우측 정위치
    	unsigned short int  LTCHKHOME		:1;		// 승강 원점 확인
		
    	unsigned short int  Fk2L		  	:1;		// 포크 No.2 - 좌 정위치
    	unsigned short int  Fk2C			:1;		// 포크 No.2 - 중심 정위치
    	unsigned short int  Fk2R			:1;		// 포크 No.2 - 우측 정위치
    	unsigned short int  FKCHKHOME		:1;		// 포크 원점 확인
			
    	unsigned short int  F1RUN		  	:1;		// 포크 No.1 - 이동중
    	unsigned short int  F2RUN		  	:1;		// 포크 No.2 - 이동중
    	unsigned short int  LtRUN	  		:1;		// 크레인 - 승강 이동중
    	unsigned short int  TrRUN		  	:1;		// 크레인 - 주행 이동중

      }bit;
};

union STAT3Reg
{
    unsigned short int    all;          //28
    struct
    {
    	unsigned short int  SCErr			:1;		// S/C 이상
    	unsigned short int  SCSauto		    :1;		// S/C 반자동(S/C 자동 + 상위 호스트(지상반)자동)Start 버튼 후
    	unsigned short int  SCOnLine	    :1;		// S/C ON_LINE(S/C자동 + 상위 호스트(지상반)자동)Start 버튼 후
    	unsigned short int  SCManu			:1;		// S/C 수동(기상반 자동 + 상위 호스트(지상반)수동)
			
    	unsigned short int  Auto_mode     	:1;		// S/C 자동
    	unsigned short int  Forced_mode	    :1;		// S/C 강제모드
    	unsigned short int  rsvd		    :2;		// reserved
			
    	unsigned short int  T_INI	      	:1;		// 주행 튜닝 중
    	unsigned short int  L_INI		   	:1;		// 승강 튜닝 중
    	unsigned short int  F_INI		   	:1;		// 포크 튜닝 중
    	unsigned short int  rsvd1			:1;		// reserved    	
			
    	unsigned short int  T_INIOK			:1;		// 주행 튜닝 완료
    	unsigned short int  L_INIOK			:1;		// 승강 튜닝 완료
    	unsigned short int  F_INIOK			:1;		// 승강 튜닝 완료
    	unsigned short int  rsvd2			:1;		// reserved

      }bit;
};


union IOSTAT1Reg
{
    unsigned short int    all;          //29
    struct
    {
    	unsigned short int  GOX1		:1;		// 화물1유무
    	unsigned short int  GOX2		:1;		// 화물2유무
    	unsigned short int  GOXM1		:1;		// GOXM			//RHS200904
		unsigned short int  GOXH1	    :1;		// GOXH
    	
    	unsigned short int  GDHFL1	      	:1;		// 화물 높이 세로 폭 이탈(앞, 좌)
    	unsigned short int  GDHRL1   	  	:1;		// 화물 높이 세로 폭 이탈(뒤, 좌)
    	unsigned short int  GDHFR1   	  	:1;		// 화물 높이 세로 폭 이탈(앞, 우)
    	unsigned short int  GDHRR1		:1;		// 화물 높이 세로 폭 이탈(뒤, 우)
			
    	unsigned short int  LSU	          	:1;		// 랙 상승단(상위치)
    	unsigned short int  LSD		        :1;		// 랙 상승단(하위치)
    	unsigned short int  SSU			:1;		// S/T 상승단(하위치)
    	unsigned short int  SSD			:1;		// S/T 하강단(상위치)
			
    	unsigned short int  LST		        :1;		// 승강 비상정지
    	unsigned short int  TST		        :1;		// 주행 비상정지
    	unsigned short int  rsvd2		:2;		// reserved

      }bit;
};

union IOSTAT2Reg
{
    unsigned short int    all;          //30
    struct
    {
    	unsigned short int  TDF		:1;		// 주행전진감속
    	unsigned short int  TDR		:1;		// 주행후진감속
    	unsigned short int  rsvd	:2;		// reserved
    	
    	unsigned short int  LDU	      	:1;		// 승강 상승 감속
    	unsigned short int  LDD      	:1;		// 승강 하강 감속
    	unsigned short int  rsvd1       :2;		// reserved
			
    	unsigned short int  TSF	      	:1;		// 주행 정위치(앞)
    	unsigned short int  TSR	     	:1;		// 주행 정위치(뒤)	
    	unsigned short int  rsvd2	:2;		// reserved    	
			
    	unsigned short int  THP1	:1;		// 주행 원점 확인
    	unsigned short int  LHP		:1;		// 승강 원점 확인
    	unsigned short int  rsvd3	:2;		// reserved

      }bit;
};

union IOSTAT3Reg
{
    unsigned short int    all;          //31
    struct
    {
    	unsigned short int  GDHFL2			:1;		// 포크 No.2 화물 세로폭이탈(앞, 좌)
    	unsigned short int  GDHFR2		    :1;		// 포크 No.2 화물 세로폭이탈(앞, 우)
    	unsigned short int  GDHRL2	        :1;		// 포크 No.2 화물 세로폭이탈(뒤, 좌)
    	unsigned short int  GDHRR2	        :1;		// 포크 No.2 화물 세로폭이탈(뒤, 우)
			
    	unsigned short int  GDHL1          :1;		// 화물 높이 이탈(좌)
    	unsigned short int  GDHR1          :1;		// 화물 높이 이탈(우)
    	unsigned short int  GOXH1		    :1;		// 포크 No.1 화물 높이 감지
    	unsigned short int  GOXH2	        :1;		// 포크 No.2 화물 높이 감지
			
    	unsigned short int  FOKL1			:1;		// 포크 No.1 끝단 감지(좌)
    	unsigned short int  FOKR1		    :1;		// 포크 No.1 끝단 감지(우)
    	unsigned short int  FOKL2		    :1;		// 포크 No.2 끝단 감지(좌)
    	unsigned short int  FOKR2			:1;		//포크 No.2 끝단 감지(우)
    	
    	unsigned short int  DSTL1			:1;		//이중입고1(좌)
    	unsigned short int  DSTR1			:1;		//이중입고1(우)
    	unsigned short int  DSTL2			:1;		//이중입고2(좌)
    	unsigned short int  DSTR2			:1;		//이중입고2(우)

      }bit;
};

union IOSTAT4Reg
{
    unsigned short int    all;          //32
    struct
    {
    	unsigned short int  RTF1		:1;		// ROPE TENSION(앞)
    	unsigned short int  RTR1		:1;		// ROPE TENSION(뒤)
    	unsigned short int  SW_EMS	        :1;		// 비상정지
    	unsigned short int  BSTOP	        :1;		// 부저정지(기상반)  RMCA.bit.BSTOP
			
    	unsigned short int  FEL1   	        :1;		// FORK END1(좌)
    	unsigned short int  FER1              	:1;		// FORK END1(우)
    	unsigned short int  FCL1		:1;		// FORK CENTER1(좌)
    	unsigned short int  FCR1	        :1;		// FORK CENTER1(우)
		
    	unsigned short int  FEL2		:1;		// FORK END2(좌)
    	unsigned short int  FER2		:1;		// FORK END2(우)
    	unsigned short int  FCL2		:1;		// FORK CENTER2(좌)
    	unsigned short int  FCR2		:1;		//FORK CENTER2(우)
    	
    	unsigned short int  GDHFL1		:1;		//포크 No.1 화물 세로폭이탈(앞, 좌)
    	unsigned short int  GDHFR1		:1;		//포크 No.1 화물 세로폭이탈(앞, 우)
    	unsigned short int  GDHRL1		:1;		//포크 No.1 화물 세로폭이탈(뒤, 좌)
    	unsigned short int  GDHRR1		:1;		//포크 No.1 화물 세로폭이탈(뒤, 우)

      }bit;
};

union IOSTAT5Reg
{
    unsigned short int    all;          //33
    struct
    {
    	unsigned short int  GWL2		  :1;		// 화물2가로폭이탈(좌)
    	unsigned short int  GWR2		  :1;		// 화물2가로폭이탈(우)
    	unsigned short int  ODSTL1	      :1;		// 화물1 출고감지(좌)	//RHS200904
		unsigned short int  ODSTR1	      :1;		// 화물1 출고감지(우)	
			
    	unsigned short int  LtRun   	          :1;		// 승강 Moter Run   IOST.bit.LtRun
    	unsigned short int  L_BRK  	          :1;		// 승강 Moter Brake
    	unsigned short int  Fk1Run		  :1;		// 포크 No.1 Moter Run   IOST.bit.Fk1Run
    	unsigned short int  CVBRK	          :1;		// 포크 No.1 Moter Brake   RFK1SE.bit.CVBRK
    	
//RHS191231
    	unsigned short int  FHL1			:1;		// 포크1 H(왼)
    	unsigned short int  FHR1			:1;		// 포크1 H(오)
    	unsigned short int  FHL2			:1;		// 포크2 H(왼)
    	unsigned short int  FHR2			:1;		// 포크2 H(오)

        //RHS191231
        unsigned short int  DSTL1e			:1;		//이중입고1(좌)
    	unsigned short int  DSTR1e			:1;		//이중입고1(우)
        unsigned short int  DSTL2e			:1;		//이중입고1(좌)
    	unsigned short int  DSTR2e			:1;		//이중입고1(우)

      }bit;
};


union IOSTAT6Reg
{
    unsigned short int    all;          //34
    struct
    {
    	unsigned short int  TrRun		:1;		// 주행 Moter Run   IOST.bit.TrRun
    	unsigned short int  T_BRK		:1;		// 주행 Moter Brake
    	unsigned short int  Fk2Run	        :1;		// 포크 No.2 Moter Run   IOST.bit.Fk2Run
    	unsigned short int  CVBRK	        :1;		// 포크 No.2 Moter Brake   RFK2SE.bit.CVBRK
			
    	unsigned short int  LAMP_RED         	:1;		// LAMP RED
    	unsigned short int  LAMP_YELLOW     	:1;		// LAMP YELLOW
    	unsigned short int  LAMP_GREEN	    	:1;		// LAMP GREEN
    	unsigned short int  LAMP_BZ	        :1;		// Buzzer
			
    	unsigned short int  MCU_ERR		:1;		// 광모뎀 이상
    	unsigned short int  SW_MANU		:1;		// 수동 KEY SW(기상반)
    	unsigned short int  SW_AUTO		:1;		// 자동 KEY SW(기상반)
    	unsigned short int  rsvd                :1;		// reserved
    	
    	unsigned short int  GWL1		:1;		// 화물1가로폭이탈(좌)
    	unsigned short int  GWR1                :1;		// 화물1가로폭이탈(우)
        unsigned short int  DSTLR1	    :1;		// 화물1 이중입고센서 뒤쪽(좌)	//RHS200904
    	unsigned short int  DSTRR1	    :1;		// 화물1 이중입고센서 뒤쪽(우)
    	
      }bit;
};

union IOSTAT7Reg
{
    unsigned short int    all;          //51
    struct
    {    	
    	unsigned short int  SEN_CVOK1L		:1;		// 포크1 1단 (좌) 허가입력
    	unsigned short int  SEN_CVOK1R		:1;		// 포크1 1단 (우) 허가입력
    	unsigned short int  SEN_CVOK2L		:1;		// 포크1 2단 (좌) 허가입력
    	unsigned short int  SEN_CVOK2R		:1;		// 포크1 2단 (우) 허가입력
    	
    	unsigned short int  SEN_CVOK3L      :1;		// 포크2 1단 (좌) 허가입력
    	unsigned short int  SEN_CVOK3R      :1;		// 포크2 1단 (우) 허가입력
    	unsigned short int  SEN_CVOK4L		:1;		// 포크2 2단 (좌) 허가입력
    	unsigned short int  SEN_CVOK4R		:1;		// 포크2 2단 (우) 허가입력
    	
    	unsigned short int  SEN_CVNO1L      :1;		// 포크1 1단 (좌) 구동금지 출력
    	unsigned short int  SEN_CVNO1R      :1;		// 포크1 1단 (우) 구동금지 출력
    	unsigned short int  SEN_CVNO2L		:1;		// 포크1 2단 (좌) 구동금지 출력
    	unsigned short int  SEN_CVNO2R		:1;		// 포크1 2단 (우) 구동금지 출력
    	
    	unsigned short int  SEN_CVNO3L      :1;		// 포크2 1단 (좌) 구동금지 출력
    	unsigned short int  SEN_CVNO3R      :1;		// 포크2 1단 (우) 구동금지 출력
    	unsigned short int  SEN_CVNO4L		:1;		// 포크2 2단 (좌) 구동금지 출력
    	unsigned short int  SEN_CVNO4R		:1;		// 포크2 2단 (우) 구동금지 출력
      }bit;
};
union IOSTAT8Reg
{
    unsigned short int    all;          //18
    struct
    {
    	unsigned short int  FML1			:1;		// 포크1 H(왼)         18.0
    	unsigned short int  FMR1			:1;		// 포크1 H(오)         18.1
    	unsigned short int  FML2			:1;		// 포크2 H(왼)         18.2
    	unsigned short int  FMR2			:1;		// 포크2 H(오)         18.3
			
        unsigned short int  DSTLR1			:1;		// 이중입고(왼)      18.4
        unsigned short int  DSTRR1			:1;		// 이중입고(오)      18.5
        unsigned short int  ODSTL1			:1;		// 이중입고(왼)      18.6
        unsigned short int  ODSTR1			:1;		// 이중입고(오)      18.7

        unsigned short int  DSTLR2			:1;		// 이중입고(왼)
        unsigned short int  DSTRR2			:1;		// 이중입고(오)
        unsigned short int  ODSTL2			:1;		// 이중입고(왼) 
        unsigned short int  ODSTR2			:1;		// 이중입고(오)
	
		unsigned short int  FORK1L			:1;		// 포크1좌측위치      18.12
        unsigned short int  FORK1R			:1;		// 포크1우측위치      18.13
        unsigned short int  FORK2L			:1;		// 포크2좌측위치      18.14       231117 ksh 추가
        unsigned short int  FORK2R			:1;		// 포크2우측위치      18.15
    	//unsigned short int  rsvd			:2;		// reserved    	
      }bit;
};

union ERRLISTReg
{
    uint16_t    data[5];
    struct
    {    	
    	unsigned short int  ERR_CODE;
    	unsigned short int  ERR_SCODE;
    	unsigned short int  ERR_SEC		    :8;
    	unsigned short int  ERR_MIN		    :8;
    	unsigned short int  ERR_HOUR        :8;
    	unsigned short int  ERR_DAY         :8;
    	unsigned short int  ERR_MON		    :8;
    	unsigned short int  ERR_YEAR 		:8;
      }bit;
};

//RHS200917
union ERRSTATReg
{
    unsigned short int    all;          //
};


// Modbus Rtu Mapping
typedef struct
{
    unsigned short int          dummy;              //00
    union   CmdReg              TsCmd;              //01 기상반 수동명령
    union   TsTunningCmdReg     TunningCmd;         //02
    union   TsFuncKeyReg        TsFuncKey;          //03
    union   ERR1Reg             ERR1;               //04
    union   ERR2Reg             ERR2;               //05
    union   ERR3Reg             ERR3 ;              //06
    unsigned short int          TEMP[4];           //07 08 09 10
	union	IOSTAT8BITReg	STAT8BIT;				//11
	unsigned short int          TEMP2[6];           //12 13 14 15 16 17 	//hsh171016
	union    IOSTAT8Reg	    IOSTAT8;            //18		//hsh171016
	union    STAT0Reg	    	STAT0;              //19		//hsh171016
	union    STAT1Reg	    	STAT1;              //20
    unsigned short int          FK1ERR;             //21
    unsigned short int          FK2ERR;             //22
    unsigned short int          ERRCODE;            //23
    unsigned short int          ROW;                //24        // 231117 ksh RBL 안넣어주는것 같은데.
    unsigned short int          BAY;                //25
    unsigned short int          LEV;                //26
    union    STAT2Reg	        STAT2;              //27
    union    STAT3Reg	        STAT3;              //28
    union    IOSTAT1Reg         IOSTAT1;            //29
    union    IOSTAT2Reg         IOSTAT2;            //30
    union    IOSTAT3Reg         IOSTAT3;            //31
    union    IOSTAT4Reg         IOSTAT4;            //32
    union    IOSTAT5Reg         IOSTAT5;            //33
    union    IOSTAT6Reg         IOSTAT6;            //34
    unsigned short int          FR_FK1STN;          //35
    unsigned short int          FR_FK1ROW;          //36
    unsigned short int          FR_FK1BAY1;         //37
    unsigned short int          FR_FK1LEV;          //38
    unsigned short int          TO_FK1STN;          //39
    unsigned short int          TO_FK1ROW;          //40
    unsigned short int          TO_FK1BAY1;         //41
    unsigned short int          TO_FK1LEV;          //42
    unsigned short int          FR_FK2STN;          //43
    unsigned short int          FR_FK2ROW;          //44
    unsigned short int          FR_FK2BAY1;         //45
    unsigned short int          FR_FK2LEV;          //46
    unsigned short int          TO_FK2STN;          //47
    unsigned short int          TO_FK2ROW;          //48
    unsigned short int          TO_FK2BAY1;         //49
    unsigned short int          TO_FK2LEV;          //50
    union    IOSTAT7Reg         IOSTAT7;            //51
	union    CmdReg             SCCmd;              //52 지상반 수동명령
    unsigned short int          MCU_MIN_SEC;        //53
    unsigned short int          MCU_DAY_HOUR;       //54
    unsigned short int          MCU_YEAR_MON;       //55
    unsigned short int          ERR_CODE;           //56
    unsigned short int          ERR_SCODE;          //57
	union    ERRLISTReg          ERRHISTORY[10];     //58~107

	// 에러 코드 업데이트 (RHS200917) MCU시간에서 터치스크린으로 에러 발생 시간 조정
	union    ERRSTATReg         ERRSTAT1;          //58 108	
    union    ERRSTATReg         ERRSTAT2;          //59 109
    union    ERRSTATReg         ERRSTAT3;          //60 110
    union    ERRSTATReg         ERRSTAT4;          //61 111
    union    ERRSTATReg         ERRSTAT5;          //62 112
    union    ERRSTATReg         ERRSTAT6;          //63 113
	union    ERRSTATReg         ERRSTAT7;          //64 114
	union    ERRSTATReg         ERRSTAT8;          //65 112
    union    ERRSTATReg         ERRSTAT9;          //66 113
	union    ERRSTATReg         ERRSTAT10;          //67 114
	
	union    ERRLISTReg          Reserved[20];     //115~137		//Reserved

}   TSDATA_TypeDef;

extern  TSDATA_TypeDef    TsData;



#endif      //_TS_H_
