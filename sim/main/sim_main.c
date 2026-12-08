// Wokwi simulation: runs the car's real drive.c and battery.c, with a fake phone.
// A fixed joystick pattern plays every 50 ms (like the phone page), then the phone
// "goes quiet" so the 0.5 s auto-stop can be checked. Battery % comes from the slider on G3.
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "drive.h"
#include "battery.h"

static const char *TAG = "sim";

typedef struct {
    int x;              // steering, -100 (full left) to 100 (full right)
    int y;              // speed, -100 (full back) to 100 (full forward)
    int ms;             // how long to hold it
    const char *what;
} step_t;

static const step_t steps[] = {
    {    0,    0, 2000, "centred, stopped" },
    {    0,   50, 3000, "forward 50%" },
    {    0,  100, 3000, "forward 100% (capped at 70% duty)" },
    { -100,   60, 3000, "forward + full left" },
    {  100,   60, 3000, "forward + full right" },
    {    0,  -60, 3000, "back 60%" },
    {    0,    0, 2000, "let go" },
};
#define STEP_COUNT (sizeof steps / sizeof steps[0])

void app_main(void) {
    drive_start();
    battery_start();

    while (1) {
        for (int i = 0; i < STEP_COUNT; i++) {
            const step_t *s = &steps[i];
            ESP_LOGI(TAG, "x=%4d y=%4d  %-36s battery %d mV, %d%%",
                     s->x, s->y, s->what, battery_mv(), battery_percent());
            for (int t = 0; t < s->ms; t += 50) {
                drive_steer(s->x);
                drive_speed(s->y);
                vTaskDelay(pdMS_TO_TICKS(50));
            }
        }

        // One last command, then silence: the motors should stop and the wheels centre after 0.5 s.
        ESP_LOGW(TAG, "phone goes quiet at full forward, auto-stop should fire");
        drive_steer(0);
        drive_speed(100);
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}
