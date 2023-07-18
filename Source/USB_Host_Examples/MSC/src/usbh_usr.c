/**
  ******************************************************************************
  * @file    usbh_usr.c
  * @author  MCD Application Team
  * @version V2.1.0
  * @date    19-March-2012
  * @brief   This file includes the usb host library user callbacks
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2012 STMicroelectronics</center></h2>
  *
  * Licensed under MCD-ST Liberty SW License Agreement V2, (the "License");
  * You may not use this file except in compliance with the License.
  * You may obtain a copy of the License at:
  *
  *        http://www.st.com/software_license_agreement_liberty_v2
  *
  * Unless required by applicable law or agreed to in writing, software 
  * distributed under the License is distributed on an "AS IS" BASIS, 
  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include <string.h>
#include <stdlib.h>
#include "usbh_usr.h"
#include "ff.h"       /* FATFS */
#include "usbh_msc_core.h"
#include "usbh_msc_scsi.h"
#include "usbh_msc_bot.h"
#include "base.h"


char  StrBuf[20];
char  StrProjNum[10];
XCHAR StrBufx[];


/** @addtogroup USBH_USER
* @{
*/

/** @addtogroup USBH_MSC_DEMO_USER_CALLBACKS
* @{
*/

/** @defgroup USBH_USR 
* @brief    This file includes the usb host stack user callbacks
* @{
*/ 

/** @defgroup USBH_USR_Private_TypesDefinitions
* @{
*/ 
/**
* @}
*/ 


/** @defgroup USBH_USR_Private_Defines
* @{
*/ 
#define IMAGE_BUFFER_SIZE    512
/**
* @}
*/ 


/** @defgroup USBH_USR_Private_Macros
* @{
*/ 
extern USB_OTG_CORE_HANDLE          USB_OTG_Core;
/**
* @}
*/ 


/** @defgroup USBH_USR_Private_Variables
* @{
*/ 
uint8_t USBH_USR_ApplicationState = USH_USR_FS_INIT;
uint8_t filenameString[15]  = {0};

FATFS fatfs;
FIL file;
//uint8_t Image_Buf[IMAGE_BUFFER_SIZE];
uint32_t Image_Buf[IMAGE_BUFFER_SIZE];
uint8_t line_idx = 0;


uint32_t UsbDataWrite = 0;
uint32_t UsbDataRead = 0;

uint32_t UsbLogNum[2] = {0, 0};


/*  Points to the DEVICE_PROP structure of current device */
/*  The purpose of this register is to speed up the execution */

USBH_Usr_cb_TypeDef USR_cb =
{
  USBH_USR_Init,
  USBH_USR_DeInit,
  USBH_USR_DeviceAttached,
  USBH_USR_ResetDevice,
  USBH_USR_DeviceDisconnected,
  USBH_USR_OverCurrentDetected,
  USBH_USR_DeviceSpeedDetected,
  USBH_USR_Device_DescAvailable,
  USBH_USR_DeviceAddressAssigned,
  USBH_USR_Configuration_DescAvailable,
  USBH_USR_Manufacturer_String,
  USBH_USR_Product_String,
  USBH_USR_SerialNum_String,
  USBH_USR_EnumerationDone,
  USBH_USR_UserInput,
  USBH_USR_MSC_Application,
  USBH_USR_DeviceNotSupported,
  USBH_USR_UnrecoveredError
    
};

/**
* @}
*/

