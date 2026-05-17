/*---------------------------------------------------------------------*/
/* --- STC MCU Limited ------------------------------------------------*/
/* --- STC 1T Series MCU Demo Programme -------------------------------*/
/* --- Mobile: (86)13922805190 ----------------------------------------*/
/* --- Fax: 86-0513-55012956,55012947,55012969 ------------------------*/
/* --- Tel: 86-0513-55012928,55012929,55012966 ------------------------*/
/* --- Web: www.STCMCU.com --------------------------------------------*/
/* --- Web: www.STCMCUDATA.com  ---------------------------------------*/
/* --- QQ:  800003751 -------------------------------------------------*/
/* 如果要在程序中使用此代码,请在程序中注明使用了STC的资料及程序        */
/*---------------------------------------------------------------------*/

#include "stc.h"
#include "usb_desc.h"

#define USBD_VID        0x34bf
#define USBD_PID        0xff03


//键盘报表描述符
char code KEYBOARDREPORTDESC[65] = 
{
    // --- 声明这是一个键盘 ---
    0x05, 0x01,                 // Usage Page (Generic Desktop Ctrls)
    0x09, 0x06,                 // Usage (Keyboard)
    0xa1, 0x01,                 // Collection (Application)

    // --- 修饰键区 (Ctrl, Shift, Alt, Win) ---
    0x05, 0x07,                 // Usage Page (Key Codes)
    0x19, 0xe0,                 // Usage Minimum (0xe0) - Left Ctrl
    0x29, 0xe7,                 // Usage Maximum (0xe7) - Right GUI
    0x15, 0x00,                 // Logical Minimum (0)
    0x25, 0x01,                 // Logical Maximum (1)
    0x75, 0x01,                 // Report Size (1)
    0x95, 0x08,                 // Report Count (8)
    0x81, 0x02,                 // Input (Data,Var,Abs) - 8个修饰键

    // --- 保留字节 (Padding) ---
    0x75, 0x08,                 // Report Size (8)
    0x95, 0x01,                 // Report Count (1)
    0x81, 0x01,                 // Input (Constant) - 1字节常量填充

    // --- 按键区 (主键区，最多6个键同时按下) ---
    0x19, 0x00,                 // Usage Minimum (0x00)
    0x29, 0x65,                 // Usage Maximum (0x65)
    0x15, 0x00,                 // Logical Minimum (0)
    0x25, 0x65,                 // Logical Maximum (0x65)
    0x75, 0x08,                 // Report Size (8)
    0x95, 0x06,                 // Report Count (6)
    0x81, 0x00,                 // Input (Data,Ary,Abs) - 6个按键

    // --- LED 输出报告 (关键部分) ---
    0x05, 0x08,                 // Usage Page (LEDs) - 切换到 LED 页
    0x19, 0x01,                 // Usage Minimum (1) - Num Lock
    0x29, 0x05,                 // Usage Maximum (5) - Kana
    0x15, 0x00,                 // Logical Minimum (0)
    0x25, 0x01,                 // Logical Maximum (1)
    0x75, 0x01,                 // Report Size (1)
    0x95, 0x05,                 // Report Count (5) - 5个LED位
    0x91, 0x02,                 // Output (Data,Var,Abs) - 5个LED状态
    
    // --- 填充位 (凑齐1字节) ---
    0x75, 0x03,                 // Report Size (3)
    0x95, 0x01,                 // Report Count (1)
    0x91, 0x01,                 // Output (Constant) - 3位填充

    0xc0                        // End Collection
};

