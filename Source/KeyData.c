#include    "base.h"

uint32_t    total_item_max = TOTAL_ITEM_MAX;

uint32_t	ItemLimit[ITEM_LIMIT_MAX+1] =
{
	LOGO_ITEM_MAX,	TOP_ITEM_MAX,   PASSWORD_ITEM_MAX,
#ifdef __F2TEST
    MENU_0XX_ITEM_MAX,
#else    
    6-1,

#endif  
    9/*MENU_00X_ITEM_MAX*/,   7-1/*MENU_01X_ITEM_MAX*/,   7-1/*MENU_02X_ITEM_MAX*/,   5-1/*MENU_03X_ITEM_MAX*/,   MENU_04X_ITEM_MAX,
    MENU_05X_ITEM_MAX,
    MENU_050_059_ITEM_MAX,   MENU_050_059_ITEM_MAX,   MENU_050_059_ITEM_MAX,   MENU_050_059_ITEM_MAX,   MENU_050_059_ITEM_MAX,
    MENU_050_059_ITEM_MAX,   MENU_050_059_ITEM_MAX,   MENU_050_059_ITEM_MAX,   MENU_050_059_ITEM_MAX,   MENU_050_059_ITEM_MAX,   
    MENU_06X_ITEM_MAX,   MENU_07X_ITEM_MAX,   MENU_08X_ITEM_MAX,   MENU_09X_ITEM_MAX,
    
    MENU_10X_ITEM_MAX,   23/*MENU_15X_ITEM_MAX*/,   MENU_20X_ITEM_MAX,   MENU_25X_ITEM_MAX,   MENU_30X_ITEM_MAX,   26-1/*MENU_35X_ITEM_MAX*/,
    MENU_4XX_ITEM_MAX,   MENU_5XX_ITEM_MAX,
    MENU_6XX_ITEM_MAX,	 MENU_60X_ITEM_MAX,
    MENU_61X_ITEM_MAX,   MENU_61Y_ITEM_MAX,   MENU_62X_ITEM_MAX,   MENU_62Y_ITEM_MAX,
    MENU_63X_ITEM_MAX,   MENU_63Y_ITEM_MAX,   MENU_64X_ITEM_MAX,   MENU_64Y_ITEM_MAX,   MENU_65X_ITEM_MAX,   MENU_65Y_ITEM_MAX,
    MENU_66X_ITEM_MAX,   MENU_66Y_ITEM_MAX,   MENU_67X_ITEM_MAX,   MENU_67Y_ITEM_MAX,   MENU_68X_ITEM_MAX,   MENU_68Y_ITEM_MAX,
    MENU_69X_ITEM_MAX,   MENU_69Y_ITEM_MAX,
    51-1/*MENU_7XX_ITEM_MAX*/,   50-1/*MENU_8XX_ITEM_MAX*/,   MENU_9XX_ITEM_MAX
};

ItemType	TopList[TOP_ITEM_MAX+1] =
{
	//	Min		Max			Value	Point	Type	pStringAddress
	{	0,	TOP_ITEM_MAX,	100,	0,		D_MENU,	pStrMENU_0XX,   },  // MONITOR
	{	0,	TOP_ITEM_MAX,	200,	0,		D_MENU,	pStrMENU_10X	},
	{	0,	TOP_ITEM_MAX,	300,	0,		D_MENU,	pStrMENU_15X	},
	{	0,	TOP_ITEM_MAX,	400,	0,		D_MENU,	pStrMENU_20X	},
	{	0,	TOP_ITEM_MAX,	500,	0,		D_MENU,	pStrMENU_25X	},
	{	0,	TOP_ITEM_MAX,	600,	0,		D_MENU,	pStrMENU_30X	},
	{	0,	TOP_ITEM_MAX,	700,	0,		D_MENU,	pStrMENU_35X	},
	{	0,	TOP_ITEM_MAX,	800,	0,		D_MENU,	pStrMENU_4XX	},
	{	0,	TOP_ITEM_MAX,	900,	0,		D_MENU,	pStrMENU_5XX	},  // LEV Info.
	{	0,	TOP_ITEM_MAX,	100,	0,		D_MENU,	pStrMENU_6XX	},  // BAY Info.
	{	0,	TOP_ITEM_MAX,	200,	0,		D_MENU,	pStrMENU_7XX	},  // STN Info.
	{	0,	TOP_ITEM_MAX,	300,	0,		D_MENU,	pStrMENU_8XX	},  // ERROR
	{	0,	TOP_ITEM_MAX,	400,	0,		D_MENU,	pStrMENU_9XX	},  // FACTORY
};

ItemType	MENU_0XX_List[MENU_0XX_ITEM_MAX+1] =
{
	//	Min		Max			Value	Point	Type	pStringAddress
	{	0,	MENU_0XX_ITEM_MAX,	100,	0,		D_MENU,	pStrMENU_00X},  // I/O
	{	0,	MENU_0XX_ITEM_MAX,	200,	0,		D_MENU,	pStrMENU_01X},
	{	0,	MENU_0XX_ITEM_MAX,	300,	0,		D_MENU,	pStrMENU_02X},
	{	0,	MENU_0XX_ITEM_MAX,	400,	0,		D_MENU,	pStrMENU_03X},
	{	0,	MENU_0XX_ITEM_MAX,	500,	0,		D_MENU,	pStrMENU_04X},
	{	0,	MENU_0XX_ITEM_MAX,	600,	0,		D_MENU,	pStrMENU_05X},
	{	0,	MENU_0XX_ITEM_MAX,	700,	0,		D_MENU,	pStrMENU_06X},
	{	0,	MENU_0XX_ITEM_MAX,	800,	0,		D_MENU,	pStrMENU_07X},
	{	0,	MENU_0XX_ITEM_MAX,	900,	0,		D_MENU,	pStrMENU_08X},
	{	0,	MENU_0XX_ITEM_MAX,	900,	0,		D_MENU,	pStrMENU_09X},
};

ItemType	MENU_6XX_List[MENU_7XX_ITEM_MAX+1] =
{
	//	Min	Max	     		    Value	Point	Type	pStringAddress
	{	0,	MENU_60X_ITEM_MAX,	100,	0,		D_MENU,	pStrMENU_60X},  // STN COMMON
	{	0,	MENU_61X_ITEM_MAX,	200,	0,		D_MENU,	pStrMENU_61X},  // STN #1
	{	0,	MENU_61Y_ITEM_MAX,	300,	0,		D_MENU,	pStrMENU_61Y},  // STN #2
	{	0,	MENU_62X_ITEM_MAX,	400,	0,		D_MENU,	pStrMENU_62X},  // STN #3
	{	0,	MENU_62Y_ITEM_MAX,	500,	0,		D_MENU,	pStrMENU_62Y},  // STN #4
	{	0,	MENU_63X_ITEM_MAX,	600,	0,		D_MENU,	pStrMENU_63X},  // STN #5
	{	0,	MENU_63Y_ITEM_MAX,	700,	0,		D_MENU,	pStrMENU_63Y},  // STN #6
	{	0,	MENU_64X_ITEM_MAX,	800,	0,		D_MENU,	pStrMENU_64X},  // STN #7
	{	0,	MENU_64Y_ITEM_MAX,	900,	0,		D_MENU,	pStrMENU_64Y},  // STN #8
	{	0,	MENU_65X_ITEM_MAX,	100,	0,		D_MENU,	pStrMENU_65X},  // STN #9
	{	0,	MENU_65Y_ITEM_MAX,	200,	0,		D_MENU,	pStrMENU_65Y},  // STN #10
	{	0,	MENU_66X_ITEM_MAX,	300,	0,		D_MENU,	pStrMENU_66X},  // STN #11
	{	0,	MENU_66Y_ITEM_MAX,	400,	0,		D_MENU,	pStrMENU_66Y},  // STN #12
	{	0,	MENU_67X_ITEM_MAX,	500,	0,		D_MENU,	pStrMENU_67X},  // STN #13
	{	0,	MENU_67Y_ITEM_MAX,	600,	0,		D_MENU,	pStrMENU_67Y},  // STN #14
	{	0,	MENU_68X_ITEM_MAX,	700,	0,		D_MENU,	pStrMENU_68X},  // STN #15
	{	0,	MENU_68Y_ITEM_MAX,	800,	0,		D_MENU,	pStrMENU_68Y},  // STN #16
	{	0,	MENU_69X_ITEM_MAX,	900,	0,		D_MENU,	pStrMENU_69X},  // STN #17
	{	0,	MENU_69Y_ITEM_MAX,	100,	0,		D_MENU,	pStrMENU_69Y}   // STN #18
};

