#ifndef __USB_HID_CLASS_H__
#define __USB_HID_CLASS_H__

#define GET_REPORT                  0x01
#define GET_IDLE                    0x02
#define GET_PROTOCOL                0x03
#define SET_REPORT                  0x09
#define SET_IDLE                    0x0A
#define SET_PROTOCOL                0x0B

#define DESC_HIDREPORT              0x22


void usb_hid_req_class(void);

extern BYTE bHidIdle;

#endif /*__USB_HID_CLASS_H__*/