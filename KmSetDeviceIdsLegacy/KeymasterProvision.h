/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <cstdint>
#include <string>

// Minimal declarations of the Qualcomm keymaster provisioning ABI. The vendor
// headers are not available in tree, so the class layout and the method
// signatures are reconstructed from the exported symbols and object layout of
// libkeymasterprovision.so and libkeymasterdeviceutils.so.

typedef enum {
    KM_SECURITY_LEVEL_SOFTWARE = 0,
    KM_SECURITY_LEVEL_TRUSTED_ENVIRONMENT = 1,
    KM_SECURITY_LEVEL_STRONGBOX = 2,
} keymaster_security_level_t;

namespace keymasterutils {

class KeymasterUtils {
  public:
    explicit KeymasterUtils(keymaster_security_level_t level);
    virtual ~KeymasterUtils();

  private:
    void* reserved_;
};

}  // namespace keymasterutils

namespace keymasterdevice {

class KeymasterKeyProvision {
  public:
    KeymasterKeyProvision()
        : utils_(new keymasterutils::KeymasterUtils(
                  static_cast<keymaster_security_level_t>(
                          KM_SECURITY_LEVEL_TRUSTED_ENVIRONMENT))),
          level_(KM_SECURITY_LEVEL_TRUSTED_ENVIRONMENT) {}
    virtual ~KeymasterKeyProvision() { delete utils_; }

    int32_t KeyMasterProvisionInit();
    int32_t KeyMasterProvisionDeviceId(std::string brand, std::string device,
                                       std::string product, std::string serial,
                                       std::string manufacturer, std::string model,
                                       std::string imei, std::string meid);
    int32_t SetProvisioniningSuccess();

  private:
    keymasterutils::KeymasterUtils* utils_;
    int32_t level_;
};

}  // namespace keymasterdevice