ItemType    MENU_00X_List[MENU_00X_ITEM_MAX+1] =
{
	//	Min		    Max		    Value	    Point	Type	    pStringAddress
	{	-9999999,	9999999,	0,          0,		D_IO,	    pStrITEM_000},  // MCU I/O
	{	-9999999,	9999999,	0, 	        0,		D_IO,	    pStrITEM_001},  // MCU S/W & LED
	{	-9999999,	9999999,	0,          0,	    D_IO,	    pStrITEM_002},  // STMC I/O
	{	-9999999,	9999999,	0,		    0,		D_IO,	    pStrITEM_003},  // STS1
	{	-9999999,	9999999,	0,		    0,		D_IO,	    pStrITEM_004},  // STS2
	{	-9999999,	9999999,	0,		    0,		D_IO,	    pStrITEM_005},  // STS3
	{	-9999999,	9999999,	0,		    0,		D_IO,	    pStrITEM_006},
	{	-9999999,	9999999,	0,		    0,		D_IO,	    pStrITEM_007},
	{	-9999999,	9999999,	0,		    0,		D_IO,	    pStrITEM_008},
	{	-9999999,	9999999,	0,		    0,		D_IO,	    pStrITEM_009}
};

ItemType    MENU_01X_List[MENU_01X_ITEM_MAX+1] =
{
	//	Min		Max		Value	Point		Type	pStringAddress
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_010},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_011},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_012},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_013},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_014},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_015},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_016},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_017},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_018},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_019}
};

ItemType    MENU_02X_List[MENU_02X_ITEM_MAX+1] =
{
	//	Min		Max		Value	Point		Type	pStringAddress
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_020},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_021},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_022},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_023},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_024},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_025},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_026},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_027},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_028},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_029}
};

ItemType    MENU_03X_List[MENU_03X_ITEM_MAX+1] =
{
	//	Min		Max		Value	Point		Type	pStringAddress
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_030},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_031},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_032},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_033},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_034},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_035},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_036},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_037},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_038},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_039}
};

ItemType    MENU_04X_List[MENU_04X_ITEM_MAX+1] =
{
	//	Min		Max		Value	Point		Type	pStringAddress
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_040},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_041},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_042},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_043},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_044},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_045},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_046},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_047},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_048},
	{	-29999,	29999,	0,		1,			D_IO,	pStrITEM_049},
    {	-29999,	29999,	0,		1,			D_IO,	pStrITEM_060}
};

ItemType    MENU_05X_List[MENU_05X_ITEM_MAX+1] =
{
	//	Min		Max		Value	Point		Type	    pStringAddress
	{	-29999,	29999,	0,		1,			D_ERROR,	pStrITEM_050},
	{	-29999,	29999,	0,		1,			D_ERROR,	pStrITEM_051},
	{	-29999,	29999,	0,		1,			D_ERROR,	pStrITEM_052},
	{	-29999,	29999,	0,		1,			D_ERROR,	pStrITEM_053},
	{	-29999,	29999,	0,		1,			D_ERROR,	pStrITEM_054},
	{	-29999,	29999,	0,		1,			D_ERROR,	pStrITEM_055},
	{	-29999,	29999,	0,		1,			D_ERROR,	pStrITEM_056},
	{	-29999,	29999,	0,		1,			D_ERROR,	pStrITEM_057},
	{	-29999,	29999,	0,		1,			D_ERROR,	pStrITEM_058},
	{	-29999,	29999,	0,		1,			D_ERROR,	pStrITEM_059}
};

ItemType    MENU_06X_List[MENU_06X_ITEM_MAX+1] =
{
	//	Min		Max		Value	Point		Type	pStringAddress
	//{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_060},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_061},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_062},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_063},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_064},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_065},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_066},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_067},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_068},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_069}
};

ItemType    MENU_07X_List[MENU_07X_ITEM_MAX+1] =
{
	//	Min		Max		Value	Point		Type	pStringAddress
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_070},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_071},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_072},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_073},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_074},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_075},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_076},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_077},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_078},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_079}
};

ItemType    MENU_08X_List[MENU_08X_ITEM_MAX+1] =
{
	//	Min		Max		Value	Point		Type	pStringAddress
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_080},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_081},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_082},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_083},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_084},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_085},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_086},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_087},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_088},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_089}
};

ItemType    MENU_09X_List[MENU_09X_ITEM_MAX+1] =
{
	//	Min		Max		Value	Point		Type	pStringAddress
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_090},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_091},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_092},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_093},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_094},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_095},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_096},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_097},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_098},
	{	-29999,	29999,	0,		1,			D_NUM,	pStrITEM_099}
};

ItemType	MENU_10X_List[MENU_10X_ITEM_MAX+1] =
{
	//	Min		Max		Value	Point		Type	pStringAddress
	{	0,		99,	    0,		0,			D_NUM,	    pStrITEM_100},      // SC ID
	{	0,	    1,	    1,		0,			D_ONOFF,	pStrITEM_101},      // MODEM FAULT
	{	0,	    3,	    3,		0,			D_HNETFLT,	pStrITEM_102},      // H-NET FAULT
	{	1,	    3,	    3,		0,			D_STBPS,	pStrITEM_103},      // H-NET BPS - 3:12Mbps, 2:6Mbps, 1:3Mbps
	{	0,	    0,	    0,		0,			D_TSCOM,	pStrITEM_104},      // 터치스크린 통신사양   (수정불가)
	{	0,	    6,	    6,		0,			D_DSEN,		pStrITEM_105},      // DEC SEN RESPONSE
	{	0,	    1,	    0,		0,			D_CALB,		pStrITEM_106},		// LT CALIBRATION
	{	0,	    1,	    0,		0,			D_CALB,		pStrITEM_107},		// TR CALIBRATION
	{	0,	    29999,	100,	0,			D_NUM,		pStrITEM_108},		// FK DELAY CNT1
	{	0,	    29999,	0,		0,			D_NUM,		pStrITEM_109},		// FK DELAY CNT2
	{	0,	    29999,	100,    0,			D_NUM,		pStrITEM_110},      // ERR BZ OFF CNT   [50msec]
	{	0,	    29999,	300,	0,			D_NUM,		pStrITEM_111},      // BK OFF-TIME CNT  [10msec]
	{	0,	    29999,	300,	0,			D_NUM,		pStrITEM_112},      // STN OVER-TIME CNT    [10msec]
	{	0,	    29999,	300,	0,			D_NUM,		pStrITEM_113},      // DST OVER-TIME CNT    [10msec]
	{	0,	    29999,	500,	0,			D_NUM,		pStrITEM_114},      // FK OVER-TIME CNT     [10msec]
	{	0,		29999,	10,		0,			D_NUM,		pStrITEM_115},		// WRN BZ OFF CNT	[200msec]
	{	5,	    200,	20,		0,			D_NUM,		pStrITEM_116},      // FORK UP POS 포크 상위치 [mm]  //RHS180709
	{	-100,	-5,	    -15,	0,			D_NUM,		pStrITEM_117},      // FORK DN POS 포크 하위치 [mm]
	{	0,	    29999, 	0,		0,			D_NUM,		pStrITEM_118},		// FK1 - FK2 DIST [mm]
	{	0,	    3,	    0,		0,			D_LTTR,		pStrITEM_119},      // 정위치 도그 확인 (절대위치센서 사용시 적용)
	{	0,	    99,		0,		0,			D_NUM,		pStrITEM_120},      // BAY NUM OFFSET
	{	0,	    99,	    0,		0,			D_NUM,	    pStrITEM_121},      // LEV NUM OFFSET
	{	0,	    1,	    0,		0,			D_ABTYPE,	pStrITEM_122},      // LSU/LSD TYPE (0:A, 1:B)
	{	0,	    99,	    0,		0,			D_NUM,	    pStrITEM_123},      // GROUP NUM
	{	0,	    1,	    0,		0,			D_CTLTYPE,	pStrITEM_124},      // LT CONTROL TYPE (0:DOG, 1:POS SEN)
	{	0,	    1,	    0,		0,			D_CTLTYPE,	pStrITEM_125},      // TR CONTROL TYPE (0:DOG, 1:POS SEN)
	{	0x3000000,0x5A99999,0x4600000,	0,	D_PROJ,	    pStrITEM_126},      // PROJECT NUM
	{	0,	    3,      3,		0,			D_LTTR,	    pStrITEM_127},      // LIMIT SW FAULT
	{	0,	    29999,	0,		0,			D_NUM,	    pStrITEM_128},      // FK1 HOME STOP CNT
	{	0,	    29999,  0,		0,			D_NUM,	    pStrITEM_129},      // FK2 HOME STOP CNT
	{	0,	    1,	    0,		0,			D_FOKLR,    pStrITEM_130},      // FOKL/FOKR TYPE
	{	0,	    1,	    0,		0,			D_NUM,	    pStrITEM_131},      // LT/TR SEQC TYPE
	{	0,	    29999,	0,		0,			D_NUM,	    pStrITEM_132},      // FK AUTO HOME CNT
	{	-29999,	29999,	0,		0,			D_NUM,	    pStrITEM_133},
	{	0,	    1,	    1,		0,			D_ONOFF,	pStrITEM_134},      // STN DSTL/R FAULT
	{	0,	    1,	    1,		0,			D_ONOFF,	pStrITEM_135},      // HOME RETURN FAULT
	{	0,		29999,	0,		0,			D_NUM,	    pStrITEM_136},		// LT CREEP STOP DELAY 1
	{	0,		29999,	0,		0,			D_NUM,		pStrITEM_137},		// LT CREEP STOP DELAY 2
	{	0,		29999,	0,		0,			D_NUM,		pStrITEM_138},		// LT HYSTERESIS MM			//RHS171007
	{	0,		29999,	0,		0,			D_NUM,		pStrITEM_139},		// TR HYSTERESIS MM			//RHS171007
	//{	0,	    29999,	10,		0,			D_NUM,	    pStrITEM_140},      // FK Delay time 			//RHS171015
	{	0,	    29999,	0,		0,			D_NUM,	    pStrITEM_140},      // UP BK OP-CNT 		[10msec]		//HSH171015
	{	0,	    29999,	0,		0,			D_NUM,	    pStrITEM_141},      // UP BK ON-TIME CNT	[10msec]		//HSH171015
	{	0,	    29999,	0,		0,			D_NUM,	    pStrITEM_142},      // UP BK OFF-TIME CNT 	[10msec]		//HSH171015
	{	0,		9999,	0,		0,			D_NUM,		pStrITEM_143},		// FK OUT GWL/R FLT		[10msec]
	{	0,	    1,	    0,		0,			D_ONOFF,	pStrITEM_144},      // RVS SPECIAL SETTING 			//RHS190123
	{	0,		29999,	0,		0,			D_NUM,	    pStrITEM_145},
	{	0,	    29999,	25,		0,			D_NUM,		pStrITEM_146},  	// FK DELAY CNT3
	{	0,		2,			0,		0,			D_EXFLTOPT,	    pStrITEM_147},
	{	0,		29999,	0,		0,			D_NUM,		pStrITEM_148},      // PROC CNT
	{	0,		29999,	0,		0,			D_NUM,		pStrITEM_149},      // 
};

