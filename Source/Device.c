#include    "base.h"

uint32_t    RX_HHT_KEY;

void GotoXY (uint32_t X, uint32_t Y)
{
	uint16_t    temp;
    
    switch (Y)
    {
        case    0   :        temp = 0x00 + 0x80;        break;      // +0x80 : Instruction Code
        case    1   :        temp = 0x40 + 0x80;        break;            
        case    2   :        temp = 0x14 + 0x80;        break;            
        case    3   :        temp = 0x54 + 0x80;        break;            
    }
    
    temp += X;
    
    SER_PutChar (temp);
    
}


void WriteStringXY (uint32_t X, uint32_t Y, char * Str)
{
	GotoXY (X, Y );
    printf (Str);
   
}

uint32_t KeyScan (void)
{
	static  uint32_t    CheckKey = 0, NewKey = 0, OnKey = 0, OldKey = 0;
    static  uint32_t    KeyIndex = 0;
            
    CheckKey = NewKey;
	NewKey = RX_HHT_KEY & 0x0F;
	
	if ((NewKey) && (CheckKey == NewKey))
	{
		OnKey  = (OldKey ^ NewKey) & NewKey;
		OldKey = NewKey;

		switch (NewKey)	//	반복 허용
		{
			case	KEY_UP	:
			case	KEY_DN	:
				KeyIndex++;
				if (KeyIndex > 10)	{KeyIndex = 8;  return NewKey;}
			break;
		}

		switch (OnKey)	//  반복 불허용
		{
            case	KEY_UP			:
            case	KEY_DN			:
			case	KEY_UP_DN		:
			case	KEY_ENT			:
			case	KEY_ESC			:
			case	KEY_ESC_ENT	:
			case	KEY_ESC_UP	:
				return OnKey;
			default						:
				return KEY_NONE;
		}
	}
	else
	{
		OldKey = KEY_NONE;
		CheckKey = KEY_NONE;
		KeyIndex = 0;
        return KEY_NONE;
	}
}

