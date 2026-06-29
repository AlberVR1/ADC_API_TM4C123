/**
 * @file adc.h
 * @author Alberto Vazquez
 * @brief source file for managing ADC peripheral
 *
 * This source file contains an API whitch includes and implementation functions
 * for managing TM4C123 ADC peripheral.
 *
 * @version 0.11
 * @date 2025-10-13
 */

#ifndef INCLUDE_ADC_H_
#define INCLUDE_ADC_H_

/**
 * @addtogroup ADC
 * @{
 */

/* Includes ----------------------------------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>

/* Public Defines ----------------------------------------------------------------------------------*/


/* Public Enumerations -----------------------------------------------------------------------------*/
/**
 * @brief ADC Module Enumeration
 *
 * Both ADC modules share the same 12 analog input channels. Each ADC module
 * operates independently and can therfore execute different sample sequencers.
 */
typedef enum {
    ADC_MODULE_0 = 0,
    ADC_MODULE_1,
    ADC_MODULE_COUNT
}ADC_Module_t;

/**
 * @brief ADC Channel Enumeration
 *
 * 12 ADC analog input channels.
 *
 */
typedef enum {
    ADC_CHANNEL_0 = 0x0,  //PE3
    ADC_CHANNEL_1,      //PE2
    ADC_CHANNEL_2,      //PE1
    ADC_CHANNEL_3,      //PE0
    ADC_CHANNEL_4,      //PD3
    ADC_CHANNEL_5,      //PD2
    ADC_CHANNEL_6,      //PD1
    ADC_CHANNEL_7,      //PD0
    ADC_CHANNEL_8,      //PE5
    ADC_CHANNEL_9,      //PE4
    ADC_CHANNEL_10,     //PB4
    ADC_CHANNEL_11,     //PB5
    ADC_TEMPSENSOR,     //Internal temperature sensor
    ADC_CHANNEL_COUNT
}ADC_Channel_t;

/**
 * @brief ADC Sequencer Enumeration
 *
 * The sampling control and data capture is handled by the sample sequencers.
 * All of the sequencers are identical in implementation except for the number
 * of saples that can be captured  and the depth of the FIFO.
 *
 */
typedef enum {
    ADC_SEQUENCER_0 = 0x0,    //Max 8 samples
    ADC_SEQUENCER_1,        //Max 4 samples
    ADC_SEQUENCER_2,        //Max 4 samples
    ADC_SEQUENCER_3,        //Max 1 sample
    ADC_SEQUENCER_COUNT
}ADC_Sequencer_t;

/**
 * @brief ADC Event Multiplexer Select Enumeration
 *
 * Selects the event (trigger) that initiates sampling for each sample sequencer.
 * Each sample sequencer can be configured with a unique trigger source.
 *
 */
typedef enum {
    ADC_EVENT_PROCESSOR = 0x0,
    ADC_EVENT_COMP0 = 0x1,
    ADC_EVENT_COMP1 = 0x2,
    ADC_EVENT_EXTERNAL_GPIO = 0x4,
    ADC_EVENT_TIMER = 0x5,
    ADC_EVENT_PWM0 = 0x6,
    ADC_EVENT_PWM1 = 0x7,
    ADC_EVENT_PWM2 = 0x8,
    ADC_EVENT_PWM3 = 0x9,
    ADC_EVENT_ALWAYS = 0xF
}ADC_Event_t;

/**
 * @brief ADC Sample Sequencer Priority Enumeration
 *
 * Sets the priority for each of the sample sequencers.
 * Sequencer 0 has te hiest prioritym and Sequencer 3 has the lowest priority (by default).
 *
 */
typedef enum {
    ADC_PRIORITY_LOWEST = 0x0,   // Priority 0 (Highest)
    ADC_PRIORITY_LOW = 0x1,      // Priority 1
    ADC_PRIORITY_HIGH = 0x2,       // Priority 2
    ADC_PRIORITY_HIGHEST = 0x3,    // Priority 3 (Lowest)
    ADC_PRIORITY_DEFAULT        // Use hardware default priority(SS0=0, SS1=1, SS2=2, SS3=3)
}ADC_Priority_t;


/**
 * @brief ADC Sample average Enumeration
 *
 * Controls the amount of hardware averaging applied to conversion results.
 *
 */
typedef enum {
    ADC_AVG_OFF = 0x0,
    ADC_AVG_X2 = 0x1,
    ADC_AVG_X4 = 0x2,
    ADC_AVG_X8 = 0x3,
    ADC_AVG_X16 = 0x4,
    ADC_AVG_X32 = 0x5,
    ADC_AVG_X64 = 0x6
}ADC_Averaging_t;

