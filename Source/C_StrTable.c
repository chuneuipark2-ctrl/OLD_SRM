/*======================================================================
	File name		:	C_StrTable.c (Look-up Table)                    
                   
	Originator	:	Hyundai Elevator Co., Ltd.

	Target			:	TMS320F28335

	Version			:	1.00
======================================================================*/

/*======================================================================
	History		:
		2012-06-28,		Version 1.00
======================================================================*/

//							 0123456789012345
char pStrTopmenu[]			=		{"TOP MENU      "};

//	Top Level
char pStrMENU_0XX[]			=		{"MONITOR       "};
char pStrMENU_10X[]			=		{"CONTROL       "};
char pStrMENU_15X[]			=		{"SENSOR        "};
char pStrMENU_20X[]			=		{"LIFT DATA     "};
char pStrMENU_25X[]			=		{"TRAV DATA     "};
char pStrMENU_30X[]			=		{"FORK DATA     "};
char pStrMENU_35X[]			=		{"COMMAND SET   "};
char pStrMENU_4XX[]			=		{"RACK (LEVEL)  "};
char pStrMENU_5XX[]			=		{"RACK (BAY)    "};
char pStrMENU_6XX[]			=		{"STATION       "};
char pStrMENU_7XX[]			=		{"INH RACK      "};
char pStrMENU_8XX[]			=		{"SPECIAL RACK  "};
char pStrMENU_9XX[]			=		{"FACTORY       "};

//	MENU_0XX
char pStrMENU_00X[]         =		{"I/O           "};
char pStrMENU_01X[]         =		{"LIFT INV      "};
char pStrMENU_02X[]         =		{"TRAV INV      "};
char pStrMENU_03X[]         =		{"H-NET         "};
char pStrMENU_04X[]         =		{"S/C STATE     "};
char pStrMENU_05X[]         =		{"ERROR         "};
char pStrMENU_06X[]         =		{"MENU_06X      "};
char pStrMENU_07X[]         =		{"MENU_07X      "};
char pStrMENU_08X[]         =		{"MENU_08X      "};
char pStrMENU_09X[]         =		{"MENU_09X      "};

//	MENU_6XX
char pStrMENU_60X[]         =		{"STN COMMON    "};
char pStrMENU_61X[]         =		{"STN #1        "};
char pStrMENU_61Y[]         =		{"STN #2        "};
char pStrMENU_62X[]         =		{"STN #3        "};
char pStrMENU_62Y[]         =		{"STN #4        "};
char pStrMENU_63X[]         =		{"STN #5        "};
char pStrMENU_63Y[]         =		{"STN #6        "};
char pStrMENU_64X[]         =		{"STN #7        "};
char pStrMENU_64Y[]         =		{"STN #8        "};
char pStrMENU_65X[]         =		{"STN #9        "};
char pStrMENU_65Y[]         =		{"STN #10       "};
char pStrMENU_66X[]         =		{"STN #11       "};
char pStrMENU_66Y[]         =		{"STN #12       "};
char pStrMENU_67X[]         =		{"STN #13       "};
char pStrMENU_67Y[]         =		{"STN #14       "};
char pStrMENU_68X[]         =		{"STN #15       "};
char pStrMENU_68Y[]         =		{"STN #16       "};
char pStrMENU_69X[]         =		{"STN #17       "};
char pStrMENU_69Y[]         =		{"STN #18       "};


char pStrITEM_000[]			=		{"MCU I/O          "};
char pStrITEM_001[]			=		{"MCU S/W          "};
char pStrITEM_002[]           =		{"LIFT INV I/O     "};
char pStrITEM_003[]           =		{"TRAV1 INV I/O    "};
char pStrITEM_004[]           =		{"TRAV2 INV I/O    "};
char pStrITEM_005[]			=		{"STMC I/O         "};
char pStrITEM_006[]			=		{"STS1 (IN32)      "};
char pStrITEM_007[]			=		{"STS2 (IN16/OUT16)"};
char pStrITEM_008[]			=		{"STS3 (IN32)      "};
char pStrITEM_009[]			=		{"STS4 (IN16/OUT16)"};


char pStrITEM_010[]			=		{"LIFT INV CTRL 1  "};
char pStrITEM_011[]			=		{"LIFT INV CTRL 2  "};
char pStrITEM_012[]			=		{"LIFT INV CTRL 3  "};
char pStrITEM_013[]			=		{"LIFT INV CTRL 4  "};
char pStrITEM_014[]			=		{"LIFT INV STAT 1  "};
char pStrITEM_015[]			=		{"LIFT INV STAT 2  "};
char pStrITEM_016[]			=		{"LIFT INV STAT 3  "};
char pStrITEM_017[]			=		{"reserved         "};
char pStrITEM_018[]			=		{"reserved         "};
char pStrITEM_019[]			=		{"reserved         "};

char pStrITEM_020[]			=		{"TRAV INV1 CTRL 1 "};
char pStrITEM_021[]			=		{"TRAV INV1 CTRL 2 "};
char pStrITEM_022[]			=		{"TRAV INV1 CTRL 3 "};
char pStrITEM_023[]			=		{"TRAV INV1 CTRL 4 "};
char pStrITEM_024[]			=		{"TRAV INV1 STAT 1 "};
char pStrITEM_025[]			=		{"TRAV INV1 STAT 2 "};
char pStrITEM_026[]			=		{"TRAV INV1 STAT 3 "};
char pStrITEM_027[]			=		{"TRAV INV2 STAT 1 "};
char pStrITEM_028[]			=		{"TRAV INV2 STAT 2 "};
char pStrITEM_029[]			=		{"TRAV INV2 STAT 3 "};

char pStrITEM_030[]			=		{"H-NET STATE 1    "};
char pStrITEM_031[]			=		{"H-NET STATE 2    "};
char pStrITEM_032[]			=		{"H-NET STATE 3    "};
char pStrITEM_033[]			=		{"H-NET STATE 4    "};
char pStrITEM_034[]			=		{"H-NET STATE 5    "};
char pStrITEM_035[]			=		{"reserved         "};
char pStrITEM_036[]			=		{"reserved         "};
char pStrITEM_037[]			=		{"reserved         "};
char pStrITEM_038[]			=		{"reserved         "};
char pStrITEM_039[]			=		{"reserved         "};

char pStrITEM_040[]			=		{"LIFT MONITOR 1   "};
char pStrITEM_041[]			=		{"TRAV MONITOR 2   "};
char pStrITEM_042[]			=		{"PROC DATA 1      "};
char pStrITEM_043[]			=		{"PROC DATA 2      "};
char pStrITEM_044[]			=		{"FORK ENCODER 1   "};
char pStrITEM_045[]			=		{"FORK HOME     "};
char pStrITEM_046[]			=		{"FK1STATUS     "};
char pStrITEM_047[]			=		{"FK2STATUS     "};
char pStrITEM_048[]			=		{"COMM DATA     "};
char pStrITEM_049[]			=		{"ABOUT CRANE   "};

char pStrITEM_050[]			=		{"ITEM_050      "};
char pStrITEM_051[]			=		{"ITEM_051      "};
char pStrITEM_052[]			=		{"ITEM_052      "};
char pStrITEM_053[]			=		{"ITEM_053      "};
char pStrITEM_054[]			=		{"ITEM_054      "};
char pStrITEM_055[]			=		{"ITEM_055      "};
char pStrITEM_056[]			=		{"ITEM_056      "};
char pStrITEM_057[]			=		{"ITEM_057      "};
char pStrITEM_058[]			=		{"ITEM_058      "};
char pStrITEM_059[]			=		{"ITEM_059      "};

char pStrITEM_060[]			=		{"LIFT INV MON      "};     // ksh SEW MONITOR  TEST
char pStrITEM_061[]			=		{"ITEM_061      "};
char pStrITEM_062[]			=		{"ITEM_062      "};
char pStrITEM_063[]			=		{"ITEM_063      "};
char pStrITEM_064[]			=		{"ITEM_064      "};
char pStrITEM_065[]			=		{"ITEM_065      "};
char pStrITEM_066[]			=		{"ITEM_066      "};
char pStrITEM_067[]			=		{"ITEM_067      "};
char pStrITEM_068[]			=		{"ITEM_068      "};
char pStrITEM_069[]			=		{"ITEM_069      "};

char pStrITEM_070[]			=		{"ITEM_070      "};
char pStrITEM_071[]			=		{"ITEM_071      "};
char pStrITEM_072[]			=		{"ITEM_072      "};
char pStrITEM_073[]			=		{"ITEM_073      "};
char pStrITEM_074[]			=		{"ITEM_074      "};
char pStrITEM_075[]			=		{"ITEM_075      "};
char pStrITEM_076[]			=		{"ITEM_076      "};
char pStrITEM_077[]			=		{"ITEM_077      "};
char pStrITEM_078[]			=		{"ITEM_078      "};
char pStrITEM_079[]			=		{"ITEM_079      "};

char pStrITEM_080[]			=		{"ITEM_080      "};
char pStrITEM_081[]			=		{"ITEM_081      "};
char pStrITEM_082[]			=		{"ITEM_082      "};
char pStrITEM_083[]			=		{"ITEM_083      "};
char pStrITEM_084[]			=		{"ITEM_084      "};
char pStrITEM_085[]			=		{"ITEM_085      "};
char pStrITEM_086[]			=		{"ITEM_086      "};
char pStrITEM_087[]			=		{"ITEM_087      "};
char pStrITEM_088[]			=		{"ITEM_088      "};
char pStrITEM_089[]			=		{"ITEM_089      "};

char pStrITEM_090[]			=		{"ITEM_090      "};
char pStrITEM_091[]			=		{"ITEM_091      "};
char pStrITEM_092[]			=		{"ITEM_092      "};
char pStrITEM_093[]			=		{"ITEM_093      "};
char pStrITEM_094[]			=		{"ITEM_094      "};
char pStrITEM_095[]			=		{"ITEM_095      "};
char pStrITEM_096[]			=		{"ITEM_096      "};
char pStrITEM_097[]			=		{"ITEM_097      "};
char pStrITEM_098[]			=		{"ITEM_098      "};
char pStrITEM_099[]			=		{"ITEM_099      "};

