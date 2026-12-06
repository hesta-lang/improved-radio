LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE := ImprovedRadio
LOCAL_CPP_EXTENSION := .cpp
LOCAL_SRC_FILES := src/main.cpp src/radio_wheel.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/external/gtasa-android-plugins-base
LOCAL_CPPFLAGS += -std=c++17 -O2 -fexceptions -frtti -Wall -Wextra -fvisibility=hidden -fvisibility-inlines-hidden
ifeq ($(TARGET_ARCH_ABI),armeabi-v7a)
    LOCAL_CPPFLAGS += -mfloat-abi=softfp
endif
LOCAL_LDLIBS += -llog
LOCAL_LDFLAGS += -Wl,--exclude-libs,ALL
include $(BUILD_SHARED_LIBRARY)
