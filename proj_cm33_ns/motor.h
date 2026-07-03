/******************************************************************************
* File Name: motor.h
*
* Description: This file contains configuration parameters for configuring the
*              haptic motor.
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
* Include guard
*******************************************************************************/
#ifndef MOTOR_H_
#define MOTOR_H_

// Macros for haptic motor operation
#define CMD_TO_CMD_DELAY           (1000UL)

#define TX_PACKET_INIT_POS         (0UL)
#define TX_PACKET_CMD_POS          (1UL)
#define STS_CMD_DONE               (0x00UL)
#define STS_CMD_FAIL               (0xFFUL)
#define TX_PACKET_SIZE             (2UL)
#define TX_WRITE_PACKET_SIZE       (2UL)
#define I2C_SUCCESS                (0UL)
#define I2C_FAILURE                (1UL)
#define TX_WRITE_READ_TIMEOUT      (0UL)
#define SIZE_VALUE_ZERO            (0UL)
#define SIZE_VALUE_ONE             (1UL)

#define BUFFER_INIT_VAL            (0UL)
#define BUFFER_SIZE_INIT_VAL       (0UL)
#define CM55_BOOT_WAIT_TIME_USEC   (10U) // The timeout value in microsecond used to wait for core to be booted
#define NUMBER_OF_MOTORS           (1U) // The number of haptic motors connected to the board.

/*******************************************************************************
 * Variables
*******************************************************************************/
typedef struct{ // Creates an motor struct
  int address;
  int vibration_code;
} Motor_struct;
extern Motor_struct motors[NUMBER_OF_MOTORS];

/*******************************************************************************
 * Function Prototypes
*******************************************************************************/
void start_motor(int motor_index);
void motor_init(int motor_index);
void test_all(int motor_index);
void update_pattern(int motor_index, int new_pattern);
void turn_green(void);
void turn_yellow(void);
void turn_red(void);

#endif