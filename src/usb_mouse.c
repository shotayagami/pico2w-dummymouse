#include <stdbool.h>
#include <stdint.h>

#include "pico/stdlib.h"
#include "tusb.h"
#include "usb_mouse.h"

#ifndef REPORT_INTERVAL_MS
#define REPORT_INTERVAL_MS (60u * 1000u)
#endif

static bool ble_active;

uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t report_id,
                               hid_report_type_t report_type, uint8_t *buffer,
                               uint16_t requested_length) {
    (void)instance; (void)report_id; (void)report_type; (void)buffer; (void)requested_length;
    return 0;
}

void tud_hid_set_report_cb(uint8_t instance, uint8_t report_id,
                           hid_report_type_t report_type, uint8_t const *buffer,
                           uint16_t buffer_size) {
    (void)instance; (void)report_id; (void)report_type; (void)buffer; (void)buffer_size;
}

void usb_mouse_task(void) { tud_task(); }
bool usb_mouse_ready(void) { return !ble_active && tud_hid_ready(); }
bool usb_mouse_send(int8_t dx, int8_t dy) { return usb_mouse_ready() && tud_hid_mouse_report(1, 0, dx, dy, 0, 0); }
void usb_mouse_set_ble_active(bool active) { ble_active = active; }
