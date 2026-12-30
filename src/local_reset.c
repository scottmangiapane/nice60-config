/*
 * Restarts the keyboard with Fn+Shift+B (or Caps Lock+Shift+B).
 *
 * The dongle handles the keymap, so a reset in the keymap only works while the
 * dongle is connected. This runs on the keyboard itself, and matches physical
 * keys because the keyboard doesn't know the keymap.
 */

#include <stdbool.h>
#include <stdint.h>

#include <zephyr/kernel.h>
#include <zephyr/sys/reboot.h>

#include <zmk/event_manager.h>
#include <zmk/events/position_state_changed.h>

/* Key positions, counted from 0 at Esc, left to right and top to bottom. */
#define POS_CAPS 28
#define POS_LSHIFT 41
#define POS_B 46
#define POS_RSHIFT 52
#define POS_FN 58

static bool caps, lshift, rshift, fn, armed;

static int local_reset_listener(const zmk_event_t *eh) {
    const struct zmk_position_state_changed *ev = as_zmk_position_state_changed(eh);

    if (ev == NULL) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    switch (ev->position) {
    case POS_CAPS:
        caps = ev->state;
        break;
    case POS_LSHIFT:
        lshift = ev->state;
        break;
    case POS_RSHIFT:
        rshift = ev->state;
        break;
    case POS_FN:
        fn = ev->state;
        break;
    case POS_B:
        /* Restart on release, so holding the keys doesn't restart repeatedly. */
        if (ev->state) {
            armed = (fn || caps) && (lshift || rshift);
        } else if (armed) {
            sys_reboot(SYS_REBOOT_WARM);
        }
        break;
    }

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(local_reset, local_reset_listener);
ZMK_SUBSCRIPTION(local_reset, zmk_position_state_changed);
