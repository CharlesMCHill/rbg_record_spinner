#include "servo.h"

#define STEP PWM_USEC(100)

// Single field to communicate if the servo is running
volatile bool is_servo_running = false;

// Check if the servo is ready
bool is_servo_ready() {
    return pwm_is_ready_dt(&servo);
}


// Servo loop that monitors state and start or stops servo motion
int start_servo_loop(void) {
    uint32_t pulse = min_pulse;
    int dir = 1;

    is_servo_running = false;

    while (1) {
        if (!is_servo_running) {
            printk("Servo off, sleeping for 1000\n");
            k_msleep(1000);
        } else {
            int ret = pwm_set_pulse_dt(&servo, pulse);

        if (ret < 0) {
            printk("pwm_set_pulse_dt failed: %d\n", ret);
            return ret;
        }

        printk("We are within the loop\n");
        if (dir > 0) {
            pulse += STEP;
            if (pulse >= max_pulse) {
                pulse = max_pulse;
                dir = -1;
            }
        } else {
            pulse -= STEP;
            if (pulse <= min_pulse) {
                pulse = min_pulse;
                dir = 1;
            }
        }

        k_msleep(100);
        }
    }
}