/** @defgroup USBH_USR_Private_Constants
* @{
*/ 
/*--------------- LCD Messages ---------------*/
/*
const uint8_t MSG_HOST_INIT[]        = "> Host Library Initialized\n";
const uint8_t MSG_DEV_ATTACHED[]     = "> Device Attached \n";
const uint8_t MSG_DEV_DISCONNECTED[] = "> Device Disconnected\n";
const uint8_t MSG_DEV_ENUMERATED[]   = "> Enumeration completed \n";
const uint8_t MSG_DEV_HIGHSPEED[]    = "> High speed device detected\n";
const uint8_t MSG_DEV_FULLSPEED[]    = "> Full speed device detected\n";
const uint8_t MSG_DEV_LOWSPEED[]     = "> Low speed device detected\n";
const uint8_t MSG_DEV_ERROR[]        = "> Device fault \n";

const uint8_t MSG_MSC_CLASS[]        = "> Mass storage device connected\n";
const uint8_t MSG_HID_CLASS[]        = "> HID device connected\n";
const uint8_t MSG_DISK_SIZE[]        = "> Size of the disk in MBytes: \n";
const uint8_t MSG_LUN[]              = "> LUN Available in the device:\n";
const uint8_t MSG_ROOT_CONT[]        = "> Exploring disk flash ...\n";
const uint8_t MSG_WR_PROTECT[]       = "> The disk is write protected\n";
const uint8_t MSG_UNREC_ERROR[]      = "> UNRECOVERED ERROR STATE\n";
*/
/**
* @}
*/


/** @defgroup USBH_USR_Private_FunctionPrototypes
* @{
*/
static uint8_t Explore_Disk (char* path , uint8_t recu_level);
static uint8_t Image_Browser (char* path);
static void     Show_Image(void);
static void     Toggle_Leds(void);
/**
* @}
*/ 


/** @defgroup USBH_USR_Private_Functions
* @{
*/ 


/**
* @brief  USBH_USR_Init 
*         Displays the message on LCD for host lib initialization
* @param  None
* @retval None
*/
void USBH_USR_Init(void)
{
  static uint8_t startup = 0;  
  
  if(startup == 0 )
  {
    startup = 1;
  }
}

/**
* @brief  USBH_USR_DeviceAttached 
*         Displays the message on LCD on device attached
* @param  None
* @retval None
*/
void USBH_USR_DeviceAttached(void)
{
    //LCD_UsrLog((void *)MSG_DEV_ATTACHED);
    UsbLogNum[1] = MSG_DEV_ATTACHED;
    LCD_Update = 1;
}


/**
* @brief  USBH_USR_UnrecoveredError
* @param  None
* @retval None
*/
void USBH_USR_UnrecoveredError (void)
{
    //LCD_ErrLog((void *)MSG_UNREC_ERROR);
    UsbLogNum[1] = MSG_UNREC_ERROR;
    LCD_Update = 1;
}


/**
* @brief  USBH_DisconnectEvent
*         Device disconnect event
* @param  None
* @retval Staus
*/
void USBH_USR_DeviceDisconnected (void)
{
    //LCD_ErrLog((void *)MSG_DEV_DISCONNECTED);
    UsbLogNum[0] = MSG_NONE;        //hsh180702
    UsbLogNum[1] = MSG_DEV_DISCONNECTED;
    LCD_Update = 1;
}
/**
* @brief  USBH_USR_ResetUSBDevice 
* @param  None
* @retval None
*/
void USBH_USR_ResetDevice(void)
{
  /* callback for USB-Reset */
}


/**
* @brief  USBH_USR_DeviceSpeedDetected 
*         Displays the message on LCD for device speed
* @param  Device speed
* @retval None
*/
void USBH_USR_DeviceSpeedDetected(uint8_t DeviceSpeed)
{
    if(DeviceSpeed == HPRT0_PRTSPD_HIGH_SPEED)
    {
        //LCD_UsrLog((void *)MSG_DEV_HIGHSPEED);
        UsbLogNum[1] = MSG_DEV_HIGHSPEED;
    }  
    else if(DeviceSpeed == HPRT0_PRTSPD_FULL_SPEED)
    {
        //LCD_UsrLog((void *)MSG_DEV_FULLSPEED);
        UsbLogNum[1] = MSG_DEV_FULLSPEED;
    }
    else if(DeviceSpeed == HPRT0_PRTSPD_LOW_SPEED)
    {
        //LCD_UsrLog((void *)MSG_DEV_LOWSPEED);
        UsbLogNum[1] = MSG_DEV_LOWSPEED;
    }
    else
    {
        //LCD_UsrLog((void *)MSG_DEV_ERROR);
        UsbLogNum[1] = MSG_DEV_ERROR;
    }
    UsbLogNum[0] = MSG_NONE;        //hsh180702
    LCD_Update = 1;
}