char pStrITEM_100[]			=		{"SC ID            "};
char pStrITEM_101[]			=		{"MODEM FAULT      "};
char pStrITEM_102[]			=		{"H-NET FAULT      "};
char pStrITEM_103[]			=		{"H-NET BPS        "};
char pStrITEM_104[]			=		{"TOUCH SCREEN     "};
char pStrITEM_105[]			=		{"DEC SEN RESPONSE "};
char pStrITEM_106[]			=		{"LT CALIBRATION   "};
char pStrITEM_107[]			=		{"TR CALIBRATION   "};
char pStrITEM_108[]			=		{"FK DELAY CNT 1   "};
char pStrITEM_109[]			=		{"FK DELAY CNT 2   "};
char pStrITEM_110[]			=		{"ERR BZ OFF CNT   "};
char pStrITEM_111[]			=		{"BK OFF-TIME CNT  "};
char pStrITEM_112[]			=		{"STN OVER-TIME CNT"};
char pStrITEM_113[]			=		{"DST OVER-TIME CNT"};
char pStrITEM_114[]			=		{"FK OVER-TIME CNT "};
char pStrITEM_115[]			=		{"WRN BZ OFF CNT   "};
char pStrITEM_116[]			=		{"FK UP MM         "};
char pStrITEM_117[]			=		{"FK DOWN MM       "};
char pStrITEM_118[]			=		{"FK1-FK2 MM       "};
char pStrITEM_119[]			=		{"POS DOG CHECK    "};
char pStrITEM_120[]			=		{"BAY NUM OFFSET   "};
char pStrITEM_121[]			=		{"LEV NUM OFFSET   "};
char pStrITEM_122[]			=		{"LSU/D, SSU/D TYPE"};
char pStrITEM_123[]			=		{"GROUP NUM        "};
char pStrITEM_124[]			=		{"LT CONTROL TYPE  "};
char pStrITEM_125[]			=		{"TR CONTROL TYPE  "};
char pStrITEM_126[]			=		{"PROJECT NUM      "};
char pStrITEM_127[]			=		{"LIMIT SW FAULT   "};
char pStrITEM_128[]			=		{"FK1 HOME STOP CNT"};
char pStrITEM_129[]			=		{"FK2 HOME STOP CNT"};
char pStrITEM_130[]			=		{"FOKL/FOKR TYPE   "};
char pStrITEM_131[]			=		{"LT/TR SEQC TYPE  "};
char pStrITEM_132[]			=		{"FK AUTO HOME CNT "};
char pStrITEM_133[]			=		{"STN INTERLOCK TYP"};
char pStrITEM_134[]			=		{"STN DSTL/R FAULT "};
char pStrITEM_135[]			=		{"HOME RETURN FAULT"};
char pStrITEM_136[]			=		{"LT CRP STOP DLY 1"};
char pStrITEM_137[]			=		{"LT CRP STOP DLY 2"};
char pStrITEM_138[]			=		{"LT HYSTERESIS MM "};//RHS171007
char pStrITEM_139[]			=		{"TR HYSTERESIS MM "};//RHS171007
//char pStrITEM_140[]			=		{"FK DELAY TIME"};//RHS171015
char pStrITEM_140[]			=		{"UBK OPEARTION CNT"};//HSH171015
char pStrITEM_141[]			=		{"UBK ON-TIME CNT  "};//HSH171015
char pStrITEM_142[]			=		{"UBK OFF-TIME CNT "};//HSH171015
char pStrITEM_143[]			=		{"FK OUT GWL/R FLT "};
char pStrITEM_144[]			=		{"Reserved         "};//RHS190123
char pStrITEM_145[]			=		{"VARIANT UP MM   "};           //RHS200108
char pStrITEM_146[]			=		{"FK DELAY CNT 3   "};      //RHS200311
char pStrITEM_147[]			=		{"UP INC/GOV FLT  "};//RHS190828     // 231205   UP INC SEN FLT ->  UP INC/GOV FLT
char pStrITEM_148[]			=		{"PROC CNT         "};
char pStrITEM_149[]			=		{"Reserved         "};

char pStrITEM_150[]			=		{"GWL1/2        "};
char pStrITEM_151[]			=		{"GWR1/2        "};
char pStrITEM_152[]			=		{"GDHFL1/2      "};
char pStrITEM_153[]			=		{"GDHFR1/2      "};
char pStrITEM_154[]			=		{"GDHRL1/2      "};
char pStrITEM_155[]			=		{"GDHRR1/2      "};
char pStrITEM_156[]			=		{"FOKL1/2       "};
char pStrITEM_157[]			=		{"FOKR1/2       "};
char pStrITEM_158[]			=		{"DSTL1/2       "};
char pStrITEM_159[]			=		{"DSTR1/2       "};
char pStrITEM_160[]			=		{"GDHHL         "};
char pStrITEM_161[]			=		{"GDHHR         "};
char pStrITEM_162[]			=		{"RTF           "};
char pStrITEM_163[]			=		{"RTR           "};
char pStrITEM_164[]			=		{"GWL1e         "};
char pStrITEM_165[]			=		{"GWR1e         "};
char pStrITEM_166[]			=		{"DSTL1e        "};
char pStrITEM_167[]			=		{"DSTR1e        "};
char pStrITEM_168[]			=		{"DSTLR1/2      "};
char pStrITEM_169[]			=		{"DSTRR1/2      "};
char pStrITEM_170[]			=		{"ODSTL1/2      "};
char pStrITEM_171[]			=		{"ODSTR1/2      "};
char pStrITEM_172[]			=		{"DSTL2e        "};
char pStrITEM_173[]			=		{"DSTR2e        "};
char pStrITEM_174[]			=		{"reserved      "};
char pStrITEM_175[]			=		{"reserved      "};
char pStrITEM_176[]			=		{"reserved      "};
char pStrITEM_177[]			=		{"reserved      "};
char pStrITEM_178[]			=		{"reserved      "};
char pStrITEM_179[]			=		{"reserved      "};
char pStrITEM_180[]			=		{"reserved      "};
char pStrITEM_181[]			=		{"reserved      "};
char pStrITEM_182[]			=		{"reserved      "};
char pStrITEM_183[]			=		{"reserved      "};
char pStrITEM_184[]			=		{"reserved      "};
char pStrITEM_185[]			=		{"reserved      "};
char pStrITEM_186[]			=		{"reserved      "};
char pStrITEM_187[]			=		{"reserved      "};
char pStrITEM_188[]			=		{"reserved      "};
char pStrITEM_189[]			=		{"reserved      "};
char pStrITEM_190[]			=		{"reserved      "};
char pStrITEM_191[]			=		{"reserved      "};
char pStrITEM_192[]			=		{"reserved      "};
char pStrITEM_193[]			=		{"reserved      "};
char pStrITEM_194[]			=		{"reserved      "};
char pStrITEM_195[]			=		{"reserved      "};
char pStrITEM_196[]			=		{"reserved      "};
char pStrITEM_197[]			=		{"reserved      "};
char pStrITEM_198[]			=		{"reserved      "};
char pStrITEM_199[]			=		{"reserved      "};

char pStrITEM_200[]			=		{"LT SPD (AT-H)    "};
//char pStrITEM_201[]			=		{"LT ACC (AT-H)    "};//RHS190829
char pStrITEM_201[]			=		{"LT ACCDEC(AT-H)"};
char pStrITEM_202[]			=		{"reserved        "};
#ifndef  __USE_MDX
char pStrITEM_203[]			=		{"LT JTACC (AT-H)  "};
char pStrITEM_204[]			=		{"LT JTDEC (AT-H)  "};
#else
char pStrITEM_203[]			=		{"LT JT1           "};
char pStrITEM_204[]			=		{"LT UP-DN SPD     "};
#endif

char pStrITEM_205[]			=		{"LT SPD (AT-M)    "};
//char pStrITEM_206[]			=		{"LT ACC (AT-M)    "};
//char pStrITEM_207[]			=		{"LT DEC (AT-M)    "};
char pStrITEM_206[]			=		{"LT ACCDEC(AT-M)"};
char pStrITEM_207[]			=		{"reserved        "};
#ifndef  __USE_MDX
char pStrITEM_208[]			=		{"LT JTACC (AT-M)  "};
char pStrITEM_209[]			=		{"LT JTDEC (AT-M)  "};
#else
char pStrITEM_208[]			=		{"reserved         "};
char pStrITEM_209[]			=		{"reserved         "};
#endif

char pStrITEM_210[]			=		{"LT SPD (MA-M)    "}; 
//char pStrITEM_211[]			=		{"LT ACC (MA-M)    "};
//char pStrITEM_212[]			=		{"LT DEC (MA-M)    "};

char pStrITEM_211[]			=		{"LT ACCDEC(MA-M)"};
char pStrITEM_212[]			=		{"reserved         "};
#ifdef  __USE_HIMC
char pStrITEM_213[]			=		{"LT JTACC (MA-M)  "};
char pStrITEM_214[]			=		{"LT JTDEC (MA-M)  "};
#else
char pStrITEM_213[]			=		{"reserved         "};
char pStrITEM_214[]			=		{"reserved         "};
#endif

char pStrITEM_215[]			=		{"LT SPD (MA-L)    "};
//char pStrITEM_216[]			=		{"LT ACC (MA-L)    "};
//char pStrITEM_217[]			=		{"LT DEC (MA-L)    "};
char pStrITEM_216[]			=		{"LT ACCDEC(MA-L)"};
char pStrITEM_217[]			=		{"reserved         "};
#ifdef  __USE_HIMC
char pStrITEM_218[]			=		{"LT JTACC (MA-L)  "};
char pStrITEM_219[]			=		{"LT JTDEC (MA-L)  "};
#else
char pStrITEM_218[]			=		{"reserved         "};
char pStrITEM_219[]			=		{"reserved         "};
#endif

char pStrITEM_220[]			=		{"LT SPD (FORCED)  "};
//char pStrITEM_221[]			=		{"LT ACC (FORCED)  "};
//char pStrITEM_222[]			=		{"LT DEC (FORCED)  "};
char pStrITEM_221[]			=		{"LT ACCDEC(FCD) "};
char pStrITEM_222[]			=		{"reserved         "};
#ifdef  __USE_HIMC
char pStrITEM_223[]			=		{"LT JTACC (FORCED)"};
char pStrITEM_224[]			=		{"LT JTDEC (FORCED)"};
#else
char pStrITEM_223[]			=		{"reserved         "};
char pStrITEM_224[]			=		{"reserved         "};
#endif

char pStrITEM_225[]			=		{"LT SPD1 (HOME)   "};
char pStrITEM_226[]			=		{"LT SPD2 (HOME)   "};
char pStrITEM_227[]			=		{"LT ACCDEC(HOME)"};
char pStrITEM_228[]			=		{"reserved         "};
char pStrITEM_229[]			=		{"reserved         "};
//char pStrITEM_227[]			=		{"LT ACC (HOME)    "};
//char pStrITEM_228[]			=		{"LT DEC1 (HOME)   "};
//char pStrITEM_229[]			=		{"LT DEC2 (HOME)   "};
char pStrITEM_230[]			=		{"LT DEC (EMG)     "};
char pStrITEM_231[]			=		{"LT JTDEC (EMG)   "};
char pStrITEM_232[]			=		{"LT SW LIMIT (HP) "};
char pStrITEM_233[]			=		{"LT SW LIMIT (OP) "};
char pStrITEM_234[]			=		{"LT POSI TOLERANCE"};
#ifdef  __USE_HIMC
char pStrITEM_235[]			=		{"reserved         "};
#else
char pStrITEM_235[]			=		{"LT LAG ERROR     "};
#endif
char pStrITEM_236[]			=		{"LT MIN MM        "};
char pStrITEM_237[]			=		{"LT MAX MM        "};
char pStrITEM_238[]			=		{"LT TOTAL MM      "};
char pStrITEM_239[]			=		{"LT DEC MM (AT-H) "};
char pStrITEM_240[]			=		{"LT DEC MM (EMG-H)"};
char pStrITEM_241[]			=		{"LT DEC MM (AT-M) "};
char pStrITEM_242[]			=		{"LT DEC MM (EMG-M)"};
char pStrITEM_243[]			=		{"LT POSI OFFSET   "};
char pStrITEM_244[]			=		{"LT CREEP SPD     "};
char pStrITEM_245[]			=		{"LT CREEP DEC     "};
char pStrITEM_246[]			=		{"LT CREEP MM      "};
char pStrITEM_247[]			=		{"LT ADD LOAD MM   "};
#ifdef  __USE_MDX
char pStrITEM_248[]			=		{"LT RPM/MPM       "};
#else
char pStrITEM_248[]         =       {"reserved         "};
#endif
char pStrITEM_249[]			=		{"LT POSITION GAIN "};

char pStrITEM_250[]			=		{"TR SPD (AT-H)    "};
//char pStrITEM_251[]			=		{"TR ACC (AT-H)    "};
//char pStrITEM_252[]			=		{"TR DEC (AT-H)    "};
char pStrITEM_251[]			=		{"TR ACCDEC(AT-H)"};
char pStrITEM_252[]			=		{"reserved         "};
#ifdef  __USE_HIMC
char pStrITEM_253[]			=		{"TR JTACC (AT-H)  "};
char pStrITEM_254[]			=		{"TR JTDEC (AT-H)  "};
#else
char pStrITEM_253[]			=		{"TR JT            "};
char pStrITEM_254[]			=		{"reserved         "};
#endif

