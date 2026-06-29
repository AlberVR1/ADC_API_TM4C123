/**
 * @file adc.c
 * @author Alberto Vazquez
 * @brief source file for managing ADC peripheral
 *
 * This source file contains an API whitch includes and implementation functions
 * for managing TM4C123 ADC peripheral.
 *
 * @version 0.11
 * @date 2025-10-13
 */

/* Includes ----------------------------------------------------------------------------------------*/
#include "adc.h"
#include "tm4c123gh6pm.h"

/* Private Defines ---------------------------------------------------------------------------------*/
#ifndef NULL
#define NULL 0
#endif


/* Private Function Prototypes ---------------------------------------------------------------------*/
static ADC_Status_t ADC_ConfigureHardware(ADC_Handle_t* handle);
static inline bool ADC_IsValidHandle(const ADC_Handle_t* handle);
static inline bool ADC_IsValidModule(ADC_Module_t module);
static inline bool ADC_IsValidChannel(ADC_Channel_t channel);
static inline bool ADC_IsValidSequencer(ADC_Sequencer_t sequencer);
static inline ADC_Status_t ADC_IsValidConfig(const ADC_Config_t* config);
static ADC_Status_t ADC_ConfigureGPIO(ADC_Channel_t channel);
static ADC_Status_t ADC_EnableGPIOPortClock(ADC_Channel_t channel);
static ADC_Status_t ADC_EnableADCPortClock(ADC_Module_t module);
static ADC_Status_t ADC_ConfigureSequencer(ADC_Handle_t* handle);
static ADC_Status_t ADC_ConfigureSamplePhase(ADC_Handle_t* handle);
static ADC_Status_t ADC_ConfigureAveraging(ADC_Handle_t* handle);
 
/* Private Implementation --------------------------------------------------------------------------*/

/**
 * @brief Initialize ADC module, channel and Sequencer
 *
 * @param handle Pointer to ADC handle structure
 * @param module ADC module to initialize
 * @param channel ADC channel to initialize
 * @param sequencer ADC sequencer to initialize
 * @param config ADC config to initialize (event, priority, interrupt, averaging, phase, mode)
 * @return ADC_Status_t status code
 */
static ADC_Status_t ADC_Init(ADC_Handle_t* handle, ADC_Module_t module, ADC_Channel_t channel, ADC_Sequencer_t sequencer, ADC_Config_t* config)
{
    if(handle == NULL || config == NULL) {
        return ADC_STATUS_INVALID_PARAM;
    }

    if(!ADC_IsValidModule(module)) {
        return ADC_STATUS_INVALID_MODULE;
    }
    if(!ADC_IsValidChannel(channel)) {
        return ADC_STATUS_INVALID_CHANNEL;
    }
    if(!ADC_IsValidSequencer(sequencer)) {
        return ADC_STATUS_INVALID_SEQUENCER;
    }
    ADC_Status_t status =  ADC_IsValidConfig(config);
    if(status != ADC_STATUS_SUCCESS) {
        return status;
    }
    // Initialize handle module
    handle->module = module;
    handle->channel = channel;
    handle->sequencer = sequencer;
    handle->config = *config;
    handle->initialized = false;

    // Initialize the ADC hardware
    status = ADC_ConfigureHardware(handle);
    if(status == ADC_STATUS_SUCCESS) {
        handle->initialized = true;
    }

    return status;
}

/**
 * @brief De-initialize ADC module, channel and Sequencer
 *
 * @param handle Pointer to ADC handle structure to de-initialize ADC module
 *
 * @return ADC_Status_t status code
 *
 */
static ADC_Status_t ADC_DeInit(ADC_Handle_t* handle)
{
    // Check if Handle exist
    if(!ADC_IsValidHandle(handle))
    {
        return ADC_STATUS_ERROR;
    }

    return ADC_STATUS_SUCCESS;
}

/**
 * @brief Read ADC conversion data
 *
 * @param handle Pointer to ADC handle structure
 * @param data Pointer to store ADC conversion data
 *
 * @return ADC_Status_t status code
 *
 */
