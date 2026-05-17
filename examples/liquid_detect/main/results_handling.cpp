#include "results_handling.hpp"
#include "frame_cap_pipeline.hpp"
#include "espnow_driver.h"

ResultsHandling::ResultsHandling(who::app::WhoDetectAppBase& detect_base_app) : 
    m_res_mutex(xSemaphoreCreateMutex())
{
    detect_base_app.set_custom_result_cb(std::bind(&ResultsHandling::results_handling_cb, this, std::placeholders::_1));
    xTaskCreate(task, "results_handling_task", 8192, this, 4, &m_task_handle);
}

void ResultsHandling::run(void) 
{
    // The run function is empty because the results handling is done in the task function.
}

void ResultsHandling::task(void* args) 
{
    ResultsHandling *self = static_cast<ResultsHandling *>(args);
    while (1) {
        vTaskDelay(1);
        xSemaphoreTake(self->m_res_mutex, portMAX_DELAY);
        while (!self->m_results.empty()) {
            self->m_result = self->m_results.front();
            self->m_results.pop();
            int i = 0;
            espnow_payload_t payload{};
            for (const auto &r : self->m_result.det_res) {
                if (i >= sizeof(payload.model_results) / sizeof(payload.model_results[0])) {
                    break;
                }
                // std::vector<int> box;      /*!< [left_up_x, left_up_y, right_down_x, right_down_y] */
                payload.model_results[i].x_start = r.box[0];
                payload.model_results[i].y_start = r.box[1];
                payload.model_results[i].width = r.box[2] - r.box[0];
                payload.model_results[i].height = r.box[3] - r.box[1];
                payload.model_results[i].rect_size = MODEL_INPUT_W;
                payload.model_results[i].class_id = r.category;
                payload.model_results[i].score = r.score;
                i++;
            }
            if (i > 0) {
                ESP_LOGI("ResultsHandling", "Got detect result, timestamp: %lld.%06lld", self->m_result.timestamp.tv_sec, self->m_result.timestamp.tv_usec);
                ESP_LOGI("ResultsHandling", "number of objects: %d", i);
                payload.local_timestamp = self->m_result.timestamp.tv_sec * 1000000 + self->m_result.timestamp.tv_usec;
                espnow_driver_send(&payload);
            }
        }
        xSemaphoreGive(self->m_res_mutex);
    }
}

void ResultsHandling::results_handling_cb(const who::detect::WhoDetect::result_t &result) 
{
    xSemaphoreTake(m_res_mutex, portMAX_DELAY);
    m_results.push(result);
    xSemaphoreGive(m_res_mutex);
}

ResultsHandling::~ResultsHandling() 
{
    vTaskDelete(m_task_handle);
    vSemaphoreDelete(m_res_mutex);
    m_task_handle = nullptr;
}
