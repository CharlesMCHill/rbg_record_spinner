#ifndef SERVO_H
#define SERVO_H

#include <zephyr/kernel.h>
#include <zephyr/drivers/pwm.h>

static const struct pwm_dt_spec servo = PWM_DT_SPEC_GET(DT_NODELABEL(servo));

extern volatile bool is_servo_running;

// Determines servo angles
static const uint32_t min_pulse = PWM_USEC(500);
static const uint32_t max_pulse = PWM_USEC(2500);

// Function definitions
bool is_servo_ready();
int start_servo_loop();

#endif