#pragma once
#include "who_frame_cap.hpp"

#if defined(CONFIG_LIQUID_DETECT_160_160)
#define MODEL_TIME 3
#define MODEL_INPUT_W 160
#define MODEL_INPUT_H 160
#elif defined(CONFIG_LIQUID_DETECT_224_224)
#define MODEL_TIME 3
#define MODEL_INPUT_W 224
#define MODEL_INPUT_H 224
#elif defined(CONFIG_LIQUID_DETECT_320_320)
#define MODEL_TIME 4
#define MODEL_INPUT_W 320
#define MODEL_INPUT_H 320
#endif

#if CONFIG_IDF_TARGET_ESP32S3
who::frame_cap::WhoFrameCap *get_lcd_dvp_frame_cap_pipeline();
who::frame_cap::WhoFrameCap *get_term_dvp_frame_cap_pipeline();
#elif CONFIG_IDF_TARGET_ESP32P4
who::frame_cap::WhoFrameCap *get_lcd_mipi_csi_frame_cap_pipeline();
who::frame_cap::WhoFrameCap *get_lcd_mipi_csi_ppa_frame_cap_pipeline(
    who::frame_cap::WhoFrameCapNode **lcd_disp_frame_cap_node);
who::frame_cap::WhoFrameCap *get_lcd_uvc_frame_cap_pipeline();
who::frame_cap::WhoFrameCap *get_term_mipi_csi_frame_cap_pipeline();
who::frame_cap::WhoFrameCap *get_term_mipi_csi_ppa_frame_cap_pipeline();
who::frame_cap::WhoFrameCap *get_term_uvc_frame_cap_pipeline();
#endif
