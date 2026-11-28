#ifndef DUMMYMOUSE_USB_MOUSE_H
#define DUMMYMOUSE_USB_MOUSE_H

#include <stdbool.h>
#include <stdint.h>

void usb_mouse_task(void);
bool usb_mouse_ready(void);
bool usb_mouse_send(int8_t dx, int8_t dy);
void usb_mouse_set_ble_active(bool active);

#endif
