/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

namespace aidl::android::hardware::biometrics::face::arcfi {

// One-shot prove-out of the ArcSoft FaceID SDK that rtwo ships for Motorola's
// app level face unlock (libarcsoft_faceid.so + libmpbase.so).
//
// It loads the libraries the way the vendor JNI bridge does, then runs
// ARC_FI_Init / ARC_FI_GetVersion / ARC_FI_DetectFace on a synthetic NV21
// frame, logging every status. Nothing is registered with the framework and no
// template is stored, so a device without the libraries or with an SDK that
// refuses the frame only produces log lines.
//
// There is no live capture. camera2ndk resolves cameraserver's AIDL
// ICameraService, which a vendor binary cannot reach: AServiceManager_* in a
// vendor process speaks to vndservicemanager, while cameraserver registers the
// instance in the framework servicemanager, and cameraserver's own policy has
// no binder_call() into any vendor domain, so the ICameraDeviceCallback
// transactions could not come back into this domain either. The vendor legal
// route is android.hardware.camera.provider.ICameraProvider/ICameraDevice,
// which needs a provider level buffer and capture result client; until that
// exists the probe only proves that the SDK loads and answers.
//
// The probe is not run at boot. It is its own oneshot service, so it can be
// repeated as often as wanted:
//   adb root && adb shell setprop ctl.start vendor.face-arcprobe-motorola
//
// The verdict is the logged DetectFace line, not the return value: 0 and the
// 0x70xx MERR range both prove the ABI, and a missing symbol is the only
// surface failure. ARC_FI_Uninit is never called: it reads the context's first
// word as an object pointer (`ldr x21, [x0]`, then `ldr x1, [x21, #0xb8]` at
// +0x20), while the context ARC_FI_Init allocates keeps the init-state byte
// DetectFace tests with `ldrb` there, so the rtwo run that called it after
// Reset died with SIGSEGV. ARC_FI_Reset is the teardown this build supports,
// and the process exit releases the context.
//
// Returns true when the SDK loaded and DetectFace was reached; a non-zero
// status is an ARC_FI_MERR_* verdict, which still proves the ABI.
bool probe();

}  // namespace aidl::android::hardware::biometrics::face::arcfi
