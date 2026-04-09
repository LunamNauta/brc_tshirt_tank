#ifndef TSHIRT_HEADER
#define TSHIRT_HEADER

#include <stdbool.h>
#include <stdint.h>

#include <linux/gpio.h>
#include <linux/can.h>

enum tshirt_cannon_status{
    TSHIRT_FIRING,
    TSHIRT_REFILLING,
    TSHIRT_READY
};

struct tshirt_settings{
    uint8_t trackl1_canid;
    uint8_t trackl2_canid;
    uint8_t trackr1_canid;
    uint8_t trackr2_canid;
    float track_max;
    float track_deadzone;
    float track_accel;
    const char* track_can_bus;

    float pitch_flat;
    float pitch_max;
    float pitch_min;
    float pitch_accel;
    uint8_t pitch_pwm_chip;
    uint8_t pitch_pwm_pin;

    uint8_t cannon_primary_pin;
    uint8_t cannon_secondary_pin;

    uint16_t fire_open_time;
    uint16_t fire_refill_time;
    uint16_t konami_reset_time;
    uint16_t update_time;

    uint16_t control_map[8];
    uint16_t konami_drive_lock[8*3];
    uint16_t konami_cannon_lock[8*3];
};

struct tshirt_tracks_state{
    float trackl_act;
    float trackr_act;
    float trackl_tgt;
    float trackr_tgt;
    bool locked;
};

struct tshirt_cannon_state{
    float pitch;
    float pitch_vel;
    enum tshirt_cannon_status status;
    bool locked;
};

struct tshirt_state{
    struct tshirt_settings settings;
    struct tshirt_tracks_state tracks;
    struct tshirt_cannon_state cannon;
};

struct tshirt_ctx{
    struct tshirt_state state;

    int tracks_can_socket;

    int pitch_pwm_period_fd;
    int pitch_pwm_duty_fd;
    int pitch_pwm_polarity_fd;
    int pitch_pwm_enable_fd;

    struct gpio_v2_line_request cannon_gpio_req;
    struct gpio_v2_line_config cannon_gpio_cfg;

    int settings_fd;
    int log_fd;
};

int tshirt_ctx_new(struct tshirt_ctx* ctx, const char* settings_file, const char* log_file);
void tshirt_ctx_free(struct tshirt_ctx* ctx);

int tshirt_update_tracks(struct tshirt_ctx* ctx, float delta_time);
int tshirt_update_pitch(struct tshirt_ctx* ctx, float delta_time);
int tshirt_update_cannon(struct tshirt_ctx* ctx, float delta_time);

int tshirt_update(struct tshirt_ctx* ctx, struct input_ctx* input);

#endif