char pStrITEM_255[]			=		{"TR SPD (AT-M)    "};
//char pStrITEM_256[]			=		{"TR ACC (AT-M)    "};
//char pStrITEM_257[]			=		{"TR DEC (AT-M)    "};
char pStrITEM_256[]			=		{"TR ACCDEC(AT-M)"};
char pStrITEM_257[]			=		{"reserved         "};
#ifdef  __USE_HIMC
char pStrITEM_258[]			=		{"TR JTACC (AT-M)  "};
char pStrITEM_259[]			=		{"TR JTDEC (AT-M)  "};
#else
char pStrITEM_258[]			=		{"reserved         "};
char pStrITEM_259[]			=		{"reserved         "};
#endif
char pStrITEM_260[]			=		{"TR SPD (MA-M)    "}; 
//char pStrITEM_261[]			=		{"TR ACC (MA-M)    "};
//char pStrITEM_262[]			=		{"TR DEC (MA-M)    "}; 
char pStrITEM_261[]			=		{"TR ACCDEC(MA-M)"};
char pStrITEM_262[]			=		{"reserved         "};
#ifdef  __USE_HIMC
char pStrITEM_263[]			=		{"TR JTACC (MA-M)  "};
char pStrITEM_264[]			=		{"TR JTDEC (MA-M)  "};
#else
char pStrITEM_263[]			=		{"reserved         "};
char pStrITEM_264[]			=		{"reserved         "};
#endif

char pStrITEM_265[]			=		{"TR SPD (MA-L)    "};
//char pStrITEM_266[]			=		{"TR ACC (MA-L)    "};
//char pStrITEM_267[]			=		{"TR DEC (MA-L)    "};
char pStrITEM_266[]			=		{"TR ACCDEC(MA-L)"};
char pStrITEM_267[]			=		{"reserved         "};
#ifdef  __USE_HIMC
char pStrITEM_268[]			=		{"TR JTACC (MA-L)  "};
char pStrITEM_269[]			=		{"TR JTDEC (MA-L)  "};
#else
char pStrITEM_268[]			=		{"reserved         "};
char pStrITEM_269[]			=		{"reserved         "};
#endif

char pStrITEM_270[]			=		{"TR SPD (FORCED)  "};
//char pStrITEM_271[]			=		{"TR ACC (FORCED)  "};
//char pStrITEM_272[]			=		{"TR DEC (FORCED)  "};
char pStrITEM_271[]			=		{"TR ACCDEC(FCD) "};
char pStrITEM_272[]			=		{"reserved         "};
#ifdef  __USE_HIMC
char pStrITEM_273[]			=		{"TR JTACC (FORCED)"};
char pStrITEM_274[]			=		{"TR JTDEC (FORCED)"};
#else
char pStrITEM_273[]			=		{"reserved         "};
char pStrITEM_274[]			=		{"reserved         "};
#endif

char pStrITEM_275[]			=		{"TR SPD1 (HOME)   "};
char pStrITEM_276[]			=		{"TR SPD2 (HOME)   "};
char pStrITEM_277[]			=		{"TR ACCDEC(HOME)"};
char pStrITEM_278[]			=		{"reserved         "};
char pStrITEM_279[]			=		{"reserved         "};
//char pStrITEM_277[]			=		{"TR ACC (HOME)    "};
//char pStrITEM_278[]			=		{"TR DEC1 (HOME)   "};
//char pStrITEM_279[]			=		{"TR DEC2 (HOME)   "};
char pStrITEM_280[]			=		{"TR DEC (EMG)     "};
char pStrITEM_281[]			=		{"TR JTDEC (EMG)   "};
char pStrITEM_282[]			=		{"TR SW LIMIT (HP) "};
char pStrITEM_283[]			=		{"TR SW LIMIT (OP) "};
char pStrITEM_284[]			=		{"TR POSI TOLERANCE"};
#ifdef  __USE_HIMC
char pStrITEM_285[]			=		{"reserved         "};
#else
char pStrITEM_285[]			=		{"TR LAG ERROR     "};
#endif
char pStrITEM_286[]			=		{"TR MIN MM        "};
char pStrITEM_287[]			=		{"TR MAX MM        "};
char pStrITEM_288[]			=		{"TR TOTAL MM      "};
char pStrITEM_289[]			=		{"TR DEC MM (AT-H) "};
char pStrITEM_290[]			=		{"TR DEC MM (EMG-H)"};
char pStrITEM_291[]			=		{"TR DEC MM (AT-M) "};
char pStrITEM_292[]			=		{"TR DEC MM (EMG-M)"};
char pStrITEM_293[]			=		{"TR POSI OFFSET   "};
char pStrITEM_294[]			=		{"TR CREEP SPD     "};
char pStrITEM_295[]			=		{"TR CREEP DEC     "};
char pStrITEM_296[]			=		{"TR CREEP MM      "};
char pStrITEM_297[]			=		{"TR ADD LOAD MM   "};
#ifdef  __USE_MDX
char pStrITEM_298[]			=		{"TR RPM/MPM       "};
#else
char pStrITEM_298[]         =       {"reserved         "};
#endif
char pStrITEM_299[]			=		{"TR POSITION GAIN "};


#ifdef  __USE_MDX_FK
char pStrITEM_300[]			=		{"FK USPD(AT-H)    "};
char pStrITEM_301[]			=		{"FK LSPD          "};
char pStrITEM_302[]			=		{"FK ACC           "};
char pStrITEM_303[]			=		{"FK DEC           "};
char pStrITEM_304[]			=		{"FK Jerk         "};           // 240621 shk 저크설정 추가
char pStrITEM_305[]			=		{"FK USPD(AT-M,MT) "};
char pStrITEM_306[]			=		{"reserved         "};
char pStrITEM_307[]			=		{"reserved         "};
char pStrITEM_308[]			=		{"reserved         "};
char pStrITEM_309[]			=		{"reserved         "};
char pStrITEM_310[]			=		{"reserved         "};
char pStrITEM_311[]			=		{"reserved         "};
char pStrITEM_312[]			=		{"reserved         "};
char pStrITEM_313[]			=		{"FK C STOP DLY     "};      // 포크센터 정지 딜레이
char pStrITEM_314[]			=		{"FK L STOP DLY(F) "};			//FK LOUT DLY(F)
char pStrITEM_315[]			=		{"FK L STOP DLY(M) "};		//FK LOUT DLY(M)
char pStrITEM_316[]			=		{"FK L STOP DLY(H) "};		//FK LOUT DLY(H)
char pStrITEM_317[]			=		{"FK R STOP DLY(F) "};		//FK ROUT DLY(F)
char pStrITEM_318[]			=		{"FK R STOP DLY(M) "};		//FK ROUT DLY(M)
char pStrITEM_319[]			=		{"FK R STOP DLY(H) "};		//FK ROUT DLY(H)
char pStrITEM_320[]			=		{"FK HOME SPD      "};

char pStrITEM_321[]			=		{"reserved         "};
char pStrITEM_322[]			=		{"reserved         "};
char pStrITEM_323[]			=		{"reserved         "};
char pStrITEM_324[]			=		{"reserved         "};
#else
char pStrITEM_300[]			=		{"FK USPD(AT-H)    "};
char pStrITEM_301[]			=		{"FK LSPD(AT-H)    "};
char pStrITEM_302[]			=		{"FK ACC (AT-H)    "};
char pStrITEM_303[]			=		{"FK DEC (AT-H)    "};
char pStrITEM_304[]			=		{"FK JT  (AT-H)    "};
char pStrITEM_305[]			=		{"FK USPD(AT-M)    "};
char pStrITEM_306[]			=		{"FK LSPD(AT-M)    "};
char pStrITEM_307[]			=		{"FK ACC (AT-M)    "};
char pStrITEM_308[]			=		{"FK DEC (AT-M)    "};
char pStrITEM_309[]			=		{"FK JT  (AT-M)    "};
char pStrITEM_310[]			=		{"FK USPD(MT)      "};
char pStrITEM_311[]			=		{"FK LSPD(MT)      "};
char pStrITEM_312[]			=		{"FK ACC (MT)      "};
char pStrITEM_313[]			=		{"FK DEC (MT)      "};
char pStrITEM_314[]			=		{"FK JT  (MT)      "};
char pStrITEM_315[]			=		{"FK USPD(FORCED)  "};
char pStrITEM_316[]			=		{"FK LSPD(FORCED)  "};
char pStrITEM_317[]			=		{"FK ACC (FORCED)  "};
char pStrITEM_318[]			=		{"FK DEC (FORCED)  "};
char pStrITEM_319[]			=		{"FK JT  (FORCED)  "};
char pStrITEM_320[]			=		{"FK USPD(HOME)    "};
char pStrITEM_321[]			=		{"FK LSPD(HOME)    "};
char pStrITEM_322[]			=		{"FK ACC (HOME)    "};
char pStrITEM_323[]			=		{"FK DEC (HOME)    "};
char pStrITEM_324[]			=		{"FK JT  (HOME)    "};
#endif

char pStrITEM_325[]			=		{"FK ST CNT(AT-H,F)"};
char pStrITEM_326[]			=		{"FK ST CNT(AT-M,F)"};

#ifdef  __USE_HIMC
char pStrITEM_327[]			=		{"reserved         "};
char pStrITEM_328[]			=		{"reserved         "};
char pStrITEM_329[]			=		{"reserved         "};
char pStrITEM_330[]			=		{"reserved         "};
#elif  __USE_MDX_FK
char pStrITEM_327[]			=		{"FK RATE MPM      "};
char pStrITEM_328[]			=		{"FK RATE RPM      "};
char pStrITEM_329[]			=		{"FK1 INV OPTION   "};
char pStrITEM_330[]			=		{"FK2 INV OPTION   "};
#else
char pStrITEM_327[]			=		{"FK RATE MPM      "};
char pStrITEM_328[]			=		{"FK RATE RPM      "};
char pStrITEM_329[]			=		{"CMX (PA06)       "};
char pStrITEM_330[]			=		{"CDV (PA07)       "};
#endif

char pStrITEM_331[]			=		{"FK ST CNT(AT-H,H)"};
char pStrITEM_332[]			=		{"FK ST CNT(AT-M,H)"};
char pStrITEM_333[]			=		{"FK POSI TOLERENCE"};
char pStrITEM_334[]			=		{"FK HYSTERESIS MM "};
char pStrITEM_335[]			=		{"FK DELAY_L2C     "};//{"reserved         "};
char pStrITEM_336[]			=		{"FK DELAY_R2C    "};//{"reserved         "};
char pStrITEM_337[]			=		{"reserved         "};
char pStrITEM_338[]			=		{"FK ST CNT(AT-H,M)"};
char pStrITEM_339[]			=		{"FK ST CNT(AT-M,M)"};
char pStrITEM_340[]			=		{"FK STROKE CONTROL"};
char pStrITEM_341[]			=		{"FK STROKE MM(LF) "};

char pStrITEM_342[]			=		{"FK STROKE MM(LH) "};
char pStrITEM_343[]			=		{"FK STROKE MM(LM) "};
char pStrITEM_344[]			=		{"FK CREEP MM      "};
char pStrITEM_345[]			=		{"FK ENC PULSE/MM  "};
char pStrITEM_346[]			=		{"FK STROKE MM(RF) "};//{"reserved         "};
char pStrITEM_347[]			=		{"FK STROKE MM(RH) "};//{"reserved         "};
char pStrITEM_348[]			=		{"FK STROKE MM(RM) "};//{"reserved         "};
char pStrITEM_349[]			=		{"FK POSITION GAIN "};


