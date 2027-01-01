/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include <android-base/logging.h>
#include <android-base/properties.h>

#include "KMHal.h"
#include "ModemIds.h"

using ::android::base::GetProperty;
using ::android::base::InitLogging;

int main(int argc, char** argv) {
    InitLogging(argv);

    bool force = argc == 3 && std::string(argv[2]) == "--force";
    if (argc != 2 && !force) {
        LOG(ERROR) << "Usage: " << argv[0] << " <serialno> [--force]";
        return 1;
    }

    ModemIds modem = fetchModemIds();

    DeviceInfo expected = {
            .brand = GetProperty("ro.product.vendor.brand", "ro.product.vendor.brand unavailable"),
            .device =
                    GetProperty("ro.product.vendor.device", "ro.product.vendor.device unavailable"),
            .product = GetProperty("ro.product.vendor.name", "ro.product.vendor.name unavailable"),
            .serial = argv[1],
            .imei = modem.imei,
            .imei2 = modem.imei2,
            .meid = modem.meid,
            .manufacturer = GetProperty("ro.product.vendor.manufacturer",
                                        "ro.product.vendor.manufacturer unavailable"),
            .model = GetProperty("ro.product.vendor.model", "ro.product.vendor.model unavailable"),
    };
    LOG(INFO) << "Device info:\n" << expected.format();

    auto km = KMHal::open();
    if (!km) return 1;

    // The Keymaster 4.1 provisioning API has no way to read the provisioned IDs back, so
    // provisioning is attempted on every run; --force is accepted for CLI compatibility.
    LOG(INFO) << "Provisioning device IDs through the legacy Keymaster provisioning API"
              << (force ? " (--force)." : ".");

    if (int32_t ret = km->provisionDeviceIds(expected)) {
        LOG(ERROR) << "KeyMasterProvisionDeviceId failed: " << ret;
        return 1;
    }
    LOG(INFO) << "Device ID provisioning complete.";

    if (int32_t ret = km->finishProvisioning()) {
        LOG(ERROR) << "SetProvisioniningSuccess failed: " << ret;
        return 1;
    }
    LOG(INFO) << "Device IDs have been provisioned on the device.";
    return 0;
}