ItemType	MENU_15X_List[MENU_15X_ITEM_MAX+1] =
{   
	//	Min	    	Max	        Value       Point   Type        pStringAddress    
	{	0,	        3,	        0,		    0,		D_SENMSK,   pStrITEM_150},      // GWL1/2
	{	0,	        3,	        0,		    0,		D_SENMSK,	pStrITEM_151},      // GWR1/2
	{	0,	        3,	        0,		    0,		D_SENMSK,	pStrITEM_152},      // GDHFL1/2
	{	0,	        3,	        0,		    0,		D_SENMSK,	pStrITEM_153},      // GDHFR1/2
	{	0,	        3,	        0,		    0,		D_SENMSK,	pStrITEM_154},      // GDHRL1/2
	{	0,	        3,	        0,		    0,		D_SENMSK,	pStrITEM_155},      // GDHRR1/2
	{	0,	        3,	        0,		    0,		D_SENMSK,	pStrITEM_156},      // FOKL1/2
	{	0,	        3,	        0,		    0,		D_SENMSK,	pStrITEM_157},      // FOKR1/2
	{	0,	        3,	        0,		    0,		D_SENMSK,	pStrITEM_158},      // DSTL1/2
	{	0,	        3,	        0,		    0,		D_SENMSK,	pStrITEM_159},      // DSTR1/2
	{	0,	        1,	        0,		    0,		D_SENMSK,	pStrITEM_160},      // GDHHL
	{	0,	        1,	        0,		    0,		D_SENMSK,	pStrITEM_161},      // GDHHR
	{	0,	        1,	        0,		    0,		D_SENMSK,	pStrITEM_162},      // RTF
	{	0,	        1,	        0,		    0,		D_SENMSK,	pStrITEM_163},      // RTR
	{	0,	        1,	        1,		    0,		D_SENMSK,	pStrITEM_164},      // GWL1e
	{	0,	        1,	        1,		    0,		D_SENMSK,	pStrITEM_165},      // GWR1e
	{	0,	        1,	        1,		    0,		D_SENMSK,	pStrITEM_166},      // DSTL1e
	{	0,	        1,	        1,		    0,		D_SENMSK,	pStrITEM_167},      // DSTR1e
	{	0,	        3,	        0,		    0,		D_SENMSK,	pStrITEM_168},      // DSTLR1/2
	{	0,	        3,	        0,		    0,		D_SENMSK,	pStrITEM_169},      // DSTRR1/2
	{	0,	        3,	        0,		    0,		D_SENMSK,	pStrITEM_170},      // ODSTL1/2
	{	0,	        3,	        0,		    0,		D_SENMSK,	pStrITEM_171},      // ODSTR1/2
	{	0,	        1,	        1,		    0,		D_SENMSK,	pStrITEM_172},      // DSTL2e
	{	0,	        1,	        1,		    0,		D_SENMSK,	pStrITEM_173},      // DSTR2e
    {	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_174},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_175},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_176},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_177},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_178},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_179},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_180},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_181},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_182},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_183},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_184},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_185},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_186},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_187},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_188},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_189},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_190},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_191},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_192},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_193},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_194},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_195},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_196},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_197},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_198},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_199},
};

ItemType	MENU_20X_List[MENU_20X_ITEM_MAX+1] =                    // LIFT DATA
{
	//	Min		    Max		    Value	    Point	Type	pStringAddress
	{	 1,	        160,	    30,	    	0,		D_NUM,	pStrITEM_200},      // LT SPD(AT/H) : 자동 화물무 속도 [MPM]
	{	 1,	        500,	    30, 	    2,		D_NUM,	pStrITEM_201},
	{	 1,	        500,	    30, 	    2,		D_NUM,	pStrITEM_202},
	{	 1,	        500,	    100,	    2,		D_NUM,	pStrITEM_203},
	{	 1,	        500,	    5,	    	0,		D_NUM,	pStrITEM_204},		// 포크 뻗고 업다운 속도 [MPM]

	{	 1,	        160,	    30,	        0,		D_NUM,	pStrITEM_205},      // LT SPD(AT/L) : 자동 화물유 속도 [MPM]
	{	 1,	        500,	    30,	        2,		D_NUM,	pStrITEM_206},
	{	 1,	        500,	    30,	        2,		D_NUM,	pStrITEM_207},
	{	 1,	        500,	    100,	    2,		D_NUM,	pStrITEM_208},
	{	 1,	        500,	    100,	    2,		D_NUM,	pStrITEM_209},

    {	 1,         160,	    20,		    0,		D_NUM,	pStrITEM_210},      // LT SPD(MT/M) : 수동 중속 속도 [MPM]
	{	 1,	        500,	    30,		    2,		D_NUM,	pStrITEM_211},
	{	 1,	        500,	    30,		    2,		D_NUM,	pStrITEM_212},      
	{	 1,	        500,	    100,	    2,		D_NUM,	pStrITEM_213},
	{	 1,	        500,	    100,        2,		D_NUM,	pStrITEM_214},

    {	 1,         60,	        10,	    	0,		D_NUM,	pStrITEM_215},      // LT SPD(MT/L) : 수동 저속 속도 [MPM]
	{	 1,	        500,	    30,	    	2,		D_NUM,	pStrITEM_216},
	{	 1,   	    500,	    30,		    2,		D_NUM,	pStrITEM_217},
	{	 1,	        500,	    100,	    2,		D_NUM,	pStrITEM_218},
	{	 1,	        500,	    100,        2,		D_NUM,	pStrITEM_219},	

    {	 1,	        10,	        5,		    0,		D_NUM,	pStrITEM_220},      // LT SPD(FORCED) : 강제 모드 속도 [MPM]
	{	 1,	        500,	    30,		    2,		D_NUM,	pStrITEM_221},
	{	 1,	        500,	    30,		    2,		D_NUM,	pStrITEM_222},
	{	 1,	        500,	    100,	    2,		D_NUM,	pStrITEM_223},
	{	 1,	        500,	    10,	        2,		D_NUM,	pStrITEM_224},
    
    {	 1,	        60,	        15,		    0,		D_NUM,	pStrITEM_225},      // LT SPD(HOME1) : HOME1 속도 [MPM]
	{	 1,	        20,	        5,		    0,		D_NUM,	pStrITEM_226},      // LT SPD(HOME2) : HOME2 속도 [MPM]
	{	 1,	        500,	    30,		    2,		D_NUM,	pStrITEM_227},      // LT ACC(HOME)  : HOME  가속도
	{	 1,	        500,	    30,	        2,		D_NUM,	pStrITEM_228},      // LT DEC(HOME1) : HOME1 감속도
	{	 1,	        500,	    30,	    	2,		D_NUM,	pStrITEM_229},      // LT DEC(HOME2) : HOME2 감속도
    
	{	 1,	        500,        40,		    2,		D_NUM,	pStrITEM_230},      // LT DEC (EMG)
	{	 1,         500,	    1,		    2,		D_NUM,	pStrITEM_231},      // LT JTDEC (EMG)
    {	 0,	        50000,      0,		    0,		D_NUM,	pStrITEM_232},      // LT SW LIMIT (HP)
	{	 0,	        50000,	    0,		    0,		D_NUM,	pStrITEM_233},      // LT SW LIMIT (OP)
    {	 1,	        20,	        3,		    0,		D_NUM,	pStrITEM_234},      // LT POSI TOLERANCE
    
    {	 0,	        1000,       50,	        0,		D_NUM,	pStrITEM_235},      // LT LAG ERROR
	{	 0,	        9999999,    0,		    0,		D_NUM,	pStrITEM_236},      // LT MIN MM
	{	 0,	        9999999,	0,		    0,		D_NUM,	pStrITEM_237},      // LT MAX MM
    {	 0,	        9999999,	0,		    0,		D_NUM,	pStrITEM_238},      // LT TOTAL MM
    
    {	 0,	        9999999,	0,		    0,		D_NUM,	pStrITEM_239},      // LT DEC MM (AT-H)
	{	 0,	        9999999,	0,		    0,		D_NUM,	pStrITEM_240},      // LT DEC MM (EMG-H)
	{	 0,	        9999999,	0,		    0,		D_NUM,	pStrITEM_241},      // LT DEC MM (AT-M)
    {	 0,	        9999999,	0,		    0,		D_NUM,	pStrITEM_242},      // LT DEC MM (EMG-M)
	{	-9999999,	9999999,	0,		    0,		D_NUM,	pStrITEM_243},      // LT POSI OFFSET
	{	 1,	        60,	        3,		    0,		D_NUM,	pStrITEM_244},      // LT CREEP SPD
	{	 1,	        500,	    7,		    2,		D_NUM,	pStrITEM_245},      // LT CREEP DEC
	{	 0,	        2000,	    80,		    0,		D_NUM,	pStrITEM_246},      // LT CREEP MM
	{	 0,	        2000,	    0,		    0,		D_NUM,	pStrITEM_247},      // LT ADD LOAD MM
	{	 0,	        9999999,	0,		    3,		D_NUM,	pStrITEM_248},      // LT RPM/MPM       120.f / 4356.f;
	{	 0,	        29999,		0,		    3,		D_NUM,	pStrITEM_249},		// LT 위치 게인
};