char pStrITEM_350[]			=		{"MCU READY        "};
char pStrITEM_351[]			=		{"reserved         "};
char pStrITEM_352[]			=		{"CMD1-FK NUM      "};
char pStrITEM_353[]			=		{"CMD1-STN         "};
char pStrITEM_354[]			=		{"CMD1-ROW         "};
char pStrITEM_355[]			=		{"CMD1-BAY         "};
char pStrITEM_356[]			=		{"CMD1-LEV         "};
char pStrITEM_357[]			=		{"CMD1-ACT         "};
char pStrITEM_358[]			=		{"CMD2-FK NUM      "};
char pStrITEM_359[]			=		{"CMD2-STN         "};
char pStrITEM_360[]			=		{"CMD2-ROW         "};
char pStrITEM_361[]			=		{"CMD2-BAY         "};
char pStrITEM_362[]			=		{"CMD2-LEV         "};
char pStrITEM_363[]			=		{"CMD2-ACT        "};
char pStrITEM_364[]			=		{"CMD3-FK NUM      "};
char pStrITEM_365[]			=		{"CMD3-STN         "};
char pStrITEM_366[]			=		{"CMD3-ROW         "};
char pStrITEM_367[]			=		{"CMD3-BAY         "};
char pStrITEM_368[]			=		{"CMD3-LEV         "};
char pStrITEM_369[]			=		{"CMD3-ACT        "};
char pStrITEM_370[]			=		{"CMD4-FK NUM      "};
char pStrITEM_371[]			=		{"CMD4-STN         "};
char pStrITEM_372[]			=		{"CMD4-ROW         "};
char pStrITEM_373[]			=		{"CMD4-BAY         "};
char pStrITEM_374[]			=		{"CMD4-LEV         "};
char pStrITEM_375[]			=		{"CMD4-ACT        "};
char pStrITEM_376[]			=		{"reserved         "};
char pStrITEM_377[]			=		{"reserved         "};
char pStrITEM_378[]			=		{"reserved         "};
char pStrITEM_379[]			=		{"reserved         "};
char pStrITEM_380[]			=		{"reserved         "};
char pStrITEM_381[]			=		{"reserved         "};
char pStrITEM_382[]			=		{"reserved         "};
char pStrITEM_383[]			=		{"reserved         "};
char pStrITEM_384[]			=		{"reserved         "};
char pStrITEM_385[]			=		{"reserved         "};
char pStrITEM_386[]			=		{"reserved         "};
char pStrITEM_387[]			=		{"reserved         "};
char pStrITEM_388[]			=		{"reserved         "};
char pStrITEM_389[]			=		{"reserved         "};
char pStrITEM_390[]			=		{"reserved         "};
char pStrITEM_391[]			=		{"reserved         "};
char pStrITEM_392[]			=		{"reserved         "};
char pStrITEM_393[]			=		{"reserved         "};
char pStrITEM_394[]			=		{"reserved         "};
char pStrITEM_395[]			=		{"reserved         "};
char pStrITEM_396[]			=		{"reserved         "};
char pStrITEM_397[]			=		{"reserved         "};
char pStrITEM_398[]			=		{"reserved         "};
char pStrITEM_399[]			=		{"reserved         "};

char pStrITEM_400[]			=		{"TOTAL LEV     "};
char pStrITEM_401[]			=		{"LEV01 [MM]    "};
char pStrITEM_402[]			=		{"LEV02 [MM]    "};
char pStrITEM_403[]			=		{"LEV03 [MM]    "};
char pStrITEM_404[]			=		{"LEV04 [MM]    "};
char pStrITEM_405[]			=		{"LEV05 [MM]    "};
char pStrITEM_406[]			=		{"LEV06 [MM]    "};
char pStrITEM_407[]			=		{"LEV07 [MM]    "};
char pStrITEM_408[]			=		{"LEV08 [MM]    "};
char pStrITEM_409[]			=		{"LEV09 [MM]    "};
char pStrITEM_410[]			=		{"LEV10 [MM]    "};
char pStrITEM_411[]			=		{"LEV11 [MM]    "};
char pStrITEM_412[]			=		{"LEV12 [MM]    "};
char pStrITEM_413[]			=		{"LEV13 [MM]    "};
char pStrITEM_414[]			=		{"LEV14 [MM]    "};
char pStrITEM_415[]			=		{"LEV15 [MM]    "};
char pStrITEM_416[]			=		{"LEV16 [MM]    "};
char pStrITEM_417[]			=		{"LEV17 [MM]    "};
char pStrITEM_418[]			=		{"LEV18 [MM]    "};
char pStrITEM_419[]			=		{"LEV19 [MM]    "};
char pStrITEM_420[]			=		{"LEV20 [MM]    "};
char pStrITEM_421[]			=		{"LEV21 [MM]    "};
char pStrITEM_422[]			=		{"LEV22 [MM]    "};
char pStrITEM_423[]			=		{"LEV23 [MM]    "};
char pStrITEM_424[]			=		{"LEV24 [MM]    "};
char pStrITEM_425[]			=		{"LEV25 [MM]    "};
char pStrITEM_426[]			=		{"LEV26 [MM]    "};
char pStrITEM_427[]			=		{"LEV27 [MM]    "};
char pStrITEM_428[]			=		{"LEV28 [MM]    "};
char pStrITEM_429[]			=		{"LEV29 [MM]    "};
char pStrITEM_430[]			=		{"LEV30 [MM]    "};
char pStrITEM_431[]			=		{"LEV31 [MM]    "};
char pStrITEM_432[]			=		{"LEV32 [MM]    "};
char pStrITEM_433[]			=		{"LEV33 [MM]    "};
char pStrITEM_434[]			=		{"LEV34 [MM]    "};
char pStrITEM_435[]			=		{"LEV35 [MM]    "};
char pStrITEM_436[]			=		{"LEV36 [MM]    "};
char pStrITEM_437[]			=		{"LEV37 [MM]    "};
char pStrITEM_438[]			=		{"LEV38 [MM]    "};
char pStrITEM_439[]			=		{"LEV39 [MM]    "};
char pStrITEM_440[]			=		{"LEV40 [MM]    "};
char pStrITEM_441[]			=		{"LEV41 [MM]    "};
char pStrITEM_442[]			=		{"LEV42 [MM]    "};
char pStrITEM_443[]			=		{"LEV43 [MM]    "};
char pStrITEM_444[]			=		{"LEV44 [MM]    "};
char pStrITEM_445[]			=		{"LEV45 [MM]    "};
char pStrITEM_446[]			=		{"LEV46 [MM]    "};
char pStrITEM_447[]			=		{"LEV47 [MM]    "};
char pStrITEM_448[]			=		{"LEV48 [MM]    "};
char pStrITEM_449[]			=		{"LEV49 [MM]    "};
char pStrITEM_450[]			=		{"LEV50 [MM]    "};
char pStrITEM_451[]			=		{"LEV51 [MM]    "};
char pStrITEM_452[]			=		{"LEV52 [MM]    "};
char pStrITEM_453[]			=		{"LEV53 [MM]    "};
char pStrITEM_454[]			=		{"LEV54 [MM]    "};
char pStrITEM_455[]			=		{"LEV55 [MM]    "};
char pStrITEM_456[]			=		{"LEV56 [MM]    "};
char pStrITEM_457[]			=		{"LEV57 [MM]    "};
char pStrITEM_458[]			=		{"LEV58 [MM]    "};
char pStrITEM_459[]			=		{"LEV59 [MM]    "};
char pStrITEM_460[]			=		{"LEV60 [MM]    "};
char pStrITEM_461[]			=		{"LEV61 [MM]    "};
char pStrITEM_462[]			=		{"LEV62 [MM]    "};
char pStrITEM_463[]			=		{"LEV63 [MM]    "};
char pStrITEM_464[]			=		{"LEV64 [MM]    "};
char pStrITEM_465[]			=		{"LEV65 [MM]    "};
char pStrITEM_466[]			=		{"LEV66 [MM]    "};
char pStrITEM_467[]			=		{"LEV67 [MM]    "};
char pStrITEM_468[]			=		{"LEV68 [MM]    "};
char pStrITEM_469[]			=		{"LEV69 [MM]    "};
char pStrITEM_470[]			=		{"LEV70 [MM]    "};
char pStrITEM_471[]			=		{"LEV71 [MM]    "};
char pStrITEM_472[]			=		{"LEV72 [MM]    "};
char pStrITEM_473[]			=		{"LEV73 [MM]    "};
char pStrITEM_474[]			=		{"LEV74 [MM]    "};
char pStrITEM_475[]			=		{"LEV75 [MM]    "};
char pStrITEM_476[]			=		{"LEV76 [MM]    "};
char pStrITEM_477[]			=		{"LEV77 [MM]    "};
char pStrITEM_478[]			=		{"LEV78 [MM]    "};
char pStrITEM_479[]			=		{"LEV79 [MM]    "};
char pStrITEM_480[]			=		{"LEV80 [MM]    "};
char pStrITEM_481[]			=		{"LEV81 [MM]    "};
char pStrITEM_482[]			=		{"LEV82 [MM]    "};
char pStrITEM_483[]			=		{"LEV83 [MM]    "};
char pStrITEM_484[]			=		{"LEV84 [MM]    "};
char pStrITEM_485[]			=		{"LEV85 [MM]    "};
char pStrITEM_486[]			=		{"LEV86 [MM]    "};
char pStrITEM_487[]			=		{"LEV87 [MM]    "};
char pStrITEM_488[]			=		{"LEV88 [MM]    "};
char pStrITEM_489[]			=		{"LEV89 [MM]    "};
char pStrITEM_490[]			=		{"LEV90 [MM]    "};
char pStrITEM_491[]			=		{"LEV91 [MM]    "};
char pStrITEM_492[]			=		{"LEV92 [MM]    "};
char pStrITEM_493[]			=		{"LEV93 [MM]    "};
char pStrITEM_494[]			=		{"LEV94 [MM]    "};
char pStrITEM_495[]			=		{"LEV95 [MM]    "};
char pStrITEM_496[]			=		{"LEV96 [MM]    "};
char pStrITEM_497[]			=		{"LEV97 [MM]    "};
char pStrITEM_498[]			=		{"LEV98 [MM]    "};
char pStrITEM_499[]			=		{"LEV99 [MM]    "};

