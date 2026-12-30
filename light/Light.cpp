/*
 * Copyright (C) 2016 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define LOG_TAG "android.hardware.light@2.0-service.rio"

#include "Light.h"

#include <log/log.h>
#include <utils/Errors.h>

#include <hardware/hardware.h>
#include <hardware/lights.h>

namespace android {
namespace hardware {
namespace light {
namespace V2_0 {
namespace implementation {

static struct light_state_t convertState(const LightState& state) {
    struct light_state_t legacy = {};

    legacy.color = state.color;
    legacy.flashMode = static_cast<int>(state.flashMode);
    legacy.flashOnMS = state.flashOnMs;
    legacy.flashOffMS = state.flashOffMs;
    legacy.brightnessMode = static_cast<int>(state.brightnessMode);

    return legacy;
}

static int openLight(const char* id, struct light_device_t** dev) {
    const struct hw_module_t* module = nullptr;
    int err = hw_get_module(LIGHTS_HARDWARE_MODULE_ID, &module);
    if (err != 0) {
        ALOGE("hw_get_module(%s) failed: %d", LIGHTS_HARDWARE_MODULE_ID, err);
        return err;
    }

    return module->methods->open(module, id,
                                 reinterpret_cast<struct hw_device_t**>(dev));
}

Light::Light()
    : mBacklightDev(nullptr),
      mBatteryDev(nullptr),
      mNotificationDev(nullptr) {
    int err;

    err = openLight(LIGHT_ID_BACKLIGHT, &mBacklightDev);
    if (err != 0) {
        ALOGE("Failed to open backlight light: %d", err);
        mBacklightDev = nullptr;
    }

    err = openLight(LIGHT_ID_BATTERY, &mBatteryDev);
    if (err != 0) {
        ALOGE("Failed to open battery light: %d", err);
        mBatteryDev = nullptr;
    }

    err = openLight(LIGHT_ID_NOTIFICATIONS, &mNotificationDev);
    if (err != 0) {
        ALOGE("Failed to open notification light: %d", err);
        mNotificationDev = nullptr;
    }

    if (!mBacklightDev && !mBatteryDev && !mNotificationDev) {
        ALOGD("No rio legacy light devices available");
    }
}

Return<Status> Light::setLight(Type type, const LightState& state) {
    std::lock_guard<std::mutex> lock(mLock);

    switch (type) {
        case Type::BACKLIGHT:
            if (mBacklightDev) {
                setBacklight(state);
                return Status::SUCCESS;
            }
            break;
        case Type::BATTERY:
            if (mBatteryDev) {
                setBatteryLight(state);
                return Status::SUCCESS;
            }
            break;
        case Type::NOTIFICATIONS:
            if (mNotificationDev) {
                setNotificationLight(state);
                return Status::SUCCESS;
            }
            break;
        default:
            break;
    }

    return Status::LIGHT_NOT_SUPPORTED;
}

Return<void> Light::getSupportedTypes(getSupportedTypes_cb _hidl_cb) {
    std::vector<Type> types;

    if (mBacklightDev) {
        types.push_back(Type::BACKLIGHT);
    }
    if (mBatteryDev) {
        types.push_back(Type::BATTERY);
    }
    if (mNotificationDev) {
        types.push_back(Type::NOTIFICATIONS);
    }

    _hidl_cb(types);
    return Void();
}

void Light::setBacklight(const LightState& state) {
    if (!mBacklightDev) {
        return;
    }

    struct light_state_t legacy = convertState(state);
    int err = mBacklightDev->set_light(mBacklightDev, &legacy);
    if (err != 0) {
        ALOGE("set_light(BACKLIGHT) failed: %d", err);
    }
}

void Light::setBatteryLight(const LightState& state) {
    if (!mBatteryDev) {
        return;
    }

    struct light_state_t legacy = convertState(state);
    int err = mBatteryDev->set_light(mBatteryDev, &legacy);
    if (err != 0) {
        ALOGE("set_light(BATTERY) failed: %d", err);
    }
}

void Light::setNotificationLight(const LightState& state) {
    if (!mNotificationDev) {
        return;
    }

    struct light_state_t legacy = convertState(state);
    int err = mNotificationDev->set_light(mNotificationDev, &legacy);
    if (err != 0) {
        ALOGE("set_light(NOTIFICATIONS) failed: %d", err);
    }
}

}  // namespace implementation
}  // namespace V2_0
}  // namespace light
}  // namespace hardware
}  // namespace android
