/* SPDX-License-Identifier: MIT */

#define DT_DRV_COMPAT zmk_behavior_bt_profile_mod

#include <zephyr/device.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>

#include <drivers/behavior.h>
#include <zmk/behavior.h>
#include <zmk/ble.h>

LOG_MODULE_REGISTER(behavior_bt_profile_mod, CONFIG_ZMK_LOG_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

#define BT_PROFILE_MOD_MAX_HELD CONFIG_ZMK_BEHAVIOR_HOLD_TAP_MAX_HELD

struct bt_profile_mod_config {
    uint32_t default_modifier;
    uint32_t profile_modifier;
    size_t profile_indices_len;
    int profile_indices[];
};

struct bt_profile_mod_slot {
    uint32_t position;
#if IS_ENABLED(CONFIG_ZMK_SPLIT)
    uint8_t source;
#endif
    bool active;
    struct zmk_behavior_binding binding;
};

struct bt_profile_mod_data {
    struct bt_profile_mod_slot slots[BT_PROFILE_MOD_MAX_HELD];
};

#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
static const struct behavior_parameter_value_metadata tap_key_values[] = {
    {
        .display_name = "Tap Key",
        .type = BEHAVIOR_PARAMETER_VALUE_TYPE_HID_USAGE,
    },
};

static const struct behavior_parameter_metadata_set parameter_metadata_set[] = {{
    .param1_values = tap_key_values,
    .param1_values_len = ARRAY_SIZE(tap_key_values),
}};

static const struct behavior_parameter_metadata parameter_metadata = {
    .sets_len = ARRAY_SIZE(parameter_metadata_set),
    .sets = parameter_metadata_set,
};
#endif

static bool slot_matches(const struct bt_profile_mod_slot *slot,
                         const struct zmk_behavior_binding_event *event) {
    if (!slot->active || slot->position != event->position) {
        return false;
    }
#if IS_ENABLED(CONFIG_ZMK_SPLIT)
    return slot->source == event->source;
#else
    return true;
#endif
}

static int on_bt_profile_mod_binding_pressed(struct zmk_behavior_binding *binding,
                                             struct zmk_behavior_binding_event event) {
    const struct device *dev = zmk_behavior_get_binding(binding->behavior_dev);
    const struct bt_profile_mod_config *config = dev->config;
    struct bt_profile_mod_data *data = dev->data;

    for (size_t i = 0; i < ARRAY_SIZE(data->slots); i++) {
        if (slot_matches(&data->slots[i], &event)) {
            LOG_ERR("BT profile modifier already pressed at position %u", event.position);
            return -EBUSY;
        }
    }

    struct bt_profile_mod_slot *slot = NULL;
    for (size_t i = 0; i < ARRAY_SIZE(data->slots); i++) {
        if (!data->slots[i].active) {
            slot = &data->slots[i];
            break;
        }
    }
    if (slot == NULL) {
        LOG_ERR("No free BT profile modifier slots");
        return -ENOMEM;
    }

    int active_profile = -1;
#if IS_ENABLED(CONFIG_ZMK_BLE) &&                                                   \
    (!IS_ENABLED(CONFIG_ZMK_SPLIT) || IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL))
    active_profile = zmk_ble_active_profile_index();
#endif
    bool profile_matches = false;
    for (size_t i = 0; i < config->profile_indices_len; i++) {
        if (active_profile == config->profile_indices[i]) {
            profile_matches = true;
            break;
        }
    }

    slot->binding = (struct zmk_behavior_binding){
        .behavior_dev = DEVICE_DT_NAME(DT_NODELABEL(mt)),
        .param1 = profile_matches ? config->profile_modifier : config->default_modifier,
        .param2 = binding->param1,
    };
    slot->position = event.position;
#if IS_ENABLED(CONFIG_ZMK_SPLIT)
    slot->source = event.source;
#endif

    int err = zmk_behavior_invoke_binding(&slot->binding, event, true);
    if (err < 0) {
        LOG_ERR("Failed to invoke BT profile modifier binding: %d", err);
        return err;
    }

    slot->active = true;
    return err;
}

static int on_bt_profile_mod_binding_released(struct zmk_behavior_binding *binding,
                                              struct zmk_behavior_binding_event event) {
    const struct device *dev = zmk_behavior_get_binding(binding->behavior_dev);
    struct bt_profile_mod_data *data = dev->data;

    for (size_t i = 0; i < ARRAY_SIZE(data->slots); i++) {
        struct bt_profile_mod_slot *slot = &data->slots[i];
        if (!slot_matches(slot, &event)) {
            continue;
        }

        int err = zmk_behavior_invoke_binding(&slot->binding, event, false);
        if (err < 0) {
            LOG_ERR("Failed to release BT profile modifier binding: %d", err);
            return err;
        }
        slot->active = false;
        return err;
    }

    LOG_ERR("BT profile modifier release without matching press at position %u", event.position);
    return -EINVAL;
}

static const struct behavior_driver_api bt_profile_mod_driver_api = {
    .binding_pressed = on_bt_profile_mod_binding_pressed,
    .binding_released = on_bt_profile_mod_binding_released,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .parameter_metadata = &parameter_metadata,
#endif
};

#define BT_PROFILE_MOD_INST(n)                                                                     \
    static const struct bt_profile_mod_config bt_profile_mod_config_##n = {                        \
        .default_modifier = DT_INST_PROP(n, default_modifier),                                     \
        .profile_modifier = DT_INST_PROP(n, profile_modifier),                                     \
        .profile_indices_len = DT_INST_PROP_LEN(n, profile_indices),                               \
        .profile_indices = DT_INST_PROP(n, profile_indices),                                       \
    };                                                                                             \
    static struct bt_profile_mod_data bt_profile_mod_data_##n = {};                               \
    BEHAVIOR_DT_INST_DEFINE(n, NULL, NULL, &bt_profile_mod_data_##n,                               \
                            &bt_profile_mod_config_##n, POST_KERNEL,                               \
                            CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &bt_profile_mod_driver_api);

DT_INST_FOREACH_STATUS_OKAY(BT_PROFILE_MOD_INST)

#endif
