#pragma once
#include "dl_detect_base.hpp"
#include "dl_detect_yolo11_postprocessor.hpp"

namespace liquid_detect {
class ESPDet : public dl::detect::DetectImpl {
public:
    static inline constexpr float default_score_thr = 0.3;
    static inline constexpr float default_nms_thr = 0.6;
    ESPDet(const char *model_name, float score_thr, float nms_thr);
};
} // namespace liquid_detect

class LiquidDetect : public dl::detect::DetectWrapper {
public:
    typedef enum {
        LIQUID_DETECT_160_160,
        LIQUID_DETECT_224_224,
        LIQUID_DETECT_320_320,
    } model_type_t;
    LiquidDetect(model_type_t model_type = static_cast<model_type_t>(CONFIG_DEFAULT_LIQUID_DETECT_MODEL),
                 bool lazy_load = false);

private:
    void load_model() override;

    model_type_t m_model_type;
};
