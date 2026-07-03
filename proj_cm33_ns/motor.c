/******************************************************************************
 * File Name: motor.c
 *
 * Description: This file contains necessary functions to activate the haptic motor
 *              after recieving a POST command from html web page.
 *
 ********************************************************************************
 * (c) 2024-2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 * This software, associated documentation and materials ("Software") is
 * owned by Infineon Technologies AG or one of its affiliates ("Infineon")
 * and is protected by and subject to worldwide patent protection, worldwide
 * copyright laws, and international treaty provisions. Therefore, you may use
 * this Software only as provided in the license agreement accompanying the
 * software package from which you obtained this Software. If no license
 * agreement applies, then any use, reproduction, modification, translation, or
 * compilation of this Software is prohibited without the express written
 * permission of Infineon.
 *
 * Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE
 * IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
 * INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF
 * THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A
 * SPECIFIC USE/PURPOSE OR MERCHANTABILITY.
 * Infineon reserves the right to make changes to the Software without notice.
 * You are responsible for properly designing, programming, and testing the
 * functionality and safety of your intended application of the Software, as
 * well as complying with any legal requirements related to its use. Infineon
 * does not guarantee that the Software will be free from intrusion, data theft
 * or loss, or other breaches ("Security Breaches"), and Infineon shall have
 * no liability arising out of any Security Breaches. Unless otherwise
 * explicitly approved by Infineon, the Software may not be used in any
 * application where a failure of the Product or any consequences of the use
 * thereof can reasonably be expected to result in personal injury.
 *******************************************************************************/

 /*******************************************************************************
* Header Files
*******************************************************************************/
#include "cybsp.h"
#include "cycfg_peripherals.h"
#include "web_server.h"
#include "retarget_io_init.h"

/*******************************************************************************
 * Variables for haptic motor operation
 ********************************************************************************/
uint32_t status_haptic;

cy_stc_scb_i2c_context_t CYBSP_I2C_CONTROLLER_context;
uint8_t  buffer_haptic[TX_PACKET_SIZE] = {BUFFER_INIT_VAL}; // Array to store the values needed for I2C communication
uint8_t size_haptic; // Keeps track of the number of bytes to be sent or received
uint8_t *data_haptic; // Pointer to the data to be sent or received (including the register address)
uint8_t cmd = CYBSP_LED_STATE_ON;
Motor_struct motors[NUMBER_OF_MOTORS]; // Creating an array of motors

#if (CY_CFG_PWR_SYS_IDLE_MODE == CY_CFG_PWR_MODE_DEEPSLEEP)

/* PWM Context for SysPm Callback */
mtb_syspm_tcpwm_deepsleep_context_t PWM1dscontext =
{
    .channelNum = CYBSP_PWM_LED_CTRL_NUM,
};

/* SysPm callback parameter structure for PWM_1 */
static cy_stc_syspm_callback_params_t PWM1DSParams =
{
        .context   = &PWM1dscontext,
        .base      = CYBSP_PWM_LED_CTRL_HW
};

/* SysPm callback structure for PWM_1 */
static cy_stc_syspm_callback_t PWM1DeepSleepCallbackHandler =
{
    .callback           = &mtb_syspm_tcpwm_deepsleep_callback,
    .skipMode           = CY_SYSPM_SKIP_CHECK_FAIL | CY_SYSPM_SKIP_CHECK_READY,
    .type               = CY_SYSPM_DEEPSLEEP,
    .callbackParams     = &PWM1DSParams,
    .prevItm            = NULL,
    .nextItm            = NULL,
    .order              = SYSPM_CALLBACK_ORDER
};

#endif /*CY_CFG_PWR_SYS_IDLE_MODE == CY_CFG_PWR_MODE_DEEPSLEEP) */

