#ifndef _KEYMENU_H_
#define _KEYMENU_H_

#include    "base.h"

#define     SPROM_SAVE_CNT       (10)
#define     SECRET_PASSWORD      (1)

typedef struct	_LCD_TYPE_
{
	int32_t	Menu;
	int32_t	Item;
	int32_t	Status;
}	LCD_Type, *pLCD_Type;

typedef struct	_DIGIT_TYPE_
{
	int32_t	Sign;					//	0 : Positive, 1 : Negative
	int32_t	Value;				//	abs(CurrentValue)
	int32_t	Remainder;		//	Value - Decimal
	int32_t	Decimal;			//	( 0 ~ 9 ) * Step
	int32_t	Step;					//	Shift Value
	int32_t	Pos;					//	Current Cursor Position, 0 ~ 6
}	DIGIT_Type, *pDIGIT_Type;

int16_t    LCD_KeyMenu (uint32_t    KeyInput);
void	LCD_UpdateDisplay (void);
void	LCD_Create(void);
void LCD_MenuInit (void);
void	ITEM_Update(void);
void LCD_LoadRomTable (uint32_t MENU);
void LCD_SaveRomTable (void);
void LCD_LoadAllSprom (void);
void LCD_SaveAllSprom (uint32_t MENU);
void LCD_SaveSprom (uint16_t Menu, uint16_t Item, uint32_t Data);
void LCD_Action (void);
void ERROR_Get (void);
void    LCD_DisplayError (void);
void    LCD_DisplayString (uint32_t Mode);
void    UpdateHHT (void);
void    LCD_ErrorErase (void);
void	LCD_DisplayProjName(int32_t a);

extern uint32_t LCD_ErrorUpdate;
extern uint32_t LCD_Update;
extern uint8_t hht_paraReq;
extern uint16_t cnt_offsetTimeout[2];

#endif