ItemType	MENU_25X_List[MENU_25X_ITEM_MAX+1] =
{
	//	Min		    Max		    Value	    Point	Type	pStringAddress
	{	 1,	        300,	    30,	    	0,		D_NUM,	pStrITEM_250},      // TR SPD(AT/H) : 자동 화물무 속도 [MPM]
	{	 1,	        500,	    30, 	    2,		D_NUM,	pStrITEM_251},
	{	 1,	        500,	    30, 	    2,		D_NUM,	pStrITEM_252},
	{	 1,	        500,	    100,	    2,		D_NUM,	pStrITEM_253},
	{	 1,	        500,	    100,	    2,		D_NUM,	pStrITEM_254},

	{	 1,	        300,	    30,	        0,		D_NUM,	pStrITEM_255},      // TR SPD(AT/L) : 자동 화물유 속도 [MPM]
	{	 1,	        500,	    30,	        2,		D_NUM,	pStrITEM_256},
	{	 1,	        500,	    30,	        2,		D_NUM,	pStrITEM_257},
	{	 1,	        500,	    100,	    2,		D_NUM,	pStrITEM_258},
	{	 1,	        500,	    100,	    2,		D_NUM,	pStrITEM_259},

    {	 1,         300,	    20,		    0,		D_NUM,	pStrITEM_260},      // TR SPD(MT/M) : 수동 중속 속도 [MPM]
	{	 1,	        500,	    30,		    2,		D_NUM,	pStrITEM_261},
	{	 1,	        500,	    30,		    2,		D_NUM,	pStrITEM_262},      
	{	 1,	        500,	    100,	    2,		D_NUM,	pStrITEM_263},
	{	 1,	        500,	    100,        2,		D_NUM,	pStrITEM_264},

    {	 1,         60,	        10,	    	0,		D_NUM,	pStrITEM_265},      // TR SPD(MT/L) : 수동 저속 속도 [MPM]
	{	 1,	        500,	    30,	    	2,		D_NUM,	pStrITEM_266},
	{	 1,   	    500,	    30,		    2,		D_NUM,	pStrITEM_267},
	{	 1,	        500,	    100,	    2,		D_NUM,	pStrITEM_268},
	{	 1,	        500,	    100,        2,		D_NUM,	pStrITEM_269},	

    {	 1,	        10,	        5,		    0,		D_NUM,	pStrITEM_270},      // TR SPD(FORCED) : 강제 모드 속도 [MPM]
	{	 1,	        500,	    30,		    2,		D_NUM,	pStrITEM_271},
	{	 1,	        500,	    30,		    2,		D_NUM,	pStrITEM_272},
	{	 1,	        500,	    100,	    2,		D_NUM,	pStrITEM_273},
	{	 1,	        1500,	    10,	        2,		D_NUM,	pStrITEM_274},
    
    {	 1,	        60,	        15,		    0,		D_NUM,	pStrITEM_275},      // TR SPD(HOME1) : HOME1 속도 [MPM]
	{	 1,	        20,	        5,		    0,		D_NUM,	pStrITEM_276},      // TR SPD(HOME2) : HOME2 속도 [MPM]
	{	 1,	        500,	    30,		    2,		D_NUM,	pStrITEM_277},      // TR ACC(HOME)  : HOME  가속도
	{	 1,	        500,	    30,	        2,		D_NUM,	pStrITEM_278},      // TR DEC(HOME1) : HOME1 감속도
	{	 1,	        500,	    30,	    	2,		D_NUM,	pStrITEM_279},      // TR DEC(HOME2) : HOME2 감속도  
    
	{	 1,	        500,        40,	    	2,		D_NUM,	pStrITEM_280},      // TR DEC (EMG)
	{	 1,         500,	    1,		    2,		D_NUM,	pStrITEM_281},      // TR JTDEC (EMG)
    {	 0,	        1000000,    0,		    0,		D_NUM,	pStrITEM_282},      // TR SW LIMIT (HP)
	{	 0,	        1000000,	0,		    0,		D_NUM,	pStrITEM_283},      // TR SW LIMIT (OP)
    {	 1,	        20,	        3,		    0,		D_NUM,	pStrITEM_284},      // TR POSI TOLERANCE
    
    {	 0,	        1000,       100,	    0,		D_NUM,	pStrITEM_285},      // TR LAG ERROR
	{	 0,	        9999999,    0,		    0,		D_NUM,	pStrITEM_286},      // TR MIN MM
	{	 0,	        9999999,	0,		    0,		D_NUM,	pStrITEM_287},      // TR MAX MM
    {	 0,	        9999999,	0,		    0,		D_NUM,	pStrITEM_288},      // TR TOTAL MM
    
    {	 0,	        9999999,    0,		    0,		D_NUM,	pStrITEM_289},      // TR DEC MM (AT-H)
	{	 0,	        9999999,    0,		    0,		D_NUM,	pStrITEM_290},      // TR DEC MM (EMG-H)
	{	 0,	        9999999,    0,		    0,		D_NUM,	pStrITEM_291},      // TR DEC MM (AT-M)
    {	 0,	        9999999,    0,		    0,		D_NUM,	pStrITEM_292},      // TR DEC MM (EMG-M)

	{	 -9999999,	9999999,	0,		    0,		D_NUM,	pStrITEM_293},      // TR POSI OFFSET
	{	 1,	        60,	        3,		    0,		D_NUM,	pStrITEM_294},      // TR CREEP SPD
	{	 1,	        500,	    12,		    2,		D_NUM,	pStrITEM_295},      // TR CREEP DEC
	{	 0,	        2000,	    80,		    0,		D_NUM,	pStrITEM_296},      // TR CREEP MM
	{	 0,	        2000,	    0,		    0,		D_NUM,	pStrITEM_297},      // TR ADD LOAD MM
	{	 0,	        9999999,	0,		    3,		D_NUM,	pStrITEM_298},      // TR RPM/MPM       300.f / 4378.f
	{	 0,	        29999,		0,		    3,		D_NUM,	pStrITEM_299},		// TR 위치 게인
};