char pStrITEM_500[]			=		{"TOTAL BAY     "};
char pStrITEM_501[]			=		{"BAY01 [MM]    "};
char pStrITEM_502[]			=		{"BAY02 [MM]    "};
char pStrITEM_503[]			=		{"BAY03 [MM]    "};
char pStrITEM_504[]			=		{"BAY04 [MM]    "};
char pStrITEM_505[]			=		{"BAY05 [MM]    "};
char pStrITEM_506[]			=		{"BAY06 [MM]    "};
char pStrITEM_507[]			=		{"BAY07 [MM]    "};
char pStrITEM_508[]			=		{"BAY08 [MM]    "};
char pStrITEM_509[]			=		{"BAY09 [MM]    "};
char pStrITEM_510[]			=		{"BAY10 [MM]    "};
char pStrITEM_511[]			=		{"BAY11 [MM]    "};
char pStrITEM_512[]			=		{"BAY12 [MM]    "};
char pStrITEM_513[]			=		{"BAY13 [MM]    "};
char pStrITEM_514[]			=		{"BAY14 [MM]    "};
char pStrITEM_515[]			=		{"BAY15 [MM]    "};
char pStrITEM_516[]			=		{"BAY16 [MM]    "};
char pStrITEM_517[]			=		{"BAY17 [MM]    "};
char pStrITEM_518[]			=		{"BAY18 [MM]    "};
char pStrITEM_519[]			=		{"BAY19 [MM]    "};
char pStrITEM_520[]			=		{"BAY20 [MM]    "};
char pStrITEM_521[]			=		{"BAY21 [MM]    "};
char pStrITEM_522[]			=		{"BAY22 [MM]    "};
char pStrITEM_523[]			=		{"BAY23 [MM]    "};
char pStrITEM_524[]			=		{"BAY24 [MM]    "};
char pStrITEM_525[]			=		{"BAY25 [MM]    "};
char pStrITEM_526[]			=		{"BAY26 [MM]    "};
char pStrITEM_527[]			=		{"BAY27 [MM]    "};
char pStrITEM_528[]			=		{"BAY28 [MM]    "};
char pStrITEM_529[]			=		{"BAY29 [MM]    "};
char pStrITEM_530[]			=		{"BAY30 [MM]    "};
char pStrITEM_531[]			=		{"BAY31 [MM]    "};
char pStrITEM_532[]			=		{"BAY32 [MM]    "};
char pStrITEM_533[]			=		{"BAY33 [MM]    "};
char pStrITEM_534[]			=		{"BAY34 [MM]    "};
char pStrITEM_535[]			=		{"BAY35 [MM]    "};
char pStrITEM_536[]			=		{"BAY36 [MM]    "};
char pStrITEM_537[]			=		{"BAY37 [MM]    "};
char pStrITEM_538[]			=		{"BAY38 [MM]    "};
char pStrITEM_539[]			=		{"BAY39 [MM]    "};
char pStrITEM_540[]			=		{"BAY40 [MM]    "};
char pStrITEM_541[]			=		{"BAY41 [MM]    "};
char pStrITEM_542[]			=		{"BAY42 [MM]    "};
char pStrITEM_543[]			=		{"BAY43 [MM]    "};
char pStrITEM_544[]			=		{"BAY44 [MM]    "};
char pStrITEM_545[]			=		{"BAY45 [MM]    "};
char pStrITEM_546[]			=		{"BAY46 [MM]    "};
char pStrITEM_547[]			=		{"BAY47 [MM]    "};
char pStrITEM_548[]			=		{"BAY48 [MM]    "};
char pStrITEM_549[]			=		{"BAY49 [MM]    "};
char pStrITEM_550[]			=		{"BAY50 [MM]    "};
char pStrITEM_551[]			=		{"BAY51 [MM]    "};
char pStrITEM_552[]			=		{"BAY52 [MM]    "};
char pStrITEM_553[]			=		{"BAY53 [MM]    "};
char pStrITEM_554[]			=		{"BAY54 [MM]    "};
char pStrITEM_555[]			=		{"BAY55 [MM]    "};
char pStrITEM_556[]			=		{"BAY56 [MM]    "};
char pStrITEM_557[]			=		{"BAY57 [MM]    "};
char pStrITEM_558[]			=		{"BAY58 [MM]    "};
char pStrITEM_559[]			=		{"BAY59 [MM]    "};
char pStrITEM_560[]			=		{"BAY60 [MM]    "};
char pStrITEM_561[]			=		{"BAY61 [MM]    "};
char pStrITEM_562[]			=		{"BAY62 [MM]    "};
char pStrITEM_563[]			=		{"BAY63 [MM]    "};
char pStrITEM_564[]			=		{"BAY64 [MM]    "};
char pStrITEM_565[]			=		{"BAY65 [MM]    "};
char pStrITEM_566[]			=		{"BAY66 [MM]    "};
char pStrITEM_567[]			=		{"BAY67 [MM]    "};
char pStrITEM_568[]			=		{"BAY68 [MM]    "};
char pStrITEM_569[]			=		{"BAY69 [MM]    "};
char pStrITEM_570[]			=		{"BAY70 [MM]    "};
char pStrITEM_571[]			=		{"BAY71 [MM]    "};
char pStrITEM_572[]			=		{"BAY72 [MM]    "};
char pStrITEM_573[]			=		{"BAY73 [MM]    "};
char pStrITEM_574[]			=		{"BAY74 [MM]    "};
char pStrITEM_575[]			=		{"BAY75 [MM]    "};
char pStrITEM_576[]			=		{"BAY76 [MM]    "};
char pStrITEM_577[]			=		{"BAY77 [MM]    "};
char pStrITEM_578[]			=		{"BAY78 [MM]    "};
char pStrITEM_579[]			=		{"BAY79 [MM]    "};
char pStrITEM_580[]			=		{"BAY80 [MM]    "};
char pStrITEM_581[]			=		{"BAY81 [MM]    "};
char pStrITEM_582[]			=		{"BAY82 [MM]    "};
char pStrITEM_583[]			=		{"BAY83 [MM]    "};
char pStrITEM_584[]			=		{"BAY84 [MM]    "};
char pStrITEM_585[]			=		{"BAY85 [MM]    "};
char pStrITEM_586[]			=		{"BAY86 [MM]    "};
char pStrITEM_587[]			=		{"BAY87 [MM]    "};
char pStrITEM_588[]			=		{"BAY88 [MM]    "};
char pStrITEM_589[]			=		{"BAY89 [MM]    "};
char pStrITEM_590[]			=		{"BAY90 [MM]    "};
char pStrITEM_591[]			=		{"BAY91 [MM]    "};
char pStrITEM_592[]			=		{"BAY92 [MM]    "};
char pStrITEM_593[]			=		{"BAY93 [MM]    "};
char pStrITEM_594[]			=		{"BAY94 [MM]    "};
char pStrITEM_595[]			=		{"BAY95 [MM]    "};
char pStrITEM_596[]			=		{"BAY96 [MM]    "};
char pStrITEM_597[]			=		{"BAY97 [MM]    "};
char pStrITEM_598[]			=		{"BAY98 [MM]    "};
char pStrITEM_599[]			=		{"BAY99 [MM]    "};

char pStrITEM_600[]			=		{"TOTAL STN        "};
char pStrITEM_601[]			=		{"TOTAL STN LEV    "};
char pStrITEM_602[]			=		{"STN LEV01 [MM]   "};
char pStrITEM_603[]			=		{"STN LEV02 [MM]   "};
char pStrITEM_604[]			=		{"STN LEV03 [MM]   "};
char pStrITEM_605[]			=		{"STN LEV04 [MM]   "};
char pStrITEM_606[]			=		{"STN LEV05 [MM]   "};
char pStrITEM_607[]			=		{"STN LEV06 [MM]   "};
char pStrITEM_608[]			=		{"STN LEV07 [MM]   "};
char pStrITEM_609[]			=		{"STN LEV08 [MM]   "};

char pStrITEM_610[]			=		{"STN01-TYPE       "};
char pStrITEM_611[]			=		{"STN01-ROW        "};
char pStrITEM_612[]			=		{"STN01-LIFT       "};
char pStrITEM_613[]			=		{"STN01-TRAV       "};
char pStrITEM_614[]			=		{"STN01-INTERLOCK  "};
char pStrITEM_615[]			=		{"STN02-TYPE       "};
char pStrITEM_616[]			=		{"STN02-ROW        "};
char pStrITEM_617[]			=		{"STN02-LIFT       "};
char pStrITEM_618[]			=		{"STN02-TRAV       "};
char pStrITEM_619[]			=		{"STN02-INTERLOCK  "};
char pStrITEM_620[]			=		{"STN03-TYPE       "};
char pStrITEM_621[]			=		{"STN03-ROW        "};
char pStrITEM_622[]			=		{"STN03-LIFT       "};
char pStrITEM_623[]			=		{"STN03-TRAV       "};
char pStrITEM_624[]			=		{"STN03-INTERLOCK  "};
char pStrITEM_625[]			=		{"STN04-TYPE       "};
char pStrITEM_626[]			=		{"STN04-ROW        "};
char pStrITEM_627[]			=		{"STN04-LIFT       "};
char pStrITEM_628[]			=		{"STN04-TRAV       "};
char pStrITEM_629[]			=		{"STN04-INTERLOCK  "};
char pStrITEM_630[]			=		{"STN05-TYPE       "};
char pStrITEM_631[]			=		{"STN05-ROW        "};
char pStrITEM_632[]			=		{"STN05-LIFT       "};
char pStrITEM_633[]			=		{"STN05-TRAV       "};
char pStrITEM_634[]			=		{"STN05-INTERLOCK  "};
char pStrITEM_635[]			=		{"STN06-TYPE       "};
char pStrITEM_636[]			=		{"STN06-ROW        "};
char pStrITEM_637[]			=		{"STN06-LIFT       "};
char pStrITEM_638[]			=		{"STN06-TRAV       "};
char pStrITEM_639[]			=		{"STN06-INTERLOCK  "};
char pStrITEM_640[]			=		{"STN07-TYPE       "};
char pStrITEM_641[]			=		{"STN07-ROW        "};
char pStrITEM_642[]			=		{"STN07-LIFT       "};
char pStrITEM_643[]			=		{"STN07-TRAV       "};
char pStrITEM_644[]			=		{"STN07-INTERLOCK  "};
char pStrITEM_645[]			=		{"STN08-TYPE       "};
char pStrITEM_646[]			=		{"STN08-ROW        "};
char pStrITEM_647[]			=		{"STN08-LIFT       "};
char pStrITEM_648[]			=		{"STN08-TRAV       "};
char pStrITEM_649[]			=		{"STN08-INTERLOCK  "};
char pStrITEM_650[]			=		{"STN09-TYPE       "};
char pStrITEM_651[]			=		{"STN09-ROW        "};
char pStrITEM_652[]			=		{"STN09-LIFT       "};
char pStrITEM_653[]			=		{"STN09-TRAV       "};
char pStrITEM_654[]			=		{"STN09-INTERLOCK  "};
char pStrITEM_655[]			=		{"STN10-TYPE       "};
char pStrITEM_656[]			=		{"STN10-ROW        "};
char pStrITEM_657[]			=		{"STN10-LIFT       "};
char pStrITEM_658[]			=		{"STN10-TRAV       "};
char pStrITEM_659[]			=		{"STN10-INTERLOCK  "};
char pStrITEM_660[]			=		{"STN11-TYPE       "};
char pStrITEM_661[]			=		{"STN11-ROW        "};
char pStrITEM_662[]			=		{"STN11-LIFT       "};
char pStrITEM_663[]			=		{"STN11-TRAV       "};
char pStrITEM_664[]			=		{"STN11-INTERLOCK  "};
char pStrITEM_665[]			=		{"STN12-TYPE       "};
char pStrITEM_666[]			=		{"STN12-ROW        "};
char pStrITEM_667[]			=		{"STN12-LIFT       "};
char pStrITEM_668[]			=		{"STN12-TRAV       "};
char pStrITEM_669[]			=		{"STN12-INTERLOCK  "};
char pStrITEM_670[]			=		{"STN13-TYPE       "};
char pStrITEM_671[]			=		{"STN13-ROW        "};
char pStrITEM_672[]			=		{"STN13-LIFT       "};
char pStrITEM_673[]			=		{"STN13-TRAV       "};
char pStrITEM_674[]			=		{"STN13-INTERLOCK  "};
char pStrITEM_675[]			=		{"STN14-TYPE       "};
char pStrITEM_676[]			=		{"STN14-ROW        "};
char pStrITEM_677[]			=		{"STN14-LIFT       "};
char pStrITEM_678[]			=		{"STN14-TRAV       "};
char pStrITEM_679[]			=		{"STN14-INTERLOCK  "};
char pStrITEM_680[]			=		{"STN15-TYPE       "};
char pStrITEM_681[]			=		{"STN15-ROW        "};
char pStrITEM_682[]			=		{"STN15-LIFT       "};
char pStrITEM_683[]			=		{"STN15-TRAV       "};
char pStrITEM_684[]			=		{"STN15-INTERLOCK  "};
char pStrITEM_685[]			=		{"STN16-TYPE       "};
char pStrITEM_686[]			=		{"STN16-ROW        "};
char pStrITEM_687[]			=		{"STN16-LIFT       "};
char pStrITEM_688[]			=		{"STN16-TRAV       "};
char pStrITEM_689[]			=		{"STN16-INTERLOCK  "};
char pStrITEM_690[]			=		{"STN17-TYPE       "};
char pStrITEM_691[]			=		{"STN17-ROW        "};
char pStrITEM_692[]			=		{"STN17-LIFT       "};
char pStrITEM_693[]			=		{"STN17-TRAV       "};
char pStrITEM_694[]			=		{"STN17-INTERLOCK  "};
char pStrITEM_695[]			=		{"STN18-TYPE       "};
char pStrITEM_696[]			=		{"STN18-ROW        "};
char pStrITEM_697[]			=		{"STN18-LIFT       "};
char pStrITEM_698[]			=		{"STN18-TRAV       "};
char pStrITEM_699[]			=		{"STN18-INTERLOCK  "};

