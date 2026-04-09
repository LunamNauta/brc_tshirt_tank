#ifndef VESC_HEADER
#define VESC_HEADER

#include <stdint.h>

#include <linux/can.h>

enum vesc_type{
    VESC_SET_DUTY                     = 0,
    VESC_SET_CURRENT                  = 1,
    VESC_SET_CURRENT_BRAKE            = 2,
    VESC_SET_RPM                      = 3,
    VESC_SET_POS                      = 4,
    VESC_SET_CURRENT_REL              = 10,
    VESC_SET_CURRENT_BRAKE_REL        = 11,
    VESC_SET_CURRENT_HANDBRAKE        = 12,
    VESC_SET_CURRENT_HANDBRAKE_REL    = 13,

    VESC_CONF_CURRENT_LIMITS          = 21,
    VESC_CONF_STORE_CURRENT_LIMITS    = 22,
    VESC_CONF_CURRENT_LIMITS_IN       = 23,
    VESC_CONF_STORE_CURRENT_LIMITS_IN = 24,
    VESC_CONF_FOC_ERPMS               = 25,
    VESC_CONF_STORE_FOC_ERPMS         = 26,

    VESC_STATUS_1                     = 9,
    VESC_STATUS_2                     = 14,
    VESC_STATUS_3                     = 15,
    VESC_STATUS_4                     = 16,
    VESC_STATUS_5                     = 27,
    VESC_STATUS_6                     = 28,

    VESC_FILL_RX_BUFFER               = 5,
    VESC_FILL_RX_BUFFER_LONG          = 6,

    VESC_PROCESS_RX_BUFFER            = 7,
    VESC_PROCESS_SHORT_BUFFER         = 8,

    VESC_PING                         = 17,
    VESC_PONG                         = 18,

    VESC_DETECT_APPLY_ALL_FOC         = 19,
    VESC_DETECT_APPLY_ALL_FOC_RES     = 20,

    VESC_INVALID                      = 255
};

struct vesc_status1{
    float erpm;
    float current;
    float duty_cycle;
};
struct vesc_status2{
    float amp_hours;
    float amp_hours_charged;
};
struct vesc_status3{
    float watt_hours;
    float watt_hours_charged;
};
struct vesc_status4{
    float temp_fet;
    float temp_motor;
    float current_in;
    float pid_pos;
};
struct vesc_status5{
    float tachometer;
    float volts_in;
};
struct vesc_status6{
    float adc1;
    float adc2;
    float adc3;
    float ppm;
};
struct vesc_status{
    uint8_t unit;
    enum vesc_type type;
    union{
        struct vesc_status1 s1;
        struct vesc_status2 s2;
        struct vesc_status3 s3;
        struct vesc_status4 s4;
        struct vesc_status5 s5;
        struct vesc_status6 s6;
    };
};

struct can_frame vesc_encode_packet(uint8_t unit, enum vesc_type type, ...);
struct vesc_status vesc_decode_packet(struct can_frame frame);

#endif