ItemType	MENU_30X_List[MENU_30X_ITEM_MAX+1] =
{
	//	Min			Max		    Value		Point	Type	pStringAddress
	{	1,	    	120,	    40,			0,		D_NUM,	pStrITEM_300},      // FK USPD (AT/H)
	{	1,	    	60,	    	5,			0,		D_NUM,	pStrITEM_301},      // FK LSPD (AT/H)
	{	1,	    	50,	    	5,			1,		D_NUM,	pStrITEM_302},      // FK ACC  (AT/H)
	{	1,	    	50,	    	5,			1,		D_NUM,	pStrITEM_303},      // FK DEC  (AT/H)
    {	1,	    	10000,	    	5,			1,		D_NUM,	pStrITEM_304},      // FK JT   (AT/H)

	{	1,	    	120,	    40,			0,		D_NUM,	pStrITEM_305},      // FK USPD (AT/M)
	{	1,	    	60,	    	5,			0,		D_NUM,	pStrITEM_306},      // FK LSPD (AT/M)
	{	1,	    	50,	    	5,			1,		D_NUM,	pStrITEM_307},      // FK ACC  (AT/M)
	{	1,	    	50,	    	5,			1,		D_NUM,	pStrITEM_308},      // FK DEC  (AT/M)
    {	1,	    	50,	    	5,			1,		D_NUM,	pStrITEM_309},      // FK JT   (AT/M)

    {	1,	    	120,	    40,			0,		D_NUM,	pStrITEM_310},      // FK USPD (MA)
	{	1,	    	60,	    	5,			0,		D_NUM,	pStrITEM_311},      // FK LSPD (MA)
	{	1,	    	50,	    	5,			1,		D_NUM,	pStrITEM_312},      // FK ACC  (MA)
	{	1,	    	5000,	    50,			1,		D_NUM,	pStrITEM_313},      // FK DEC  (MA)
//RHS210225
    {	1,	    	10000,	    5,			0,		D_NUM,	pStrITEM_314},      // FK Left OUT DLY(F)
    {	1,	    	10000,	    5,			0,		D_NUM,	pStrITEM_315},      // FK Left OUT DLY(M)
	{	1,	    	10000,	   	5,			0,		D_NUM,	pStrITEM_316},      // FK Left OUT DLY(H)
	{	1,	    	10000,	    5,			0,		D_NUM,	pStrITEM_317},      // FK Right OUT DLY(F)
	{	1,	    	10000,	    5,			0,		D_NUM,	pStrITEM_318},      // FK Right OUT DLY(M)
    {	1,	    	10000,	    5,			0,		D_NUM,	pStrITEM_319},      // FK Right OUT DLY(H)
	
    {	1,	    	10,	        5,			0,		D_NUM,	pStrITEM_320},      // FK USPD (HOME)
	{	1,	    	10,	    	5,			0,		D_NUM,	pStrITEM_321},      // FK LSPD (HOME)
	{	1,	    	50,	    	5,			1,		D_NUM,	pStrITEM_322},      // FK ACC  (HOME)
	{	1,	    	50,	    	5,			1,		D_NUM,	pStrITEM_323},      // FK DEC  (HOME)
	{	1,	    	50,	    	5,			1,		D_NUM,	pStrITEM_324},      // FK JT   (HOME)
    
    {	0,	    	5000,	    1000,		0,		D_NUM,	pStrITEM_325},      // FK STROKE 1 AT-H, F MODE
	{	0,	    	5000,	    1000,		0,		D_NUM,	pStrITEM_326},      // FK STROKE 2 AT-M, F MODE
	{	0,	    	1200,	    50,			0,		D_NUM,	pStrITEM_327},      // FK RATE MPM
	{	0,	    	6000000,	180000,		2,		D_NUM,	pStrITEM_328},      // FK RATE RPM
	{	0,	    1,	    0,		0,		D_FKINV,	pStrITEM_329},      // 포크 인버터 타입 설정,RHS230102		CMX (PA06) - 모니터링용
	{	0,	    1,	    0,		0,		D_FKINV,	pStrITEM_330},      // 포크 인버터 타입 설정,RHS230102		 CDV (PA07) - 모니터링용
	{	0,	    	5000,	    1000,   	0,		D_NUM,	pStrITEM_331},      // FK STROKE 1 AT-H, H MODE
	{   0,	    	5000,	    1000,		0,		D_NUM,	pStrITEM_332},      // FK STROKE 2 AT-M, H MODE
	{	0,	    	29999,	    0,			0,		D_NUM,	pStrITEM_333},      // FK POSI TOLERENCE
	{	0,	    	29999,	    0,			0,		D_NUM,	pStrITEM_334},      // FK HYSTERESIS MM
	{	0,	    	29999,	    5,			0,		D_NUM,	pStrITEM_335},      // FK Left FULL to Center
	{	0,	    	29999,	    5,			0,		D_NUM,	pStrITEM_336},      // FK Left HALF to Center
	{	0,	    	29999,	    5,			0,		D_NUM,	pStrITEM_337},      // FK Left MID to Center
	{	0,	    	5000,	    1000,		0,		D_NUM,	pStrITEM_338},      // FK STROKE 1 AT-H, M MODE
	{	0,	    	5000,	    1000,		0,		D_NUM,	pStrITEM_339},      // FK STROKE 2 AT-M, M MODE
    {	0,	    1,	        0,		0,		D_FKCONTROL,	pStrITEM_340},      // FK STROKE CONTROL
	{	0,	    	29999,	    0,			0,		D_NUM,	pStrITEM_341},      // FK STROKE MM (F)
	{	0,	    	29999,	    0,			0,		D_NUM,	pStrITEM_342},      // FK STROKE MM (H)
	{	0,	    	29999,	    0,			0,		D_NUM,	pStrITEM_343},      // FK STROKE MM (M)
	{	0,	    	29999,	    0,			0,		D_NUM,	pStrITEM_344},      // FK CREEP MM
    
	{	1,	    	9999999,	1,			0,		D_NUM,	pStrITEM_345},      // FK ENC PULSE/MM
	{	0,	    	29999,	    5,			0,		D_NUM,	pStrITEM_346},      // FK RIGHT FULL to Center
	{	0,	    	29999,	    5,			0,		D_NUM,	pStrITEM_347},      // FK RIGHT HALT to Center
	{	0,	    	29999,	    5,			0,		D_NUM,	pStrITEM_348},      // FK RIGHT MID to Center
	{	0,	    	29999,	    0,			3,		D_NUM,	pStrITEM_349},		// FK 위치 게인
};

ItemType	MENU_35X_List[MENU_35X_ITEM_MAX+1] =
{
	{	    0,	    1,	    1,		0,		D_ONOFF,pStrITEM_350},          // MCU READY
	{	    0,	    4,	    0,		0,		D_NUM,	pStrITEM_351},          // CMD NUM
	{	    0,	    2,	    0,		0,		D_NUM,	pStrITEM_352},          // CMD1-FK NUM
	{	    0,	   18,	    0,		0,		D_NUM,	pStrITEM_353},          // CMD1-STN
	{	    0,	    4,	    0,		0,		D_NUM,	pStrITEM_354},          // CMD1-ROW
	{	    0,	   99,	    0,		0,		D_NUM,	pStrITEM_355},          // CMD1-BAY
	{	    0,	   99,	    0,		0,		D_NUM,	pStrITEM_356},          // CMD1-LEV
	{	    0,	    2,	    0,		0,		D_NUM,	pStrITEM_357},          // CMD1-LOAD
	{	    0,	    2,	    0,		0,		D_NUM,	pStrITEM_358},          // CMD2-FK NUM
	{	    0,	   18,	    0,		0,		D_NUM,	pStrITEM_359},          // CMD2-STN
	{	    0,	    4,	    0,		0,		D_NUM,	pStrITEM_360},          // CMD2-ROW
	{	    0,	   99,	    0,		0,		D_NUM,	pStrITEM_361},          // CMD2-BAY
	{	    0,	   99,	    0,		0,		D_NUM,	pStrITEM_362},          // CMD2-LEV
	{	    0,	    2,	    0,		0,		D_NUM,	pStrITEM_363},          // CMD2-LOAD
	{	    0,	    2,	    0,		0,		D_NUM,	pStrITEM_364},          // CMD3-FK NUM
	{	    0,	   18,	    0,		0,		D_NUM,	pStrITEM_365},          // CMD3-STN
	{	    0,	    4,	    0,		0,		D_NUM,	pStrITEM_366},          // CMD3-ROW
	{	    0,	   99,	    0,		0,		D_NUM,	pStrITEM_367},          // CMD3-BAY
	{	    0,	   99,	    0,		0,		D_NUM,	pStrITEM_368},          // CMD3-LEV
	{	    0,	    2,	    0,		0,		D_NUM,	pStrITEM_369},          // CMD3-LOAD
	{	    0,	    2,	    0,		0,		D_NUM,	pStrITEM_370},          // CMD4-FK NUM
	{	    0,	   18,	    0,		0,		D_NUM,	pStrITEM_371},          // CMD4-STN
	{	    0,	    4,	    0,		0,		D_NUM,	pStrITEM_372},          // CMD4-ROW
	{	    0,	   99,	    0,		0,		D_NUM,	pStrITEM_373},          // CMD4-BAY
	{	    0,	   99,	    0,		0,		D_NUM,	pStrITEM_374},          // CMD4-LEV
	{	    0,	    2,	    0,		0,		D_NUM,	pStrITEM_375},          // CMD4-LOAD	
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_376},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_377},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_378},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_379},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_380},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_381},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_382},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_383},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_384},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_385},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_386},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_387},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_388},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_389},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_390},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_391},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_392},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_393},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_394},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_395},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_396},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_397},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_398},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_399},
};

