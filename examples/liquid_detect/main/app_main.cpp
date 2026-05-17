#include "frame_cap_pipeline.hpp"
#include "who_detect_app_lcd.hpp"
#include "who_detect_app_term.hpp"
#include "bsp/esp-bsp.h"
#include "liquid_detect.hpp"
#include "results_handling.hpp"
#include "nvs_flash.h"
#include "softap.h"
#include "espnow_driver.h"

using namespace who::frame_cap;
using namespace who::app;

static void dump_mem(const char *where)
{
    ESP_LOGI("MEM", "---- %s ----", where);

    ESP_LOGI("MEM", "PSRAM free      : %u", (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
    ESP_LOGI("MEM", "PSRAM largest   : %u", (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_SPIRAM));
    ESP_LOGI("MEM", "PSRAM min free  : %u", (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_SPIRAM));

    ESP_LOGI("MEM", "DMA free        : %u", (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA));
    ESP_LOGI("MEM", "DMA largest     : %u", (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA));

    ESP_LOGI("MEM", "Internal 8bit free    : %u", (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT));
    ESP_LOGI("MEM", "Internal 8bit largest : %u", (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT));

    ESP_LOGI("MEM", "------------");
}

dl::detect::Detect *get_detect_model()
{
    return new LiquidDetect(static_cast<LiquidDetect::model_type_t>(CONFIG_DEFAULT_LIQUID_DETECT_MODEL), false);
}

void run_detect_lcd()
{
    WhoFrameCapNode *lcd_disp_frame_cap_node = nullptr;
#if CONFIG_IDF_TARGET_ESP32S3
    auto frame_cap = get_lcd_dvp_frame_cap_pipeline();
#elif CONFIG_IDF_TARGET_ESP32P4
    auto frame_cap = get_lcd_mipi_csi_frame_cap_pipeline();
    // auto frame_cap = get_lcd_mipi_csi_ppa_frame_cap_pipeline(&lcd_disp_frame_cap_node);
    // auto frame_cap = get_lcd_uvc_frame_cap_pipeline();
#endif
    auto detect_app = new WhoDetectAppLCD({{255, 0, 0}}, frame_cap, lcd_disp_frame_cap_node);
    auto results_handling = new ResultsHandling(*detect_app);
    // create model later to avoid memory fragmentation.
    detect_app->set_model(get_detect_model());
    detect_app->run();
    results_handling->run();
}

void run_detect_term()
{
#if CONFIG_IDF_TARGET_ESP32S3
    auto frame_cap = get_term_dvp_frame_cap_pipeline();
#elif CONFIG_IDF_TARGET_ESP32P4
    auto frame_cap = get_term_mipi_csi_frame_cap_pipeline();
    // auto frame_cap = get_term_mipi_csi_ppa_frame_cap_pipeline();
    // auto frame_cap = get_term_uvc_frame_cap_pipeline();
#endif
    auto detect_app = new WhoDetectAppTerm(frame_cap);
    auto results_handling = new ResultsHandling(*detect_app);
    // create model later to avoid memory fragmentation.
    detect_app->set_model(get_detect_model());
    detect_app->run();
    results_handling->run();
}

extern "C" void app_main(void)
{
    // Initialize NVS
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK( nvs_flash_erase() );
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK( ret );

    vTaskPrioritySet(xTaskGetCurrentTaskHandle(), 5);
#if CONFIG_DB_FATFS_FLASH
    ESP_ERROR_CHECK(fatfs_flash_mount());
#elif CONFIG_DB_SPIFFS
    ESP_ERROR_CHECK(bsp_spiffs_mount());
#endif
#if CONFIG_DB_FATFS_SDCARD || CONFIG_LIQUID_DETECT_MODEL_IN_SDCARD
    ESP_ERROR_CHECK(bsp_sdcard_mount());
#endif

// close led
#ifdef BSP_BOARD_ESP32_S3_EYE
    ESP_ERROR_CHECK(bsp_leds_init());
    ESP_ERROR_CHECK(bsp_led_set(BSP_LED_GREEN, false));
#endif

    dump_mem("before wifi");
    softap_init();
    dump_mem("after wifi");
    dump_mem("before espnow");
    espnow_driver_init();
    dump_mem("after espnow");
    dump_mem("before LVGL");
    run_detect_lcd();
    dump_mem("after LVGL");
    // try this if you don't have a lcd.
    // run_detect_term();
}