static ADC_Status_t ADC_ReadPin(ADC_Handle_t* handle, uint32_t* data)
{
    // Check if Handle exist
    if(!ADC_IsValidHandle(handle))
    {
        return ADC_STATUS_ERROR;
    }

    switch(handle->module) {
        case ADC_MODULE_0:
            ADC0_PSSI_R |= (1 << handle->sequencer); // Start conversion
            while((ADC0_RIS_R & (1 << handle->sequencer)) == 0); // Wait for conversion complete

            // Read data from FIFO based on sequencer
            switch(handle->sequencer) {
                case ADC_SEQUENCER_0:
                    *data = ADC0_SSFIFO0_R; // Read data from FIFO
                break;
                case ADC_SEQUENCER_1:
                    *data = ADC0_SSFIFO1_R; // Read data from FIFO
                break;
                case ADC_SEQUENCER_2:
                    *data = ADC0_SSFIFO2_R; // Read data from FIFO
                break;
                case ADC_SEQUENCER_3:
                    *data = ADC0_SSFIFO3_R; // Read data from FIFO
                break;
            }
            ADC0_ISC_R |= (1 << handle->sequencer); // Clear interrupt flag
            break;
        case ADC_MODULE_1:
            ADC1_PSSI_R |= (1 << handle->sequencer); // Start conversion
            while((ADC1_RIS_R & (1 << handle->sequencer)) == 0); // Wait for conversion complete

            // Read data from FIFO based on sequencer
            switch(handle->sequencer) {
                case ADC_SEQUENCER_0:
                    *data = ADC1_SSFIFO0_R; // Read data from FIFO
                break;
                case ADC_SEQUENCER_1:
                    *data = ADC1_SSFIFO1_R; // Read data from FIFO
                break;
                case ADC_SEQUENCER_2:
                    *data = ADC1_SSFIFO2_R; // Read data from FIFO
                break;
                case ADC_SEQUENCER_3:
                    *data = ADC1_SSFIFO3_R; // Read data from FIFO
                break;
            }
            ADC1_ISC_R |= (1 << handle->sequencer); // Clear interrupt flag
            break;
        default:
            return ADC_STATUS_INVALID_MODULE;
    }
    return ADC_STATUS_SUCCESS;
}

static inline bool ADC_IsValidHandle(const ADC_Handle_t* handle)
{
    return (handle != NULL);
}
/**
 * @brief Check if ADC Handle is valid
 *
 * @param handle Pointer to ADC handle structure
 * @return true if valid, false otherwise
 */
static inline bool ADC_IsValidModule(ADC_Module_t module)
{
    return (module < ADC_MODULE_COUNT);
}

/**
 * @brief Check if ADC Channel is valid
 *
 * @param channel ADC channel to validate
 * @return true if valid, false otherwise
 */
static inline bool ADC_IsValidChannel(ADC_Channel_t channel)
{
    return (channel < ADC_CHANNEL_COUNT);
}

/**
 * @brief Check if ADC Sequencer is valid
 *
 * @param sequencer ADC sequencer to validate
 * @return true if valid, false otherwise
 */
static inline bool ADC_IsValidSequencer(ADC_Sequencer_t sequencer)
{
    return (sequencer < ADC_SEQUENCER_COUNT);
}

/**
 * @brief Check if ADC Config is valid
 *
 * @param config Pointer to ADC configuration structure
 * @return ADC_Status_t status code
 */
static inline ADC_Status_t ADC_IsValidConfig(const ADC_Config_t* config)
{
    if(!(config->event <= ADC_EVENT_ALWAYS)) {
        return ADC_STATUS_INVALID_EVENT;
    }
    else if(!(config->priority <= ADC_PRIORITY_DEFAULT)) {
        return ADC_STATUS_INVALID_PRIORITY;
    }
    else if(!(config->averaging <= ADC_AVG_X64)) {
        return ADC_STATUS_INVALID_AVERAGING;
    }
    else if(!(config->phase <= ADC_PHASE_337_5)) {
        return ADC_STATUS_INVALID_PHASE;
    }
    else if(!(config->mode <= ADC_MODE_DIFFERENTIAL)) {
        return ADC_STATUS_INVALID_MODE;
    }
    return ADC_STATUS_SUCCESS;
}

