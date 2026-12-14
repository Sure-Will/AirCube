#include "driver/i2c_master.h"
#include "esp_idf_version.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "measurements.h"

namespace {
constexpr char tag[] = "AirCube";
constexpr int timeout_ms = 100;
constexpr uint8_t sht31_address = 0x44;
constexpr uint8_t bh1750_address = 0x23;

i2c_master_dev_handle_t attach(i2c_master_bus_handle_t bus, uint8_t address, const char *name)
{
    esp_err_t err = i2c_master_probe(bus, address, timeout_ms);
    if (err != ESP_OK) {
        ESP_LOGW(tag, "%s 0x%02x probe: %s", name, address, esp_err_to_name(err));
        return nullptr;
    }

    i2c_device_config_t config{};
    config.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    config.device_address = address;
    config.scl_speed_hz = 100000;
    i2c_master_dev_handle_t device = nullptr;
    err = i2c_master_bus_add_device(bus, &config, &device);
    if (err != ESP_OK) {
        ESP_LOGE(tag, "%s setup: %s", name, esp_err_to_name(err));
        return nullptr;
    }
    ESP_LOGI(tag, "%s 0x%02x ready", name, address);
    return device;
}

esp_err_t sample_sht31(i2c_master_dev_handle_t device)
{
    // High repeatability, single shot without clock stretching.
    constexpr uint8_t command[] = {0x24, 0x00};
    esp_err_t err = i2c_master_transmit(device, command, sizeof(command), timeout_ms);
    if (err != ESP_OK) {
        return err;
    }
    // One extra tick accounts for the partial tick at the start of the delay.
    vTaskDelay(pdMS_TO_TICKS(20) + 1);
    uint8_t frame[6];
    err = i2c_master_receive(device, frame, sizeof(frame), timeout_ms);
    if (err != ESP_OK) {
        return err;
    }
    sht31_sample_t sample;
    if (!sht31_decode(frame, &sample)) {
        return ESP_ERR_INVALID_CRC;
    }
    ESP_LOGI(tag, "SHT31 %.2f C, %.1f %%RH", sample.temperature_c, sample.humidity_percent);
    return ESP_OK;
}

esp_err_t sample_bh1750(i2c_master_dev_handle_t device)
{
    constexpr uint8_t one_shot_high_res = 0x20;
    esp_err_t err = i2c_master_transmit(device, &one_shot_high_res, 1, timeout_ms);
    if (err != ESP_OK) {
        return err;
    }
    vTaskDelay(pdMS_TO_TICKS(180) + 1);
    uint8_t frame[2];
    err = i2c_master_receive(device, frame, sizeof(frame), timeout_ms);
    if (err != ESP_OK) {
        return err;
    }
    ESP_LOGI(tag, "BH1750 %.1f lx", bh1750_high_res_lux(frame));
    return ESP_OK;
}
} // namespace

extern "C" void app_main(void)
{
    i2c_master_bus_config_t config{};
    config.i2c_port = I2C_NUM_0;
    config.sda_io_num = GPIO_NUM_21;
    config.scl_io_num = GPIO_NUM_22;
    config.clk_source = I2C_CLK_SRC_DEFAULT;
    config.glitch_ignore_cnt = 7;
    config.flags.enable_internal_pullup = true;
    ESP_LOGI(tag, "v1.3 | ESP-IDF %s | SDA=%d SCL=%d", esp_get_idf_version(),
             config.sda_io_num, config.scl_io_num);

    i2c_master_bus_handle_t bus = nullptr;
    esp_err_t err = i2c_new_master_bus(&config, &bus);
    if (err != ESP_OK) {
        ESP_LOGE(tag, "I2C setup: %s", esp_err_to_name(err));
        return;
    }
    const auto sht31 = attach(bus, sht31_address, "SHT31");
    const auto bh1750 = attach(bus, bh1750_address, "BH1750");
    if (!sht31 && !bh1750) {
        ESP_LOGW(tag, "No sensors available. Check wiring and restart.");
        ESP_ERROR_CHECK_WITHOUT_ABORT(i2c_del_master_bus(bus));
        return;
    }

    TickType_t last_wake = xTaskGetTickCount();
    for (;;) {
        if (sht31 && (err = sample_sht31(sht31)) != ESP_OK) {
            ESP_LOGW(tag, "SHT31 sample: %s", esp_err_to_name(err));
        }
        if (bh1750 && (err = sample_bh1750(bh1750)) != ESP_OK) {
            ESP_LOGW(tag, "BH1750 sample: %s", esp_err_to_name(err));
        }
        xTaskDelayUntil(&last_wake, pdMS_TO_TICKS(10000));
    }
}