//鼠标报表描述符
char code MOUSEREPORTDESC[52]= 
{
    // --- 声明这是一个鼠标 ---
    0x05, 0x01,             // Usage Page (Generic Desktop Ctrls)
    0x09, 0x02,             // Usage (Mouse)
    0xa1, 0x01,             // Collection (Application)

    // --- 指针集合 ---
    0x09, 0x01,             // Usage (Pointer)
    0xa1, 0x00,             // Collection (Physical)

    // --- 按键 (左中右) ---
    0x05, 0x09,             // Usage Page (Buttons)
    0x19, 0x01,             // Usage Minimum (0x01)
    0x29, 0x03,             // Usage Maximum (0x03)
    0x15, 0x00,             // Logical Minimum (0)
    0x25, 0x01,             // Logical Maximum (1)
    0x75, 0x01,             // Report Size (1)
    0x95, 0x03,             // Report Count (3) - 3个按键
    0x81, 0x02,             // Input (Data,Var,Abs) - 数据输入

    // --- 填充位 (凑齐1字节) ---
    0x75, 0x05,             // Report Size (5)
    0x95, 0x01,             // Report Count (1)
    0x81, 0x01,             // Input (Constant) - 常量

    // --- 坐标与滚轮 (相对值) ---
    0x05, 0x01,             // Usage Page (Generic Desktop Ctrls)
    0x09, 0x30,             // Usage (X) - X轴
    0x09, 0x31,             // Usage (Y) - Y轴
    0x09, 0x38,             // Usage (Wheel) - 滚轮
    0x15, 0x81,             // Logical Minimum (-127) 有符号数
    0x25, 0x7f,             // Logical Maximum (+127)
    0x75, 0x08,             // Report Size (8) - 8bit/项
    0x95, 0x03,             // Report Count (3) - X, Y, Wheel
    0x81, 0x06,             // Input (Data,Var,Rel) - 相对值输入
    0xc0,                   // End Collection - 结束指针
    0xc0                    // End Collection - 结束鼠标
};

//设备描述符
char code DEVICEDESC[18] =
{
    0x12,                   // bLength: 长度 18 字节 (固定)
    0x01,                   // bDescriptorType: 设备描述符 (0x01)

    0x10, 0x01,             // bcdUSB: USB 版本 1.1 (0x0110)
    0x00,                   // bDeviceClass: 0x00 (在接口中定义类)
    0x00,                   // bDeviceSubClass: 0x00
    0x00,                   // bDeviceProtocol: 0x00
    0x40,                   // bMaxPacketSize0: 端点0最大包大小 (通常8/16/32/64)

    // --- VID 和 PID (厂商ID和产品ID) --
    // idVendor: VID
    USBD_VID & 0x00FF,
    ((USBD_VID & 0xFF00) >> 8),

    // idProduct: PID
    USBD_PID & 0x00FF,
    ((USBD_PID & 0xFF00) >> 8), 

    0x01,0x00,             // bcdDevice(1.00);
    0x00,                  // iManufacturer: 0 (无厂商字符串)
    0x00,                  // iProdcut:    0 (无产品字符串)
    0x00,                  // iSerialNumber: 0 (无序列号)
    0x01                   // bNumConfigurations
};


