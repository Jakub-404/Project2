#include "stdio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_adc/adc_oneshot.h"

#define MOISTURE_ADC_UNIT ADC_UNIT_1
#define MOISTURE_ADC_CHANNEL ADC_CHANNEL_6

static const char *TAG = "PLANT_CARE";


void app_main() {
    
    ESP_LOGI(TAG,"----humidity measurement----");

    adc_oneshot_unit_handle_t adc1_handle;
    adc_oneshot_unit_init_cfg_t init_config = {
        .unit_id = MOISTURE_ADC_UNIT,
        .clk_src = ADC_DIGI_CLK_SRC_DEFAULT,  
    };

    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, &adc1_handle));

    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH_DEFAULT,
        .atten = ADC_ATTEN_DB_12,
    };

    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, MOISTURE_ADC_CHANNEL, &config));

    ESP_LOGI(TAG, "Hardware configuration completed successfully.");

    int raw_adc_value = 0;

    while(1){
        ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, MOISTURE_ADC_CHANNEL, &raw_adc_value));
        ESP_LOGI(TAG,"Odczyt surowy ADC: %d", raw_adc_value );

        if(raw_adc_value > 3000){
            ESP_LOGI(TAG,"Dry soil");
            
        }else{
            ESP_LOGI(TAG,"Wet soil");
        }

        vTaskDelay(2000/portTICK_PERIOD_MS);
    }
    
    
}