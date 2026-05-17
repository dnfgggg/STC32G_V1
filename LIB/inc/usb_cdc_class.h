#ifndef __USB_CDC_CLASS_H__
#define __USB_CDC_CLASS_H__


#define CDC_GET_LINE_CODING         0X21     /* This request allows the host to find out the currently configured line coding */
#define CDC_SET_LINE_CODING         0x20     /* Configures DTE rate, stop-bits, parity, and number-of-character */
#define CDC_SET_LINE_CTLSTE         0X22     /* This request generates RS-232/V.24 style control signals */
#define CDC_SEND_BREAK              0X23     /* Sends special carrier modulation used to specify RS-232 style break */


extern volatile BYTE LINE_CODING[7];

void usb_cdc_req_class(void);

#endif /*__USB_CDC_CLASS_H__*/