// 配置描述符
// 总长度计算: 
// Config(9) = 9
// KB_IAD(8) + KB_IF(9) + KB_HID(9) + KB_EP(7) = 33
// MS_IAD(8) + MS_IF(9) + MS_HID(9) + MS_EP(7) = 33
// CDC_IAD(8) + CDC_IF_CTRL(9) + CDC_Header(5) + CDC_CallMgmt(5) + CDC_AbsCtrl(4) + CDC_Union(5) + CDC_EP_Int(7) + CDC_IF_DATA(9) + CDC_EP_BulkIN(7) + CDC_EP_BulkOUT(7) = 66 
// 9 + 33 + 33 + 66 = 141 (0x8D)
char code CONFIGDESC[141] =
{
    // -----------------------------------------------------------------------
    // 0. 配置头
    // -----------------------------------------------------------------------
    0x09,                   // bLength: 长度 9 字节
    0x02,                   // bDescriptorType: 配置描述符 (0x02)

    0x8d, 0x00,             // wTotalLength: 总长度 141 字节
    0x04,                   // bNumInterfaces: 接口数量 4 个接口
    0x01,                   // bConfigurationValue: 配置值 1
    0x00,                   // iConfiguration
    0xA0,                   // bmAttributes: 0x80(总线供电) + 0x20(远程唤醒)
    0x32,                   // MaxPower:  100mA (0x32 * 2mA)

    // -----------------------------------------------------------------------
    // 1. 键盘功能 (Interface 0)
    // -----------------------------------------------------------------------
    // IAD描述符
    0x08,                   // bLength: 长度 8 字节
    0x0b,                   // bDescriptorType: 0x0b (接口关联描述符)
    0x00,                   // bFirstInterface：第一个接口编号
    0x01,                   // bInterfaceCount：接口总数量
    0x03,                   // bFunctionClass：HID类，值0x03
    0x00,                   // bFunctionSubClass：无  
    0x00,                   // bFunctionProtocol：无
    0x00,                   // iFunction：描述符字符串索引

    // 接口描述符
    0x09,                   // bLength: 长度 9 字节
    0x04,                   // bDescriptorType: 0x04 (接口描述符)
    0x00,                   // bInterfaceNumber: 接口编号 0
    0x00,                   // bAlternateSetting: 备用接口值 0
    0x01,                   // bNumEndpoints: 端点数量 1
    0x03,                   // bInterfaceClass: HID类，值0x03
    0x01,                   // bInterfaceSubClass: 0x01 (启动接口)
    0x01,                   // bInterfaceProtocol: 0x01 (键盘)
    0x00,                   // iInterface: 描述符字符串索引

    // HID描述符
    0x09,                   // bLength: 长度 9 字节
    0x21,                   // bDescriptorType: 0x21 (HID描述符)
    0x10, 0x01,             // bcdHID: HID版本 1.10 (0x0110)
    0x00,                   // bCountryCode: 无
    0x01,                   // bNumDescriptors: 描述符数量 1
    0x22,                   // bDescriptorType: 0x22 (报告描述符)
    
    // wDescriptorLength: 键盘描述符长度由编译器填充
    sizeof(KEYBOARDREPORTDESC)& 0xFF, 
    ((sizeof(KEYBOARDREPORTDESC)>>8) & 0xFF),           

    // 端点描述符
    0x07,                   // bLength: 长度 7 字节
    0x05,                   // bDescriptorType: 端点描述符 (0x05)
    0x81,                   // bEndpointAddress: 端点地址 0x81 (IN)
    0x03,                   // bmAttributes: 0x03 (中断传输)
    0x08, 0x00,             // wMaxPacketSize: 最大包大小 8 字节
    0x0a,                   // bInterval: 10ms

    // -----------------------------------------------------------------------
    // 2. 鼠标功能 (Interface 1)
    // -----------------------------------------------------------------------
    // IAD描述符
    0x08,                   // bLength: 长度 8 字节
    0x0b,                   // bDescriptorType: 0x0b (接口关联描述符)
    0x01,                   // bFirstInterface：第一个接口编号
    0x01,                   // bInterfaceCount：接口总数量
    0x03,                   // bFunctionClass：HID类，值0x03
    0x00,                   // bFunctionSubClass：无  
    0x00,                   // bFunctionProtocol：无
    0x00,                   // iFunction：描述符字符串索引

    // 接口描述符
    0x09,                   // bLength: 长度 9 字节
    0x04,                   // bDescriptorType: 0x04 (接口描述符)
    0x01,                   // bInterfaceNumber: 接口编号 1
    0x00,                   // bAlternateSetting: 备用接口值 0
    0x01,                   // bNumEndpoints: 端点数量 1
    0x03,                   // bInterfaceClass: HID类，值0x03
    0x01,                   // bInterfaceSubClass: 0x01 (启动接口)
    0x02,                   // bInterfaceProtocol: 0x02 (鼠标)
    0x00,                   // iInterface: 描述符字符串索引

    // HID描述符
    0x09,                   // bLength: 长度 9 字节
    0x21,                   // bDescriptorType: 0x21 (HID描述符)
    0x10, 0x01,             // bcdHID: HID版本 1.10 (0x0110)
    0x00,                   // bCountryCode: 无
    0x01,                   // bNumDescriptors: 描述符数量 1
    0x22,                   // bDescriptorType: 0x22 (报告描述符)
    
    // wDescriptorLength: 键盘描述符长度由编译器填充
    sizeof(MOUSEREPORTDESC)& 0xFF, 
    ((sizeof(MOUSEREPORTDESC)>>8) & 0xFF),           

    // 端点描述符
    0x07,                   // bLength: 长度 7 字节
    0x05,                   // bDescriptorType: 端点描述符 (0x05)
    0x82,                   // bEndpointAddress: 端点地址 0x82 (IN)
    0x03,                   // bmAttributes: 0x03 (中断传输)
    0x04, 0x00,             // wMaxPacketSize: 最大包大小 4 字节
    0x0a,                   // bInterval: 10ms

    // -----------------------------------------------------------------------
    // 3. CDC虚拟串口 (Interface 2 & 3)
    // -----------------------------------------------------------------------
    // IAD描述符
    0x08,                   // bLength: 长度 8 字节
    0x0b,                   // bDescriptorType: 0x0b (接口关联描述符)
    0x02,                   // bFirstInterface：第一个接口编号
    0x02,                   // bInterfaceCount：接口总数量
    0x02,                   // bFunctionClass：CDC类，值0x02                  
    0x02,                   // bFunctionSubClass： Abstract Control Model (ACM)，其标准值为 0x02。               
    0x01,                   // bFunctionProtocol： 当 bFunctionSubClass 为 0x02 (ACM) 时，bFunctionProtocol 通常定义为 V.25ter protocol (AT Commands)，其标准值为 0x01。
    0x00,                   // iFunction：描述符字符串索引

    // ---------------------------------
    // CDC控制接口：Interface 2
    // ---------------------------------
    // 接口描述符
    0x09,                   // bLength: 长度 9 字节
    0x04,                   // bDescriptorType: 0x04 (接口描述符)
    0x02,                   // bInterfaceNumber：接口编号 2
    0x00,                   // bAlternateSetting：备用接口设置
    0x01,                   // bNumEndpoints：端点数量
    0x02,                   // bInterfaceClass：CDC类，值0x02
    0x02,                   // bInterfaceSubClass： Abstract Control Model (ACM)，其标准值为 0x02。
    0x01,                   // bInterfaceProtocol：当 bInterfaceSubClass 为 0x02 (ACM) 时，bInterfaceProtocol 通常定义为 V.25ter protocol (AT Commands)，其标准值为 0x01。
    0x00,                   // iInterface：描述符字符串索引

    // CDC 头部功能描述符
    0x05,                   // bLength: 长度 5 字节
    0x24,                   // bDescriptorType: 0x24 (CDC功能描述符)
    0x00,                   // bDescriptorSubType: 0x00 (CDC头部功能描述符)
    0x10, 0x01,             // bcdCDC: CDC版本 1.10 (0x0110)

    // CDC 呼叫管理功能描述符
    0x05,                   // bLength: 长度 5 字节
    0x24,                   // bDescriptorType: 0x24 (CDC功能描述符)
    0x01,                   // bDescriptorSubType: 0x01 (呼叫管理功能描述符)

    0x00,                   // bmCapabilities: 接口支持呼叫管理功能，但不支持呼叫状态通知
                            // D7..D2: 保留，置零
                            // D1:     0-仅通过通信类接口收发呼叫管理信息； 1-可通过数据类接口收发呼叫管理信息
                            // D0:     0-设备不自行处理呼叫管理；          1-设备自行处理呼叫管理。
                            // 若D0为0，D1值被忽略，且为兼容性应置零。)

    0x03,                   // bDataInterface: 数据接口编号

    // CDC 抽象控制管理功能描述符
    0x04,                   // bLength: 长度 4 字节
    0x24,                   // bDescriptorType: 0x24 (CDC功能描述符)
    0x02,                   // bDescriptorSubType: 0x02 (抽象控制管理功能描述符)

    0x02,                   // bDataCapabilities: 能力位图
                            // D7..D4: 保留，置零
                            // D3: 1-支持Network_Connection通知
                            // D2: 1-支持Send_Break请求
                            // D1: 1-支持Set_Line_Coding、Set_Control_Line_State、Get_Line_Coding请求和Serial_State通知
                            // D0: 1-支持Set_Comm_Feature、Clear_Comm_Feature、Get_Comm_Feature请求

    // CDC 联合功能描述符
    0x05,                   // bLength: 长度 5 字节
    0x24,                   // bDescriptorType: 0x24 (CDC功能描述符)
    0x06,                   // bDescriptorSubType: 0x06 (联合功能描述符)
    0x02,                   // bMasterInterface: 控制接口编号
    0x03,                   // bSlaveInterface0: 数据接口编号

    // 端点描述符
    0x07,                   // bLength: 长度 7 字节
    0x05,                   // bDescriptorType: 0x05 (端点描述符)
    0x83,                   // bEndpointAddress: 端点地址 0x83 (IN)
    0x03,                   // bmAttributes: 0x03 (中断传输)
    0x40, 0x00,             // wMaxPacketSize: 端点最大包大小
    0xff,                   // bInterval: 255ms

    // ---------------------------------
    // CDC数据接口：Interface 3
    // ---------------------------------
    // 接口描述符
    0x09,                   // bLength: 长度 9 字节
    0x04,                   // bDescriptorType: 0x04 (接口描述符)
    0x03,                   // bInterfaceNumber：接口编号 3
    0x00,                   // bAlternateSetting：备用接口设置
    0x02,                   // bNumEndpoints：端点数量
    0x0a,                   // bInterfaceClass：CDC-Data (CDC 数据类)
    0x00,                   // bInterfaceSubClass：对于 CDC-Data 接口 (Class 0x0A)，bInterfaceSubClass 必须 为 0x00。
    0x00,                   // bInterfaceProtocol：无协议
    0x00,                   // iInterface：描述符字符串索引   

    // 端点描述符（CDC数据输入端点）
    0x07,                   // bLength: 长度 7 字节
    0x05,                   // bDescriptorType: 0x05 (端点描述符)
    0x84,                   // bEndpointAddress: 端点地址 0x84 (IN)
    0x02,                   // bmAttributes: 0x02 (批量传输)
    0x40, 0x00,             // wMaxPacketSize: 端点最大包大小
    0x00,                   // bInterval: 对批量传输而言，此字段无意义          

    // 端点描述符（CDC数据输出端点）
    0x07,                   // bLength: 长度 7 字节
    0x05,                   // bDescriptorType: 0x05 (端点描述符)
    0x04,                   // bEndpointAddress: 端点地址 0x04 (OUT)
    0x02,                   // bmAttributes: 0x02 (批量传输)
    0x40, 0x00,             // wMaxPacketSize: 端点最大包大小
    0x00,                   // bInterval: 对批量传输而言，此字段无意义             
};


char code LANGIDDESC[4] =
{
    0x04,0x03,
    0x09,0x04,
};

char code MANUFACTDESC[8] =
{
    0x08,0x03,
    'S',0,
    'T',0,
    'C',0,
};

char code PRODUCTDESC[34] =
{
    0x22,0x03,
    'S',0,
    'T',0,
    'C',0,
    ' ',0,
    'U',0,
    'S',0,
    'B',0,
    ' ',0,
    'K',0,
    'e',0,
    'y',0,
    'b',0,
    'o',0,
    'a',0,
    'r',0,
    'd',0,
};

char code PACKET0[2] = 
{
    0, 0,
};

char code PACKET1[2] = 
{
    1, 0,
};

char code PACKET2[2] = 
{
    2, 0,
};



