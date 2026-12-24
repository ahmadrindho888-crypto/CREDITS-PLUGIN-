LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := CreditText
LOCAL_SRC_FILES := main.cpp $(subst $(LOCAL_PATH)/,,$(wildcard $(LOCAL_PATH)/mod/*.cpp))
LOCAL_C_INCLUDES := $(LOCAL_PATH)
LOCAL_CFLAGS := -O2 -DNDEBUG -DAML32
LOCAL_CPPFLAGS := -std=c++17
LOCAL_LDLIBS := -llog
include $(BUILD_SHARED_LIBRARY)