/**
* @brief  USBH_USR_Device_DescAvailable 
*         Displays the message on LCD for device descriptor
* @param  device descriptor
* @retval None
*/
void USBH_USR_Device_DescAvailable(void *DeviceDesc)
{ 
//hsh  USBH_DevDesc_TypeDef *hs;
//hsh  hs = DeviceDesc;  
  
//hsh  LCD_UsrLog("VID : %04Xh\n" , (uint32_t)(*hs).idVendor); 
//hsh  LCD_UsrLog("PID : %04Xh\n" , (uint32_t)(*hs).idProduct); 
}

/**
* @brief  USBH_USR_DeviceAddressAssigned 
*         USB device is successfully assigned the Address 
* @param  None
* @retval None
*/
void USBH_USR_DeviceAddressAssigned(void)
{
  
}


/**
* @brief  USBH_USR_Conf_Desc 
*         Displays the message on LCD for configuration descriptor
* @param  Configuration descriptor
* @retval None
*/
void USBH_USR_Configuration_DescAvailable(USBH_CfgDesc_TypeDef * cfgDesc,
                                          USBH_InterfaceDesc_TypeDef *itfDesc,
                                          USBH_EpDesc_TypeDef *epDesc)
{
    USBH_InterfaceDesc_TypeDef *id;
  
    id = itfDesc;  
  
    if((*id).bInterfaceClass  == 0x08)
    {
        //LCD_UsrLog((void *)MSG_MSC_CLASS);
        UsbLogNum[1] = MSG_MSC_CLASS;

    }
    else if((*id).bInterfaceClass  == 0x03)
    {
        //LCD_UsrLog((void *)MSG_HID_CLASS);
        UsbLogNum[1] = MSG_HID_CLASS;
    }
    LCD_Update = 1;    
}

/**
* @brief  USBH_USR_Manufacturer_String 
*         Displays the message on LCD for Manufacturer String 
* @param  Manufacturer String 
* @retval None
*/
void USBH_USR_Manufacturer_String(void *ManufacturerString)
{
//hsh  LCD_UsrLog("Manufacturer : %s\n", (char *)ManufacturerString);
}

/**
* @brief  USBH_USR_Product_String 
*         Displays the message on LCD for Product String
* @param  Product String
* @retval None
*/
void USBH_USR_Product_String(void *ProductString)
{
//hsh  LCD_UsrLog("Product : %s\n", (char *)ProductString);  
}

/**
* @brief  USBH_USR_SerialNum_String 
*         Displays the message on LCD for SerialNum_String 
* @param  SerialNum_String 
* @retval None
*/
void USBH_USR_SerialNum_String(void *SerialNumString)
{
//hsh  LCD_UsrLog( "Serial Number : %s\n", (char *)SerialNumString);    
} 



/**
* @brief  EnumerationDone 
*         User response request is displayed to ask application jump to class
* @param  None
* @retval None
*/
void USBH_USR_EnumerationDone(void)
{
  
  /* Enumeration complete */
    //LCD_UsrLog((void *)MSG_DEV_ENUMERATED);
    UsbLogNum[1] = MSG_DEV_ENUMERATED;
    LCD_Update = 1;
  

    //LCD_DisplayStringLine( LCD_PIXEL_HEIGHT - 42, "To see the root content of the disk : " );
    //LCD_DisplayStringLine( LCD_PIXEL_HEIGHT - 30, "Press Key...                       ");

  
} 


/**
* @brief  USBH_USR_DeviceNotSupported
*         Device is not supported
* @param  None
* @retval None
*/
void USBH_USR_DeviceNotSupported(void)
{
//hsh  LCD_ErrLog ("> Device not supported."); 
}  


