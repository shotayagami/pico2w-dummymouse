#include "tusb.h"

#define ITF_NUM_CDC 0
#define ITF_NUM_CDC_DATA 1
#define ITF_NUM_HID 2
#define ITF_NUM_TOTAL 3
#define CONFIG_TOTAL_LEN (TUD_CONFIG_DESC_LEN + TUD_CDC_DESC_LEN + TUD_HID_DESC_LEN)
#define EPNUM_CDC_NOTIF 0x81
#define EPNUM_CDC_OUT 0x02
#define EPNUM_CDC_IN 0x82
#define EPNUM_HID 0x83

static const uint8_t hid_report_descriptor[] = {
    TUD_HID_REPORT_DESC_MOUSE(HID_REPORT_ID(1))
};

uint8_t const *tud_hid_descriptor_report_cb(uint8_t instance) {
    (void)instance;
    return hid_report_descriptor;
}

uint8_t const *tud_descriptor_device_cb(void) {
    static const tusb_desc_device_t descriptor = {
        .bLength = sizeof(tusb_desc_device_t), .bDescriptorType = TUSB_DESC_DEVICE,
        .bcdUSB = 0x0200, .bDeviceClass = TUSB_CLASS_MISC,
        .bDeviceSubClass = MISC_SUBCLASS_COMMON, .bDeviceProtocol = MISC_PROTOCOL_IAD,
        .bMaxPacketSize0 = CFG_TUD_ENDPOINT0_SIZE, .idVendor = 0x2e8a,
        .idProduct = 0x000a, .bcdDevice = 0x0100, .iManufacturer = 1,
        .iProduct = 2, .iSerialNumber = 3, .bNumConfigurations = 1,
    };
    return (const uint8_t *)&descriptor;
}

uint8_t const *tud_descriptor_configuration_cb(uint8_t index) {
    (void)index;
    static const uint8_t descriptor[] = {
        TUD_CONFIG_DESCRIPTOR(1, ITF_NUM_TOTAL, 0, CONFIG_TOTAL_LEN,
                              TUSB_DESC_CONFIG_ATT_REMOTE_WAKEUP, 100),
        TUD_CDC_DESCRIPTOR(ITF_NUM_CDC, 4, EPNUM_CDC_NOTIF, 8,
                           EPNUM_CDC_OUT, EPNUM_CDC_IN, 64),
        TUD_HID_DESCRIPTOR(ITF_NUM_HID, 5, HID_ITF_PROTOCOL_MOUSE,
                           sizeof(hid_report_descriptor), EPNUM_HID,
                           CFG_TUD_HID_EP_BUFSIZE, 10),
    };
    return descriptor;
}

uint16_t const *tud_descriptor_string_cb(uint8_t index, uint16_t langid) {
    (void)langid;
    static uint16_t buffer[32];
    static const char *strings[] = { "", "DummyMouse", "DummyMouse CDC + HID", "0001", "CDC", "Mouse" };
    if (index == 0) { buffer[0] = (TUSB_DESC_STRING << 8) | 4; buffer[1] = 0x0409; return buffer; }
    if (index >= sizeof(strings) / sizeof(strings[0])) return NULL;
    const char *s = strings[index];
    uint8_t n = 0;
    while (s[n] && n < 31) { buffer[1 + n] = (uint8_t)s[n]; ++n; }
    buffer[0] = (TUSB_DESC_STRING << 8) | (2 * n + 2);
    return buffer;
}
