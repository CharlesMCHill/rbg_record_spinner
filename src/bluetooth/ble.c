#include <zephyr/kernel.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>
#include <bluetooth/services/nus.h>
#include <stdlib.h>
#include "../servo/servo.h"


// Advertise device
static const struct bt_data ad[] = {
    BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)),
    BT_DATA(BT_DATA_NAME_COMPLETE, CONFIG_BT_DEVICE_NAME,
            sizeof(CONFIG_BT_DEVICE_NAME) - 1),
};

// Scan data
static const struct bt_data sd[] = {
    BT_DATA_BYTES(BT_DATA_UUID128_ALL, BT_UUID_NUS_RX_VAL),
};

static void connected(struct bt_conn *conn, uint8_t err)
{
    printk("BLE %s\n", err ? "connect failed" : "connected");
}

static void disconnected(struct bt_conn *conn, uint8_t reason)
{
    printk("BLE disconnected (reason %u)\n", reason);
}

static void recycled(void)
{
    bt_le_adv_start(BT_LE_ADV_CONN_FAST_1, ad, ARRAY_SIZE(ad), sd, ARRAY_SIZE(sd));
}

// Set all connection lifecycle callbacks
BT_CONN_CB_DEFINE(conn_callbacks) = {
    .connected = connected,
    .disconnected = disconnected,
    .recycled = recycled,
};

// Called on recept of a bluetooth command. Currently handles starting and stopping the servo.
static void nus_received(struct bt_conn *conn, const uint8_t *data, uint16_t len)
{
    char buf[16] = {0};
    memcpy(buf, data, MIN(len, sizeof(buf) - 1));
    printk("%s\n", buf);

    if (strcmp(buf, "start") == 0) {
        printk("Starting servo\n");
        is_servo_running = true;
    } else if (strcmp(buf, "stop") == 0) {
        printk("Stopping servo\n");
        is_servo_running = false;
    }
    /* servo_set_angle(angle); */
}

// Register the callback
static struct bt_nus_cb nus_cb = {
    .received = nus_received,
};


// Bluetooth init method
int ble_start(void)
{
    int err = bt_enable(NULL);
    if (err) {
        printk("bt_enable failed: %d\n", err);
        return err;
    }

    err = bt_nus_init(&nus_cb);
    if (err) {
        return err;
    }

    err = bt_le_adv_start(BT_LE_ADV_CONN_FAST_1, ad, ARRAY_SIZE(ad), sd, ARRAY_SIZE(sd));
    if (err) {
        printk("advertising failed: %d\n", err);
    }
    return err;
}