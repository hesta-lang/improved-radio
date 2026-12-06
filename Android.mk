LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)

LOCAL_MODULE := ImprovedRadio
LOCAL_CPP_EXTENSION := .cpp .cc
LOCAL_SRC_FILES := \
    src/main.cpp \
    src/radio_wheel.cpp \
    src/radio_wheel_ui.cpp \
    external/gtasa-android-plugins-base/mod/logger.cpp \
    external/gtasa-android-plugins-base/mod/thirdparty/imgui/imgui.cpp \
    external/gtasa-android-plugins-base/mod/thirdparty/imgui/imgui_draw.cpp \
    external/gtasa-android-plugins-base/mod/thirdparty/imgui/imgui_tables.cpp \
    external/gtasa-android-plugins-base/mod/thirdparty/imgui/imgui_widgets.cpp \
    external/gtasa-android-plugins-base/plugin-sdk/renderware/imgui/imgui_impl_renderware.cpp \
    external/gtasa-android-plugins-base/plugin-sdk/renderware/imgui/imgui_shared.cpp

LOCAL_CFLAGS += -O2 -DNDEBUG -std=c++17
LOCAL_CPPFLAGS += -Wall -Wextra -Wno-unused-parameter -fexceptions -frtti -fvisibility=hidden -fvisibility-inlines-hidden
ifeq ($(TARGET_ARCH_ABI),armeabi-v7a)
    LOCAL_CFLAGS += -mfloat-abi=softfp
endif
LOCAL_C_INCLUDES += $(LOCAL_PATH)/external/gtasa-android-plugins-base $(LOCAL_PATH)/external/gtasa-android-plugins-base/plugin-sdk $(LOCAL_PATH)/external/gtasa-android-plugins-base/mod/thirdparty
LOCAL_LDLIBS += -llog
LOCAL_LDFLAGS += -Wl,--exclude-libs,ALL
include $(BUILD_SHARED_LIBRARY)