/**
 * @brief Initialize ADC Hardware
 *
 * @param handle Pointer to ADC handle structure
 * @return ADC_Status_t status code
 */
static ADC_Status_t ADC_ConfigureHardware(ADC_Handle_t* handle)
{
    ADC_Status_t status;

    // Enable GPIO module clock
    status = ADC_EnableGPIOPortClock(handle->channel);
    if(status != ADC_STATUS_SUCCESS) {
        return status;
    }

    // Configure GPIO for ADC input
    status = ADC_ConfigureGPIO(handle->channel);
    if(status != ADC_STATUS_SUCCESS) {
        return status;
    }

    // Enable ADC module clock
    status = ADC_EnableADCPortClock(handle->module);
    if(status != ADC_STATUS_SUCCESS) {
        return status;
    }

    // Configure ADC sample Sequencer
    if(handle->config.mode == ADC_MODE_SINGLE_ENDED) {
        status = ADC_ConfigureSequencer(handle);
        if(status == ADC_STATUS_SUCCESS) {
            return status;
    } else {
        return ADC_STATUS_INVALID_MODE;
    }

    }

    return ADC_STATUS_SUCCESS;
}

/**
 * @brief Configure GPIO pins for ADC input
 *
 * @param channel ADC channel to configure
 * @return ADC_Status_t status code
 */
