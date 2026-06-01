
#include "main.h"
#include "blinky_flick.h"
#include "SPI_ADC.h"
#include "stm32g4xx_hal_fdcan.h"
#include "stm32g4xx_hal.h"
#include "stm32g4xx_hal_spi.h"
#include "can.h"
#include "stm32g_can.h"
#include "can_storage.h"
#include "CAN_shortcuts.h"
#include "SPI.h"
#include "SPI_ADC.h"
#include "app_fatfs.h"
#include "user_diskio_spi.h"
#include "SPI_SD.h"
#include "ff_gen_drv.h"


int main(void) {

    // Initazaltion code dont touch
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_ADC1_Init();
    MX_TIM1_Init();
    MX_FDCAN1_Init();
    MX_SPI1_Init();

    SPI_ADC_INIT(); // To test
    SD_initialize();
    
    // Initialize CAN with receive callback
    stm32g4_can_init(&hfdcan1, my_recive_callback); 
    
    HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET);

    while (1) {
        // blinky_flick_delay_L12();

        //  SPI_SendCommand(0x63);
      
        // blinky_flick();
        // HAL_Delay(10);
        // SPI_SendCommand(DEBUG_SPI_ADC);

        // can_msg_t msg;
        // msg.sid = can_sid_test;
        // msg.data_len = can_data_len_test;
        // msg.data[0] = can_data_test;

        // if (stm32g4_can_send_rdy()){
        //     bool ok = stm32g4_can_send(&msg);
        //     if (!ok) {
        //         // Handle transmission error
        //         Error_Handler();
        //     }
        // }
        

    }
     
    
 

    return 0;



}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(GPIO_Pin);

  /* NOTE: This function should not be modified, when the callback is needed,
           the HAL_GPIO_EXTI_Callback could be implemented in the user file
   */
}



void Error_Handler(void) {
    // Signal error by toggling LED rapidly
    while (1) {
        HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET);
        HAL_Delay(100);  
        HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);
        HAL_Delay(100);
    }
}

