/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <cstdint>
#include <memory>
#include <optional>

#include "DeviceInfo.h"
#include "KeymasterProvision.h"

class KMHal {
  public:
    static std::optional<KMHal> open();

    int32_t provisionDeviceIds(const DeviceInfo& info);
    int32_t finishProvisioning();

  private:
    KMHal() = default;

    std::unique_ptr<keymasterdevice::KeymasterKeyProvision> km_;
};