char pStrITEM_700[]			=		{"TOTAL INH RACK  "};
char pStrITEM_701[]			=		{"INH RACK 01     "};
char pStrITEM_702[]			=		{"INH RACK 02     "};
char pStrITEM_703[]			=		{"INH RACK 03     "};
char pStrITEM_704[]			=		{"INH RACK 04     "};
char pStrITEM_705[]			=		{"INH RACK 05     "};
char pStrITEM_706[]			=		{"INH RACK 06     "};
char pStrITEM_707[]			=		{"INH RACK 07     "};
char pStrITEM_708[]			=		{"INH RACK 08     "};
char pStrITEM_709[]			=		{"INH RACK 09     "};
char pStrITEM_710[]			=		{"INH RACK 10     "};
char pStrITEM_711[]			=		{"INH RACK 11     "};
char pStrITEM_712[]			=		{"INH RACK 12     "};
char pStrITEM_713[]			=		{"INH RACK 13     "};
char pStrITEM_714[]			=		{"INH RACK 14     "};
char pStrITEM_715[]			=		{"INH RACK 15     "};
char pStrITEM_716[]			=		{"INH RACK 16     "};
char pStrITEM_717[]			=		{"INH RACK 17     "};
char pStrITEM_718[]			=		{"INH RACK 18     "};
char pStrITEM_719[]			=		{"INH RACK 19     "};
char pStrITEM_720[]			=		{"INH RACK 20     "};
char pStrITEM_721[]			=		{"INH RACK 21     "};
char pStrITEM_722[]			=		{"INH RACK 22     "};
char pStrITEM_723[]			=		{"INH RACK 23     "};
char pStrITEM_724[]			=		{"INH RACK 24     "};
char pStrITEM_725[]			=		{"INH RACK 25     "};
char pStrITEM_726[]			=		{"INH RACK 26     "};
char pStrITEM_727[]			=		{"INH RACK 27     "};
char pStrITEM_728[]			=		{"INH RACK 28     "};
char pStrITEM_729[]			=		{"INH RACK 29     "};
char pStrITEM_730[]			=		{"INH RACK 30     "};
char pStrITEM_731[]			=		{"INH RACK 31     "};
char pStrITEM_732[]			=		{"INH RACK 32     "};
char pStrITEM_733[]			=		{"INH RACK 33     "};
char pStrITEM_734[]			=		{"INH RACK 34     "};
char pStrITEM_735[]			=		{"INH RACK 35     "};
char pStrITEM_736[]			=		{"INH RACK 36     "};
char pStrITEM_737[]			=		{"INH RACK 37     "};
char pStrITEM_738[]			=		{"INH RACK 38     "};
char pStrITEM_739[]			=		{"INH RACK 39     "};
char pStrITEM_740[]			=		{"INH RACK 40     "};
char pStrITEM_741[]			=		{"INH RACK 41     "};
char pStrITEM_742[]			=		{"INH RACK 42     "};
char pStrITEM_743[]			=		{"INH RACK 43     "};
char pStrITEM_744[]			=		{"INH RACK 44     "};
char pStrITEM_745[]			=		{"INH RACK 45     "};
char pStrITEM_746[]			=		{"INH RACK 46     "};
char pStrITEM_747[]			=		{"INH RACK 47     "};
char pStrITEM_748[]			=		{"INH RACK 48     "};
char pStrITEM_749[]			=		{"INH RACK 49     "};
char pStrITEM_750[]			=		{"INH RACK 50     "};
char pStrITEM_751[]			=		{"ITEM_751      "};
char pStrITEM_752[]			=		{"ITEM_752      "};
char pStrITEM_753[]			=		{"ITEM_753      "};
char pStrITEM_754[]			=		{"ITEM_754      "};
char pStrITEM_755[]			=		{"ITEM_755      "};
char pStrITEM_756[]			=		{"ITEM_756      "};
char pStrITEM_757[]			=		{"ITEM_757      "};
char pStrITEM_758[]			=		{"ITEM_758      "};
char pStrITEM_759[]			=		{"ITEM_759      "};
char pStrITEM_760[]			=		{"ITEM_760      "};
char pStrITEM_761[]			=		{"ITEM_761      "};
char pStrITEM_762[]			=		{"ITEM_762      "};
char pStrITEM_763[]			=		{"ITEM_763      "};
char pStrITEM_764[]			=		{"ITEM_764      "};
char pStrITEM_765[]			=		{"ITEM_765      "};
char pStrITEM_766[]			=		{"ITEM_766      "};
char pStrITEM_767[]			=		{"ITEM_767      "};
char pStrITEM_768[]			=		{"ITEM_768      "};
char pStrITEM_769[]			=		{"ITEM_769      "};
char pStrITEM_770[]			=		{"ITEM_770      "};
char pStrITEM_771[]			=		{"ITEM_771      "};
char pStrITEM_772[]			=		{"ITEM_772      "};
char pStrITEM_773[]			=		{"ITEM_773      "};
char pStrITEM_774[]			=		{"ITEM_774      "};
char pStrITEM_775[]			=		{"ITEM_775      "};
char pStrITEM_776[]			=		{"ITEM_776      "};
char pStrITEM_777[]			=		{"ITEM_777      "};
char pStrITEM_778[]			=		{"ITEM_778      "};
char pStrITEM_779[]			=		{"ITEM_779      "};
char pStrITEM_780[]			=		{"ITEM_780      "};
char pStrITEM_781[]			=		{"ITEM_781      "};
char pStrITEM_782[]			=		{"ITEM_782      "};
char pStrITEM_783[]			=		{"ITEM_783      "};
char pStrITEM_784[]			=		{"ITEM_784      "};
char pStrITEM_785[]			=		{"ITEM_785      "};
char pStrITEM_786[]			=		{"ITEM_786      "};
char pStrITEM_787[]			=		{"ITEM_787      "};
char pStrITEM_788[]			=		{"ITEM_788      "};
char pStrITEM_789[]			=		{"ITEM_789      "};
char pStrITEM_790[]			=		{"ITEM_790      "};
char pStrITEM_791[]			=		{"ITEM_791      "};
char pStrITEM_792[]			=		{"ITEM_792      "};
char pStrITEM_793[]			=		{"ITEM_793      "};
char pStrITEM_794[]			=		{"ITEM_794      "};
char pStrITEM_795[]			=		{"ITEM_795      "};
char pStrITEM_796[]			=		{"ITEM_796      "};
char pStrITEM_797[]			=		{"ITEM_797      "};
char pStrITEM_798[]			=		{"ITEM_798      "};
char pStrITEM_799[]			=		{"ITEM_799      "};

char pStrITEM_800[]			=		{"TOTAL S RACK    "};
char pStrITEM_801[]			=		{"SPECIAL RACK 01 "};
char pStrITEM_802[]			=		{"SPECIAL RACK 02 "};
char pStrITEM_803[]			=		{"SPECIAL RACK 03 "};
char pStrITEM_804[]			=		{"SPECIAL RACK 04 "};
char pStrITEM_805[]			=		{"SPECIAL RACK 05 "};
char pStrITEM_806[]			=		{"SPECIAL RACK 06 "};
char pStrITEM_807[]			=		{"SPECIAL RACK 07 "};
char pStrITEM_808[]			=		{"SPECIAL RACK 08 "};
char pStrITEM_809[]			=		{"SPECIAL RACK 09 "};
char pStrITEM_810[]			=		{"SPECIAL RACK 10 "};
char pStrITEM_811[]			=		{"SPECIAL RACK 11 "};
char pStrITEM_812[]			=		{"SPECIAL RACK 12 "};
char pStrITEM_813[]			=		{"SPECIAL RACK 13 "};
char pStrITEM_814[]			=		{"SPECIAL RACK 14 "};
char pStrITEM_815[]			=		{"SPECIAL RACK 15 "};
char pStrITEM_816[]			=		{"SPECIAL RACK 16 "};
char pStrITEM_817[]			=		{"SPECIAL RACK 17 "};
char pStrITEM_818[]			=		{"SPECIAL RACK 18 "};
char pStrITEM_819[]			=		{"SPECIAL RACK 19 "};
char pStrITEM_820[]			=		{"SPECIAL RACK 20 "};
char pStrITEM_821[]			=		{"SPECIAL RACK 21 "};
char pStrITEM_822[]			=		{"SPECIAL RACK 22 "};
char pStrITEM_823[]			=		{"SPECIAL RACK 23 "};
char pStrITEM_824[]			=		{"SPECIAL RACK 24 "};
char pStrITEM_825[]			=		{"SPECIAL RACK 25 "};
char pStrITEM_826[]			=		{"SPECIAL RACK 26 "};
char pStrITEM_827[]			=		{"SPECIAL RACK 27 "};
char pStrITEM_828[]			=		{"SPECIAL RACK 28 "};
char pStrITEM_829[]			=		{"SPECIAL RACK 29 "};
char pStrITEM_830[]			=		{"SPECIAL RACK 30 "};
char pStrITEM_831[]			=		{"SPECIAL RACK 31 "};
char pStrITEM_832[]			=		{"SPECIAL RACK 32 "};
char pStrITEM_833[]			=		{"SPECIAL RACK 33 "};
char pStrITEM_834[]			=		{"SPECIAL RACK 34 "};
char pStrITEM_835[]			=		{"SPECIAL RACK 35 "};
char pStrITEM_836[]			=		{"SPECIAL RACK 36 "};
char pStrITEM_837[]			=		{"SPECIAL RACK 37 "};
char pStrITEM_838[]			=		{"SPECIAL RACK 38 "};
char pStrITEM_839[]			=		{"SPECIAL RACK 39 "};
char pStrITEM_840[]			=		{"SPECIAL RACK 40 "};
char pStrITEM_841[]			=		{"SPECIAL RACK 41 "};
char pStrITEM_842[]			=		{"SPECIAL RACK 42 "};
char pStrITEM_843[]			=		{"SPECIAL RACK 43 "};
char pStrITEM_844[]			=		{"SPECIAL RACK 44 "};
char pStrITEM_845[]			=		{"SPECIAL RACK 45 "};
char pStrITEM_846[]			=		{"SPECIAL RACK 46 "};
char pStrITEM_847[]			=		{"SPECIAL RACK 47 "};
char pStrITEM_848[]			=		{"SPECIAL RACK 48 "};
char pStrITEM_849[]			=		{"SPECIAL RACK 49 "};
char pStrITEM_850[]			=		{"ITEM_850      "};
char pStrITEM_851[]			=		{"ITEM_851      "};
char pStrITEM_852[]			=		{"ITEM_852      "};
char pStrITEM_853[]			=		{"ITEM_853      "};
char pStrITEM_854[]			=		{"ITEM_854      "};
char pStrITEM_855[]			=		{"ITEM_855      "};
char pStrITEM_856[]			=		{"ITEM_856      "};
char pStrITEM_857[]			=		{"ITEM_857      "};
char pStrITEM_858[]			=		{"ITEM_858      "};
char pStrITEM_859[]			=		{"ITEM_859      "};
char pStrITEM_860[]			=		{"ITEM_860      "};
char pStrITEM_861[]			=		{"ITEM_861      "};
char pStrITEM_862[]			=		{"ITEM_862      "};
char pStrITEM_863[]			=		{"ITEM_863      "};
char pStrITEM_864[]			=		{"ITEM_864      "};
char pStrITEM_865[]			=		{"ITEM_865      "};
char pStrITEM_866[]			=		{"ITEM_866      "};
char pStrITEM_867[]			=		{"ITEM_867      "};
char pStrITEM_868[]			=		{"ITEM_868      "};
char pStrITEM_869[]			=		{"ITEM_869      "};
char pStrITEM_870[]			=		{"ITEM_870      "};
char pStrITEM_871[]			=		{"ITEM_871      "};
char pStrITEM_872[]			=		{"ITEM_872      "};
char pStrITEM_873[]			=		{"ITEM_873      "};
char pStrITEM_874[]			=		{"ITEM_874      "};
char pStrITEM_875[]			=		{"ITEM_875      "};
char pStrITEM_876[]			=		{"ITEM_876      "};
char pStrITEM_877[]			=		{"ITEM_877      "};
char pStrITEM_878[]			=		{"ITEM_878      "};
char pStrITEM_879[]			=		{"ITEM_879      "};
char pStrITEM_880[]			=		{"ITEM_880      "};
char pStrITEM_881[]			=		{"ITEM_881      "};
char pStrITEM_882[]			=		{"ITEM_882      "};
char pStrITEM_883[]			=		{"ITEM_883      "};
char pStrITEM_884[]			=		{"ITEM_884      "};
char pStrITEM_885[]			=		{"ITEM_885      "};
char pStrITEM_886[]			=		{"ITEM_886      "};
char pStrITEM_887[]			=		{"ITEM_887      "};
char pStrITEM_888[]			=		{"ITEM_888      "};
char pStrITEM_889[]			=		{"ITEM_889      "};
char pStrITEM_890[]			=		{"ITEM_890      "};
char pStrITEM_891[]			=		{"ITEM_891      "};
char pStrITEM_892[]			=		{"ITEM_892      "};
char pStrITEM_893[]			=		{"ITEM_893      "};
char pStrITEM_894[]			=		{"ITEM_894      "};
char pStrITEM_895[]			=		{"ITEM_895      "};
char pStrITEM_896[]			=		{"ITEM_896      "};
char pStrITEM_897[]			=		{"ITEM_897      "};
char pStrITEM_898[]			=		{"ITEM_898      "};
char pStrITEM_899[]			=		{"ITEM_899      "};

