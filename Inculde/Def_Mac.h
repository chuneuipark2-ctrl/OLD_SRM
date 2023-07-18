#ifndef	_Def_Mac_H_
#define	_Def_Mac_H_

#define     BIT00_SET       0x0001
#define     BIT01_SET       0x0002
#define     BIT02_SET       0x0004
#define     BIT03_SET       0x0008
#define     BIT04_SET       0x0010
#define     BIT05_SET       0x0020
#define     BIT06_SET       0x0040
#define     BIT07_SET       0x0080
#define     BIT08_SET       0x0100
#define     BIT09_SET       0x0200
#define     BIT10_SET       0x0400
#define     BIT11_SET       0x0800
#define     BIT12_SET       0x1000
#define     BIT13_SET       0x2000
#define     BIT14_SET       0x4000
#define     BIT15_SET       0x8000

#define	    BOUND(X, MAX, MIN)	((X) > (MAX)) ? (MAX) : ((X) < (MIN)) ? (MIN) : (X)
#define     ROUNDOFF(x, dig)    (floor((x)*pow(10, dig)+0.5)/pow(10,dig))









#endif	// _Def_Mac_H_

