#include "../../include/tshirt/vesc.h"

#include <stdarg.h>
#include <stdint.h>
#include <string.h>

#include <linux/can.h>

canid_t vesc_encode_id(uint8_t unit, enum vesc_type type){
    canid_t out = 0;
    out |= (canid_t)type << 8;
    out |= unit;
    return out;
}
void vesc_decode_id(canid_t id, uint8_t* unit_out, enum vesc_type* type_out){
    *unit_out = id & 255;
    *type_out = (id >> 8) & 0xff;
}

void vesc_push_u16(uint8_t* buf, uint16_t uval){
    buf[0] = uval >> 8;
    buf[1] = uval;
}
void vesc_push_u32(uint8_t* buf, uint32_t uval){
    buf[0] = uval >> 24;
    buf[1] = uval >> 16;
    buf[2] = uval >> 8;
    buf[3] = uval;
}
void vesc_push_i16(uint8_t* buf, int16_t val){
    vesc_push_u16(buf, val);
}
void vesc_push_i32(uint8_t* buf, int32_t val){
    vesc_push_u32(buf, val);
}
void vesc_push_f16(uint8_t* buf, float val, float scale){
    vesc_push_i16(buf, val*scale);
}
void vesc_push_f32(uint8_t* buf, float val, float scale){
    vesc_push_i32(buf, val*scale);
}

uint16_t vesc_pop_u16(const uint8_t* buf){
    uint16_t out = 0;
    out |= (uint16_t)buf[0] << 8;
    out |= (uint16_t)buf[1];
    return out;
}
uint32_t vesc_pop_u32(const uint8_t* buf){
    uint32_t out = 0;
    out |= (uint16_t)buf[0] << 24;
    out |= (uint16_t)buf[1] << 16;
    out |= (uint16_t)buf[2] << 8;
    out |= (uint16_t)buf[3];
    return out;
}
int16_t vesc_pop_i16(const uint8_t* buf){
    return vesc_pop_u16(buf);
}
int32_t vesc_pop_i32(const uint8_t* buf){
    return vesc_pop_u32(buf);
}
float vesc_pop_f16(const uint8_t* buf, float scale){
    return (float)vesc_pop_i16(buf) / scale;
}
float vesc_pop_f32(const uint8_t* buf, float scale){
    return (float)vesc_pop_i32(buf) / scale;
}