static ADC_Status_t ADC_ConfigureGPIO(ADC_Channel_t channel)
{

    switch(channel) {
        case ADC_CHANNEL_0: // PE3
            GPIO_PORTE_AFSEL_R |= (1 << 3);      // Enable alternate function on PE3
            GPIO_PORTE_DIR_R &= ~(1 << 3);        // Set PE3 as input
            GPIO_PORTE_DEN_R &= ~(1 << 3);        // Disable digital function on PE3
            GPIO_PORTE_AMSEL_R |= (1 << 3);      // Enable analog function on PE3
            break;
        case ADC_CHANNEL_1:     // PE2
            GPIO_PORTE_AFSEL_R |= (1 << 2);      // Enable alternate function on PE2
            GPIO_PORTE_DIR_R &= ~(1 << 2);        // Set PE2 as input
            GPIO_PORTE_DEN_R &= ~(1 << 2);        // Disable digital function on PE2
            GPIO_PORTE_AMSEL_R |= (1 << 2);      // Enable analog function on PE2
        break;
        case ADC_CHANNEL_2:     // PE1
            GPIO_PORTE_AFSEL_R |= (1 << 1);      // Enable alternate function on PE1
            GPIO_PORTE_DIR_R &= ~(1 << 1);        // Set PE1 as input
            GPIO_PORTE_DEN_R &= ~(1 << 1);        // Disable digital function on PE1
            GPIO_PORTE_AMSEL_R |= (1 << 1);      // Enable analog function on PE1
        break;
        case ADC_CHANNEL_3:     // PE0
            GPIO_PORTE_AFSEL_R |= (1 << 0);      // Enable alternate function on PE0
            GPIO_PORTE_DIR_R &= ~(1 << 0);        // Set PE0 as input
            GPIO_PORTE_DEN_R &= ~(1 << 0);        // Disable digital function on PE0
            GPIO_PORTE_AMSEL_R |= (1 << 0);      // Enable analog function on PE0
        break;
        case ADC_CHANNEL_4:     // PD3
            GPIO_PORTD_AFSEL_R |= (1 << 3);      // Enable alternate function on PD3
            GPIO_PORTD_DIR_R &= ~(1 << 3);        // Set PD3 as input
            GPIO_PORTD_DEN_R &= ~(1 << 3);        // Disable digital function on PD3
            GPIO_PORTD_AMSEL_R |= (1 << 3);      // Enable analog function on PD3
        break;
        case ADC_CHANNEL_5:     // PD2
            GPIO_PORTD_AFSEL_R |= (1 << 2);      // Enable alternate function on PD2
            GPIO_PORTD_DIR_R &= ~(1 << 2);        // Set PD2 as input
            GPIO_PORTD_DEN_R &= ~(1 << 2);        // Disable digital function on PD2
            GPIO_PORTD_AMSEL_R |= (1 << 2);      // Enable analog function on PD2
        break;
        case ADC_CHANNEL_6:     // PD1
            GPIO_PORTD_AFSEL_R |= (1 << 1);      // Enable alternate function on PD1
            GPIO_PORTD_DIR_R &= ~(1 << 1);        // Set PD1 as input
            GPIO_PORTD_DEN_R &= ~(1 << 1);        // Disable digital function on PD1
            GPIO_PORTD_AMSEL_R |= (1 << 1);      // Enable analog function on PD1
        break;
        case ADC_CHANNEL_7:     // PD0
            GPIO_PORTD_AFSEL_R |= (1 << 0);      // Enable alternate function on PD0
            GPIO_PORTD_DIR_R &= ~(1 << 0);        // Set PD0 as input
            GPIO_PORTD_DEN_R &= ~(1 << 0);        // Disable digital function on PD0
            GPIO_PORTD_AMSEL_R |= (1 << 0);      // Enable analog function on PD0
        break;
        case ADC_CHANNEL_8:     // PE5
            GPIO_PORTE_AFSEL_R |= (1 << 5);      // Enable alternate function on PE5
            GPIO_PORTE_DIR_R &= ~(1 << 5);        // Set PE5 as input
            GPIO_PORTE_DEN_R &= ~(1 << 5);        // Disable digital function on PE5
            GPIO_PORTE_AMSEL_R |= (1 << 5);      // Enable analog function on PE5
        break;
        case ADC_CHANNEL_9:     // PE4
            GPIO_PORTE_AFSEL_R |= (1 << 4);      // Enable alternate function on PE4
            GPIO_PORTE_DIR_R &= ~(1 << 4);        // Set PE4 as input
            GPIO_PORTE_DEN_R &= ~(1 << 4);        // Disable digital function on PE4
            GPIO_PORTE_AMSEL_R |= (1 << 4);      // Enable analog function on PE4
        break;
        case ADC_CHANNEL_10:    // PB4
            GPIO_PORTB_AFSEL_R |= (1 << 4);      // Enable alternate function on PB4
            GPIO_PORTB_DIR_R &= ~(1 << 4);        // Set PB4 as input
            GPIO_PORTB_DEN_R &= ~(1 << 4);        // Disable digital function on PB4
            GPIO_PORTB_AMSEL_R |= (1 << 4);      // Enable analog function on PB4
        break;
        case ADC_CHANNEL_11:    // PB5
            GPIO_PORTB_AFSEL_R |= (1 << 5);      // Enable alternate function on PB5
            GPIO_PORTB_DIR_R &= ~(1 << 5);        // Set PB5 as input
            GPIO_PORTB_DEN_R &= ~(1 << 5);        // Disable digital function on PB5
            GPIO_PORTB_AMSEL_R |= (1 << 5);      // Enable analog function on PB5
        break;
        case ADC_TEMPSENSOR:    // Internal temperature sensor
        break;
        default:                // Invalid channel
            return ADC_STATUS_INVALID_CHANNEL;
    }
    return ADC_STATUS_SUCCESS;
}

/**
 * @brief Configure GPIO clock for ADC input
 *
 * @param channel ADC channel to configure GPIO port clock
 * @return ADC_Status_t status code
 */
