LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE := android.hardware.light@2.0-service.rio
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_INIT_RC := android.hardware.light@2.0-service.rio.rc

LOCAL_SRC_FILES := \
    service.cpp \
    Light.cpp \
    lights.c

LOCAL_SHARED_LIBRARIES := \
    libcutils \
    libhardware \
    libhidlbase \
    libhidltransport \
    liblog \
    libhwbinder \
    libutils \
    android.hardware.light@2.0

LOCAL_PROPRIETARY_MODULE := true


LOCAL_ADDITIONAL_DEPENDENCIES := $(TARGET_OUT_INTERMEDIATES)/KERNEL_OBJ/usr
LOCAL_C_INCLUDES += \
    $(TARGET_OUT_INTERMEDIATES)/KERNEL_OBJ/usr/include \
    device/huawei/rio/light

include $(BUILD_EXECUTABLE)