/*******************************************************************************
* Function Name: I2C_controller_write
********************************************************************************
* Summary:
*    1. This function configures and initializes the I2C bus.
*    2. It then sends the data to the target device over the I2C bus.
*
* Parameters:
*  int motor_address - The address of the motor driver to send data to
*
* Return:
*  uint32_t
*
*******************************************************************************/
uint32_t I2C_controller_write(int motor_address)
{
    size_haptic = TX_WRITE_PACKET_SIZE;
    data_haptic = &buffer_haptic[TX_PACKET_INIT_POS];
    cy_en_scb_i2c_status_t status_haptic = CY_SCB_I2C_SUCCESS;

    /* Controller send start command */
    if (CYBSP_I2C_CONTROLLER_context.state == CY_SCB_I2C_IDLE)
    {
        status_haptic = Cy_SCB_I2C_MasterSendStart(CYBSP_I2C_CONTROLLER_HW,
            motor_address, CY_SCB_I2C_WRITE_XFER, TX_WRITE_READ_TIMEOUT,
            &CYBSP_I2C_CONTROLLER_context);
    }
    else
    {
        status_haptic = Cy_SCB_I2C_MasterSendReStart(CYBSP_I2C_CONTROLLER_HW,
            motor_address, CY_SCB_I2C_WRITE_XFER, TX_WRITE_READ_TIMEOUT,
            &CYBSP_I2C_CONTROLLER_context);
    }

    if (CY_SCB_I2C_SUCCESS == status_haptic)
    {
        while (SIZE_VALUE_ZERO < size_haptic)
        {
            /* Controller write byte command */
            status_haptic = Cy_SCB_I2C_MasterWriteByte(CYBSP_I2C_CONTROLLER_HW, *data_haptic,
                     TX_WRITE_READ_TIMEOUT, &CYBSP_I2C_CONTROLLER_context);

            if (CY_SCB_I2C_SUCCESS != status_haptic)
            {
                break;
            }
            --size_haptic;
            ++data_haptic;
        }
    }

    /* Controller send stop command */
    Cy_SCB_I2C_MasterSendStop(CYBSP_I2C_CONTROLLER_HW,TX_WRITE_READ_TIMEOUT,
            &CYBSP_I2C_CONTROLLER_context);

    return status_haptic;
}

/*******************************************************************************
* Function Name: I2C_register_read
********************************************************************************
* Summary:
*    1. This function configures and initializes the I2C bus.
*    2. It then reads data from the target device over the I2C bus, at the input register address.
*
* Parameters:
*  uint32_t reg_addr - The address of the register to read from
*  int motor_address - The address of the motor driver to read from
*
* Return:
*  uint32_t
*
*******************************************************************************/
uint32_t I2C_register_read(uint32_t reg_addr, int motor_address)
{
    cy_en_scb_i2c_command_t ack = CY_SCB_I2C_NAK;
    cy_en_scb_i2c_status_t status_haptic = CY_SCB_I2C_SUCCESS;
    data_haptic = &buffer_haptic[TX_PACKET_INIT_POS];

    if (CYBSP_I2C_CONTROLLER_context.state == CY_SCB_I2C_IDLE)
    {
        status_haptic = Cy_SCB_I2C_MasterSendStart(CYBSP_I2C_CONTROLLER_HW,
            motor_address, CY_SCB_I2C_WRITE_XFER, TX_WRITE_READ_TIMEOUT,
            &CYBSP_I2C_CONTROLLER_context);
    }
    else
    {
        status_haptic = Cy_SCB_I2C_MasterSendReStart(CYBSP_I2C_CONTROLLER_HW,
            motor_address, CY_SCB_I2C_WRITE_XFER, TX_WRITE_READ_TIMEOUT,
            &CYBSP_I2C_CONTROLLER_context);
    }

    if (CY_SCB_I2C_SUCCESS == status_haptic)
    {
        status_haptic = Cy_SCB_I2C_MasterWriteByte(CYBSP_I2C_CONTROLLER_HW, reg_addr,
                     TX_WRITE_READ_TIMEOUT, &CYBSP_I2C_CONTROLLER_context);
    }
    
    if (CY_SCB_I2C_SUCCESS == status_haptic)
    {
        status_haptic = Cy_SCB_I2C_MasterSendReStart(CYBSP_I2C_CONTROLLER_HW,
            motor_address, CY_SCB_I2C_READ_XFER, TX_WRITE_READ_TIMEOUT,
            &CYBSP_I2C_CONTROLLER_context);
    }

    if (CY_SCB_I2C_SUCCESS == status_haptic)
    {
        status_haptic = Cy_SCB_I2C_MasterReadByte(CYBSP_I2C_CONTROLLER_HW,
                    ack,(uint8_t *)data_haptic,TX_WRITE_READ_TIMEOUT,
                    &CYBSP_I2C_CONTROLLER_context);
    }

    Cy_SCB_I2C_MasterSendStop(CYBSP_I2C_CONTROLLER_HW, TX_WRITE_READ_TIMEOUT,
                             &CYBSP_I2C_CONTROLLER_context);
    return status_haptic;
}

