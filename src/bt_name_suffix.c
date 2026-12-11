/*
 * Advertise "<keyboard name>-<profile number>" so each BT profile shows up
 * under its own name on the host (Eyelash Corne-1, Eyelash Corne-2, ...).
 * The name is updated whenever the active BT profile changes.
 */
#include <stdio.h>
#include <string.h>
#include <zephyr/kernel.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/logging/log.h>
#include <zmk/ble.h>
#include <zmk/event_manager.h>
#include <zmk/events/ble_active_profile_changed.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

static char name[CONFIG_BT_DEVICE_NAME_MAX + 1];

static void apply_name(int index) {
    char new_name[32];
    snprintf(new_name, sizeof(new_name), "%s-%d", CONFIG_ZMK_KEYBOARD_NAME, index + 1);
    if (strlen(new_name) > CONFIG_BT_DEVICE_NAME_MAX) {
        return; // would not fit in the advertising data; keep the plain name
    }
    if (strcmp(new_name, bt_get_name()) != 0) {
        strcpy(name, new_name);
        LOG_INF("BT device name -> %s", name);
        zmk_ble_set_device_name(name);
    }
}

static int bt_name_suffix_listener(const zmk_event_t *eh) {
    const struct zmk_ble_active_profile_changed *ev = as_zmk_ble_active_profile_changed(eh);
    if (ev != NULL) {
        apply_name(ev->index);
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(bt_name_suffix, bt_name_suffix_listener);
ZMK_SUBSCRIPTION(bt_name_suffix, zmk_ble_active_profile_changed);

// Also apply once shortly after boot (after the saved active profile has been loaded)
static void boot_work_cb(struct k_work *work) { apply_name(zmk_ble_active_profile_index()); }
static K_WORK_DELAYABLE_DEFINE(boot_work, boot_work_cb);

static int bt_name_suffix_init(void) {
    k_work_schedule(&boot_work, K_SECONDS(2));
    return 0;
}
SYS_INIT(bt_name_suffix_init, APPLICATION, 99);