ItemType	MENU_4XX_List[MENU_4XX_ITEM_MAX+1] =
{
	//	Min		Max		Value	Point		Type	pStringAddress
	{	0,	    99,	    0,		0,			D_NUM,	pStrITEM_400},      // TOTAL LEV
	{	0,	    50000,	1000,		0,			D_NUM,	pStrITEM_401},      // LEV01 [MM]
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_402},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_403},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_404},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_405},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_406},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_407},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_408},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_409},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_410},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_411},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_412},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_413},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_414},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_415},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_416},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_417},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_418},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_419},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_420},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_421},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_422},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_423},
    {	0,	    50000,	0,		0,			D_NUM,	pStrITEM_424},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_425},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_426},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_427},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_428},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_429},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_430},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_431},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_432},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_433},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_434},
    {	0,	    50000,	0,		0,			D_NUM,	pStrITEM_435},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_436},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_437},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_438},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_439},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_440},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_441},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_442},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_443},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_444},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_445},
    {	0,	    50000,	0,		0,			D_NUM,	pStrITEM_446},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_447},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_448},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_449},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_450},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_451},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_452},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_453},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_454},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_455},
    {	0,	    50000,	0,		0,			D_NUM,	pStrITEM_456},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_457},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_458},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_459},
    {	0,	    50000,	0,		0,			D_NUM,	pStrITEM_460},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_461},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_462},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_463},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_464},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_465},
    {	0,	    50000,	0,		0,			D_NUM,	pStrITEM_466},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_467},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_468},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_469},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_470},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_471},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_472},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_473},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_474},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_475},
    {	0,	    50000,	0,		0,			D_NUM,	pStrITEM_476},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_477},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_478},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_479},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_480},
	{	0,	    50000,	0,		0,			D_NUM,	pStrITEM_481},
	{	0,	        50000,	0,		0,			D_NUM,	pStrITEM_482},
	{	0,	        50000,	0,		0,			D_NUM,	pStrITEM_483},
	{	0,	        50000,	0,		0,			D_NUM,	pStrITEM_484},
	{	0,	        50000,	0,		0,			D_NUM,	pStrITEM_485},
    {	0,	        50000,	0,		0,			D_NUM,	pStrITEM_486},
	{	0,	        50000,	0,		0,			D_NUM,	pStrITEM_487},
	{	0,	        50000,	    0,		    0,		D_NUM,	    pStrITEM_488},
	{	0,	        50000,	    0,		    0,		D_NUM,	    pStrITEM_489},
	{	0,	        50000,	    0,		    0,		D_NUM,	    pStrITEM_490},
	{	0,	        50000,	    0,		    0,		D_NUM,	    pStrITEM_491},
	{	0,	        50000,	    0,		    0,		D_NUM,	    pStrITEM_492},
	{	0,	        50000,	    0,		    0,		D_NUM,	    pStrITEM_493},
	{	0,	        50000,	    0,		    0,		D_NUM,	    pStrITEM_494},
	{	0,	        50000,	    0,		    0,		D_NUM,	    pStrITEM_495},
    {	0,	        50000,	    0,		    0,		D_NUM,	    pStrITEM_496},
	{	0,	        50000,	    0,		    0,		D_NUM,	    pStrITEM_497},
	{	0,	        50000,	    0,		    0,		D_NUM,	    pStrITEM_498},
	{	0,	        50000,	    0,		    0,		D_NUM,	    pStrITEM_499},
};

ItemType	MENU_5XX_List[MENU_5XX_ITEM_MAX+1] =
{
	//	Min	    	Max	        Value       Point   Type        pStringAddress
    {	0,          99,         0,		    0,	    D_NUM,	    pStrITEM_500},      // TOTAL BAY
    {	-100000,    1000000,	    1000,	        0,		D_NUM,	    pStrITEM_501},      // BAY 1
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_502},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_503},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_504},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_505},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_506},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_507},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_508},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_509},
    {	0,          1000000,	    0,	        0,		D_NUM,	    pStrITEM_510},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_511},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_512},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_513},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_514},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_515},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_516},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_517},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_518},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_519},
    {	0,          1000000,	    0,	        0,		D_NUM,	    pStrITEM_520},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_521},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_522},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_523},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_524},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_525},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_526},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_527},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_528},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_529},
    {	0,          1000000,	    0,	        0,		D_NUM,	    pStrITEM_530},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_531},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_532},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_533},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_534},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_535},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_536},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_537},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_538},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_539},
    {	0,          1000000,	    0,	        0,		D_NUM,	    pStrITEM_540},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_541},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_542},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_543},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_544},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_545},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_546},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_547},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_548},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_549},
    {	0,          1000000,	    0,	        0,		D_NUM,	    pStrITEM_550},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_551},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_552},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_553},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_554},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_555},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_556},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_557},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_558},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_559},
    {	0,          1000000,	    0,	        0,		D_NUM,	    pStrITEM_560},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_561},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_562},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_563},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_564},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_565},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_566},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_567},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_568},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_569},
    {	0,          1000000,	    0,	        0,		D_NUM,	    pStrITEM_570},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_571},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_572},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_573},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_574},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_575},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_576},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_577},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_578},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_579},
    {	0,          1000000,	    0,	        0,		D_NUM,	    pStrITEM_580},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_581},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_582},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_583},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_584},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_585},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_586},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_587},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_588},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_589},
    {	0,          1000000,	    0,	        0,		D_NUM,	    pStrITEM_590},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_591},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_592},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_593},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_594},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_595},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_596},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_597},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_598},
    {	0, 	        1000000,	    0,	        0,		D_NUM,	    pStrITEM_599},
};

ItemType	MENU_60X_List[MENU_60X_ITEM_MAX+1] =
{
	//	Min		    Max		    Value	    Point   Type	    pStringAddress
    {	0,       	18,     	0,		    0,		D_NUM,	    pStrITEM_600},  //TOTAL STN
    {	0,       	8,			0,	        0,		D_NUM,	    pStrITEM_601},  //STATION으로만 사용되는 주행 BAY 값을 입력함.
    {	0,       	9999999,	0,	        0,		D_NUM,	    pStrITEM_602},  
	{	0,       	9999999,	0,	        0,		D_NUM,	    pStrITEM_603},
    {	0,       	9999999,	0,	        0,		D_NUM,	    pStrITEM_604},
    {	0,       	9999999,	0,	        0,		D_NUM,	    pStrITEM_605},
    {	0,       	9999999,	0,	        0,		D_NUM,	    pStrITEM_606},
    {	0,       	9999999,	0,	        0,		D_NUM,	    pStrITEM_607},
    {	0,       	9999999,	0,	        0,		D_NUM,	    pStrITEM_608},
    {	0,       	9999999,	0,	        0,		D_NUM,	    pStrITEM_609},
};

ItemType	MENU_61X_List[MENU_61X_ITEM_MAX+1] =
{  
    {	0,       	5,	        0,	        0,		D_STNTYPE,	pStrITEM_610},  // STNxx-TYPE			//RHS221202		3->5
    {	1,       	6,	        1,		    0,		D_NUM,	    pStrITEM_611},  // STNxx-ROW            //RHS180707
    {	0,       	50000,	    0,		    0,		D_NUM,	    pStrITEM_612},  // STNxx-LIFT [MM]
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_613},  // STNxx-TRAV [MM]
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_614},  // STNxx-INTERLOCK
};

ItemType	MENU_61Y_List[MENU_61Y_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,  pStrITEM_615},
    {	1,       	6,	        1,		    0,		D_NUM,	    pStrITEM_616},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_617},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_618},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_619},

};

ItemType	MENU_62X_List[MENU_62X_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,  pStrITEM_620},
    {	1,       	6,	        1,		    0,		D_NUM,	    pStrITEM_621},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_622},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_623},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_624},
};

ItemType	MENU_62Y_List[MENU_62Y_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,  pStrITEM_625},
    {	1,       	6,	        1,		    0,		D_NUM,	    pStrITEM_626},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_627},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_628},
    {	0,       	7,      	0,		    0,		D_ITL,	    pStrITEM_629},
};

