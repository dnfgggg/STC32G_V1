#include "stc.h"
#include "usb_cdc_class.h"
#include "usb.h"
#include "usb_desc.h"
#include "usb_req_class.h"

//CDC串口通信参数
volatile BYTE LINE_CODING[7] = 
{
    0x00, 0xC2, 0x01, 0x00,         // 波特率（小端格式存储）
    0x00,                           // 停止位 (0:1位, 1:1.5位, 2:2位)
    0x00,                           // 奇偶校验 (0:无, 1:奇, 2:偶, 3:标记, 4:空格)
    0x08,                           // 数据位 (5, 6, 7, 8, 16)
};

//RS232流控参数
WORD ConSigValues = 0;              

void usb_cdc_set_line_coding(void);
void usb_cdc_get_line_coding(void);
void usb_cdc_set_ctlste(void);

//cdc类请求
void usb_cdc_req_class(void)
{
    switch (Setup.bRequest)
    {
        // 从端点0读取7字节数据到 CDC_LineCoding
        case CDC_SET_LINE_CODING: usb_cdc_set_line_coding(); break;

        // 将 CDC_LineCoding 发送回主机
        case CDC_GET_LINE_CODING: usb_cdc_get_line_coding(); break;

        // 处理连接状态或硬件引脚
        case CDC_SET_LINE_CTLSTE: usb_cdc_set_ctlste();     break;

        default:
        usb_setup_stall();
        return;
    }
}

void usb_cdc_set_line_coding(void)
{
    if ((DeviceState != DEVSTATE_CONFIGURED) ||                                             // 设备未配置
        (Setup.bmRequestType != (OUT_DIRECT | CLASS_REQUEST | INTERFACE_RECIPIENT)) ||      // 请求类型错误(输出, 类, 接口)
        (CDC_SET_LINE_CODING != Setup.bRequest)                                     ||      // 请求类型错误
        (7 != Setup.wLength)                                                        ||      // 数据过程的长度错误
        (0 != Setup.wIndexH)                                                        ||      // 接口号高字节不为0
        (2 != Setup.wIndexL)                                                        ||      // 接口号错误
        (0 != Setup.wValueH)                                                        ||      // 值高字节不为0
        (0 != Setup.wValueL))                                                               // 值低字节不为0
    {
        usb_setup_stall();
        return;
    }
    // 获取 CDC_LineCoding 数据
    Ep0State.pData = (BYTE*)(LINE_CODING);
    Ep0State.wSize = Setup.wLength;
    usb_setup_out();
}

void usb_cdc_get_line_coding(void)
{
    if ((DeviceState != DEVSTATE_CONFIGURED) ||                                             // 设备未配置
        (Setup.bmRequestType != (IN_DIRECT | CLASS_REQUEST | INTERFACE_RECIPIENT))  ||      // 请求类型错误(输出, 类, 接口)
        (CDC_GET_LINE_CODING != Setup.bRequest)                                     ||      // 请求类型错误
        (7 != Setup.wLength)                                                        ||      // 数据过程的长度错误
        (0 != Setup.wIndexH)                                                        ||      // 接口号高字节不为0
        (2 != Setup.wIndexL)                                                        ||      // 接口号错误
        (0 != Setup.wValueH)                                                        ||      // 值高字节不为0
        (0 != Setup.wValueL))                                                               // 值低字节不为0
    {
        usb_setup_stall();
        return;
    }
    // 设置 CDC_LineCoding 数据
    Ep0State.pData = (BYTE*)(LINE_CODING);
    Ep0State.wSize = 7;
    usb_setup_in();
}

void usb_cdc_set_ctlste(void)
{
    if ((DeviceState != DEVSTATE_CONFIGURED) ||                                             // 设备未配置
        (Setup.bmRequestType != (OUT_DIRECT | CLASS_REQUEST | INTERFACE_RECIPIENT)) ||      // 请求类型错误(输出, 类, 接口)
        (CDC_SET_LINE_CTLSTE != Setup.bRequest)                                     ||      // 请求类型错误
        (0 != Setup.wLength)                                                        ||      // 数据过程的长度错误
        (0 != Setup.wIndexH)                                                        ||      // 接口号高字节不为0
        (2 != Setup.wIndexL) )                                                              // 接口号错误
    {
        usb_setup_stall();
        return;
    }

    ConSigValues  = Setup.wValueH << 8; 
    ConSigValues |= Setup.wValueL;
    usb_setup_status();
}
