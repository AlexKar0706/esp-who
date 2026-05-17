#include "liquid_detect.hpp"
#include "esp_log.h"

#if CONFIG_LIQUID_DETECT_MODEL_IN_FLASH_RODATA
extern const uint8_t liquid_detect_espdl[] asm("_binary_liquid_detect_espdl_start");
static const char *path = (const char *)liquid_detect_espdl;
#elif CONFIG_LIQUID_DETECT_MODEL_IN_FLASH_PARTITION
static const char *path = "liquid_det";
#else
#if !defined(CONFIG_BSP_SD_MOUNT_POINT)
#define CONFIG_BSP_SD_MOUNT_POINT "/sdcard"
#endif
#endif
namespace liquid_detect {
ESPDet::ESPDet(const char *model_name, float score_thr, float nms_thr)
{
#if !CONFIG_LIQUID_DETECT_MODEL_IN_SDCARD
    m_model =
        new dl::Model(path, model_name, static_cast<fbs::model_location_type_t>(CONFIG_LIQUID_DETECT_MODEL_LOCATION));
#else
    char sd_path[256];
    snprintf(sd_path,
             sizeof(sd_path),
             "%s/%s/%s",
             CONFIG_BSP_SD_MOUNT_POINT,
             CONFIG_LIQUID_DETECT_MODEL_SDCARD_DIR,
             model_name);
    m_model = new dl::Model(sd_path, static_cast<fbs::model_location_type_t>(CONFIG_LIQUID_DETECT_MODEL_LOCATION));
#endif
    m_model->minimize();
#if CONFIG_IDF_TARGET_ESP32P4
    m_image_preprocessor = new dl::image::ImagePreprocessor(m_model, {0, 0, 0}, {255, 255, 255});
#else
    m_image_preprocessor = new dl::image::ImagePreprocessor(
        m_model, {0, 0, 0}, {255, 255, 255}, dl::image::DL_IMAGE_CAP_RGB565_BIG_ENDIAN);
#endif
    m_image_preprocessor->enable_letterbox({114, 114, 114});
    m_postprocessor = new dl::detect::yolo11PostProcessor(
        m_model, m_image_preprocessor, score_thr, nms_thr, 10, {{8, 8, 4, 4}, {16, 16, 8, 8}, {32, 32, 16, 16}});
}

} // namespace liquid_detect

LiquidDetect::LiquidDetect(model_type_t model_type, bool lazy_load) : m_model_type(model_type)
{
    switch (model_type) {
    case model_type_t::LIQUID_DETECT_160_160:
    case model_type_t::LIQUID_DETECT_224_224:
    case model_type_t::LIQUID_DETECT_320_320:
        m_score_thr[0] = liquid_detect::ESPDet::default_score_thr;
        m_nms_thr[0] = liquid_detect::ESPDet::default_nms_thr;
        break;
    }
    if (lazy_load) {
        m_model = nullptr;
    } else {
        load_model();
    }
}

void LiquidDetect::load_model()
{
    switch (m_model_type) {

    case model_type_t::LIQUID_DETECT_160_160:
#if CONFIG_FLASH_LIQUID_DETECT_160_160 || CONFIG_LIQUID_DETECT_MODEL_IN_SDCARD
        m_model = new liquid_detect::ESPDet("liquid_160_160_yolo11n.espdl", m_score_thr[0], m_nms_thr[0]);
#else
        ESP_LOGE("liquid_detect", "liquid_detect_160_160 is not supported yet.");
#endif
        break;

    case model_type_t::LIQUID_DETECT_224_224:
#if CONFIG_FLASH_LIQUID_DETECT_224_224 || CONFIG_LIQUID_DETECT_MODEL_IN_SDCARD
        m_model = new liquid_detect::ESPDet("liquid_224_224_yolo11n.espdl", m_score_thr[0], m_nms_thr[0]);
#else
        ESP_LOGE("liquid_detect", "liquid_detect_224_224 is not supported yet.");
#endif
        break;

    case model_type_t::LIQUID_DETECT_320_320:
#if CONFIG_FLASH_LIQUID_DETECT_320_320 || CONFIG_LIQUID_DETECT_MODEL_IN_SDCARD
        m_model = new liquid_detect::ESPDet("liquid_320_320_yolo11n.espdl", m_score_thr[0], m_nms_thr[0]);
#else
        ESP_LOGE("liquid_detect", "liquid_320_320 is not selected in menuconfig.");
#endif
        break;
    }
}
