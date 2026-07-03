[Click here](../README.md) to view the README.

## Design and implementation

The design of this application is minimalistic to get started with code examples on PSOC&trade; Edge MCU devices. All PSOC&trade; Edge E84 MCU applications have a dual-CPU three-project structure to develop code for the CM33 and CM55 cores. The CM33 core has two separate projects for the secure processing environment (SPE) and non-secure processing environment (NSPE). A project folder consists of various subfolders, each denoting a specific aspect of the project. The three project folders are as follows:

**Table 1. Application projects**

Project | Description
--------|------------------------
*proj_cm33_s* | Project for CM33 secure processing environment (SPE)
*proj_cm33_ns* | Project for CM33 non-secure processing environment (NSPE)
*proj_cm55* | CM55 project

In this code example, at device reset, the secure boot process starts from the ROM boot with the secure enclave (SE) as the root of trust (RoT). From the secure enclave, the boot flow is passed on to the system CPU subsystem where the secure CM33 application starts. After all necessary secure configurations, the flow is passed on to the non-secure CM33 application. 

This example uses the Arm® Cortex®-M33 (CM33) CPU of PSOC&trade; Edge MCU to start the `server_task`. This code example configures the device in AP+STA (Access Point + Station) concurrent mode and starts an HTTP (Hypertext Transfer Protocol) web server. The HTTP web server then hosts an HTTP web page using which the device can be connected to a Wi-Fi AP. A new web server is started after the device gets connected to Wi-Fi AP and the device data is displayed on a web page hosted by this web server.

The entry point of the application is `int main()`, which initializes the board support package (BSP), initializes retarget-io to use the debug UART port, and creates `server_task`. This task calls `start_ap_mode()`, which initializes the Wi-Fi device as a SoftAP and prints the IP address assigned to the SoftAP on the UART terminal.

Before starting the HTTP web server, the `configure_http_server()` function registers dynamic URL handlers to handle the HTTP `GET` and `POST` requests. After this, the web page hosted by the HTTP server can be accessed at the URL `http://<IP address>:80`, where the IP address is defined using the `SOFTAP_IP_ADDRESS` macro in the *web_server.h* file.

The data entered via the web page undergoes URL encoding; a custom function, `url_decode()`, is used to decode the URL-encoded HTTP data.

The IP address of the STA interface is retrieved after the device gets connected to the Wi-Fi AP. The `reconfigure_http_server()` function deletes the existing HTTP server instance and creates a new server instance using this IP address. 

The device initializes TCPWM for CYBSP_USER_LED3. The device data (LED brightness value) is retrieved and displayed on the web page hosted by the new server instance where the brightness of LED can be controlled. In this code example, the brightness of the LED can also be varied using  CAPSENSE&trade; buttons (BTN0 and BTN1) and  CAPSENSE&trade; slider. PSOC&trade; Edge acts as an I2C master and reads the CAPSENSE™ buttons and slider status from the PSOC&trade; 4000T CAPSENSE&trade; chip which is configured as an EZI2C Slave.

The UART resource initialization and retarget of the standard I/O to the UART port is done using the retarget-io library.
