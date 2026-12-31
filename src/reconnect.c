/*
 * Keeps the keyboard findable whenever it's disconnected from the dongle.
 *
 * ZMK v0.3 starts advertising once after a disconnect. If that fails it never
 * tries again, and the dongle can't find the keyboard until it restarts. See
 * https://github.com/zmkfirmware/zmk/pull/3593
 *
 * This starts advertising again every 10 seconds until the dongle connects. If
 * that isn't enough, the next key press restarts the keyboard, but only once
 * per lost connection, so it can't loop while the dongle is unplugged.
 */

#include <stdbool.h>

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/init.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/reboot.h>

#include <zmk/event_manager.h>
#include <zmk/events/position_state_changed.h>
#include <zmk/split/bluetooth/peripheral.h>
#include <zmk/split/transport/peripheral.h>

#define CHECK_INTERVAL K_SECONDS(10)
#define RESTART_AFTER_RETRIES 3

/* Defined by ZMK, but not in its public headers. */
struct zmk_split_transport_peripheral *zmk_split_transport_peripheral_bt(void);

static bool was_connected;
static int checks_disconnected;

static void reconnect_check(struct k_work *work) {
    k_work_schedule(k_work_delayable_from_work(work), CHECK_INTERVAL);

    if (zmk_split_bt_peripheral_is_connected()) {
        was_connected = true;
        checks_disconnected = 0;
        return;
    }

    const struct zmk_split_transport_peripheral *bt = zmk_split_transport_peripheral_bt();
    if (!bt->api->get_status().enabled) {
        return;
    }

    /* The first check may land just after a disconnect, so give ZMK a turn. */
    if (++checks_disconnected < 2) {
        return;
    }

    /* Stop first, in case Bluetooth wrongly believes it's still advertising. */
    bt_le_adv_stop();
    bt->api->set_enabled(true);
}

static K_WORK_DELAYABLE_DEFINE(reconnect_work, reconnect_check);

static int reconnect_listener(const zmk_event_t *eh) {
    const struct zmk_position_state_changed *ev = as_zmk_position_state_changed(eh);

    /* Restart on release, so the key isn't still held when it starts up. */
    if (ev != NULL && !ev->state && was_connected && !zmk_split_bt_peripheral_is_connected() &&
        checks_disconnected > RESTART_AFTER_RETRIES) {
        sys_reboot(SYS_REBOOT_WARM);
    }

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(reconnect, reconnect_listener);
ZMK_SUBSCRIPTION(reconnect, zmk_position_state_changed);

static int reconnect_init(void) {
    k_work_schedule(&reconnect_work, CHECK_INTERVAL);
    return 0;
}

SYS_INIT(reconnect_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