struct can_frame vesc_encode_conf_store_current_limits_in(uint8_t unit, float min_curr, float max_curr){
    struct can_frame out;
    memset(&out, 0, sizeof(struct can_frame));
    out.can_id = vesc_encode_id(unit, VESC_CONF_STORE_CURRENT_LIMITS_IN) | CAN_EFF_FLAG;
    vesc_push_f32(out.data, min_curr, 1000.0f);
    vesc_push_f32(out.data + 4, max_curr, 1000.0f);
    out.len = 8;
    return out;
}
struct can_frame vesc_encode_conf_store_current_limits(uint8_t unit, float min_curr, float max_curr){
    struct can_frame out;
    memset(&out, 0, sizeof(struct can_frame));
    out.can_id = vesc_encode_id(unit, VESC_CONF_STORE_CURRENT_LIMITS) | CAN_EFF_FLAG;
    vesc_push_f32(out.data, min_curr, 1000.0f);
    vesc_push_f32(out.data + 4, max_curr, 1000.0f);
    out.len = 8;
    return out;
}
struct can_frame vesc_encode_conf_current_limits_in(uint8_t unit, float min_curr, float max_curr){ 
    struct can_frame out;
    memset(&out, 0, sizeof(struct can_frame));
    out.can_id = vesc_encode_id(unit, VESC_CONF_CURRENT_LIMITS_IN) | CAN_EFF_FLAG;
    vesc_push_f32(out.data, min_curr, 1000.0f);
    vesc_push_f32(out.data + 4, max_curr, 1000.0f);
    out.len = 8;
    return out;
}
struct can_frame vesc_encode_conf_current_limits(uint8_t unit, float min_curr, float max_curr){
    struct can_frame out;
    memset(&out, 0, sizeof(struct can_frame));
    out.can_id = vesc_encode_id(unit, VESC_CONF_CURRENT_LIMITS) | CAN_EFF_FLAG;
    vesc_push_f32(out.data, min_curr, 1000.0f);
    vesc_push_f32(out.data + 4, max_curr, 1000.0f);
    out.len = 8;
    return out;
}
struct can_frame vesc_encode_current_brake_rel(uint8_t unit, float current){ 
    struct can_frame out;
    memset(&out, 0, sizeof(struct can_frame));
    out.can_id = vesc_encode_id(unit, VESC_SET_CURRENT_BRAKE_REL) | CAN_EFF_FLAG;
    vesc_push_f32(out.data, current, 100000.0f);
    out.len = 4;
    return out;
}
struct can_frame vesc_encode_current_brake(uint8_t unit, float current){
    struct can_frame out;
    memset(&out, 0, sizeof(struct can_frame));
    out.can_id = vesc_encode_id(unit, VESC_SET_CURRENT_BRAKE) | CAN_EFF_FLAG;
    vesc_push_f32(out.data, current, 1000.0f);
    out.len = 4;
    return out;
}
struct can_frame vesc_encode_current_rel(uint8_t unit, float current){ 
    struct can_frame out;
    memset(&out, 0, sizeof(struct can_frame));
    out.can_id = vesc_encode_id(unit, VESC_SET_CURRENT_REL) | CAN_EFF_FLAG;
    vesc_push_f32(out.data, current, 100000.0f);
    out.len = 4;
    return out;
}
struct can_frame vesc_encode_current(uint8_t unit, float current){ 
    struct can_frame out;
    memset(&out, 0, sizeof(struct can_frame));
    out.can_id = vesc_encode_id(unit, VESC_SET_CURRENT) | CAN_EFF_FLAG;
    vesc_push_f32(out.data, current, 1000.0f);
    out.len = 4;
    return out;
}
struct can_frame vesc_encode_erpm(uint8_t unit, float erpm){ 
    struct can_frame out;
    memset(&out, 0, sizeof(struct can_frame));
    out.can_id = vesc_encode_id(unit, VESC_SET_RPM) | CAN_EFF_FLAG;
    vesc_push_f32(out.data, erpm, 1.0f);
    out.len = 4;
    return out;
}
struct can_frame vesc_encode_duty(uint8_t unit, float duty){
    struct can_frame out;
    memset(&out, 0, sizeof(struct can_frame));
    out.can_id = vesc_encode_id(unit, VESC_SET_DUTY) | CAN_EFF_FLAG;
    vesc_push_f32(out.data, duty, 100000.0f);
    out.len = 4;
    return out;
}
struct can_frame vesc_encode_pos(uint8_t unit, float pos){ 
    struct can_frame out;
    memset(&out, 0, sizeof(struct can_frame));
    out.can_id = vesc_encode_id(unit, VESC_SET_POS) | CAN_EFF_FLAG;
    vesc_push_f32(out.data, pos, 1000000.0f);
    out.len = 4;
    return out;
}