static ADC_Status_t ADC_EnableGPIOPortClock(ADC_Channel_t channel)
{

    switch(channel) {
        case ADC_CHANNEL_0: // PE3
        case ADC_CHANNEL_1: // PE2
        case ADC_CHANNEL_2: // PE1
        case ADC_CHANNEL_3: // PE0
        case ADC_CHANNEL_8: // PE5
        case ADC_CHANNEL_9: // PE4
            SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R4; // Enable clock for Port E
            while((SYSCTL_PRGPIO_R & SYSCTL_PRGPIO_R4) == 0); // Wait until Port E is ready
            break;
        case ADC_CHANNEL_4: // PD3
        case ADC_CHANNEL_5: // PD2
        case ADC_CHANNEL_6: // PD1
        case ADC_CHANNEL_7: // PD0
            SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R3; // Enable clock for Port D
            while((SYSCTL_PRGPIO_R & SYSCTL_PRGPIO_R3) == 0); // Wait until Port D is ready
            break;
        case ADC_CHANNEL_10: // PB4
        case ADC_CHANNEL_11: // PB5
            SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R1; // Enable clock for Port B
            while((SYSCTL_PRGPIO_R & SYSCTL_PRGPIO_R1) == 0); // Wait until Port B is ready
            break;
        case ADC_TEMPSENSOR: // Internal temperature sensor
            // No GPIO port clock needed for internal temperature sensor
            break;
        default:                // Invalid channel
            return ADC_STATUS_INVALID_CHANNEL;
    }
    return ADC_STATUS_SUCCESS;
}

/**
 * @brief Configure ADC clock for ADC input
 *
 * @param channel ADC channel to configure ADC port clock
 * @return ADC_Status_t status code
 */
static ADC_Status_t ADC_EnableADCPortClock(ADC_Module_t module)
{

    switch(module) {
        case ADC_MODULE_0:
            SYSCTL_RCGCADC_R |= SYSCTL_RCGCADC_R0; // Enable clock for ADC0
            while((SYSCTL_PRADC_R & SYSCTL_PRADC_R0) == 0); // Wait until ADC0 is ready
            break;
        case ADC_MODULE_1:
            SYSCTL_RCGCADC_R |= SYSCTL_RCGCADC_R1; // Enable clock for ADC1
            while((SYSCTL_PRADC_R & SYSCTL_PRADC_R1) == 0); // Wait until ADC1 is ready
            break;
        default:                // Invalid module
            return ADC_STATUS_INVALID_MODULE;
    }
    return ADC_STATUS_SUCCESS;
}

/**
 * @brief Configure ADC Sequencer
 *
 * @param handle Pointer to ADC handle structure and set the sequencer configuration
 * @return ADC_Status_t status code
 */