/**
* @brief  USBH_USR_UserInput
*         User Action for application state entry
* @param  None
* @retval USBH_USR_Status : User response for key button
*/
USBH_USR_Status USBH_USR_UserInput(void)
{
  USBH_USR_Status usbh_usr_status;
  
  usbh_usr_status = USBH_USR_NO_RESP;  
  
  /*Key B3 is in polling mode to detect user action */
  //if(STM_EVAL_PBGetState(Button_KEY) == RESET)        // ?뚯뒪??
  {
    
    usbh_usr_status = USBH_USR_RESP_OK;
    
  } 
  return usbh_usr_status;
}  

/**
* @brief  USBH_USR_OverCurrentDetected
*         Over Current Detected on VBUS
* @param  None
* @retval Staus
*/
void USBH_USR_OverCurrentDetected (void)
{
//hsh  LCD_ErrLog ("Overcurrent detected.");
}


/**
* @brief  USBH_USR_MSC_Application 
*         Demo application for mass storage
* @param  None
* @retval Staus
*/
int USBH_USR_MSC_Application(void)
{
    //FRESULT res;
    //uint8_t writeTextBuff[] = "STM32 Connectivity line Host Demo application using FAT_FS   ";
    //uint32_t writeTextBuff[10] = {0x30,0x31,0x33,0x34,0x35,0x36,0x37,0x38,0x39,0x30};  
    //uint32_t writeTextBuff[10] = {1234,23324,24235,2423,123123,1231231,123123123,12312312,123,123};
    //uint32_t writeTextBuff[10] = {0x11223344,2,3,4,5,6,7,8,9,0};
    //uint32_t  writeTextBuff[100];
    
    //uint16_t bytesWritten, bytesToWrite;
  
    switch(USBH_USR_ApplicationState)
    {
        case USH_USR_FS_INIT: 
            /* Initialises the File System*/
            if ( f_mount( 0, &fatfs ) != FR_OK ) 
            {
            /* efs initialisation fails*/
            //LCD_ErrLog("> Cannot initialize File System.\n");
                return(-1);
            }
            //LCD_UsrLog("> File System initialized.\n");
            //LCD_UsrLog("> Disk capacity : %d Bytes\n", USBH_MSC_Param.MSCapacity * \
            USBH_MSC_Param.MSPageLength); 
           
            if(USBH_MSC_Param.MSWriteProtect == DISK_WRITE_PROTECTED)
            {
                //LCD_ErrLog((void *)MSG_WR_PROTECT);
                UsbLogNum[1] = MSG_WR_PROTECT;
                LCD_Update = 1;
            }
    
            USBH_USR_ApplicationState = USH_USR_FS_READLIST;
            break;
    
        case USH_USR_FS_READLIST:
            //LCD_UsrLog((void *)MSG_ROOT_CONT);
            UsbLogNum[1] = MSG_ROOT_CONT;
            LCD_Update = 1;
            Explore_Disk("0:/", 1);
            line_idx = 0;   
            USBH_USR_ApplicationState = USH_USR_FS_WAIT;    //hsh150513
            break;
  
        case USH_USR_FS_WAIT:     //hsh150513
            if(UsbDataWrite)
            {
                USBH_USR_ApplicationState = USH_USR_FS_WRITEFILE;
                UsbLogNum[0] = MSG_USB_WRITING;
                LCD_Update = 1;
                UsbDataWrite = 0;
            }        
            if(UsbDataRead)
            {   
                USBH_USR_ApplicationState = USH_USR_FS_READFILE;
                UsbLogNum[0] = MSG_USB_READING;
                LCD_Update = 1;
                UsbDataRead = 0;
            }
            break;
    
        case USH_USR_FS_WRITEFILE:
    
            USB_OTG_BSP_mDelay(100);
    
//hsh       LCD_UsrLog("> Writing File to disk flash ...\n");
            if(USBH_MSC_Param.MSWriteProtect == DISK_WRITE_PROTECTED)
            {
      
//hsh           LCD_ErrLog ( "> Disk flash is write protected \n");
      
                USBH_USR_ApplicationState = USH_USR_FS_WAIT;
                break;
            }
    
            /* Register work area for logical drives */
            f_mount(0, &fatfs);

            //sprintf(StrBuf, "iSC_G%02dE%02d.csv", *pGroupNum, *pScId);
			sprintf(StrProjNum, "%c%d%d%d%d%d", (((*pProjNum)>>20)&0xFF), (((*pProjNum)>>16)&0xF),(((*pProjNum)>>12)&0xF),(((*pProjNum)>>8)&0xF),(((*pProjNum)>>4)&0xF),((*pProjNum)&0xF));
            sprintf(StrBuf, "iSC_%sG%02dE%02d.csv", StrProjNum, *pGroupNum, *pScId);
            
            if(f_open(&file, StrBuf, FA_CREATE_ALWAYS | FA_WRITE) == FR_OK)
            { 
                /* Write buffer to file */
                //bytesToWrite = sizeof(writeTextBuff);
                char*       StrMenuTabel[29] = {pStrMENU_10X, pStrMENU_15X, pStrMENU_20X, pStrMENU_25X, pStrMENU_30X,
                                                pStrMENU_4XX, pStrMENU_5XX, pStrMENU_60X, pStrMENU_61X, pStrMENU_61Y,
                                                pStrMENU_62X, pStrMENU_62Y, pStrMENU_63X, pStrMENU_63Y, pStrMENU_64X,
                                                pStrMENU_64Y, pStrMENU_65X, pStrMENU_65Y, pStrMENU_66X, pStrMENU_66Y,
                                                pStrMENU_67X, pStrMENU_67Y, pStrMENU_68X, pStrMENU_68Y, pStrMENU_69X,
                                                pStrMENU_69Y, pStrMENU_7XX, pStrMENU_8XX, pStrMENU_9XX};
                ItemType*   MENUListTable[29] = {MENU_10X_List, MENU_15X_List, MENU_20X_List, MENU_25X_List, MENU_30X_List,
                                                 MENU_4XX_List, MENU_5XX_List, MENU_60X_List, MENU_61X_List, MENU_61Y_List,
                                                 MENU_62X_List, MENU_62Y_List, MENU_63X_List, MENU_63Y_List, MENU_64X_List, 
                                                 MENU_64Y_List, MENU_65X_List, MENU_65Y_List, MENU_66X_List, MENU_66Y_List,
                                                 MENU_67X_List, MENU_67Y_List, MENU_68X_List, MENU_68Y_List, MENU_69X_List,
                                                 MENU_69Y_List, MENU_7XX_List, MENU_8XX_List, MENU_9XX_List};
                int32_t     ItemLimitTable[29] = {MENU_10X, MENU_15X, MENU_20X, MENU_25X, MENU_30X,
                                                  MENU_4XX, MENU_5XX, MENU_60X, MENU_61X, MENU_61Y,
                                                  MENU_62X, MENU_62Y, MENU_63X, MENU_63Y, MENU_64X, 
                                                  MENU_64Y, MENU_65X, MENU_65Y, MENU_66X, MENU_66Y, 
                                                  MENU_67X, MENU_67Y, MENU_68X, MENU_68Y, MENU_69X,
                                                  MENU_69Y, MENU_7XX, MENU_8XX, MENU_9XX};
            
                
                for (uint32_t i = 0; i < 29; i++)
                {                
                    f_printf(&file, "%s\n", StrMenuTabel[i]);
                    for (uint32_t j = 0; j <= ItemLimit[ItemLimitTable[i]] ; j++)
                    {
                        f_printf(&file, "%d\n", MENUListTable[i][j].Value);
                    }
                }
                
/*                
                for (uint32_t j = 1 ; j <= 10 ; j++)
                {
                    f_printf(&file, "ERROR %d\n", j);
                    for (uint32_t i = 0; i < 30 ; i++)
                    {
                        f_printf(&file, "%d\n", FaultState[j][i]);
                    }
                }                    
*/                    
                /*close file and filesystem*/
                f_close(&file);
                f_mount(0, NULL); 
            }
            else
            {
                //LCD_UsrLog ("> STM32.TXT created in the disk\n");
            }

            USBH_USR_ApplicationState = USH_USR_FS_WAIT;    
            UsbLogNum[0] = MSG_USB_WRITECOMP;
            LCD_Update = 1;
            break;
    
        case USH_USR_FS_READFILE:
    
            USB_OTG_BSP_mDelay(100);
    
            //LCD_UsrLog("> Reading File from disk flash ...\n");
            
            f_mount(0, &fatfs);
        
            //sprintf(StrBuf, "iSC_G%02dE%02d.csv", *pGroupNum, *pScId);
			sprintf(StrProjNum, "%c%d%d%d%d%d", (((*pProjNum)>>20)&0xFF), (((*pProjNum)>>16)&0xF),(((*pProjNum)>>12)&0xF),(((*pProjNum)>>8)&0xF),(((*pProjNum)>>4)&0xF),((*pProjNum)&0xF));
            sprintf(StrBuf, "iSC_%sG%02dE%02d.csv", StrProjNum, *pGroupNum, *pScId);
            
            if(f_open(&file, StrBuf, FA_OPEN_EXISTING | FA_READ) == FR_OK)
            { 
                //bytesToWrite = sizeof(writeTextBuff);
                
                char*       StrMenuTabel[29] = {pStrMENU_10X, pStrMENU_15X, pStrMENU_20X, pStrMENU_25X, pStrMENU_30X,
                                                pStrMENU_4XX, pStrMENU_5XX, pStrMENU_60X, pStrMENU_61X, pStrMENU_61Y,
                                                pStrMENU_62X, pStrMENU_62Y, pStrMENU_63X, pStrMENU_63Y, pStrMENU_64X,
                                                pStrMENU_64Y, pStrMENU_65X, pStrMENU_65Y, pStrMENU_66X, pStrMENU_66Y,
                                                pStrMENU_67X, pStrMENU_67Y, pStrMENU_68X, pStrMENU_68Y, pStrMENU_69X,
                                                pStrMENU_69Y, pStrMENU_7XX, pStrMENU_8XX, pStrMENU_9XX};
                ItemType*   MENUListTable[29] = {MENU_10X_List, MENU_15X_List, MENU_20X_List, MENU_25X_List, MENU_30X_List,
                                                 MENU_4XX_List, MENU_5XX_List, MENU_60X_List, MENU_61X_List, MENU_61Y_List,
                                                 MENU_62X_List, MENU_62Y_List, MENU_63X_List, MENU_63Y_List, MENU_64X_List, 
                                                 MENU_64Y_List, MENU_65X_List, MENU_65Y_List, MENU_66X_List, MENU_66Y_List,
                                                 MENU_67X_List, MENU_67Y_List, MENU_68X_List, MENU_68Y_List, MENU_69X_List,
                                                 MENU_69Y_List, MENU_7XX_List, MENU_8XX_List, MENU_9XX_List};
                int32_t     ItemLimitTable[29] = {MENU_10X, MENU_15X, MENU_20X, MENU_25X, MENU_30X,
                                                  MENU_4XX, MENU_5XX, MENU_60X, MENU_61X, MENU_61Y,
                                                  MENU_62X, MENU_62Y, MENU_63X, MENU_63Y, MENU_64X, 
                                                  MENU_64Y, MENU_65X, MENU_65Y, MENU_66X, MENU_66Y, 
                                                  MENU_67X, MENU_67Y, MENU_68X, MENU_68Y, MENU_69X,
                                                  MENU_69Y, MENU_7XX, MENU_8XX, MENU_9XX};
                
                for (uint32_t i = 0; i < 29; i++)
                {                                                  
                    f_gets(StrBuf, 30, &file);                    //hsh180702
                    if (*StrBuf == *StrMenuTabel[i])
                    {
                        for (uint32_t j = 0; j <= ItemLimit[ItemLimitTable[i]] ; j++)
                        {
                            f_gets(StrBuf, 15, &file);      //hsh180702
                            sscanf(StrBuf, "%d", &MENUListTable[i][j].Value);
                            LCD_SaveSprom(ItemLimitTable[i], j, MENUListTable[i][j].Value);
                        } 
                    }
                    else 
                    {
                        USBH_USR_ApplicationState = USH_USR_FS_WAIT;
                        break;
                    }
                }
                
                /*close file and filesystem*/
                f_close(&file);
                f_mount(0, NULL);
                
                if (USBH_USR_ApplicationState == USH_USR_FS_READFILE)
                {
                    NVIC_SystemReset();
                }
            }
            else
            {
                //LCD_UsrLog ("> STM32.TXT created in the disk\n");
            }
            USBH_USR_ApplicationState = USH_USR_FS_WAIT;
            UsbLogNum[0] = MSG_USB_READCOMP;
            LCD_Update = 1;            
            break;
    
    case USH_USR_FS_DRAW:
    
        while(HCD_IsDeviceConnected(&USB_OTG_Core))
        {
            if ( f_mount( 0, &fatfs ) != FR_OK ) 
            {
                /* fat_fs initialisation fails*/
                return(-1);
            }
            return Image_Browser("0:/");
        }
        break;
    default: break;
  }
  return(0);
}