/*******************************************************************************
* Function Name: controller_init
********************************************************************************
* Summary:
*    1. This function configures and initializes the I2C controller.
*    2. It then initializes the I2C HAL object to enable CLIB support library 
*       to work with the provided I2C module.
*
* Parameters:
*  void
*
* Return:
*  uint32_t
*
*******************************************************************************/
uint32_t controller_init(void)
{
    printf(">> Configuring I2C controller.....\r\n");
    cy_en_scb_i2c_status_t initStatus = CY_SCB_I2C_SUCCESS;

    /* Initialize and enable the I2C in controller mode. */
    initStatus = Cy_SCB_I2C_Init(CYBSP_I2C_CONTROLLER_HW,
                 &CYBSP_I2C_CONTROLLER_config, &CYBSP_I2C_CONTROLLER_context);

    if(CY_SCB_I2C_SUCCESS != initStatus)
    {
        handle_app_error();
    }

    /* Enable I2C controller hardware. */
    Cy_SCB_I2C_Enable(CYBSP_I2C_CONTROLLER_HW);
    printf("Done\r\n\n");

    return I2C_SUCCESS;
}

/*******************************************************************************
* Function Name: turn_green
********************************************************************************
* Summary:
*    1. This function turns on the green LED.
*
* Parameters:
*  void
*
* Return:
*  void
*
*******************************************************************************/
void turn_green(void)
{
    Cy_GPIO_Set(GPIO_PRT16, 0u);
    Cy_GPIO_Clr(GPIO_PRT16, 1u);
    Cy_GPIO_Clr(GPIO_PRT16, 2u);
}

/*******************************************************************************
* Function Name: turn_yellow
********************************************************************************
* Summary:
*    1. This function turns on the yellow LED. (when the webpage is loading or
*       when the motor is called to start)
*
* Parameters:
*  void
*
* Return:
*  void
*
*******************************************************************************/
void turn_yellow(void)
{
    Cy_GPIO_Clr(GPIO_PRT16, 0u);
    Cy_GPIO_Set(GPIO_PRT16, 1u);
    Cy_GPIO_Clr(GPIO_PRT16, 2u);
}

/*******************************************************************************
* Function Name: turn_red
********************************************************************************
* Summary:
*    1. This function turns on the red LED.
*
* Parameters:
*  void
*
* Return:
*  void
*
*******************************************************************************/
void turn_red(void)
{
    Cy_GPIO_Clr(GPIO_PRT16, 0u);
    Cy_GPIO_Clr(GPIO_PRT16, 1u);
    Cy_GPIO_Set(GPIO_PRT16, 2u);
}