static ADC_Status_t ADC_ConfigureSequencer(ADC_Handle_t* handle)
{
    // Check if Handle exist
    if(!ADC_IsValidHandle(handle))
    {
        return ADC_STATUS_ERROR;
    }

    ADC_Status_t status;
    switch(handle->module) {
        case ADC_MODULE_0:
            // Disable sequencer before configuration
            ADC0_ACTSS_R &= ~(1 << handle->sequencer);

            // Set Sample Phase Control
            status = ADC_ConfigureSamplePhase(handle);
            if(status != ADC_STATUS_SUCCESS) {
                return status;
            }

            // Set Hardware Averaging
            status = ADC_ConfigureAveraging(handle);
            if(status != ADC_STATUS_SUCCESS) {
                return status;
            }

            // Configure sequencer trigger event
            ADC0_EMUX_R &= ~(0xF << (handle->sequencer * 4)); // Clear trigger event bits
            ADC0_EMUX_R |= (handle->config.event << (handle->sequencer * 4)); // Set trigger event

            // Select ADC channel for the sequencer
            switch(handle->sequencer) {
                case ADC_SEQUENCER_0:
                    ADC0_SSMUX0_R = handle->channel; // Set channel for sequencer 0
                    break;
                case ADC_SEQUENCER_1:
                    ADC0_SSMUX1_R = handle->channel; // Set channel for sequencer 1
                    break;
                case ADC_SEQUENCER_2:
                    ADC0_SSMUX2_R = handle->channel; // Set channel for sequencer 2
                    break;
                case ADC_SEQUENCER_3:
                    ADC0_SSMUX3_R = handle->channel; // Set channel for sequencer 3
                    break;
                default:
                    return ADC_STATUS_INVALID_SEQUENCER;
            }

            // Select ADC Configuration for Sample Sequence Control
            switch(handle->sequencer) {
                case ADC_SEQUENCER_0:
                    ADC0_SSCTL0_R &= ~(ADC_SSCTL0_D0 | ADC_SSCTL0_END0 | ADC_SSCTL0_IE0 | ADC_SSCTL0_TS0); // Clear existing bits
                    ADC0_SSCTL0_R |= (ADC_SSCTL0_END0 | ADC_SSCTL0_IE0); // Set interrupt enable and end of sequence
                    break;
                case ADC_SEQUENCER_1:
                    ADC0_SSCTL1_R &= ~(ADC_SSCTL1_D0 | ADC_SSCTL1_END0 | ADC_SSCTL1_IE0 | ADC_SSCTL1_TS0); // Clear existing bits
                    ADC0_SSCTL1_R |= (ADC_SSCTL1_END0 | ADC_SSCTL1_IE0); // Set interrupt enable and end of sequence
                    break;
                case ADC_SEQUENCER_2:
                    ADC0_SSCTL2_R &= ~(ADC_SSCTL2_D0 | ADC_SSCTL2_END0 | ADC_SSCTL2_IE0 | ADC_SSCTL2_TS0); // Clear existing bits
                    ADC0_SSCTL2_R |= (ADC_SSCTL2_END0 | ADC_SSCTL2_IE0); // Set interrupt enable and end of sequence
                    break;
                case ADC_SEQUENCER_3:
                    ADC0_SSCTL3_R &= ~(ADC_SSCTL3_D0 | ADC_SSCTL3_END0 | ADC_SSCTL3_IE0 | ADC_SSCTL3_TS0); // Clear existing bits
                    ADC0_SSCTL3_R |= (ADC_SSCTL3_END0 | ADC_SSCTL3_IE0); // Set interrupt enable and end of sequence
                    break;
                default:
                    return ADC_STATUS_INVALID_SEQUENCER;
            }

            // Configure sequencer priority
            //ADC0_SSPRI_R &= ~(0xF << (handle->sequencer * 4)); // Clear priority bits
            //ADC0_SSPRI_R |= (handle->config.priority << (handle->sequencer * 4)); // Set priority
            
            // Enable sequencer interrupt if required
            //if(handle->config.InterruptEnable) {
            //    ADC0_IM_R |= (1 << handle->sequencer); // Enable interrupt
            //} else {
            //    ADC0_IM_R &= ~(1 << handle->sequencer); // Disable interrupt
            //}
            
            // Re-enable sequencer after configuration
            ADC0_ACTSS_R |= (1 << handle->sequencer);
            break;
        case ADC_MODULE_1:
            // Disable sequencer before configuration
            ADC1_ACTSS_R &= ~(1 << handle->sequencer);

            // Set Sample Phase Control
            status = ADC_ConfigureSamplePhase(handle);
            if(status != ADC_STATUS_SUCCESS) {
                return status;
            }

            // Set Hardware Averaging
            status = ADC_ConfigureAveraging(handle);
            if(status != ADC_STATUS_SUCCESS) {
                return status;
            }

            // Configure sequencer trigger event
            ADC1_EMUX_R &= ~(0xF << (handle->sequencer * 4)); // Clear trigger event bits
            ADC1_EMUX_R |= (handle->config.event << (handle->sequencer * 4)); // Set trigger event



            // Select ADC channel for the sequencer and 
            switch(handle->sequencer) {
                case ADC_SEQUENCER_0:
                    ADC1_SSMUX0_R = handle->channel; // Set channel for sequencer 0
                    break;
                case ADC_SEQUENCER_1:
                    ADC1_SSMUX1_R = handle->channel; // Set channel for sequencer 1
                    break;
                case ADC_SEQUENCER_2:
                    ADC1_SSMUX2_R = handle->channel; // Set channel for sequencer 2
                    break;
                case ADC_SEQUENCER_3:
                    ADC1_SSMUX3_R = handle->channel; // Set channel for sequencer 3
                    break;
                default:
                    return ADC_STATUS_INVALID_SEQUENCER;
            }

            // Select ADC Configuration for Sample Sequence Control
            switch(handle->sequencer) {
                case ADC_SEQUENCER_0:
                    ADC1_SSCTL0_R &= ~(ADC_SSCTL0_D0 | ADC_SSCTL0_END0 | ADC_SSCTL0_IE0 | ADC_SSCTL0_TS0); // Clear existing bits
                    ADC1_SSCTL0_R |= (ADC_SSCTL0_END0 | ADC_SSCTL0_IE0); // Set interrupt enable and end of sequence
                    break;
                case ADC_SEQUENCER_1:
                    ADC1_SSCTL1_R &= ~(ADC_SSCTL1_D0 | ADC_SSCTL1_END0 | ADC_SSCTL1_IE0 | ADC_SSCTL1_TS0); // Clear existing bits
                    ADC1_SSCTL1_R |= (ADC_SSCTL1_END0 | ADC_SSCTL1_IE0); // Set interrupt enable and end of sequence
                    break;
                case ADC_SEQUENCER_2:
                    ADC1_SSCTL2_R &= ~(ADC_SSCTL2_D0 | ADC_SSCTL2_END0 | ADC_SSCTL2_IE0 | ADC_SSCTL2_TS0); // Clear existing bits
                    ADC1_SSCTL2_R |= (ADC_SSCTL2_END0 | ADC_SSCTL2_IE0); // Set interrupt enable and end of sequence
                    break;
                case ADC_SEQUENCER_3:
                    ADC1_SSCTL3_R &= ~(ADC_SSCTL3_D0 | ADC_SSCTL3_END0 | ADC_SSCTL3_IE0 | ADC_SSCTL3_TS0); // Clear existing bits
                    ADC1_SSCTL3_R |= (ADC_SSCTL3_END0 | ADC_SSCTL3_IE0); // Set interrupt enable and end of sequence
                    break;
                default:
                    return ADC_STATUS_INVALID_SEQUENCER;
            }

            // Configure sequencer priority
            //ADC1_SSPRI_R &= ~(0xF << (handle->sequencer * 4)); // Clear priority bits
            //ADC1_SSPRI_R |= (handle->config.priority << (handle->sequencer * 4)); // Set priority
            
            // Enable sequencer interrupt if required
            //if(handle->config.InterruptEnable) {
            //    ADC1_IM_R |= (1 << handle->sequencer); // Enable interrupt
            //} else {
            //    ADC1_IM_R &= ~(1 << handle->sequencer); // Disable interrupt
            //}

            // Re-enable sequencer after configuration
            ADC1_ACTSS_R |= (1 << handle->sequencer);
            break;
    }
    return ADC_STATUS_SUCCESS;
}