/**
* @brief  Explore_Disk 
*         Displays disk content
* @param  path: pointer to root path
* @retval None
*/

static uint8_t Explore_Disk (char* path , uint8_t recu_level)
{

  FRESULT res;
  FILINFO fno;
  DIR dir;
  char *fn;
  char tmp[14];
  
  res = f_opendir(&dir, path);
  if (res == FR_OK) {
    while(HCD_IsDeviceConnected(&USB_OTG_Core)) 
    {
      res = f_readdir(&dir, &fno);
      if (res != FR_OK || fno.fname[0] == 0) 
      {
        break;
      }
      if (fno.fname[0] == '.')
      {
        continue;
      }

      fn = fno.fname;
      strcpy(tmp, fn); 

      line_idx++;
      if(line_idx > 9)
      {
        line_idx = 0;
//hsh        LCD_SetTextColor(Green);
//hsh        LCD_DisplayStringLine( LCD_PIXEL_HEIGHT - 42, "                                              ");
//hsh        LCD_DisplayStringLine( LCD_PIXEL_HEIGHT - 30, "Press Key to continue...");
//hsh        LCD_SetTextColor(LCD_LOG_DEFAULT_COLOR); 
        
        /*Key B3 in polling*/
//         while((HCD_IsDeviceConnected(&USB_OTG_Core)) && \
//           (STM_EVAL_PBGetState (BUTTON_KEY) == SET))
//         {
//           Toggle_Leds();
//           
//         }
      } 
      
      if(recu_level == 1)
      {
//hsh        LCD_DbgLog("   |__");
      }
      else if(recu_level == 2)
      {
//hsh        LCD_DbgLog("   |   |__");
      }
      if((fno.fattrib & AM_MASK) == AM_DIR)
      {
        strcat(tmp, "\n"); 
//hsh        LCD_UsrLog((void *)tmp);
      }
      else
      {
        strcat(tmp, "\n"); 
//hsh        LCD_DbgLog((void *)tmp);
      }

      if(((fno.fattrib & AM_MASK) == AM_DIR)&&(recu_level == 1))
      {
        Explore_Disk(fn, 2);
      }
    }
  }
  return res;
}