struct vesc_status1 vesc_decode_status1(struct can_frame frame){
    struct vesc_status1 out;
    out.erpm = vesc_pop_f32(frame.data, 1.0f);
    out.current = vesc_pop_f16(frame.data + 4, 10.0f);
    out.duty_cycle = vesc_pop_f16(frame.data + 6, 1000.0f);
    return out;
}
struct vesc_status2 vesc_decode_status2(struct can_frame frame){
    struct vesc_status2 out;
    out.amp_hours = vesc_pop_f32(frame.data, 10000.0f);
    out.amp_hours_charged = vesc_pop_f32(frame.data + 4, 10000.0f);
    return out;
}
struct vesc_status3 vesc_decode_status3(struct can_frame frame){
    struct vesc_status3 out;
    out.watt_hours = vesc_pop_f32(frame.data, 10000.0f);
    out.watt_hours_charged = vesc_pop_f32(frame.data + 4, 10000.0f);
    return out;
}
struct vesc_status4 vesc_decode_status4(struct can_frame frame){
    struct vesc_status4 out;
    out.temp_fet = vesc_pop_f16(frame.data, 10.0f);
    out.temp_motor = vesc_pop_f16(frame.data + 2, 10.0f);
    out.current_in = vesc_pop_f16(frame.data + 4, 10.f);
    out.pid_pos = vesc_pop_f16(frame.data + 6, 50.0f);
    return out;
}
struct vesc_status5 vesc_decode_status5(struct can_frame frame){
    struct vesc_status5 out;
    out.tachometer = vesc_pop_f32(frame.data, 1.0f);
    out.volts_in = vesc_pop_f16(frame.data, 10.0f);
    return out;
}
struct vesc_status6 vesc_decode_status6(struct can_frame frame){
    struct vesc_status6 out;
    out.adc1 = vesc_pop_f16(frame.data, 1000.0f);
    out.adc2 = vesc_pop_f16(frame.data, 1000.0f);
    out.adc3 = vesc_pop_f16(frame.data, 1000.0f);
    out.ppm = vesc_pop_f16(frame.data, 1000.0f);
    return out;
}

struct can_frame vesc_encode_packet(uint8_t unit, enum vesc_type type, ...){
    va_list args;
    va_start(args, type);

    switch (type){
        case VESC_CONF_STORE_CURRENT_LIMITS_IN: return vesc_encode_conf_store_current_limits(unit, va_arg(args, double), va_arg(args, double));
        case VESC_CONF_STORE_CURRENT_LIMITS: return vesc_encode_conf_store_current_limits(unit, va_arg(args, double), va_arg(args, double));
        case VESC_CONF_CURRENT_LIMITS_IN: return vesc_encode_conf_current_limits_in(unit, va_arg(args, double), va_arg(args, double));
        case VESC_CONF_CURRENT_LIMITS: return vesc_encode_conf_current_limits(unit, va_arg(args, double), va_arg(args, double));
        case VESC_SET_CURRENT_BRAKE_REL: return vesc_encode_current_brake_rel(unit, va_arg(args, double));
        case VESC_SET_CURRENT_BRAKE: return vesc_encode_current_brake(unit, va_arg(args, double));
        case VESC_SET_CURRENT_REL: return vesc_encode_current_rel(unit, va_arg(args, double));
        case VESC_SET_CURRENT: return vesc_encode_current(unit, va_arg(args, double));
        case VESC_SET_RPM: return vesc_encode_erpm(unit, va_arg(args, double));
        case VESC_SET_DUTY: return vesc_encode_duty(unit, va_arg(args, double));
        case VESC_SET_POS: return vesc_encode_pos(unit, va_arg(args, double));
        default: return (struct can_frame){VESC_INVALID};
    }
}
struct vesc_status vesc_decode_packet(struct can_frame frame){
    uint8_t unit;
    enum vesc_type type;
    struct vesc_status out;
    vesc_decode_id(frame.can_id, &unit, &type);

    switch (type){
        case VESC_STATUS_1: return (struct vesc_status){unit, VESC_STATUS_1, .s1 = vesc_decode_status1(frame)};
        case VESC_STATUS_2: return (struct vesc_status){unit, VESC_STATUS_2, .s2 = vesc_decode_status2(frame)};
        case VESC_STATUS_3: return (struct vesc_status){unit, VESC_STATUS_3, .s3 = vesc_decode_status3(frame)};
        case VESC_STATUS_4: return (struct vesc_status){unit, VESC_STATUS_4, .s4 = vesc_decode_status4(frame)};
        case VESC_STATUS_5: return (struct vesc_status){unit, VESC_STATUS_5, .s5 = vesc_decode_status5(frame)};
        case VESC_STATUS_6: return (struct vesc_status){unit, VESC_STATUS_6, .s6 = vesc_decode_status6(frame)};
        default: return (struct vesc_status){VESC_INVALID};
    }
}