/**
 * @brief ADC Sample Phase Enumeration
 *
 * Increase the sampling time.
 * Allows the input signal to stabilize before the conversion starts by the capacitor charge time.
 *
 */
typedef enum {
    ADC_PHASE_0 = 0x0,
    ADC_PHASE_22_5 = 0x1,
    ADC_PHASE_45 = 0x2,
    ADC_PHASE_67_5 = 0x3,
    ADC_PHASE_90 = 0x4,
    ADC_PHASE_112_5 = 0x5,
    ADC_PHASE_135 = 0x6,
    ADC_PHASE_157_5 = 0x7,
    ADC_PHASE_180 = 0x8,
    ADC_PHASE_202_5 = 0x9,
    ADC_PHASE_225 = 0xA,
    ADC_PHASE_247_5 = 0xB,
    ADC_PHASE_270 = 0xC,
    ADC_PHASE_292_5 = 0xD,
    ADC_PHASE_315 = 0xE,
    ADC_PHASE_337_5 = 0xF
}ADC_Phase_t;

/**
 * @brief ADC Sample mode Enumeration
 *
 * Configures single-ended or differential mode.
 *
 */
typedef enum {
    ADC_MODE_SINGLE_ENDED = 0,
    ADC_MODE_DIFFERENTIAL   //Combinations of two channels: 
                            /* 0: AIN0 - AIN1
                             * 2: AIN2 - AIN3
                             * 4: AIN4 - AIN5
                             * 6: AIN6 - AIN7
                             * 8: AIN8 - AIN9
                             * 10: AIN10 - AIN11
                            */
}ADC_Mode_t;
/**
 * @brief ADC Status codes Enumeration
 * Status codes for the ADC functions.
 *
 */
typedef enum {
    ADC_STATUS_SUCCESS = 0,
    ADC_STATUS_ERROR,
    ADC_STATUS_INVALID_PARAM,
    ADC_STATUS_INVALID_MODULE,
    ADC_STATUS_INVALID_CHANNEL,
    ADC_STATUS_INVALID_SEQUENCER,
    ADC_STATUS_INVALID_EVENT,
    ADC_STATUS_INVALID_PRIORITY,
    ADC_STATUS_INVALID_INTERRUPT,
    ADC_STATUS_INVALID_AVERAGING,
    ADC_STATUS_INVALID_PHASE,
    ADC_STATUS_INVALID_MODE,
    ADC_STATUS_INVALID_CONFIG,
    ADC_STATUS_NOT_INITIALIZED,
    ADC_STATUS_BUSY,
    ADC_STATUS_TIMEOUT
}ADC_Status_t;

/* Public Structures -------------------------------------------------------------------------------*/
/**
 * @brief UART Configuration Structure
 *
 * This structure contains the configuration parameters for the ADC module.
 */
typedef struct {
    ADC_Event_t     event;                //Selects the event (trigger) that initiates sampling
    ADC_Priority_t  priority;             //Sets the priority for each of the sample sequencers
    bool InterruptEnable;               //Enables or Disables the sample sequencer interrupt
    ADC_Averaging_t averaging;            //Controls the amount of hardware averaging applied to conversion results
    ADC_Phase_t     phase;                //Increase the sampling time
    ADC_Mode_t      mode;                 //Configures single-ended or differential mode
}ADC_Config_t;

/**
 * @brief UART Handle Structure
 */
 typedef struct {
    ADC_Module_t    module;               //Selects the ADC module
    ADC_Channel_t   channel;              //Selects the ADC channel
    ADC_Sequencer_t sequencer;            //Selects the ADC sample sequencer
    ADC_Config_t    config;               //ADC configuration structure
    bool            initialized;          //Initialization flag
}ADC_Handle_t;

/* Public Function Pointer Structures --------------------------------------------------------------*/
typedef struct {
    ADC_Status_t (*Init)(ADC_Handle_t* handle, ADC_Module_t module, ADC_Channel_t channel, ADC_Sequencer_t sequencer, ADC_Config_t* config);
    ADC_Status_t (*DeInit)(ADC_Handle_t* handle);
    ADC_Status_t (*ReadPin)(ADC_Handle_t* handle, uint32_t* data);
    ADC_Status_t (*Enable)(ADC_Handle_t* handle);
    ADC_Status_t (*Disable)(ADC_Handle_t* handle);
}ADC_Interface_t;

/* Public API Instance -----------------------------------------------------------------------------*/
extern const ADC_Interface_t ADC_API;

/**
  * @}
*/

#endif /* INCLUDE_ADC_H_ */