/*******************************************************************************
* Function Name: motor_init
********************************************************************************
* Summary:
*    1. This function configures and initializes the I2C motor driver.
*    2. As part of the initialization process, a calibration process is performed.
*
* Parameters:
*  int motor_index - The index of the motor to be initialized
*
* Return:
*  void
*
*******************************************************************************/
void motor_init(int motor_index)
{
    /*Initiate and enable controller SCB*/
    if(I2C_FAILURE == controller_init()) handle_app_error();

    int address = motors[motor_index].address;
    // Motor driver initialization: LRA mode, closed loop mode
    buffer_haptic[TX_PACKET_INIT_POS] = 0x1a;
    buffer_haptic[TX_PACKET_CMD_POS]  = 0xAA;
    if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
    // //1-5 & 7 for ERM motors, 6 for LRA motors
    buffer_haptic[TX_PACKET_INIT_POS] = 0x03;
    buffer_haptic[TX_PACKET_CMD_POS]  = 0x06;
    if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();

    // Start a calibration process
    buffer_haptic[TX_PACKET_INIT_POS] = 0x01;
    buffer_haptic[TX_PACKET_CMD_POS]  = 0x07;
    if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
    // Set the rated voltage to 117 V decimal
    buffer_haptic[TX_PACKET_INIT_POS] = 0x16;
    buffer_haptic[TX_PACKET_CMD_POS]  = 0x75;
    if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
    // Set the clam voltage to 200 V decimal
    buffer_haptic[TX_PACKET_INIT_POS] = 0x17;
    buffer_haptic[TX_PACKET_CMD_POS]  = 0xC8;
    if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
    // Change the auto call time to 3 from 2
    if(I2C_FAILURE == I2C_register_read(0x1E, address)) handle_app_error();
    uint32_t value = buffer_haptic[TX_PACKET_INIT_POS];
    value |= (0x1 << 4);
    buffer_haptic[TX_PACKET_INIT_POS] = 0x1E;
    buffer_haptic[TX_PACKET_CMD_POS]  = value;
    if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
    // Change the drive time to 23
    if(I2C_FAILURE == I2C_register_read(0x1B, address)) handle_app_error();
    uint32_t value1 = buffer_haptic[TX_PACKET_INIT_POS];
    value1 |= (0x04);
    buffer_haptic[TX_PACKET_INIT_POS] = 0x1B;
    buffer_haptic[TX_PACKET_CMD_POS]  = value1;
    if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();

    // Turn on the calibration process
    buffer_haptic[TX_PACKET_INIT_POS] = 0x0c;
    buffer_haptic[TX_PACKET_CMD_POS]  = 0x01;
    if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
    if(I2C_FAILURE == I2C_register_read(0x0c, address)) handle_app_error();
    while(1 == buffer_haptic[TX_PACKET_INIT_POS])
    {
        if(I2C_FAILURE == I2C_register_read(0x0c, address)) handle_app_error();
    }

    if(I2C_FAILURE == I2C_register_read(0x00, address)) handle_app_error();
    if ((buffer_haptic[TX_PACKET_INIT_POS] | 0xf7) == 0xf7){
        printf("Calibration of motor %d was successful.\n", motor_index + 1);
        turn_green();
        Cy_SysLib_Delay(5000);
        turn_red();
    }
    else
    {
        printf("Calibration of motor %d failed.\n", motor_index + 1);
        while(1);
    }

    // Internal trigger input mode -- Must use the GO() function to trigger playback
    buffer_haptic[TX_PACKET_INIT_POS] = 0x01;
    buffer_haptic[TX_PACKET_CMD_POS]  = 0x00;
    if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
}

/********************************************************************************
 * Function Name: start_motor
 ********************************************************************************
 * Summary:
 *  The function starts the haptic motor with the vibration code stored in the
 *  motors array.
 *
 * Parameters:
 *  int motor_index - The index of the motor to be started
 *
 * Return:
 *  void
 *
 *******************************************************************************/
void start_motor(int motor_index)
{
    int address = motors[motor_index].address;

    switch (motors[motor_index].vibration_code){
        case 1:
            buffer_haptic[TX_PACKET_INIT_POS] = 0x04; // Normal pattern
            buffer_haptic[TX_PACKET_CMD_POS]  = 108; // Transition Ramp Up Medium Smooth 1 – 0 to 50%
            if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
            buffer_haptic[TX_PACKET_INIT_POS] = 0x05;
            buffer_haptic[TX_PACKET_CMD_POS]  = 49; // Buzz 3 – 60%
            if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
            buffer_haptic[TX_PACKET_INIT_POS] = 0x06;
            buffer_haptic[TX_PACKET_CMD_POS]  = 96; // Transition Ramp Down Medium Smooth 1 – 50 to 0%
            if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
            break;
        case 2:
            buffer_haptic[TX_PACKET_INIT_POS] = 0x04; // Strong pattern
            buffer_haptic[TX_PACKET_CMD_POS]  = 88; // Transition Ramp Up Long Sharp 1 – 0 to 100%
            if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
            buffer_haptic[TX_PACKET_INIT_POS] = 0x05;
            buffer_haptic[TX_PACKET_CMD_POS]  = 47; // Buzz 1 – 100%
            if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
            buffer_haptic[TX_PACKET_INIT_POS] = 0x06;
            buffer_haptic[TX_PACKET_CMD_POS]  = 76; // Transition Ramp Down Long Sharp 1 – 100 to 0%
            if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
            break;
        case 3:
            buffer_haptic[TX_PACKET_INIT_POS] = 0x04; // Soft pattern
            buffer_haptic[TX_PACKET_CMD_POS]  = 110; // Transition Ramp Up Short Smooth 1 – 0 to 50%
            if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
            buffer_haptic[TX_PACKET_INIT_POS] = 0x05;
            buffer_haptic[TX_PACKET_CMD_POS]  = 50; // Buzz 4 – 40%
            if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
            buffer_haptic[TX_PACKET_INIT_POS] = 0x06;
            buffer_haptic[TX_PACKET_CMD_POS]  = 98; // Transition Ramp Down Short Smooth 1 – 50 to 0%
            if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
            break;
    }
    buffer_haptic[TX_PACKET_INIT_POS] = 0x07;
    buffer_haptic[TX_PACKET_CMD_POS]  = 0;
    if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();

    // Set the go register
    buffer_haptic[TX_PACKET_INIT_POS] = 0x0C;
    buffer_haptic[TX_PACKET_CMD_POS]  = 0x01;
    if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
    printf("Waveforms Activated! The motor %d is activated using the vibration code %d\n", motor_index, motors[motor_index].vibration_code);
}