ItemType	MENU_63X_List[MENU_63X_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,	pStrITEM_630},
    {	1,       	6,	        1,		    0,		D_NUM,	    pStrITEM_631},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_632},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_633},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_634},
};

ItemType	MENU_63Y_List[MENU_63Y_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,	pStrITEM_635},
    {	1,       	6,	        1,		    0,		D_NUM,	    pStrITEM_636},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_637},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_638},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_639},
};

ItemType	MENU_64X_List[MENU_64X_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,	pStrITEM_640},
    {	1,       	4,	        1,		    0,		D_NUM,	    pStrITEM_641},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_642},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_643},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_644},
};

ItemType	MENU_64Y_List[MENU_64Y_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,	pStrITEM_645},
    {	1,       	4,	        1,		    0,		D_NUM,	    pStrITEM_646},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_647},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_648},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_649},
};

ItemType	MENU_65X_List[MENU_65X_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,	pStrITEM_650},
    {	1,       	4,	        1,		    0,		D_NUM,	    pStrITEM_651},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_652},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_653},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_654},
};

ItemType	MENU_65Y_List[MENU_65Y_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,	pStrITEM_655},
    {	1,       	4,	        1,		    0,		D_NUM,	    pStrITEM_656},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_657},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_658},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_659},
};

ItemType	MENU_66X_List[MENU_66X_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,	pStrITEM_660},
    {	1,       	4,	        1,		    0,		D_NUM,	    pStrITEM_661},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_662},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_663},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_664},
};

ItemType	MENU_66Y_List[MENU_66Y_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,	pStrITEM_665},
    {	1,       	4,	        1,		    0,		D_NUM,	    pStrITEM_666},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_667},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_668},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_669},
};

ItemType	MENU_67X_List[MENU_67X_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,	pStrITEM_670},
    {	1,       	4,	        1,		    0,		D_NUM,	    pStrITEM_671},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_672},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_673},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_674},
};

ItemType	MENU_67Y_List[MENU_67Y_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,	pStrITEM_675},
    {	1,       	4,	        1,		    0,		D_NUM,	    pStrITEM_676},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_677},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_678},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_679},
};

ItemType	MENU_68X_List[MENU_68X_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,	pStrITEM_680},
    {	1,       	4,	        1,		    0,		D_NUM,	    pStrITEM_681},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_682},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_683},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_684},
};

ItemType	MENU_68Y_List[MENU_68Y_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,	pStrITEM_685},
    {	1,       	4,	        1,		    0,		D_NUM,	    pStrITEM_686},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_687},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_688},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_689},
};

ItemType	MENU_69X_List[MENU_69X_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,	pStrITEM_690},
    {	1,       	4,	        1,		    0,		D_NUM,	    pStrITEM_691},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_692},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_693},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_694},
};

ItemType	MENU_69Y_List[MENU_69Y_ITEM_MAX+1] =
{
    {	0,       	5,	        0,		    0,		D_STNTYPE,	pStrITEM_695},
    {	1,       	4,	        1,		    0,		D_NUM,	    pStrITEM_696},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_697},
    {	0,       	9999999,	0,		    0,		D_NUM,	    pStrITEM_698},
    {	0,       	7,	        0,		    0,		D_ITL,	    pStrITEM_699}
};



ItemType    MENU_7XX_List[MENU_7XX_ITEM_MAX+1] =
{
	//	Min		    Max		    Value	    Point	Type	    pStringAddress
	{	0,   	    50,         0,		    0,	    D_NUM,	    pStrITEM_700},  // TOTAL INH RACK
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_701},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_702},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_703},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_704},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_705},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_706},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_707},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_708},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_709},
	{	0,      	6999999,    0,   	    0,		D_RACK,	    pStrITEM_710},
    {	0,       	6999999,	0,          0,		D_RACK,	    pStrITEM_711},
    {	0,          6999999,	0,	        0,		D_RACK,	    pStrITEM_712},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_713},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_714},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_715},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_716},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_717},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_718},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_719},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_720},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_721},
	{	0,      	6999999,    0,   	    0,		D_RACK,	    pStrITEM_722},
    {	0,       	6999999,	0,          0,		D_RACK,	    pStrITEM_723},
    {	0,          6999999,	0,	        0,		D_RACK,	    pStrITEM_724},
    {	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_725},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_726},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_727},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_728},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_729},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_730},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_731},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_732},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_733},
	{	0,      	6999999,    0,   	    0,		D_RACK,	    pStrITEM_734},
    {	0,       	6999999,	0,          0,		D_RACK,	    pStrITEM_735},
    {	0,          6999999,	0,	        0,		D_RACK,	    pStrITEM_736},
    {	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_737},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_738},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_739},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_740},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_741},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_742},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_743},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_744},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_745},
	{	0,      	6999999,    0,   	    0,		D_RACK,	    pStrITEM_746},
    {	0,       	6999999,	0,          0,		D_RACK,	    pStrITEM_747},
    {	0,          6999999,	0,	        0,		D_RACK,	    pStrITEM_748},
    {	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_749},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_750},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_751},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_752},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_753},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_754},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_755},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_756},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_757},
	{	0,      	6999999,    0,   	    0,		D_RACK,	    pStrITEM_758},
    {	0,       	6999999,	0,          0,		D_RACK,	    pStrITEM_759},
    {	0,          6999999,	0,	        0,		D_RACK,	    pStrITEM_760},
    {	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_761},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_762},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_763},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_764},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_765},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_766},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_767},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_768},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_769},
    {	0,          6999999,	0,	        0,		D_RACK,	    pStrITEM_770},
    {	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_771},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_772},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_773},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_774},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_775},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_776},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_777},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_778},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_779},
    {	0,          6999999,	0,	        0,		D_RACK,	    pStrITEM_780},
    {	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_781},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_782},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_783},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_784},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_785},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_786},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_787},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_788},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_789},
    {	0,          6999999,	0,	        0,		D_RACK,	    pStrITEM_790},
    {	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_791},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_792},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_793},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_794},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_795},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_796},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_797},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_798},
	{	0,	        6999999,    0,		    0,		D_RACK,	    pStrITEM_799}
};

ItemType	MENU_8XX_List[MENU_8XX_ITEM_MAX+1] =
{
	//	Min		    Max		    Value	    Point	Type	    pStringAddress
	{	0,   	    49,         0,		    0,	    D_NUM,	    pStrITEM_800},  // TOTAL S RACK
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_801},      //RHS190509
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_802},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_803},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_804},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_805},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_806},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_807},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_808},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_809},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_810},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_811},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_812},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_813},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_814},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_815},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_816},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_817},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_818},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_819},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_820},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_821},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_822},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_823},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_824},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_825},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_826},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_827},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_828},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_829},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_830},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_831},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_832},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_833},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_834},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_835},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_836},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_837},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_838},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_839},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_840},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_841},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_842},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_843},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_844},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_845},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_846},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_847},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_848},
	{	0,	    22006999,   0,	        0,		D_SRACK,	pStrITEM_849},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_850},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_851},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_852},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_853},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_854},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_855},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_856},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_857},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_858},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_859},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_860},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_861},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_862},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_863},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_864},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_865},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_866},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_867},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_868},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_869},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_870},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_871},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_872},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_873},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_874},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_875},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_876},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_877},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_878},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_879},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_880},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_881},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_882},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_883},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_884},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_885},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_886},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_887},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_888},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_889},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_890},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_891},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_892},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_893},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_894},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_895},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_896},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_897},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_898},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_899},
};

