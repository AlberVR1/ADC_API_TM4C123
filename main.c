/**
 * @file main.c
 * @author Alberto Vazquez
 *
 * @brief source file main, an example of use ADC module using
 * BMP by an interface user.
 *
 * This source file contains the main system initialization for ADC
 * and a ADC control
 *
 *
 * Alt+217 -> ┘    Alt+218 -> ┌    Alt+191 -> ┐    Alt+192-> └    Alt+196 -> ─    Alt+124 -> |    Alt+195-> ├    Alt+180 -> ┤
 *
 * ┌─────────────────────────────────┐
 * |        APLICATION (main.c)      |  <- Your api code
 * ├─────────────────────────────────┤
 * |       PUBLIC API  (ADC_API)     |  <- Simple and clean interface
 * ├─────────────────────────────────┤
 * |    IMPLEMENTATION (static       |  <- hidden inner logic
 * |    functions in adc.c)          |
 * ├─────────────────────────────────┤
 * |        HARDWARE (TM4C123)       |  <- MCU's registers
 * └─────────────────────────────────┘
 *
 *
 * @version 0.11
 * @date 2025-10-13
 */

/**
 * @addtogroup main
 * @{
 */

/* Includes ----------------------------------------------------------------------------------------*/
#include "pll.h"
#include "adc.h"

/* Private variables -------------------------------------------------------------------------------*/
static ADC_Handle_t PE3, PE4, PE5;

static uint32_t pe3_ADC = 0, pe4_ADC = 0, pe5_ADC = 0;


/* Private function prototypes ---------------------------------------------------------------------*/
static void SystemConfig(void);

/*
 *
 * @brief Main function -System Entry point
 *
 * Initializes the system and set a Clock frequency using PLL to set a ADC pin
 *
 * @return int - Never returns
 *
 */
int main(void)
{
    SystemConfig();

    while(true)
    {
        ADC_API.ReadPin(&PE3,
                        &pe3_ADC);
        PLL_API.delayMs(5);
        ADC_API.ReadPin(&PE4,
                        &pe4_ADC);
        PLL_API.delayMs(5);
        ADC_API.ReadPin(&PE5,
                        &pe5_ADC);
        PLL_API.delayMs(5);
    }
}


/*
 *
 * @brief
 *
 */
static void SystemConfig(void)
{
    volatile PLL_Status_t statusPLL;
    statusPLL = PLL_API.init(MHz80);
    if(statusPLL != PLL_STATUS_SUCCESS) {
            while(true) {};
        }

    // ADC Module 0 PE3 pin
    ADC_Config_t PE3Config = {
    .InterruptEnable = false,
    .averaging = ADC_AVG_OFF,
    .event = ADC_EVENT_PROCESSOR,
    .mode = ADC_MODE_SINGLE_ENDED,
    .phase = ADC_PHASE_0,
    .priority = ADC_PRIORITY_DEFAULT
    };

    ADC_API.Init(&PE3,
                 ADC_MODULE_0,
                 ADC_CHANNEL_0,
                 ADC_SEQUENCER_3,
                 &PE3Config);

    // ADC Module 0 PE4 pin
    ADC_Config_t PE4Config = {
    .InterruptEnable = false,
    .averaging = ADC_AVG_OFF,
    .event = ADC_EVENT_PROCESSOR,
    .mode = ADC_MODE_SINGLE_ENDED,
    .phase = ADC_PHASE_0,
    .priority = ADC_PRIORITY_DEFAULT
    };

    ADC_API.Init(&PE4,
                 ADC_MODULE_0,
                 ADC_CHANNEL_9,
                 ADC_SEQUENCER_2,
                 &PE4Config);

    // ADC Module 1 PE5 pin
    ADC_Config_t PE5Config = {
    .InterruptEnable = false,
    .averaging = ADC_AVG_OFF,
    .event = ADC_EVENT_PROCESSOR,
    .mode = ADC_MODE_SINGLE_ENDED,
    .phase = ADC_PHASE_0,
    .priority = ADC_PRIORITY_DEFAULT
    };

    ADC_API.Init(&PE5,
                 ADC_MODULE_1,
                 ADC_CHANNEL_8,
                 ADC_SEQUENCER_2,
                 &PE5Config);
}