char pStrITEM_900[]			=		{"ERROR INIT       "};
char pStrITEM_901[]			=		{"SPROM INIT       "};
char pStrITEM_902[]			=		{"USE PRU          "};  //{"DURABILITY TEST  "};
char pStrITEM_903[]			=		{"SET-UP MODE      "};
char pStrITEM_904[]			=		{"MCU DATE/TIME    "};
char pStrITEM_905[]			=		{"FORK TYPE        "};
char pStrITEM_906[]			=		{"USB              "};
char pStrITEM_907[]			=		{"GCP COMM. TYPE   "};
char pStrITEM_908[]			=		{"ETHERNET         "};
char pStrITEM_909[]			=		{"TS-ENB(MX3)      "};
char pStrITEM_910[]			=		{"MAINTENANCE CAGE "};
char pStrITEM_911[]			=		{"POS DATA TRANSFER"};
char pStrITEM_912[]			=		{"OUTPUT TEST MODE "};
char pStrITEM_913[]			=		{"MDX INIT         "};
char pStrITEM_914[]			=		{"TRAV2            "};
char pStrITEM_915[]			=		{"IP ADDRESS       "};
char pStrITEM_916[]			=		{"NETMASK ADDRESS  "};
char pStrITEM_917[]			=		{"GATEWAY ADDRESS  "};
char pStrITEM_918[]			=		{"ETH PORT         "};
char pStrITEM_919[]			=		{"DEST IP ADDRESS   "};
char pStrITEM_920[]			=		{"DRIVE IP ADDRESS  "};
char pStrITEM_921[]			=		{"TOUCH IP ADDRESS  "};
char pStrITEM_922[]			=		{"reserved         "};
char pStrITEM_923[]			=		{"reserved         "};
char pStrITEM_924[]			=		{"reserved         "};
char pStrITEM_925[]			=		{"reserved         "};
char pStrITEM_926[]			=		{"MC CHG CNT       "};      //RHS180920
char pStrITEM_927[]			=		{"MC RDY CNT       "};       //RHS180920
char pStrITEM_928[]			=		{"MC FLT CNT       "};       //RHS180920
char pStrITEM_929[]			=		{"INV PSF RDY CNT  "};    //RHS180920
char pStrITEM_930[]			=		{"INV PARAMETER    "};
char pStrITEM_931[]			=		{"reserved         "};
char pStrITEM_932[]			=		{"reserved         "};
char pStrITEM_933[]			=		{"reserved         "};
char pStrITEM_934[]			=		{"reserved         "};
char pStrITEM_935[]			=		{"reserved         "};
char pStrITEM_936[]			=		{"reserved         "};
char pStrITEM_937[]			=		{"reserved         "};
char pStrITEM_938[]			=		{"reserved         "};
char pStrITEM_939[]			=		{"Abnormal INIT    "};
char pStrITEM_940[]			=		{"fromOPsafeZone1  "};		//RHS221103		(가장 거리가 먼 것)
char pStrITEM_941[]			=		{"fromOPsafeZone2  "};		//							(중간거리)
char pStrITEM_942[]			=		{"fromOPsafeZone3  "};		//							(짧은거리)
char pStrITEM_943[]			=		{"fromHPsafeZone1  "};
char pStrITEM_944[]			=		{"fromHPsafeZone2  "};
char pStrITEM_945[]			=		{"fromHPsafeZone3  "};
char pStrITEM_946[]			=		{"Rvs Out Signal   "};	
char pStrITEM_947[]			=		{"reserved         "};
char pStrITEM_948[]			=		{"-SENSOR DELAY-   "};
char pStrITEM_949[]			=		{"RTF//R T(2ms)    "};//센서 타이머 
char pStrITEM_950[]			=		{"GWL//R T(2ms)    "};//센서 타이머 
char pStrITEM_951[]			=		{"GDHF//R T(2ms)   "};//센서 타이머 
char pStrITEM_952[]			=		{"FOKL//R T(2ms)   "};
char pStrITEM_953[]			=		{"reserved         "};
char pStrITEM_954[]			=		{"-FK OPTION-      "};
char pStrITEM_955[]			=		{"V DD FK HOME     "};
char pStrITEM_956[]			=		{"Self HP Chk FK  "};
char pStrITEM_957[]			=		{"reserved         "};
char pStrITEM_958[]			=		{"reserved         "};
char pStrITEM_959[]			=		{"FK ST UP MM      "};
char pStrITEM_960[]			=		{"FK ST DN MM      "};
char pStrITEM_961[]			=		{"reserved         "};
char pStrITEM_962[]			=		{"reserved         "};
char pStrITEM_963[]			=		{"reserved         "};
char pStrITEM_964[]			=		{"reserved         "};
char pStrITEM_965[]			=		{"reserved         "};
char pStrITEM_966[]			=		{"reserved         "};
char pStrITEM_967[]			=		{"reserved         "};
char pStrITEM_968[]			=		{"reserved         "};
char pStrITEM_969[]			=		{"CHG DSTL CODE    "};		//RHS220114
char pStrITEM_970[]			=		{"GCP COMM ERR     "};		//RHS220117
char pStrITEM_971[]			=		{"CANOPEN TEST     "};
char pStrITEM_972[]			=		{"GCP STOPTYPE     "};		//RHS221216
char pStrITEM_973[]			=		{"SELF TEST MODE   "};
char pStrITEM_974[]			=		{"SELF TEST CNT    "};
char pStrITEM_975[]			=		{"CMD1-FKNUM       "};
char pStrITEM_976[]			=		{"CMD1-ROW         "};
char pStrITEM_977[]			=		{"CMD1-BAY         "};		//RHS220117
char pStrITEM_978[]			=		{"CMD1-LEV         "};
char pStrITEM_979[]			=		{"CMD1-MODE        "};
char pStrITEM_980[]			=		{"CMD2-FKNUM       "};
char pStrITEM_981[]			=		{"CMD2-ROW         "};
char pStrITEM_982[]			=		{"CMD2-BAY         "};
char pStrITEM_983[]			=		{"CMD2-LEV         "};
char pStrITEM_984[]			=		{"CMD2-MODE        "};
char pStrITEM_985[]			=		{"CMD3-FKNUM       "};
char pStrITEM_986[]			=		{"CMD3-ROW         "};
char pStrITEM_987[]			=		{"CMD3-BAY         "};
char pStrITEM_988[]			=		{"CMD3-LEV         "};
char pStrITEM_989[]			=		{"CMD3-MODE        "};
char pStrITEM_990[]			=		{"CMD4-FKNUM       "};
char pStrITEM_991[]			=		{"CMD4-ROW         "};
char pStrITEM_992[]			=		{"CMD4-BAY         "};
char pStrITEM_993[]			=		{"CMD4-LEV         "};
char pStrITEM_994[]			=		{"CMD4-MODE        "};
char pStrITEM_995[]			=		{"reserved         "};
char pStrITEM_996[]			=		{"reserved         "};
char pStrITEM_997[]			=		{"reserved         "};
char pStrITEM_998[]			=		{"PASS INIT         "};
char pStrITEM_999[]			=		{"MENAM SPECIAL    "};


const char pStrFltName[100][21] =   {"NONE                ",
                                     "FLT NAME 01         ",
                                     "FLT NAME 02         ",
                                     "EMERGENCY STOP:OP   ",   // 03
                                     "FLT NAME 04         ",
                                     "FLT NAME 05         ",
                                     "SAFETY PLUG:OP      ",
                                     "FLT NAME 07         ",
                                     "FLT NAME 08         ",
                                     "LOAD LIMITER:LIFT   ",   // 9
                                     "ROPE TENSION        ",   // 10
                                     "FLT NAME 11         ",
                                     "FLT NAME 12         ",
                                     "LIMIT STOP:LIFT     ",   // 13
                                     "LIMIT STOP:TRAV     ",   // 14
                                     "FLT NAME 15         ",
                                     "FLT NAME 16         ",
                                     "MAG-CONTACTOR:LIFT  ",   // 17
                                     "MAG-CONTACTOR:TRAV  ",   // 18
                                     "FLT NAME 19         ",
                                     "LOAD WIDTH          ",   // 20
                                     "LOAD DEPTH/HEIGHT   ",   // 21
                                     "LOAD DEPTH          ",   // 22
                                     "SPECIAL RACK        ",   // 23			//RHS201007//"LOAD HEIGHT         ",   // 23
                                     "SMALL LOAD HEIGHT   ",
                                     "FLT NAME 25         ",
                                     "LIMIT STOP:         ",   // 26
                                     "GOVERNER FLT        ",
                                     "FLT NAME 28         ",
                                     "FLT NAME 29         ",
                                     "FLT NAME 30         ",
                                     "FLT NAME 31         ",
                                     "FLT NAME 32         ",
                                     "FORK SENSOR         ",   // 33
                                     "FLT NAME 34         ",
                                     "FIXED POSITION:FORK ",
                                     "FLT NAME 36         ",
                                     "FLT NAME 37         ",
                                     "DECEL SENSOR:LIFT   ",   // 38
                                     "DECEL SENSOR:TRAV   ",   // 39
                                     "FLT NAME 40         ",
                                     "FLT NAME 41         ",
                                     "FLT NAME 42         ",
                                     "FLT NAME 43         ",
                                     "INVERTER:FORK1      ",    // 44
                                     "INVERTER:FORK2      ",    // 45
                                     "INVERTER:TRAV       ",    // 46
                                     "INVERTER:LIFT       ",    // 47
                                     "INVERTER:FORK       ",    // 48
                                     "INVERTER:TRAV2      ",    // 49
                                     "STOP POSITION:LIFT  ",    // 50
                                     "STOP POSITION:TRAV  ",    // 51
                                     "HOME POSITION:FORK  ",    // 52
                                     "DEC SPEED CHECK:LIFT",    // 53
                                     "DEC SPEED CHECK:TRAV",    // 54
                                     "FLT NAME 55         ",
                                     "FLT NAME 56         ",
                                     "FLT NAME 57         ",
                                     "FLT NAME 58         ",
                                     "FLT NAME 59         ",
                                     "OCCUPIED:LEFT       ",   // 60
                                     "OCCUPIED:RIGHT      ",   // 61
                                     "LOAD DETECTION      ",   // 62
                                     "LOAD DETECTION      ",   // 63
                                     "NO LOAD             ",   // 64
                                     "LOADED              ",   // 65
                                     "INH RACK            ",   // 66
                                     "FLT NAME 67         ",
                                     "FLT NAME 68         ",
                                     "FLT NAME 69         ",
                                     "FLT NAME 70         ",
                                     "FLT NAME 71         ",
                                     "FLT NAME 72         ",
                                     "FLT NAME 73         ",
                                     "POSITION SENSOR:LIFT",    // 74
                                     "POSITION SENSOR:TRAV",    // 75
                                     "ENC POSITION:LIFT   ",    // 76
                                     "ENC POSITION:TRAV   ",    // 77
                                     "ENC POSITION:FORK   ",    // 78
                                     "FLT NAME 79         ",
                                     "OPERATION TIME      ",   // 80
                                     "OPERATION TIME:FORK ",   // 81
                                     "STATION WAIT TIME   ",   // 82
                                     "FLT NAME 83         ",
                                     "FLT NAME 84         ",
                                     "FLT NAME 85         ",
                                     "CAN COMMUNICATION   ",
                                     "FLT NAME 87         ",
                                     "H-NET               ",   // 88
                                     "HOME CHECK FLT      ",
                                     "FORK DATA           ",    // 90
                                     "TRAV DATA           ",	// 91
                                     "LIFT DATA           ",	// 92
                                     "MCU DATA            ",    // 93
                                     "MCU DATA:MDX        ",    // 94
                                     "MCU DATA:HIMC       ",    // 95
                                     "OPTICAL TRANS       ",    // 96
                                     "FLT NAME 97         ",
                                     "EMERGENCY STOP:CP   ",    // 98
                                     "FLT NAME 99         "};                                


