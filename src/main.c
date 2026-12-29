#include "servo/servo.h"

int main(void)
{
    if (ble_start() < 0) {
        return -1;
    }

    while (true) {
        printk("sleeping\n");
        k_msleep(5000);
    }
}

static void servo_loop() {
    if (!is_servo_ready()) {
        return;
    }

    printk("Starting servo loop\n");
    start_servo_loop();
}

// Start the loop in a separate thread
K_THREAD_DEFINE(my_tid, 1024, servo_loop, NULL, NULL, NULL, 5, 0, 0);
