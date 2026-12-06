LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE := ImprovedRadio
LOCAL_CPP_EXTENSION := .cpp
LOCAL_SRC_FILES := src/main.cpp src/radio_wheel.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/external/aml-psdk
LOCAL_CPPFLAGS += -std=c++17 -O2 -fexceptions -frtti -Wall -Wextra
LOCAL_LDLIBS += -llog
include $(BUILD_SHARED_LIBRARY)
