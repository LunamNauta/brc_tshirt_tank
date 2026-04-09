#include "../../include/tshirt/tshirt.h"
#include "../../include/tshirt/vesc.h"

#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

#include <sys/ioctl.h>
#include <net/if.h>
#include <unistd.h>
#include <fcntl.h>

#define PWM_CHIP_ROOT_PATH ("/sys/class/pwm/pwmchip")
#define PWM_CHIP_MAX (64)
#define PWM_CHIP_MAX_DIG (2)
#define PWM_PIN_MAX (64)
#define PWM_PIN_MAX_DIG (2)

int tshirt_init_settings(struct tshirt_ctx* ctx){
    if (ctx->state.settings.pitch_pwm_chip > PWM_CHIP_MAX) return -1;
    if (ctx->state.settings.pitch_pwm_pin > PWM_PIN_MAX) return -1;
    return 0;
}

int tshirt_init_can(struct tshirt_ctx* ctx){
    ctx->tracks_can_socket = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (ctx->tracks_can_socket < 0) return -1;
    struct sockaddr_can addr = {0};
    struct ifreq ifreq;
    strncpy(ifreq.ifr_name, ctx->state.settings.track_can_bus, IFNAMSIZ);
    if (ioctl(ctx->tracks_can_socket, SIOCGIFINDEX, &ifreq) < 0) return -1;
    addr.can_ifindex = ifreq.ifr_ifindex;
    addr.can_family = AF_CAN;
    if (bind(ctx->tracks_can_socket, (struct sockaddr*)&addr, sizeof(struct sockaddr_can)) < 0) return -1;
    return 0;
}

int tshirt_init_pwm(struct tshirt_ctx* ctx){
    char path[(sizeof(PWM_CHIP_ROOT_PATH) - 1) + PWM_CHIP_MAX_DIG + (sizeof("/pwm") - 1) + PWM_PIN_MAX_DIG + (sizeof("/duty_cycle") - 1) + 1];
    char buf[21];
    int len;

    memcpy(path, PWM_CHIP_ROOT_PATH, strlen(PWM_CHIP_ROOT_PATH));
    if (sprintf(path + strlen(PWM_CHIP_ROOT_PATH), "/export") < 0) return -1;
    int export_fd = open(path, O_WRONLY | O_TRUNC);
    if (export_fd < 0) return -1;
    if ((len = snprintf(buf, sizeof(buf), "%d", ctx->state.settings.pitch_pwm_pin), len < 0)) return -1;
    if (write(export_fd, buf, len) < 0) return -1;
    usleep(100000);
    close(export_fd);

    if ((len = sprintf(path + strlen(PWM_CHIP_ROOT_PATH), "/pwm%i", ctx->state.settings.pitch_pwm_pin), len < 0)) return -1;
    if (sprintf(path + strlen(PWM_CHIP_ROOT_PATH) + len, "/period")) return -1;
    ctx->pitch_pwm_period_fd = open(path, O_WRONLY | O_NONBLOCK);
    if (sprintf(path + strlen(PWM_CHIP_ROOT_PATH) + len, "/duty_cycle")) return -1;
    ctx->pitch_pwm_duty_fd = open(path, O_WRONLY | O_NONBLOCK);
    if (sprintf(path + strlen(PWM_CHIP_ROOT_PATH) + len, "/polarity")) return -1;
    ctx->pitch_pwm_polarity_fd = open(path, O_WRONLY | O_NONBLOCK);
    if (sprintf(path + strlen(PWM_CHIP_ROOT_PATH) + len, "/enable")) return -1;
    ctx->pitch_pwm_enable_fd = open(path, O_WRONLY | O_NONBLOCK);

    if ((len = snprintf(buf, sizeof(buf), "%lu", 1900000UL), len < 0)) return -1;
    if (write(ctx->pitch_pwm_period_fd, buf, len) < 0) return -1;
    if ((len = snprintf(buf, sizeof(buf), "%lu", 1100000UL), len < 0)) return -1;
    if (write(ctx->pitch_pwm_duty_fd, buf, len) < 0) return -1;
    if ((len = snprintf(buf, sizeof(buf), "normal"), len < 0)) return -1;
    if (write(ctx->pitch_pwm_polarity_fd, buf, len) < 0) return -1;
    if ((len = snprintf(buf, sizeof(buf), "%d", 0), len < 0)) return -1;
    if (write(ctx->pitch_pwm_enable_fd, buf, len) < 0) return -1;

    return 0;
}

int tshirt_init_gpio(struct tshirt_ctx* ctx){
    return 0;
}

int tshirt_ctx_new(struct tshirt_ctx* ctx, const char* settings_file, const char* log_file){
    ctx->log_fd = open(log_file, O_WRONLY);
    if (ctx->log_fd < 0) return -1;

    ctx->settings_fd = open(settings_file, O_RDONLY | O_NONBLOCK);
    if (ctx->settings_fd < 0) return -1;
    if (tshirt_init_settings(ctx)) return -1;

    if (tshirt_init_can(ctx) < 0) return -1;
    if (tshirt_init_pwm(ctx) < 0) return -1;
    if (tshirt_init_gpio(ctx) < 0) return -1;

    return 0;
}
void tshirt_ctx_free(struct tshirt_ctx* ctx){
    close(ctx->log_fd);

    close(ctx->settings_fd);

    close(ctx->tracks_can_socket);

    close(ctx->pitch_pwm_period_fd);
    close(ctx->pitch_pwm_duty_fd);
    close(ctx->pitch_pwm_polarity_fd);
    close(ctx->pitch_pwm_enable_fd);
}

int tshirt_update_tracks(struct tshirt_ctx* ctx, float delta_time){
    struct tshirt_tracks_state* tracks = &ctx->state.tracks;
    struct tshirt_settings* settings = &ctx->state.settings;

    if (tracks->locked){
        tracks->trackl_tgt = 0.0f;
        tracks->trackr_tgt = 0.0f;
    }
    tracks->trackl_act += (-tracks->trackl_tgt - tracks->trackl_act)*settings->track_accel*delta_time;
    tracks->trackr_act += (-tracks->trackr_tgt - tracks->trackr_act)*settings->track_accel*delta_time;
    struct can_frame frame = vesc_encode_packet(settings->trackl1_canid, VESC_SET_DUTY, tracks->trackl_act);
    if (write(ctx->tracks_can_socket, &frame, sizeof(struct can_frame)) < 0) return -1;

    return 0;
}
int tshirt_update_pitch(struct tshirt_ctx* ctx, float delta_time){
    struct tshirt_cannon_state* cannon = &ctx->state.cannon;
    struct tshirt_settings* settings = &ctx->state.settings;
    char buf[21];
    int len;

    if (cannon->locked) cannon->pitch = settings->pitch_flat;
    else cannon->pitch = fmaxf(settings->pitch_min, fminf(cannon->pitch + settings->pitch_accel * delta_time, settings->pitch_max));
    uint64_t duty = 1100000.0f + 800000.0f*ctx->state.cannon.pitch;
    if ((len = snprintf(buf, sizeof(buf), "%lu", duty), len < 0)) return -1;
    if (write(ctx->pitch_pwm_duty_fd, buf, len) < 0) return -1;

    return 0;
}
int tshirt_update_cannon(struct tshirt_ctx* ctx, float delta_time);

//int tshirt_update(struct tshirt_ctx* ctx, struct input_ctx* input);
