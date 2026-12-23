/*
 * Copyright (c) 2024 The ZMK Contributors
 *
 * SPDX-License-Identifier: MIT
 */

#include "custom_status_screen.h"
#include "widgets/battery_status.h"
// #include "widgets/peripheral_status.h"
#include "widgets/modifiers.h"
#include "widgets/bongo_drum.h"
#include "widgets/layer_status.h"
#include "widgets/output_status.h"
#include <zmk/display/widgets/battery_status.h>

// #include "widgets/peripheral_status.h"

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/logging/log.h>
LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

static const struct device *oled_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));

static int oled_diag_init(const struct device *unused) {
    ARG_UNUSED(unused);
    const struct device *i2c_dev = DEVICE_DT_GET(DT_NODELABEL(i2c0));
    LOG_INF("OLED_DIAG: display=%s ready=%d", oled_dev->name, device_is_ready(oled_dev));
    LOG_INF("OLED_DIAG: i2c0=%s ready=%d", i2c_dev->name, device_is_ready(i2c_dev));
    uint8_t dummy = 0;
    int ret = i2c_reg_read_byte(i2c_dev, 0x3c, 0x00, &dummy);
    LOG_INF("OLED_DIAG: i2c probe addr=0x3c ret=%d", ret);
    return 0;
}
SYS_INIT(oled_diag_init, APPLICATION, 50);

static struct zmk_widget_output_status output_status_widget;
static struct zmk_widget_layer_status layer_status_widget;
static struct zmk_widget_battery_status battery_status_widget;
static struct zmk_widget_peripheral_battery_status peripheral_battery_status_widget;
// static struct zmk_widget_peripheral_status peripheral_status_widget;
static struct zmk_widget_modifiers modifiers_widget;
static struct zmk_widget_bongo_drum bongo_drum_widget;

lv_style_t global_style;

lv_obj_t *zmk_display_status_screen() {
    lv_obj_t *screen;

    LOG_INF("OLED diagnostic: device=%s ready=%d", oled_dev->name, device_is_ready(oled_dev));

    screen = lv_obj_create(NULL);
    // 诊断：上下两半分别填黑/白，无论反色极性如何，只要 OLED 正常必有一半全亮
    lv_obj_t *diag_top = lv_obj_create(screen);
    lv_obj_set_size(diag_top, 128, 16);
    lv_obj_align(diag_top, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_set_style_bg_color(diag_top, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(diag_top, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(diag_top, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(diag_top, 0, LV_PART_MAIN);

    lv_obj_t *diag_bottom = lv_obj_create(screen);
    lv_obj_set_size(diag_bottom, 128, 16);
    lv_obj_align(diag_bottom, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    lv_obj_set_style_bg_color(diag_bottom, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(diag_bottom, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(diag_bottom, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(diag_bottom, 0, LV_PART_MAIN);
    // 屏幕旋转90度
    // LV_DISP_ROT_NONE, LV_DISP_ROT_90, LV_DISP_ROT_180, or LV_DISP_ROT_270
    //lv_disp_set_rotation(NULL, LV_DISP_ROT_90);

    lv_style_init(&global_style);
    lv_style_set_text_font(&global_style, &lv_font_unscii_8);
    lv_style_set_text_letter_space(&global_style, 1);
    lv_style_set_text_line_space(&global_style, 1);
    lv_obj_add_style(screen, &global_style, LV_PART_MAIN);
    
 
    // 修饰符
    zmk_widget_modifiers_init(&modifiers_widget, screen);
    lv_obj_align(zmk_widget_modifiers_obj(&modifiers_widget), LV_ALIGN_BOTTOM_LEFT, 0, 0);
    // lv_obj_align(zmk_widget_modifiers_obj(&modifiers_widget), LV_ALIGN_TOP_LEFT, 0, 0);

    // 层
    zmk_widget_layer_status_init(&layer_status_widget, screen);
    lv_obj_align(zmk_widget_layer_status_obj(&layer_status_widget), LV_ALIGN_TOP_LEFT, 33,1);
    // lv_obj_align_to(zmk_widget_layer_status_obj(&layer_status_widget), zmk_widget_bongo_drum_obj(&bongo_drum_widget), LV_ALIGN_BOTTOM_LEFT, 0, 5);

    // 敲鼓动画
    zmk_widget_bongo_drum_init(&bongo_drum_widget, screen);
    lv_obj_align(zmk_widget_bongo_drum_obj(&bongo_drum_widget), LV_ALIGN_TOP_LEFT, 80, 0);

    // 电池电量
    // zmk_widget_battery_status_init(&battery_status_widget, screen);
    // lv_obj_align(zmk_widget_battery_status_obj(&battery_status_widget), LV_ALIGN_TOP_LEFT, 2, 2);

// #if IS_ENABLED(CONFIG_ZMK_WIDGET_BATTERY_STATUS_SHOW_PERIPHERAL)
    zmk_widget_peripheral_battery_status_init(&peripheral_battery_status_widget, screen);
    lv_obj_align(zmk_widget_peripheral_battery_status_obj(&peripheral_battery_status_widget), LV_ALIGN_TOP_LEFT, 0, 0);
    // zmk_widget_peripheral_status_init(&peripheral_status_widget, screen);
    // lv_obj_align(zmk_widget_peripheral_status_obj(&peripheral_status_widget), LV_ALIGN_TOP_LEFT, 0, 0);
// #endif

    // 输入输出状态
    zmk_widget_output_status_init(&output_status_widget, screen);
    lv_obj_align(zmk_widget_output_status_obj(&output_status_widget), LV_ALIGN_TOP_LEFT, 110, 0);

    return screen;
}