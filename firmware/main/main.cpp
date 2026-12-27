#include <Languages.h>
#include <ScreenRenderer.h>
#include <Screens.h>
#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

/** Draws the Free screen into memory once a second and logs how long that takes. */
extern "C" void app_main() {
  using Clock = ScreenRenderer::Clock;
  using std::chrono::milliseconds;

  const Localization localization(Languages::kEnglish);
  const ScreenInfo& info = kFreeScreen.info();

  ScreenRenderer renderer(Panels::kWaffle, Look::Character);
  renderer.show(kFreeScreen,
                {.headline = localization.translate(info.headline), .detail = localization.translate(info.detail)},
                Clock::now());

  while (true) {
    const auto start = Clock::now();
    renderer.render(start);
    const auto elapsed = std::chrono::duration_cast<milliseconds>(Clock::now() - start);
    ESP_LOGI("DeskTag", "Drew a frame in %d ms", static_cast<int>(elapsed.count()));
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