static uint8_t Image_Browser (char* path)
{
  FRESULT res;
  uint8_t ret = 1;
  FILINFO fno;
  DIR dir;
  char *fn;
  
  res = f_opendir(&dir, path);
  if (res == FR_OK) {
    
    for (;;) {
      res = f_readdir(&dir, &fno);
      if (res != FR_OK || fno.fname[0] == 0) break;
      if (fno.fname[0] == '.') continue;

      fn = fno.fname;
 
      if (fno.fattrib & AM_DIR) 
      {
        continue;
      } 
      else 
      {
        if((strstr(fn, "dat")) || (strstr(fn, "DAT")))
        {
          res = f_open(&file, fn, FA_OPEN_EXISTING | FA_READ);
          Show_Image();
          USB_OTG_BSP_mDelay(100);
          ret = 0;
//hsh          while((HCD_IsDeviceConnected(&USB_OTG_Core)) && \
//hsh            (STM_EVAL_PBGetState (BUTTON_KEY) == SET))
          {
            Toggle_Leds();
          }
          f_close(&file);
          
        }
      }
    }  
  }
  
  #ifdef USE_USB_OTG_HS 
  LCD_LOG_SetHeader(" USB OTG HS MSC Host");
#else
//hsh  LCD_LOG_SetHeader(" USB OTG FS MSC Host");
#endif
//hsh  LCD_LOG_SetFooter ("     USB Host Library v2.1.0" );
//hsh  LCD_UsrLog("> Disk capacity : %d Bytes\n", USBH_MSC_Param.MSCapacity * \
      USBH_MSC_Param.MSPageLength); 
  USBH_USR_ApplicationState = USH_USR_FS_READLIST;
  return ret;
}