/*******************************************************************************
* Function Name: test_all
********************************************************************************
* Summary:
*    1. This function loads all the waveforms for the specified motor.
*
* Parameters:
*  int motor_index - The index of the motor to be tested
*
* Return:
*  void
*
*******************************************************************************/
void test_all(int motor_index)
{
    int address = motors[motor_index].address;

    printf("Beginning the testing of motor %d!\n", motor_index + 1);
    for (int i = 1; i <= 113; i += 7)
    {
        for (int index = 0; index < 7; index++)
        {
            buffer_haptic[TX_PACKET_INIT_POS] = 0x04 + index;
            buffer_haptic[TX_PACKET_CMD_POS]  = i + index;
            if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
        }
        buffer_haptic[TX_PACKET_INIT_POS] = 0x0B;
        buffer_haptic[TX_PACKET_CMD_POS]  = 0;
        if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();

        printf("Starting waveforms between %d to %d!\n", i, i + 6);
        // Set the go register
        buffer_haptic[TX_PACKET_INIT_POS] = 0x0C;
        buffer_haptic[TX_PACKET_CMD_POS]  = 0x01;
        if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();

        // Delay based on whether the go register is 1
        if(I2C_FAILURE == I2C_register_read(0x0c, address)) handle_app_error();
        while(1 == buffer_haptic[TX_PACKET_INIT_POS])
        {
            if(I2C_FAILURE == I2C_register_read(0x0c, address)) handle_app_error();
        }
        
        // Give delay between commands
        Cy_SysLib_Delay(CMD_TO_CMD_DELAY);
    }

    // Load the remaining patterns up to 123
    for (int i = 120; i <= 123; i++){
        buffer_haptic[TX_PACKET_INIT_POS] = 0x04 + i - 120;
        buffer_haptic[TX_PACKET_CMD_POS]  = i;
        if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();
    }
    buffer_haptic[TX_PACKET_INIT_POS] = 0x08;
    buffer_haptic[TX_PACKET_CMD_POS]  = 0;
    if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();

    printf("Starting the last waveforms between 120 to 123!\n");
    // Set the go register
    buffer_haptic[TX_PACKET_INIT_POS] = 0x0C;
    buffer_haptic[TX_PACKET_CMD_POS]  = 0x01;
    if(I2C_FAILURE == I2C_controller_write(address)) handle_app_error();

}

/*******************************************************************************
* Function Name: update_pattern
********************************************************************************
* Summary:
*    1. This function updates the vibration pattern for the specified motor.
*
* Parameters:
*  int motor_index - The index of the motor for which to update the pattern
*  int new_pattern - The new vibration pattern to set
*
* Return:
*  void
*
*******************************************************************************/
void update_pattern(int motor_index, int new_pattern)
{
    motors[motor_index].vibration_code = new_pattern;
    printf("Pattern updated for motor %d, to %d!\n", motor_index + 1, new_pattern);
}