ItemType	MENU_9XX_List[MENU_9XX_ITEM_MAX+1] =
{
	//	Min		Max		    Value	    Point   Type	        pStringAddress
	{	0,      1,	        0,		    0,		D_EXE,	        pStrITEM_900},      // ERROR INIT
	{	0,	    13,	        0,		    0,		D_SPROMINIT,	pStrITEM_901},      // SPROM INIT
	{	0,	    1,	        0,		    0,		D_ONOFF,	    pStrITEM_902},		// PRU OPTION (RHS210331)
	{	0,	    2,	        0,		    0,		D_SETUPMODE,	pStrITEM_903},      // Setup Mode
	{	-29999,	29999,	    0,		    0,		D_TIME,	        pStrITEM_904},      // MCU DATE/TIME
	{	0,	    5,	        0,		    0,		D_FKTYPE,       pStrITEM_905},      // FORK TYPE
	{	0,	    2,	        0,		    0,		D_USB,	        pStrITEM_906},      // USB, 1:WRITE 2:READ
	{	0,	    1,	        0,		    0,		D_NUM,	        pStrITEM_907},      // GCP COMM. TYPE      
	{	0,	    1,	        0,		    0,		D_ONOFF,	    pStrITEM_908},      // ETHERNET
	{	0,	    1,	        0,		    0,		D_ONOFF,	    pStrITEM_909},      // TS-ENB
	{	0,      1,		    0,		    0,		D_ONOFF,	    pStrITEM_910},      // MAINTENANCE CAGE
	{	0,	    4,	        0,		    0,		D_PDT,          pStrITEM_911},      // POS DATA TRANSFER
	{	0,	    1,	        0,		    0,		D_ONOFF,	    pStrITEM_912},      // OUTPUT TEST MODE

	{	0,	    4,	        0,		    0,		D_MDXINIT,	    pStrITEM_913},      // MDX INIT
	{	0,	    1,	        0,		    0,		D_ONOFF,	    pStrITEM_914},      // TRAV2
	{	0,	    0xFFFFFFFF,	0xC0A80064, 0,		D_ETHADDR,	    pStrITEM_915},      // IP ADDRESS    
	{	0,	    0xFFFFFFFF,	0xFFFFFF00,	0,		D_ETHADDR,	    pStrITEM_916},      // NETMASK ADDRESS
	{	0,	    0xFFFFFFFF,	0xC0A800FE,	0,		D_ETHADDR,	    pStrITEM_917},      // GATEWAY ADDRESS
	{	0,	    0xFFFF,	    50000,	    0,		D_NUM,	        pStrITEM_918},      // ETH PORT
	{	0,	    0xFFFFFFFF,	0xC0A800C9,	0,		D_ETHADDR,	    pStrITEM_919},      // DEST ADDRESS
	{	0,			0xFFFFFFFF,	0xC0A800C8,	0,		D_ETHADDR,	    pStrITEM_920},			// DRIVE ADDRESS
	{	0,			0xFFFFFFFF,	0xC0A800CA,	0,		D_ETHADDR,	    pStrITEM_921},			//  TOUCH ADDRESS
	{	-29999,	29999,	    0,		    0,		D_NUM,	        pStrITEM_922},
	{	-29999,	29999,	    0,		    0,		D_NUM,	        pStrITEM_923},
	{	-29999,	29999,	    0,		    0,		D_NUM,	        pStrITEM_924},
	{	-29999,	29999,	    0,		    0,		D_NUM,	        pStrITEM_925},
	{	1,	    29999,      40,			0,		D_NUM,	        pStrITEM_926},      // MC CHG CNT       //RHS180920
	{	1,	    29999,      50,			0,		D_NUM,	        pStrITEM_927},      // MC RDY CNT       //RHS180920
	{	0,	    29999,	    500,		0,		D_NUM,	        pStrITEM_928},      // MC FLT CNT           //RHS180920
	{	0,	    29999,	    10,			0,		D_NUM,	        pStrITEM_929},      // INV PSF RDY CNT  //RHS180920
	{	0,	99999999,	    0,		    0,		D_PARA,	        pStrITEM_930},
	{	-29999,	29999,	    0,		    0,		D_NUM,	        pStrITEM_931},
	{	-29999,	29999,	    0,		    0,		D_NUM,	        pStrITEM_932},
	{	-29999,	29999,	    0,		    0,		D_NUM,	        pStrITEM_933},
	{	-29999,	29999,	    0,		    0,		D_NUM,	        pStrITEM_934},
	{	-29999,	29999,	    0,		    0,		D_NUM,	        pStrITEM_935},
	{	-29999,	29999,	    0,		    0,		D_NUM,	        pStrITEM_936},
	{	-29999,	29999,	    0,		    0,		D_NUM,	        pStrITEM_937},
	{	-29999,	29999,	    0,		    0,		D_NUM,	        pStrITEM_938},
	{	-29999,	29999,	    0,		    0,		D_NUM,	        pStrITEM_939},
	{	-29999,	29999,		0,			0,		D_NUM,			pStrITEM_940},
	{	-29999,	29999,		0,			0,		D_NUM,			pStrITEM_941},
	{	-29999,	29999,		0,			0,		D_NUM,			pStrITEM_942},
	{	-29999,	29999,		0,			0,		D_NUM,			pStrITEM_943},
	{	-29999,	29999,		0,			0,		D_NUM,			pStrITEM_944},
	{	-29999,	29999,		0,			0,		D_NUM,			pStrITEM_945},
	{	-29999,	29999,		0,			0,		D_NUM,			pStrITEM_946},
	{	-29999,	29999,		0,			0,		D_NUM,			pStrITEM_947},
	{	-29999,	29999,		0,			0,		D_NUM,			pStrITEM_948},
	{	0,		29999,		10,			0,		D_NUM,			pStrITEM_949},		//RTF,R 타이머
	{	0,		29999,		10,			0,		D_NUM,			pStrITEM_950},		//GWLR
	{	0,		29999,		10,			0,		D_NUM,			pStrITEM_951},		//GDHFR
	{	0,		29999,		10,			0,		D_NUM,			pStrITEM_952},		//FOKLR타이머
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_953},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_954},
	{	0,	    1,	    0,		0,			D_ONOFF,pStrITEM_955},		//포크 홈복귀 옵션
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_956},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_957},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_958},
	{	0,	    500,	0,		0,			D_NUM,	pStrITEM_959},      // FORK STN UP POS 포크 상위치 [mm]  
	{	-100,	0,	    0,		0,			D_NUM,	pStrITEM_960},      // FORK STN DN POS 포크 하위치 [mm]
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_961},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_962},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_963},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_964},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_965},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_966},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_967},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_968},
	{	0,	    1,	    0,		0,			D_ONOFF,pStrITEM_969},		//RHS210114
	{	0,	    1,	    0,		0,			D_ONOFF,pStrITEM_970},
	{	0,	    1,	    0,		0,			D_ONOFF,pStrITEM_971},
	{	0,		2,		0,		0,			D_GCPSTOP,	pStrITEM_972},
	{	0,		4,		0,		0,			D_TESTMODE,pStrITEM_973},		//SELF TEST MODE
	{	0,		29999,	0,		0,			D_NUM,	pStrITEM_974},		//SELF TEST CNT
	{	0,		4,		0,		0,			D_NUM,	pStrITEM_975},		//FKNUM	Proc-1
	{	1,		6,		1,		0,			D_NUM,	pStrITEM_976},		//ROW
	{	0,		999,	1,		0,			D_NUM,	pStrITEM_977},		//BAY
	{	0,		999,	1,		0,			D_NUM,	pStrITEM_978},		//LEV
	{	0,		2,		0,		0,			D_NUM,	pStrITEM_979},		//MODE
	{	0,		4,		0,		0,			D_NUM,	pStrITEM_980},		//FKNUM Proc-2
	{	1,		6,		1,		0,			D_NUM,	pStrITEM_981},		//ROW
	{	0,		999,	1,		0,			D_NUM,	pStrITEM_982},		//BAY
	{	0,		999,	1,		0,			D_NUM,	pStrITEM_983},		//LEV
	{	0,		2,		0,		0,			D_NUM,	pStrITEM_984},		//MODE
	{	0,		4,		0,		0,			D_NUM,	pStrITEM_985},		//FKNUM Proc-3
	{	1,		6,		1,		0,			D_NUM,	pStrITEM_986},		//ROW
	{	0,		999,	1,		0,			D_NUM,	pStrITEM_987},		//BAY
	{	0,		999,	1,		0,			D_NUM,	pStrITEM_988},		//LEV
	{	0,		2,		0,		0,			D_NUM,	pStrITEM_989},		//MODE
	{	0,		4,		0,		0,			D_NUM,	pStrITEM_990},		//FKNUM Proc-4
	{	1,		6,		1,		0,			D_NUM,	pStrITEM_991},		//ROW
	{	0,		999,	1,		0,			D_NUM,	pStrITEM_992},		//BAY
	{	0,		999,	1,		0,			D_NUM,	pStrITEM_993},		//LEV
	{	0,		2,		0,		0,			D_NUM,	pStrITEM_994},		//MODE
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_995},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_996},
	{	-29999,	29999,	0,		0,			D_NUM,	pStrITEM_997},
	{	0,	    1,	    0,		0,			D_ONOFF,pStrITEM_998},
	{	0,	    1,	    0,		0,		    D_ONOFF,pStrITEM_999},
};


ItemType	PassList[PASSWORD_ITEM_MAX+1] =		//	0 + 1 = 1
{
	//	Min		Max		Value	Point	Type	pStringAddress
	{	0,		29999,	0,		0,		D_NUM,	&pStrPass	}
};

ItemType	LogoList[2] =							//	0 + 1 = 1
{
	//	Min		Max		Value	Point	Type	pStringAddress
	{	0,		0,		0,		0,		D_LOGO,	pStrLogo1	},
	{	0,		0,		0,		0,		D_LOGO,	pStrLogo2	}
};



/*======================================================================
	End of file.
======================================================================*/