/**
* @brief  Show_Image 
*         Displays BMP image
* @param  None
* @retval None
*/
static void Show_Image(void)
{
  
  uint16_t i = 0;
  uint16_t numOfReadBytes = 0;
  FRESULT res; 
  
//hsh  LCD_SetDisplayWindow(239, 319, 240, 320);
//hsh  LCD_WriteReg(R3, 0x1008);
//hsh  LCD_WriteRAM_Prepare(); /* Prepare to write GRAM */
  
  /* Bypass Bitmap header */ 
  //f_lseek (&file, 54);
  
  while (HCD_IsDeviceConnected(&USB_OTG_Core))
  {
    res = f_read(&file, Image_Buf, IMAGE_BUFFER_SIZE, (void *)&numOfReadBytes);
    if((numOfReadBytes == 0) || (res != FR_OK)) /*EOF or Error*/
    {
      break; 
    }
    for(i = 0 ; i < IMAGE_BUFFER_SIZE; i+= 2)
    {
//hsh      LCD_WriteRAM(Image_Buf[i+1] << 8 | Image_Buf[i]); 
    } 
  }
  
}

/**
* @brief  Toggle_Leds
*         Toggle leds to shows user input state
* @param  None
* @retval None
*/
static void Toggle_Leds(void)
{
  static uint32_t i;
  if (i++ == 0x10000)
  {
//hsh    STM_EVAL_LEDToggle(LED1);
//hsh    STM_EVAL_LEDToggle(LED2);
//hsh    STM_EVAL_LEDToggle(LED3);
//hsh    STM_EVAL_LEDToggle(LED4);
    i = 0;
  }  
}
/**
* @brief  USBH_USR_DeInit
*         Deint User state and associated variables
* @param  None
* @retval None
*/
void USBH_USR_DeInit(void)
{
  USBH_USR_ApplicationState = USH_USR_FS_INIT;
}


WCHAR ff_convert (WCHAR wch, UINT dir)
{
    if (wch < 0x80)     // ASCII Char
    {
        return wch;
    }
    return 0;
}

WCHAR ff_wtoupper (WCHAR wch)
{
    if (wch < 0x80)
    {
        if (wch >= 'a' && wch <= 'z')
        {
            wch &= ~0x20;
        }
        return wch;
    }
    return 0;
}


/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

