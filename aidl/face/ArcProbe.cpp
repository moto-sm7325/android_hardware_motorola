/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

// Entry point of the standalone ArcSoft probe, so a device that ships the SDK
// but has no face engine (rtwo) can run it without the AIDL HAL. The verdict is
// the DetectFace line the probe logs, not the exit status; it tears down with
// ARC_FI_Reset and never calls the crashing ARC_FI_Uninit.
#include "ArcFiProbe.h"

int main() {
    aidl::android::hardware::biometrics::face::arcfi::probe();
    return 0;
}
