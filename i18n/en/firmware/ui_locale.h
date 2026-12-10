#ifndef ELABEL_UI_LOCALE_H
#define ELABEL_UI_LOCALE_H

#include "lvgl.h"

#define UI_LOCALE_ZH 0

LV_IMG_DECLARE(ui_img_cancel_n_png);
LV_IMG_DECLARE(ui_img_connecation_info_host_png);
LV_IMG_DECLARE(ui_img_connection_info_slave_png);
LV_IMG_DECLARE(ui_img_devide_info_png);
LV_IMG_DECLARE(ui_img_disconnectwifi_png);
LV_IMG_DECLARE(ui_img_notaskcount_png);
LV_IMG_DECLARE(ui_img_otan_png);
LV_IMG_DECLARE(ui_img_otay_png);
LV_IMG_DECLARE(ui_img_power_info_png);
LV_IMG_DECLARE(ui_img_rebootn_png);
LV_IMG_DECLARE(ui_img_rebooty_png);
LV_IMG_DECLARE(ui_img_retry_y_png);
LV_IMG_DECLARE(ui_img_start_y_png);

/* Text */
#define UI_TEXT_AUTO_START "Auto start in    secs"
#define UI_TEXT_CANCEL "CANCEL"
#define UI_TEXT_CHECKING_UPDATE "Checking update"
#define UI_TEXT_CONNECTING_WIFI "Connect to WIFI"
#define UI_TEXT_FINISH_RECORDING "FINISH"
#define UI_TEXT_OTA_FAIL "OTA Fail"
#define UI_TEXT_OTA_SUCCESS "OTA Success"
#define UI_TEXT_OTA_UPDATING "OTA Updating"
#define UI_TEXT_RECORD_AGAIN "AGAIN"
#define UI_TEXT_RECORD_SECONDS_LEFT "secs left"
#define UI_TEXT_RECORD_TASK_AND_TIME "Say task & time"
#define UI_TEXT_RETRY "RETRY"
#define UI_TEXT_SHUTDOWN "See you next time"
#define UI_TEXT_START "START"
#define UI_TEXT_SUCCESS "SUCCESS"
#define UI_TEXT_UPDATE_AVAILABLE "Update available"
#define UI_TEXT_UPDATE_CONNECTION_FAILURE "Fail to Connect"
#define UI_TEXT_UP_TO_DATE "Up to date"
#define UI_TEXT_WAITING "Waiting"
#define UI_TEXT_WIFI_TIMEOUT "Timeout in     secs"

/* Images */
#define UI_IMAGE_ACTIVATE1 ui_img_activate1_png
#define UI_IMAGE_ACTIVATE2 ui_img_activate2_png
#define UI_IMAGE_CANCEL_N ui_img_cancel_n_png
#define UI_IMAGE_HOST_CONNECTION_INFO ui_img_connecation_info_host_png
#define UI_IMAGE_CONNECTION_INFO_SLAVE ui_img_connection_info_slave_png
#define UI_IMAGE_DEVICE_INFO ui_img_devide_info_png
#define UI_IMAGE_DISCONNECT_WIFI ui_img_disconnectwifi_png
#define UI_IMAGE_NO_TASK_COUNT ui_img_notaskcount_png
#define UI_IMAGE_OTA_RELEASED ui_img_otan_png
#define UI_IMAGE_OTA_PRESSED ui_img_otay_png
#define UI_IMAGE_POWER_INFO ui_img_power_info_png
#define UI_IMAGE_REBOOT_RELEASED ui_img_rebootn_png
#define UI_IMAGE_REBOOT_PRESSED ui_img_rebooty_png
#define UI_IMAGE_RETRY_Y ui_img_retry_y_png
#define UI_IMAGE_START_Y ui_img_start_y_png

/* Fonts */
#define UI_FONT_BUTTON_LABEL lv_font_montserrat_16
#define UI_FONT_SHUTDOWN_LABEL lv_font_montserrat_20

/* Layout */
#define UI_CONNECTION_INFO_HOST_X -54
#define UI_CONNECTION_INFO_SLAVE_X -54
#define UI_DEVIDEINFO_X -69
#define UI_HOST_ACTIVE_AUTO_TIME_X 34
#define UI_HOST_ACTIVE_CANCEL_HEIGHT 24
#define UI_HOST_ACTIVE_RETRY_HEIGHT 19
#define UI_IMAGE14_X -30
#define UI_LABEL21_X 14
#define UI_LABEL22_X 15
#define UI_MESSAGE111_X 96
#define UI_MESSAGE11_X 96
#define UI_MESSAGE121_X 90
#define UI_MESSAGE121_Y -11
#define UI_MESSAGE12_X 91
#define UI_MESSAGE131_X 75
#define UI_MESSAGE131_Y 6
#define UI_MESSAGE141_X 60
#define UI_MESSAGE14_X 62
#define UI_MESSAGE151_X 132
#define UI_MESSAGE151_Y 40
#define UI_MESSAGE15_X 119
#define UI_MESSAGE1_X 62
#define UI_MESSAGE2_X 60
#define UI_MESSAGE3_X 82
#define UI_MESSAGE4_X 88
#define UI_MESSAGE5_X 51
#define UI_MESSAGE5_Y 38
#define UI_NO_OPERATE_AUTO_GUIDE_X 42
#define UI_NO_OPERATE_AUTO_GUIDE_Y 25
#define UI_NO_OPERATE_CHOOSE_START_HEIGHT 19
#define UI_POWER_INFO_X -64
#define UI_RECORD_OPERATE_MIDDLE_TEXT_PADDING_X 10
#define UI_RECORD_OPERATE_MIDDLE_TEXT_X -48
#define UI_RECORD_OPERATE_MIDDLE_TEXT_Y 3
#define UI_TASK_OPERATE_AUTO_GUIDE_PADING_X 2
#define UI_TASK_OPERATE_AUTO_GUIDE_PADING_Y 33
#define UI_TASK_OPERATE_AUTO_GUIDE_X 42
#define UI_TASK_OPERATE_AUTO_GUIDE_Y 34
#define UI_TODAY_TASK_COUNT_X -24
#define UI_TODAY_TASK_COUNT_Y 16

#endif