/*
char pStrFltHwIpm[]			=		{"LIST_01-03-02"};
char pStrFltSwIpm[]			=		{"LIST_01-03-03"};
char pStrFltSwOC_A[]		=		{"LIST_01-03-04"};
char pStrFltSwOC_B[]		=		{"LIST_01-03-05"};
char pStrFltSwOC_C[]		=		{"LIST_01-03-06"};
char pStrFltSwUV[]			=		{"LIST_01-03-07"};
char pStrFltSwOV[]			=		{"LIST_01-03-08"};
char pStrFltSPI[]				=		{"LIST_01-03-09"};
char pStrFltVersion[]		=		{"LIST_01-03-10"};
char pStrFltOverHeat[]	=		{"LIST_01-03-11"};
char pStrFltOT_IGBT[]		=		{"LIST_01-03-12"};
char pStrFltPGBreak1[]	=		{"LIST_01-03-13"};
char pStrFltPGBreak2[]	=		{"LIST_01-03-14"};
char pStrFltOverLoad1[]	=		{"LIST_01-03-15"};
char pStrFltOverLoad2[]	=		{"LIST_01-03-16"};
char pStrFltOverLoad3[]	=		{"LIST_01-03-17"};
char pStrFltOverSpeed[]	=		{"LIST_01-03-18"};
char pStrFltMath[]			=		{"LIST_01-03-19"};
char pStrFltStation[]		=		{"LIST_01-03-20"};
char pStrFltCAN[]				=		{"LIST_01-03-21"};
char pStrFltUnKnown[]		=		{"LIST_01-03-22"};
*/
//	IO Title,	1 Ea
char pStrIOTitle[]			=		{"abcdefghABCDEFGH"};

//	Password Title, 1 Ea
char pStrPass[]					=		{"Password Chk"};

//	Logo Tile, 2 Ea
char pStrLogo1[]				=		{"   HYUNDAI MOVEX    "};
char pStrLogo2[]				=		{" S.CRANE CONTROLLER "};
char pStrLogo3[]				=	    {"                    "};
char pStrLogo4[]				=       {"                    "};

//	Station
char pStrStation00[]		=		{"STATION NUM"};

//	Position, 50Ea
char pStrPosition00[]		=		{"POSITION NUM"};
/*
//	DAC Item, 24 Ea
char pStrDacItem00[]		={"FBK IUS"};
char pStrDacItem01[]		={"FBK IVS"};
char pStrDacItem02[]		={"FBK IWS"};
char pStrDacItem03[]		={"FBK VDC"};
char pStrDacItem04[]		={"FBK IDSS"};
char pStrDacItem05[]		={"FBK IQSS"};
char pStrDacItem06[]		={"REF RPM"};
char pStrDacItem07[]		={"FBK RPM"};
char pStrDacItem08[]		={"REF IDSE"};
char pStrDacItem09[]		={"FBK IDSE"};
char pStrDacItem10[]		={"REF IQSE"};
char pStrDacItem11[]		={"FBK IQSE"};
char pStrDacItem12[]		={"REF VDSE"};
char pStrDacItem13[]		={"REF VQSE"};
char pStrDacItem14[]		={"X123 Status"};
char pStrDacItem15[]		={"X45 Status"};
char pStrDacItem16[]		={"On Time A"};
char pStrDacItem17[]		={"On Time B"};
char pStrDacItem18[]		={"On Time C"};
char pStrDacItem19[]		={"CC Status"};
char pStrDacItem20[]		={"SC Status"};
char pStrDacItem21[]		={"Van Ref"};
char pStrDacItem22[]		={"Vbn Ref"};
char pStrDacItem23[]		={"Vcn Ref"};
char pStrDacItem24[]		={"Vas Ref"};
char pStrDacItem25[]		={"Vbs Ref"};
char pStrDacItem26[]		={"Vcs Ref"};
char pStrDacItem27[]		={"Flag OVM"};
char pStrDacItem28[]		={"Theta"};

//	DAC Range, 3 Ea
char pStrDacRange00[]		=		{" 50 %"};
char pStrDacRange01[]		=		{"100 %"};
char pStrDacRange02[]		=		{"200 %"};
char pStrDacRange03[]		=		{"400 %"};
*/

const char pStrOffOn[2][21]       =     {" OFF           ",
                                         " ON            "};

const char pStrHnetBpsItem[4][21]  =    {" -- Mbps       ",
                                         "  3 Mbps       ",
                                         "  6 Mbps       ",
                                         " 12 Mbps       "};

const char pStrSpromInitItem[14][21] =  {" NONE          ",
                                         " ALL DATA      ",
                                         " CONTROL       ",
                                         " SENSOR        ",
                                         " LIFT DATA     ",
                                         " TRAV DATA     ",
                                         " FORK DATA     ",
                                         " COMMAND SET   ",
                                         " RACK (LEVEL)  ",
                                         " RACK (BAY)    ",
                                         " STATION       ",
                                         " INH RACK      ",
                                         " SPECIAL RACK  ",
                                         " FACTORY       "};
const char pStrTestTypeItem[5][21] =     {" NO USE        ",	//0
                                         " SEMI AUTO RtoR",		//1
                                         " Reserved1     ",			//2
                                         " Reserved2     ",		//3
											//" LEFT RACK     ",			//2
                                         //" RIGHT RACK    ",		//3		
                                         " RANDOM CELL   "};		//4		 

const char pStrStopTypeItem[3][21]       =     {" FAULT(0)      ",
                                         " CYCLE FLT     ",
										" FK CENTER FLT "};

const char pStrFkTypeItem[6][21] =      {" SD SINGLE FORK(0)",
                                         " SD TWIN FORK  ",
                                         " DD SINGLE FORK",
                                         " DD TWIN FORK  ",
                                         " DD 3POS SINGLE",
                                         " DD 3POS TWIN F"};

const char pStrSenMskItem[4][21] =      {" 1:ON,  2:ON(0)",
                                         " 1:OFF, 2:ON   ",
                                         " 1:ON,  2:OFF  ",
                                         " 1:OFF, 2:OFF  "};

const char pStrStnTypeItem[6][21] =     {" NO USE(0)     ",	//0
                                         " STORAGE       ",		//1
                                         " RETRIEVAL     ",			//2
                                         " STORAG/RETRIEV",	//3
                                         " RETRIEVAL SG  ",		//4		//트윈타입에서 싱글 스테이션을 적용하는 경우		RHS221202
                                         " STORAGE SG    "};	//5		//트윈타입에서 싱글 스테이션을 적용하는 경우 
                              
const char pStrInterlockItem[8][21] =   {" CVOK/CVNO 1(0)",
                                         " CVOK/CVNO 2   ",
                                         " CVOK/CVNO 3   ",
                                         " CVOK/CVNO 4   ",
                                         " CVOK/CVNO 5   ",
                                         " CVOK/CVNO 6   ",
                                         " CVOK/CVNO 7   ",
                                         " CVOK/CVNO 8   "};

const char pStrExeItem[2][21] =         {" NONE          ",
                                         " EXECUTE       "};

const char pStrSetupModeItem[3][21] =   {" NORMAL MODE(0)",
                                         " SET-UP MODE 1 ",
                                         " SET-UP MODE 2 "};

const char pStrTouchScreenItem[1][21] = {" 19200, N-8-1  "};

const char pStrHnetFltItem[4][21] =     {" OFF           ",
                                         " LNG FLT       ",
                                         " LCare FLT     ",
                                         " MCare FLT     "};

const char pStrPosDataTransItem[5][21] ={" NONE          ",
                                         " MCU ~ LT INV  ",
                                         " LT INV ~ MCU  ",
                                         " MCU ~ TR INV  ",
                                         " TR INV ~ MCU  "};

const char pStrLiftTravItem[4][21] =    {" OFF           ",
                                         " LIFT          ",
                                         " TRAV          ",
                                         " LIFT + TRAV   "};

const char pStrABType[2][21] =     		{" A TYPE        ",
                                         " B TYPE        "};

const char pStrFkInvItem[2][21] =         {" NONE          ",
                                         " INV USE,ENC(X)"};

const char pStrUsbItem[3][21] =         {" NONE          ",
                                         " MCU ~ USB     ",
                                         " USB ~ MCU     "};

const char pStrExFltOptionItem[3][21] =         {" NONE          ",
                                         " UPgrad SEN FLT",
                                         " GOV SEN FLT   "};

const char pStrCtrlTypeItem[2][21] =    {" DOG TYPE(0)   ",
                                         " POS SEN TYPE  "};

const char pStrCalibTypeItem[3][21] =   {" NONE          ",
                                         " EXECUTE       ",
                                         " COMPLETE      "};
const char pStrFkControlItem[2][21] =   {" ENCODER(0)    ",
                                         " DOG STOP      "};
const char pStrFoklrTypeItem[2][21] =   {" FOKL, FOKR(0) ",
                                         " GWL, GWR      "};


const char pStrMdxInitItem[5][21] =     {" NONE          ",
                                         " CANOPEN       ",
                                         " LIFT INV      ",
                                         " TRAV INV      ",
                                         " LIFT+TRAV INV "};
										 
const char pStrDecSenRespItem[7][21] =  {" NO RESPONSE   ",
                                         " LT FLT        ",
                                         " TR FLT        ",
                                         " LT, TR FLT    ",
                                         " LT DECEL      ",
                                         " TR DECEL      ",
                                         " LT, TR DECEL  "};										 

const char pStrUsbLog[20][21] =         {"                    ",
                                         " Host Library Ini...",
                                         " USB ATTACHED       ",    //" Device Attached    ",
                                         " USB DISCONNECTED   ",    //" Device Disconnec...",
                                         " CHECKING USB (3/3)",    //" Enumeration comp...",
                                         " CHECKING USB (1/3)",    //" High speed devic...",
                                         " CHECKING USB (1/3)",    //" Full speed devic...",
                                         " CHECKING USB (1/3)",    //" Low speed device...",
                                         " DEVICE FAULT       ",
                                         " CHECKING USB (2/3)",    //" Mass storage dev...",
                                         " HID device conne...",
                                         " Size of the disk...",
                                         " LUN Available in...",
                                         " READY TO WRITE/READ",    //" Exploring disk f...",
                                         " WRITE PROTECTED    ",
                                         " UNRECOVERED ERRO...",
                                         " WRITING...         ", 
                                         " READING...         ",
                                         " WRITE COMPLETION   ",
                                         " READ COMPLETION    ",};
        
char pStrProject[]			=		{"SC_IM_HN_11"};

/*======================================================================
	End of file.
======================================================================*/

