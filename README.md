# PSOC&trade; Edge MCU: Wi-Fi web server

This code example demonstrates Wi-Fi provisioning via a SoftAP and setting up a web server using the PSOC&trade; Edge MCU with AIROC&trade; CYW55513 Wi-Fi & Bluetooth&reg; combo chip.

In this example, the PSOC&trade; Edge MCU device is configured in AP (Access Point)+STA (Station) concurrent mode. It starts an HTTP (Hypertext Transfer Protocol) web server while in AP+STA concurrent mode and hosts an HTTP web page. The kit can be connected to the desired Wi-Fi network using the credentials entered via this HTTP web page. After connecting to the specified Wi-Fi network, the device is reconfigured to start a new HTTP web server. The new web server displays the buttons to change the brightness of an LED from a web page. It also uses CapSense buttons and Slider to control the brightness of an LED.

This code example has a three project structure: CM33 secure, CM33 non-secure, and CM55 projects. All three projects are programmed to the external QSPI flash and executed in Execute in Place (XIP) mode. Extended boot launches the CM33 secure project from a fixed location in the external flash, which then configures the protection settings and launches the CM33 non-secure application. Additionally, CM33 non-secure application enables CM55 CPU and launches the CM55 application.

[View this README on GitHub.](https://github.com/Infineon/mtb-example-psoc-edge-wifi-web-server)

[Provide feedback on this code example.](https://yourvoice.infineon.com/jfe/form/SV_1NTns53sK2yiljn?Q_EED=eyJVbmlxdWUgRG9jIElkIjoiQ0UyNDA0ODIiLCJTcGVjIE51bWJlciI6IjAwMi00MDQ4MiIsIkRvYyBUaXRsZSI6IlBTT0MmdHJhZGU7IEVkZ2UgTUNVOiBXaS1GaSB3ZWIgc2VydmVyIiwicmlkIjoic25laGEuc2FyYXZhbmFrdW1hckBpbmZpbmVvbi5jb20iLCJEb2MgdmVyc2lvbiI6IjIuMy4wIiwiRG9jIExhbmd1YWdlIjoiRW5nbGlzaCIsIkRvYyBEaXZpc2lvbiI6Ik1DRCIsIkRvYyBCVSI6IklDVyIsIkRvYyBGYW1pbHkiOiJQU09DIn0=)

See the [Design and implementation](docs/design_and_implementation.md) for the functional description of this code example.

> **Note**: 
> 1. This code example requires you to first program the PSOC&trade; 4000T CAPSENSE&trade; chip with the provided *.cyacd2* file using the DFU Host Tool before programming the PSOC&trade; Edge E84 MCU.
> 2. This is applicable only for PSOC&trade; Edge E84 Evaluation kit as PSOC&trade; Edge AI kit does not have CAPSENSE&trade; on board.

## Requirements

- [ModusToolbox&trade;](https://www.infineon.com/modustoolbox) v3.7 or later (tested with v3.7)
- Board support package (BSP) minimum required version: 1.0.0
- Programming language: C
- Associated parts: All [PSOC&trade; Edge MCU](https://www.infineon.com/products/microcontroller/32-bit-psoc-arm-cortex/32-bit-psoc-edge-arm) parts


## Supported toolchains (make variable 'TOOLCHAIN')

- GNU Arm&reg; Embedded Compiler v14.2.1 (`GCC_ARM`) – Default value of `TOOLCHAIN`
- Arm&reg; Compiler v6.22 (`ARM`)
- IAR C/C++ Compiler v9.50.2 (`IAR`)
- LLVM Embedded Toolchain for Arm&reg; v19.1.5 (`LLVM_ARM`)


## Supported kits (make variable 'TARGET')

- [PSOC&trade; Edge E84 Evaluation Kit](https://www.infineon.com/KIT_PSE84_EVAL) (`KIT_PSE84_EVAL_EPC2`) – Default value of `TARGET`
- [PSOC&trade; Edge E84 Evaluation Kit](https://www.infineon.com/KIT_PSE84_EVAL) (`KIT_PSE84_EVAL_EPC4`)
- [PSOC&trade; Edge E84 AI Kit](https://www.infineon.com/KIT_PSE84_AI) (`KIT_PSE84_AI`)


## Hardware setup

This example uses the board's default configuration. See the kit user guide to ensure that the board is configured correctly.

Ensure the following jumper and pin configuration on board.
- BOOT SW must be in the HIGH/ON position
- J20 and J21 must be in the tristate/not connected (NC) position

> **Note:** This hardware setup is not required for KIT_PSE84_AI.

## Software setup

See the [ModusToolbox&trade; tools package installation guide](https://www.infineon.com/ModusToolboxInstallguide) for information about installing and configuring the tools package.

Install a terminal emulator if you do not have one. Instructions in this document use [Tera Term](https://teratermproject.github.io/index-en.html).

This example requires no additional software or tools.


## Operation

See [Using the code example](docs/using_the_code_example.md) for instructions on creating a project, opening it in various supported IDEs, and performing tasks, such as building, programming, and debugging the application within the respective IDEs.

**Note**: The idle power mode configuration in the device configurator is set to CPU Sleep to enable LED blinking, which is controlled by PWMs. You can change the idle power mode to Deep Sleep to allow the device to enter Deep Sleep mode; however, this may affect PWM functionality.

1. Connect the board to your PC using the provided USB cable, which is connected through the KitProg3 USB connector

2. Program the PSOC&trade; 4000T CAPSENSE&trade; device by following the [Steps to Program PSOC&trade; 4000T using DFU Host Tool](#steps-to-program-psoc-4000t-using-the-dfu-host-tool) section
   
   **Note:** Once you program the application on PSOC&trade; 4000T CAPSENSE&trade; device, the program counter switches from bootloader to the application. If you need to program the PSOC&trade; 4000T CAPSENSE&trade; device using DFU Host Tool again, the program counter needs to be reset to the bootloader mode, allowing it to receive and install the new application. Refer to the instructions provided in the provided in the [Switching to Bootloader from the Application on PSOC&trade; 4000T CAPSENSE&trade; device](#switching-to-bootloader-from-the-application-on-psoc-4000t-capsense-device) section to switch back to bootloader. This is applicable only supported for PSOC&trade; Edge E84 Evaluation kit.

3. (Optional) Open *web_server.h* from the *proj_cm33_ns* folder and modify the `SOFTAP_SSID`, `SOFTAP_PASSWORD`, and `SOFTAP_SECURITY_TYPE` macros to the desired values for the SoftAP

   All possible security types are defined in the `cy_wcm_security_t` structure in the *cy_wcm.h* file

4. Modify the IP address assigned to the SoftAP by updating the value of the `SOFTAP_IP_ADDRESS` macro, which is defined in the *web_server.h* file

   For example, if you are assigning the SoftAP with the IP address `192.168.0.2`, update the macro as follows:
   ```
   #define SOFTAP_IP_ADDRESS             MAKE_IPV4_ADDRESS(192, 168, 0, 2)
   ```
> **Note:** Build the application if there are any changes made

5. Open a terminal program and select the KitProg3 COM port. Set the serial port parameters to 8N1 and 115200 baud

6. After programming, the application starts automatically. Confirm that "PSOC Edge MCU: Wi-Fi Web Server" is displayed on the UART terminal

   **Figure 1. Terminal output on program startup**

   ![](images/terminal-output.png)

7. Connect your PC to the SoftAP using the credentials updated in **Step 3**
8. Open the web browser of your choice and enter the URL `http://<IP address>:80`, where the IP address is the one that was updated in **Step 3**. This will open the home page for the web server application. This will look like the following:

   **Figure 2. Wi-Fi web server - home page**

   ![](images/web_server_homepage.png)

9. If the Wi-Fi network and its credentials are already known, enter those directly and click **Connect to Wi-Fi**. This sends an HTTP `POST` command to the server running on the kit. If the credentials entered by you are correct, you will be redirected to a page where you have options to return to the home page or display the device data as shown in **Figure 3**.

   **Figure 3. Connection to Wi-Fi success**

   ![](images/wifi_connect_success_response.png)

   If the credentials are incorrect, you will have only one option, that is to return back to the home page as shown in **Figure 4**

   **Figure 4. Connection to Wi-Fi failed**

   ![](images/wifi_connect_failed_response.png)

10. If the Wi-Fi APs are unknown, click **Scan for Wi-Fi Access Points** to perform a Wi-Fi scan to get the list of available APs. This action sends an HTTP `GET` command to the server running on the .
   This redirects to another web page which is populated with the list of available Wi-Fi APs. The list of available APs  is returned by the server as a response to the HTTP `GET` command. The web page will also contain a login form to enter Wi-Fi credentials. The web page will look like as shown in **Figure 5**

   **Figure 5. Available access points**

   ![](images/scan_ap_list.png)

> **Note:** Step 10 is required only if step 9 is not successful.

11. After the device is successfully connected to the network, click **Display Device Data**. This will redirect you to another web page, which provides instructions to follow the steps in the UART terminal to view the device data

   **Figure 6. Display device data - redirect web page**

   ![](images/device_data_redirect_page.png)


   **Figure 7. UART - instructions to view the device data**

   ![](images/device_data_uart_instructions.png)

12. Connect your PC to the same Wi-Fi access point (AP) whose credentials you entered in either **Step 9** or **Step 10**

13. Open the web browser of your choice and enter the URL `http://<IP address>:80`, where the IP address is the one that is displayed on the UART terminal. This will open the web page that displays the real-time device data

   **Figure 8. Device data - web page**

   ![](images/device_data_logger.png)

14. Perform one of the following to vary the brightness of the USER_LED3:
    - Click the **Increase**/**Decrease** button from the web page
    - Touch the CAPSENSE&trade; slider at different positions
    - Touch the CAPSENSE&trade; button (BTN1/BTN0)
    > **Note:** This is applicable only supported for PSOC&trade; Edge E84 Evaluation kit.


## Overview of PSOC&trade; 4000T CAPSENSE&trade;

The PSOC&trade; Edge E84 is connected to the I2C bus of the PSOC&trade; 4000T device. The psoc4-csd-button-slider.cyacd2 file, provided along with the code example, contains the code implementation that utilizes the CAPSENSE&trade; middleware library to retrieve the status of CAPSENSE&trade; buttons and sliders, which is then sent over EZI2C buffer1. Additionally, EZI2C buffer2 is configured to receive commands from the Bridge Control Panel, allowing for [Switch to the bootloader from the application on a PSOC&trade; 4000T CAPSENSE&trade; device](#switch-to-the-bootloader-from-the-application-on-a-psoc-4000t-capsense-device) device, in case reprogramming of the PSOC&trade; 4000T chip is necessary.


## Program a PSOC&trade; 4000T device using the DFU Host Tool

> **Note:** Ensure to erase the existing application on the PSOC&trade; Edge E84 MCU by following [Steps to erase the application on PSOC&trade; Edge E84 MCU](#erase-the-application-on-psoc-edge-e84-mcu) section if the existing application uses the default I2C lines (P8_0 and P8_1) before following these steps. This should be implemented to ensure that no other I2C communication is happening via the same I2C lines connected between the PSOC&trade; Edge E84 MCU and PSOC&trade; 4000T CAPSENSE&trade; MCU.

Before programming the main application to the PSOC&trade; Edge E84 MCU, program the PSOC&trade; 4000T CAPSENSE&trade; device, which is present on the PSOC&trade; Edge E84 MCU SOM. The PSOC&trade; Edge E84 Evaluation Kit has an onboard KitProg, which acts as the USB-to-I2C bridge and it is connected to the I2C bus of the PSOC&trade; 4000T device. Therefore, program the PSOC&trade; 4000T CAPSENSE&trade; device via the I2C lines connected to the KitProg using the DFU Host Tool.

Follow these steps for programming the PSOC&trade; 4000T using the DFU Host Tool.

1. Open Device Firmware Update Host Tool from the Quick Panel as shown in **Figure 9** or search for DFU Configurator Tool from the Search Panel

   **Figure 9. Open DFU Host Tool**

   ![](images/figure5.png)

2. Select the *psoc4-csd-button-slider.cyacd2* file provided along with the code example

3. Select the KitProg3 - I2C port from the list of **Ports** and provide the **I2C address** as **8** and select the **I2C Speed** as **400 kHz**. Ensure that no other serial terminal or port is opened. Here `0x08` is the I2C address provided in the bootloader

4. Click on **Program** icon to program the *.cyacd2* file into the PSOC&trade; 4000T CAPSENSE&trade; chip

   **Figure 10** shows the steps 2, 3, and 4

   **Figure 10. Program the application using DFU Host Tool**

   ![](images/figure6.png)


## Switch to the bootloader from the application on a PSOC&trade; 4000T CAPSENSE&trade; device

> **Note:** Ensure to erase the existing application on the PSOC&trade; Edge E84 MCU by following [Erase the application on PSOC&trade; Edge E84 MCU](#erase-the-application-on-psoc-edge-e84-mcu) section if the application uses the default I2C lines (P8_0 and P8_1) before following these steps. This should be implemented to ensure that no other I2C communication is happening via the same I2C lines connected between the PSOC&trade; Edge E84 MCU and PSOC&trade; 4000T CAPSENSE&trade; MCU.

Dynamic switching between the bootloader and the application is triggered by sending commands over I2C.

To send the commands, a USB-to-I2C bridge and a I2C serial terminal software like **Bridge Control Panel** (BCP) is used. BCP is included with the installation of [PSOC&trade; Programmer](https://www.infineon.com/cms/en/design-support/tools/programming-testing/psoc-programming-solutions/). The PSOC&trade; Edge E84 Evaluation kit has an onboard KitProg, which acts as the USB-to-I2C bridge and it is connected to the I2C bus of the PSOC&trade; 4000T device.

To switch to the bootloader while the application is running, follow these steps:

1. Open Bridge Control Panel and select the KitProg3 port from the "Connected I2C/SPI/Rx8 Ports tab
2. Select I2C from the Protocol tab
3. Enter the below command and click the send button

   > **Note:** `0x09` is the I2C address provided in the application to switch back to the bootloader<br>

   ```
   w 09 01 EA 17 p
   ```

   **Figure 11. BCP command**

   ![](images/figure7.png)


## Erase the application on PSOC&trade; Edge E84 MCU

1. Open the erase_app/common.sh file and modify the below details,
      - CM33_AP_SN=100D0F5102122400 . Update with the serial number of the device connected. To get the serial number of the connected device, Open modus-shell application ({ModusToolbox™ install directory}/tools_<version>/modus-shell/Cygwin.bat) and use the below command in Modus Shell.

   ```
   fw-loader --device-list
   ```
2. Make sure the path to the OpenOCD is correctly mentioned in the erase_app/common.sh file.

3. Open modus-shell application ({ModusToolbox™ install directory}/tools_<version>/modus-shell/Cygwin.bat) and navigate to the application_folder/erase_app and run the erase_smif.sh by entering `./erase_smif_epc2.sh` or `./erase_smif_epc4.sh` based on the BSP chosen to erase existing application in PSOC&trade; Edge MCU.


## Related resources

Resources  | Links
-----------|----------------------------------
Application notes  | [AN235935](https://www.infineon.com/AN235935) – Getting started with PSOC&trade; Edge E8 MCU on ModusToolbox&trade; software <br/> [AN236697](https://www.infineon.com/AN236697) - Getting started with PSOC&trade; MCU and AIROC&trade; Connectivity devices
Code examples  | [Using ModusToolbox&trade;](https://github.com/Infineon/Code-Examples-for-ModusToolbox-Software) on GitHub
Device documentation | [PSOC&trade; Edge MCU datasheets](https://www.infineon.com/products/microcontroller/32-bit-psoc-arm-cortex/32-bit-psoc-edge-arm#documents) <br> [PSOC&trade; Edge MCU reference manuals](https://www.infineon.com/products/microcontroller/32-bit-psoc-arm-cortex/32-bit-psoc-edge-arm#documents)
Development kits | Select your kits from the [Evaluation board finder](https://www.infineon.com/cms/en/design-support/finder-selection-tools/product-finder/evaluation-board)
Libraries  | [mtb-dsl-pse8xxgp](https://github.com/Infineon/mtb-dsl-pse8xxgp) – Device support library for PSE8XXGP <br> [retarget-io](https://github.com/Infineon/retarget-io) – Utility library to retarget STDIO messages to a UART port <br> [wifi-core-freertos-lwip-mbedtls](https://github.com/Infineon/wifi-core-freertos-lwip-mbedtls) -This repo includes core components needed for Wi-Fi connectivity support. The library bundles FreeRTOS, lwIP TCP/IP stack, Mbed TLS for security, Wi-Fi host driver (WHD), Wi-Fi Connection Manager (WCM), secure sockets, connectivity utilities, and configuration files
Tools  | [ModusToolbox&trade;](https://www.infineon.com/modustoolbox) – ModusToolbox&trade; software is a collection of easy-to-use libraries and tools enabling rapid development with Infineon MCUs for applications ranging from wireless and cloud-connected systems, edge AI/ML, embedded sense and control, to wired USB connectivity using PSOC&trade; Industrial/IoT MCUs, AIROC&trade; Wi-Fi and Bluetooth&reg; connectivity devices, XMC&trade; Industrial MCUs, and EZ-USB&trade;/EZ-PD&trade; wired connectivity controllers. ModusToolbox&trade; incorporates a comprehensive set of BSPs, HAL, libraries, configuration tools, and provides support for industry-standard IDEs to fast-track your embedded application development

<br>


## Other resources

Infineon provides a wealth of data at [www.infineon.com](https://www.infineon.com) to help you select the right device, and quickly and effectively integrate it into your design.


## Document history

Document title: *CE240482* – *PSOC&trade; Edge MCU: Wi-Fi web server*

 Version | Description of change
 ------- | ---------------------
 1.x.0   | New code example <br> Early access release
 2.0.0   | GitHub release
 2.1.0   | Added KIT_PSE84_AI BSP support
 2.2.0   | Added BSP templates
 2.3.0   | Updated design files to fix ModusToolbox&trade; v3.7 build warnings
<br>


All referenced product or service names and trademarks are the property of their respective owners.

The Bluetooth&reg; word mark and logos are registered trademarks owned by Bluetooth SIG, Inc., and any use of such marks by Infineon is under license.

PSOC&trade;, formerly known as PSoC&trade;, is a trademark of Infineon Technologies. Any references to PSoC&trade; in this document or others shall be deemed to refer to PSOC&trade;.

---------------------------------------------------------

© Cypress Semiconductor Corporation, 2023-2025. This document is the property of Cypress Semiconductor Corporation, an Infineon Technologies company, and its affiliates ("Cypress").  This document, including any software or firmware included or referenced in this document ("Software"), is owned by Cypress under the intellectual property laws and treaties of the United States and other countries worldwide.  Cypress reserves all rights under such laws and treaties and does not, except as specifically stated in this paragraph, grant any license under its patents, copyrights, trademarks, or other intellectual property rights.  If the Software is not accompanied by a license agreement and you do not otherwise have a written agreement with Cypress governing the use of the Software, then Cypress hereby grants you a personal, non-exclusive, nontransferable license (without the right to sublicense) (1) under its copyright rights in the Software (a) for Software provided in source code form, to modify and reproduce the Software solely for use with Cypress hardware products, only internally within your organization, and (b) to distribute the Software in binary code form externally to end users (either directly or indirectly through resellers and distributors), solely for use on Cypress hardware product units, and (2) under those claims of Cypress's patents that are infringed by the Software (as provided by Cypress, unmodified) to make, use, distribute, and import the Software solely for use with Cypress hardware products.  Any other use, reproduction, modification, translation, or compilation of the Software is prohibited.
<br>
TO THE EXTENT PERMITTED BY APPLICABLE LAW, CYPRESS MAKES NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, WITH REGARD TO THIS DOCUMENT OR ANY SOFTWARE OR ACCOMPANYING HARDWARE, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.  No computing device can be absolutely secure.  Therefore, despite security measures implemented in Cypress hardware or software products, Cypress shall have no liability arising out of any security breach, such as unauthorized access to or use of a Cypress product. CYPRESS DOES NOT REPRESENT, WARRANT, OR GUARANTEE THAT CYPRESS PRODUCTS, OR SYSTEMS CREATED USING CYPRESS PRODUCTS, WILL BE FREE FROM CORRUPTION, ATTACK, VIRUSES, INTERFERENCE, HACKING, DATA LOSS OR THEFT, OR OTHER SECURITY INTRUSION (collectively, "Security Breach").  Cypress disclaims any liability relating to any Security Breach, and you shall and hereby do release Cypress from any claim, damage, or other liability arising from any Security Breach.  In addition, the products described in these materials may contain design defects or errors known as errata which may cause the product to deviate from published specifications. To the extent permitted by applicable law, Cypress reserves the right to make changes to this document without further notice. Cypress does not assume any liability arising out of the application or use of any product or circuit described in this document. Any information provided in this document, including any sample design information or programming code, is provided only for reference purposes.  It is the responsibility of the user of this document to properly design, program, and test the functionality and safety of any application made of this information and any resulting product.  "High-Risk Device" means any device or system whose failure could cause personal injury, death, or property damage.  Examples of High-Risk Devices are weapons, nuclear installations, surgical implants, and other medical devices.  "Critical Component" means any component of a High-Risk Device whose failure to perform can be reasonably expected to cause, directly or indirectly, the failure of the High-Risk Device, or to affect its safety or effectiveness.  Cypress is not liable, in whole or in part, and you shall and hereby do release Cypress from any claim, damage, or other liability arising from any use of a Cypress product as a Critical Component in a High-Risk Device. You shall indemnify and hold Cypress, including its affiliates, and its directors, officers, employees, agents, distributors, and assigns harmless from and against all claims, costs, damages, and expenses, arising out of any claim, including claims for product liability, personal injury or death, or property damage arising from any use of a Cypress product as a Critical Component in a High-Risk Device. Cypress products are not intended or authorized for use as a Critical Component in any High-Risk Device except to the limited extent that (i) Cypress's published data sheet for the product explicitly states Cypress has qualified the product for use in a specific High-Risk Device, or (ii) Cypress has given you advance written authorization to use the product as a Critical Component in the specific High-Risk Device and you have signed a separate indemnification agreement.
<br>
Cypress, the Cypress logo, and combinations thereof, ModusToolbox, PSoC, CAPSENSE, EZ-USB, F-RAM, and TRAVEO are trademarks or registered trademarks of Cypress or a subsidiary of Cypress in the United States or in other countries. For a more complete list of Cypress trademarks, visit www.infineon.com. Other names and brands may be claimed as property of their respective owners.