/**
 * @brief Configure ADC Sample Phase
 *
 * @param handle Pointer to ADC handle structure and set the sample phase configuration
 * @return ADC_Status_t status code
 */
static ADC_Status_t ADC_ConfigureSamplePhase(ADC_Handle_t* handle)
{
    switch(handle->module) {
        case ADC_MODULE_0:
            ADC0_SPC_R = handle->config.phase;
            break;
        case ADC_MODULE_1:
            ADC1_SPC_R = handle->config.phase;
            break;
        default:
            return ADC_STATUS_INVALID_MODULE;
    }
    return ADC_STATUS_SUCCESS;
}


/**
 * @brief Configure ADC Hardware Averaging
 *
 * @param handle Pointer to ADC handle structure and set the averaging configuration
 * @return ADC_Status_t status code
 */
static ADC_Status_t ADC_ConfigureAveraging(ADC_Handle_t* handle)
{
    switch(handle->module) {
        case ADC_MODULE_0:
            ADC0_SAC_R = handle->config.averaging;
            break;
        case ADC_MODULE_1:
            ADC1_SAC_R = handle->config.averaging;
            break;
        default:
            return ADC_STATUS_INVALID_MODULE;
    }
    return ADC_STATUS_SUCCESS;
}

const ADC_Interface_t ADC_API = {
    .Init = ADC_Init,
    .DeInit = ADC_DeInit,
    .ReadPin = ADC_ReadPin

    // Other function pointers can be added here
};

