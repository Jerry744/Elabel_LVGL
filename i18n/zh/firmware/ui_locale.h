#ifndef ELABEL_UI_LOCALE_H
#define ELABEL_UI_LOCALE_H

#include "lvgl.h"

#define UI_LOCALE_ZH 1

LV_IMG_DECLARE(ui_img_activate1_ch_png);
LV_IMG_DECLARE(ui_img_activate2_ch_png);
LV_IMG_DECLARE(ui_img_cancel_n_ch_png);
LV_IMG_DECLARE(ui_img_connecation_info_host_ch_png);
LV_IMG_DECLARE(ui_img_connection_info_slave_ch_png);
LV_IMG_DECLARE(ui_img_devide_info_ch_png);
LV_IMG_DECLARE(ui_img_disconnectwifi_ch_png);
LV_IMG_DECLARE(ui_img_notaskcount_ch_png);
LV_IMG_DECLARE(ui_img_otan_ch_png);
LV_IMG_DECLARE(ui_img_otay_ch_png);
LV_IMG_DECLARE(ui_img_power_info_ch_png);
LV_IMG_DECLARE(ui_img_rebootn_ch_png);
LV_IMG_DECLARE(ui_img_rebooty_ch_png);
LV_IMG_DECLARE(ui_img_retry_y_ch_png);
LV_IMG_DECLARE(ui_img_start_y_ch_png);

/* Text */
#define UI_TEXT_AUTO_START "    秒后自动开始"
#define UI_TEXT_CANCEL "取消"
#define UI_TEXT_CHECKING_UPDATE "检测更新中"
#define UI_TEXT_CONNECTING_WIFI "连接Wi-Fi中"
#define UI_TEXT_FINISH_RECORDING "结束录制"
#define UI_TEXT_OTA_FAIL "OTA更新失败"
#define UI_TEXT_OTA_SUCCESS "OTA更新成功"
#define UI_TEXT_OTA_UPDATING "OTA更新中"
#define UI_TEXT_RECORD_AGAIN "重录"
#define UI_TEXT_RECORD_SECONDS_LEFT "剩余      秒"
#define UI_TEXT_RECORD_TASK_AND_TIME "录制任务和时间"
#define UI_TEXT_RETRY "重试"
#define UI_TEXT_SHUTDOWN "下次再见"
#define UI_TEXT_START "开始"
#define UI_TEXT_SUCCESS "成功"
#define UI_TEXT_UPDATE_AVAILABLE "发现新版本"
#define UI_TEXT_UPDATE_CONNECTION_FAILURE "连接失败"
#define UI_TEXT_UP_TO_DATE "已是最新"
#define UI_TEXT_WAITING "请等待"
#define UI_TEXT_WIFI_TIMEOUT "将在      秒后超时"

/* Images */
#define UI_IMAGE_ACTIVATE1 ui_img_activate1_ch_png
#define UI_IMAGE_ACTIVATE2 ui_img_activate2_ch_png
#define UI_IMAGE_CANCEL_N ui_img_cancel_n_ch_png
#define UI_IMAGE_HOST_CONNECTION_INFO ui_img_connecation_info_host_ch_png
#define UI_IMAGE_CONNECTION_INFO_SLAVE ui_img_connection_info_slave_ch_png
#define UI_IMAGE_DEVICE_INFO ui_img_devide_info_ch_png
#define UI_IMAGE_DISCONNECT_WIFI ui_img_disconnectwifi_ch_png
#define UI_IMAGE_NO_TASK_COUNT ui_img_notaskcount_ch_png
#define UI_IMAGE_OTA_RELEASED ui_img_otan_ch_png
#define UI_IMAGE_OTA_PRESSED ui_img_otay_ch_png
#define UI_IMAGE_POWER_INFO ui_img_power_info_ch_png
#define UI_IMAGE_REBOOT_RELEASED ui_img_rebootn_ch_png
#define UI_IMAGE_REBOOT_PRESSED ui_img_rebooty_ch_png
#define UI_IMAGE_RETRY_Y ui_img_retry_y_ch_png
#define UI_IMAGE_START_Y ui_img_start_y_ch_png

/* Fonts */
#define UI_FONT_BUTTON_LABEL ui_font_Chinese24
#define UI_FONT_SHUTDOWN_LABEL ui_font_Chinese24

/* Layout */
#define UI_CONNECTION_INFO_HOST_X -78
#define UI_CONNECTION_INFO_SLAVE_X -77
#define UI_DEVIDEINFO_X -82
#define UI_HOST_ACTIVE_AUTO_TIME_X -20
#define UI_HOST_ACTIVE_CANCEL_HEIGHT 25
#define UI_HOST_ACTIVE_RETRY_HEIGHT 25
#define UI_IMAGE14_X -44
#define UI_LABEL21_X 20
#define UI_LABEL22_X 20
#define UI_MESSAGE111_X 70
#define UI_MESSAGE11_X 66
#define UI_MESSAGE121_X 54
#define UI_MESSAGE121_Y -10
#define UI_MESSAGE12_X 48
#define UI_MESSAGE131_X 78
#define UI_MESSAGE131_Y 7
#define UI_MESSAGE141_X 54
#define UI_MESSAGE14_X 52
#define UI_MESSAGE151_X 90
#define UI_MESSAGE151_Y 41
#define UI_MESSAGE15_X 89
#define UI_MESSAGE1_X 50
#define UI_MESSAGE2_X 46
#define UI_MESSAGE3_X 46
#define UI_MESSAGE4_X 50
#define UI_MESSAGE5_X 52
#define UI_MESSAGE5_Y 39
#define UI_NO_OPERATE_AUTO_GUIDE_X -67
#define UI_NO_OPERATE_AUTO_GUIDE_Y 24
#define UI_NO_OPERATE_CHOOSE_START_HEIGHT 25
#define UI_POWER_INFO_X -78
#define UI_RECORD_OPERATE_MIDDLE_TEXT_PADDING_X 0
#define UI_RECORD_OPERATE_MIDDLE_TEXT_X 10
#define UI_RECORD_OPERATE_MIDDLE_TEXT_Y 2
#define UI_TASK_OPERATE_AUTO_GUIDE_PADING_X 5
#define UI_TASK_OPERATE_AUTO_GUIDE_PADING_Y 38
#define UI_TASK_OPERATE_AUTO_GUIDE_X -72
#define UI_TASK_OPERATE_AUTO_GUIDE_Y 37
#define UI_TODAY_TASK_COUNT_X 51
#define UI_TODAY_TASK_COUNT_Y 14

#endif
