/*
 * Copyright (C) 2026 The LineageOS Project
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <dlfcn.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace {

constexpr const char kHalSensor[] = "libcam.halsensor.so";
constexpr const char kMetadataProvider[] = "libcam.metadataprovider.so";
constexpr const char kMetadata[] = "libmtkcam_metadata.so";

// MTK_STATISTICS_INFO_AVAILABLE_FACE_DETECT_MODES, section 18 << 16.
constexpr unsigned int kAvailableFaceDetectModes = 0x120000;
constexpr unsigned char kFaceDetectModeOff = 0;

using ConstructMetadata = int (*)(void*, void*);

void* lookup(const char* library, const char* symbol) {
    void* handle = dlopen(library, RTLD_NOW);
    if (handle == nullptr) {
        return nullptr;
    }
    return dlsym(handle, symbol);
}

ConstructMetadata resolve(const char* library, const char* symbol) {
    return reinterpret_cast<ConstructMetadata>(lookup(library, symbol));
}

void denyFaceDetect(void* metadata) {
    using Ctor = void (*)(void*, unsigned int);
    using PushBack = void (*)(void*, const unsigned char*, int);
    using Update = int (*)(void*, unsigned int, const void*);
    using Dtor = void (*)(void*);

    static auto ctor = reinterpret_cast<Ctor>(
            lookup(kMetadata, "_ZN5NSCam9IMetadata6IEntryC1Ej"));
    static auto pushBack = reinterpret_cast<PushBack>(
            lookup(kMetadata, "_ZN5NSCam9IMetadata6IEntry9push_backERKhNS_9Type2TypeIhEE"));
    static auto update = reinterpret_cast<Update>(
            lookup(kMetadata, "_ZN5NSCam9IMetadata6updateEjRKNS0_6IEntryE"));
    static auto dtor = reinterpret_cast<Dtor>(
            lookup(kMetadata, "_ZN5NSCam9IMetadata6IEntryD1Ev"));

    if (ctor == nullptr || pushBack == nullptr || update == nullptr || dtor == nullptr) {
        return;
    }

    // Oversized on purpose, IEntry is a handful of words...
    alignas(8) unsigned char entry[512] = {};
    ctor(entry, kAvailableFaceDetectModes);
    pushBack(entry, &kFaceDetectModeOff, 0);
    update(metadata, kAvailableFaceDetectModes, entry);
    dtor(entry);
}

}  // namespace

#define ALIAS(alias, library, target)                             \
    extern "C" int alias(void* metadata, void* info) {            \
        static ConstructMetadata fn = resolve(library, #target);  \
        return fn != nullptr ? fn(metadata, info) : 0;            \
    }

#define ALIAS_NO_FACE_DETECT(alias, library, target)              \
    extern "C" int alias(void* metadata, void* info) {            \
        static ConstructMetadata fn = resolve(library, #target);  \
        if (fn == nullptr) {                                      \
            return 0;                                             \
        }                                                         \
        int status = fn(metadata, info);                          \
        denyFaceDetect(metadata);                                 \
        return status;                                            \
    }

ALIAS(constructCustStaticMetadata_DEVICE_CAMERA_SENSOR_DRVNAME_OV02B_MIPI_RAW, kHalSensor,
      constructCustStaticMetadata_DEVICE_CAMERA_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)
ALIAS(constructCustStaticMetadata_DEVICE_FLASHLIGHT_SENSOR_DRVNAME_OV02B_MIPI_RAW, kHalSensor,
      constructCustStaticMetadata_DEVICE_FLASHLIGHT_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)
ALIAS(constructCustStaticMetadata_DEVICE_LENS_SENSOR_DRVNAME_OV02B_MIPI_RAW, kHalSensor,
      constructCustStaticMetadata_DEVICE_LENS_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)
ALIAS(constructCustStaticMetadata_DEVICE_SENSOR_SENSOR_DRVNAME_OV02B_MIPI_RAW, kHalSensor,
      constructCustStaticMetadata_DEVICE_SENSOR_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)
ALIAS(constructCustStaticMetadata_DEVICE_TUNING_3A_SENSOR_DRVNAME_OV02B_MIPI_RAW, kHalSensor,
      constructCustStaticMetadata_DEVICE_TUNING_3A_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)

ALIAS_NO_FACE_DETECT(constructCustStaticMetadata_DEVICE_FEATURE_SENSOR_DRVNAME_OV02B_MIPI_RAW,
                     kMetadataProvider,
                     constructCustStaticMetadata_DEVICE_FEATURE_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)
ALIAS(constructCustStaticMetadata_DEVICE_REQUEST_SENSOR_DRVNAME_OV02B_MIPI_RAW, kMetadataProvider,
      constructCustStaticMetadata_DEVICE_REQUEST_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)
ALIAS(constructCustStaticMetadata_DEVICE_SCALER_SENSOR_DRVNAME_OV02B_MIPI_RAW, kMetadataProvider,
      constructCustStaticMetadata_DEVICE_SCALER_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)
ALIAS(constructCustRequestMetadata_SENSOR_DRVNAME_OV02B_MIPI_RAW, kMetadataProvider,
      constructCustRequestMetadata_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)

ALIAS(constructCustStaticMetadata_DEVICE_CAMERA_SENSOR_DRVNAME_OV9734_MIPI_RAW, kHalSensor,
      constructCustStaticMetadata_DEVICE_CAMERA_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)
ALIAS(constructCustStaticMetadata_DEVICE_FLASHLIGHT_SENSOR_DRVNAME_OV9734_MIPI_RAW, kHalSensor,
      constructCustStaticMetadata_DEVICE_FLASHLIGHT_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)
ALIAS(constructCustStaticMetadata_DEVICE_LENS_SENSOR_DRVNAME_OV9734_MIPI_RAW, kHalSensor,
      constructCustStaticMetadata_DEVICE_LENS_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)
ALIAS(constructCustStaticMetadata_DEVICE_SENSOR_SENSOR_DRVNAME_OV9734_MIPI_RAW, kHalSensor,
      constructCustStaticMetadata_DEVICE_SENSOR_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)
ALIAS(constructCustStaticMetadata_DEVICE_TUNING_3A_SENSOR_DRVNAME_OV9734_MIPI_RAW, kHalSensor,
      constructCustStaticMetadata_DEVICE_TUNING_3A_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)

ALIAS_NO_FACE_DETECT(constructCustStaticMetadata_DEVICE_FEATURE_SENSOR_DRVNAME_OV9734_MIPI_RAW,
                     kMetadataProvider,
                     constructCustStaticMetadata_DEVICE_FEATURE_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)
ALIAS(constructCustStaticMetadata_DEVICE_REQUEST_SENSOR_DRVNAME_OV9734_MIPI_RAW, kMetadataProvider,
      constructCustStaticMetadata_DEVICE_REQUEST_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)
ALIAS(constructCustStaticMetadata_DEVICE_SCALER_SENSOR_DRVNAME_OV9734_MIPI_RAW, kMetadataProvider,
      constructCustStaticMetadata_DEVICE_SCALER_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)
ALIAS(constructCustRequestMetadata_SENSOR_DRVNAME_OV9734_MIPI_RAW, kMetadataProvider,
      constructCustRequestMetadata_SENSOR_DRVNAME_GC2375MIPI_RAW_CHXT_REAR)

ALIAS(constructCustStaticMetadata_DEVICE_CAMERA_SENSOR_DRVNAME_GC0312_RAW, kHalSensor,
      constructCustStaticMetadata_DEVICE_CAMERA_SENSOR_DRVNAME_GC030A_MIPI_RAW)
ALIAS(constructCustStaticMetadata_DEVICE_FLASHLIGHT_SENSOR_DRVNAME_GC0312_RAW, kHalSensor,
      constructCustStaticMetadata_DEVICE_FLASHLIGHT_SENSOR_DRVNAME_GC030A_MIPI_RAW)
ALIAS(constructCustStaticMetadata_DEVICE_LENS_SENSOR_DRVNAME_GC0312_RAW, kHalSensor,
      constructCustStaticMetadata_DEVICE_LENS_SENSOR_DRVNAME_GC030A_MIPI_RAW)
ALIAS(constructCustStaticMetadata_DEVICE_SENSOR_SENSOR_DRVNAME_GC0312_RAW, kHalSensor,
      constructCustStaticMetadata_DEVICE_SENSOR_SENSOR_DRVNAME_GC030A_MIPI_RAW)
ALIAS(constructCustStaticMetadata_DEVICE_TUNING_3A_SENSOR_DRVNAME_GC0312_RAW, kHalSensor,
      constructCustStaticMetadata_DEVICE_TUNING_3A_SENSOR_DRVNAME_GC030A_MIPI_RAW)

ALIAS_NO_FACE_DETECT(constructCustStaticMetadata_DEVICE_FEATURE_SENSOR_DRVNAME_GC0312_RAW,
                     kMetadataProvider,
                     constructCustStaticMetadata_DEVICE_FEATURE_SENSOR_DRVNAME_GC030A_MIPI_RAW)
ALIAS(constructCustStaticMetadata_DEVICE_REQUEST_SENSOR_DRVNAME_GC0312_RAW, kMetadataProvider,
      constructCustStaticMetadata_DEVICE_REQUEST_SENSOR_DRVNAME_GC030A_MIPI_RAW)
ALIAS(constructCustStaticMetadata_DEVICE_SCALER_SENSOR_DRVNAME_GC0312_RAW, kMetadataProvider,
      constructCustStaticMetadata_DEVICE_SCALER_SENSOR_DRVNAME_GC030A_MIPI_RAW)
ALIAS(constructCustRequestMetadata_SENSOR_DRVNAME_GC0312_RAW, kMetadataProvider,
      constructCustRequestMetadata_SENSOR_DRVNAME_GC030A_MIPI_RAW)

namespace {

// The functions in libmtkcam_device3.so that give convertToHidl() a hidl_vec
// on their stack, pass it to the HIDL reply callback and leave the block to
// the hidl_vec's destructor.
constexpr const char* kCallersWithoutCleanup[] = {
        "_ZN5NSCam2v324CameraDevice3SessionImpl31constructDefaultRequestSettingsE"
        "N7android8hardware6camera6device4V3_215RequestTemplateE"
        "NSt3__18functionIFvNS4_6common4V1_06StatusERKNS3_8hidl_vecIhEEEEE",
        "_ZN5NSCam17CameraDevice3Impl24getCameraCharacteristicsE"
        "NSt3__18functionIFvN7android8hardware6camera6common4V1_06StatusERKNS4_8hidl_vecIhEEEEE",
};

// android::hardware::hidl_vec<uint8_t>: an 8-byte pointer, the size and
// mOwnsBuffer.
constexpr size_t kHidlVecOwnsBuffer = 12;

bool returnsToCallerWithoutCleanup(void* returnAddress) {
    // convertToHidl() also runs for every capture result, so each call site is
    // looked up once. A slot holds the return address, whose lowest bit is the
    // Thumb bit and is replaced by the result of the lookup.
    static uintptr_t callSites[8] = {};

    const uintptr_t address = reinterpret_cast<uintptr_t>(returnAddress) & ~uintptr_t{1};
    for (const uintptr_t& slot : callSites) {
        const uintptr_t known = __atomic_load_n(&slot, __ATOMIC_RELAXED);
        if (known == 0) {
            break;
        }
        if ((known & ~uintptr_t{1}) == address) {
            return (known & 1) != 0;
        }
    }

    bool found = false;
    Dl_info info;
    if (dladdr(returnAddress, &info) != 0 && info.dli_sname != nullptr) {
        for (const char* caller : kCallersWithoutCleanup) {
            found = found || strcmp(info.dli_sname, caller) == 0;
        }
    }

    const uintptr_t entry = address | (found ? 1 : 0);
    for (uintptr_t& slot : callSites) {
        uintptr_t empty = 0;
        if (__atomic_compare_exchange_n(&slot, &empty, entry, false, __ATOMIC_RELAXED,
                                        __ATOMIC_RELAXED) ||
            empty == entry) {
            break;
        }
    }
    return found;
}

}  // namespace

// MetadataConverter::convertToHidl() allocates a camera_metadata block and
// attaches it to the caller's hidl_vec without making the hidl_vec its owner.
// That suits AppStreamMgr, which frees the blocks of capture results itself.
// constructDefaultRequestSettings() and getCameraCharacteristics() do not: they
// leave the block to the hidl_vec's destructor, which frees only what the
// hidl_vec owns. The framework asks for a request template every time a client
// opens the camera, so each open leaks about 2.5 kB in camerahalserver. Make
// the hidl_vec the owner for these two callers, whose destructor then frees
// the block once the reply is sent (operator delete[] on a malloc'ed block,
// which is free() in bionic).
extern "C" int _ZN7android17MetadataConverter13convertToHidlERKN5NSCam9IMetadataEPv(
        void* self, const void* metadata, void* hidlVec) {
    using Convert = int (*)(void*, const void*, void*);
    // The HAL libraries are loaded after this shim and outside its scope, so
    // RTLD_NEXT does not find them. Ask the library itself.
    static auto original = reinterpret_cast<Convert>(lookup(
            kMetadata, "_ZN7android17MetadataConverter13convertToHidlERKN5NSCam9IMetadataEPv"));
    if (original == nullptr ||
        original == &_ZN7android17MetadataConverter13convertToHidlERKN5NSCam9IMetadataEPv) {
        return 0;
    }

    void* returnAddress = __builtin_return_address(0);
    const int converted = original(self, metadata, hidlVec);

    if (converted != 0 && hidlVec != nullptr && returnsToCallerWithoutCleanup(returnAddress)) {
        auto* vec = static_cast<uint8_t*>(hidlVec);
        if (*reinterpret_cast<void**>(vec) != nullptr) {
            vec[kHidlVecOwnsBuffer] = 1;
        }
    }
    return converted;
}
