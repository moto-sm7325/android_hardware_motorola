/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include "KMHal.h"

#include <android-base/logging.h>

std::optional<KMHal> KMHal::open() {
    KMHal hal;
    hal.km_ = std::make_unique<keymasterdevice::KeymasterKeyProvision>();
    if (int32_t ret = hal.km_->KeyMasterProvisionInit()) {
        LOG(ERROR) << "KeyMasterProvisionInit failed: " << ret;
        return std::nullopt;
    }
    return hal;
}

int32_t KMHal::provisionDeviceIds(const DeviceInfo& info) {
    return km_->KeyMasterProvisionDeviceId(info.brand, info.device, info.product, info.serial,
                                           info.manufacturer, info.model, info.imei, info.meid);
}

int32_t KMHal::finishProvisioning() {
    return km_->SetProvisioniningSuccess();
}
