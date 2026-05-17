#pragma once
#include <queue>
#include "who_detect_app_base.hpp"

class ResultsHandling {
public:
    ResultsHandling(who::app::WhoDetectAppBase& detect_base_app);
    ~ResultsHandling();
    void run(void);

private:
    static void task(void* args);
    void results_handling_cb(const who::detect::WhoDetect::result_t &result);

    TaskHandle_t m_task_handle;
    SemaphoreHandle_t m_res_mutex;
    std::queue<who::detect::WhoDetect::result_t> m_results;
    who::detect::WhoDetect::result_t m_result;
};
