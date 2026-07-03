/*******************************************************************************
* File Name: web_server.c
*
* Description: This file contains the necessary functions to configure the device 
*              in SoftAP mode and starts an HTTP server. The device can be 
*              provisioned to connect to an AP, by using the credentials entered via HTTP client. 
*              Once the device is connected to AP, starts an HTTP server which 
*              processes GET and POST request from the HTTP client. 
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
/* Header file includes */

/* Secure Sockets header file */
#include "cy_secure_sockets.h"
#include "cy_tls.h"

/* Wi-Fi connection manager header files */
#include "cy_wcm.h"
#include "cy_wcm_error.h"

/* Standard C header file */
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

/* HTTP server task header file. */
#include "cy_http_server.h"
#include "html_web_page.h"
#include "web_server.h"
#include "cy_log.h"

#include "retarget_io_init.h"
/*****************************************************************************
 * Macros
 *****************************************************************************/
#define RESET_VALUE         "\0"
#define NUMBER_OF_BYTES     (1U)
#define DATA_LENGTH         (1U)
#define MAX_NUMBER_OF_CHAR  (4U)
#define BUFF_INDEX          (0U)
#define VALUE_TO_BE_FILLED  (0U)
#define AP_CHANNEL          (1U)
#define DELAY_MS            (50U)
#define IP_ADDR_MASK        (0xFF)
#define BYTE_SHIFT_0        (0U)
#define BYTE_SHIFT_1        (8U)
#define BYTE_SHIFT_2        (16U)
#define BYTE_SHIFT_3        (24U)
#define CHECK_CONDITION     (0U)
#define APP_SDIO_INTERRUPT_PRIORITY                  (7U)
#define APP_HOST_WAKE_INTERRUPT_PRIORITY             (2U)
#define APP_SDIO_FREQUENCY_HZ                        (25000000U)
#define SDHC_SDIO_64BYTES_BLOCK                      (64U)

/*******************************************************************************
* Global Variables
********************************************************************************/
static const cy_wcm_ip_setting_t ap_sta_mode_ip_settings =
{
    INITIALISER_IPV4_ADDRESS( .ip_address, SOFTAP_IP_ADDRESS),
    INITIALISER_IPV4_ADDRESS( .netmask,    SOFTAP_NETMASK),
    INITIALISER_IPV4_ADDRESS( .gateway,    SOFTAP_GATEWAY),
};

/* Holds the IP address and port number details of the socket for the HTTP server. */
cy_socket_sockaddr_t http_server_ip_address;

/* Pointer to HTTP event stream used to send device data to client. */
cy_http_response_stream_t* http_event_stream;

/* Wi-Fi network interface. */
cy_network_interface_t nw_interface;

/* HTTP server instance. */
cy_http_server_t http_ap_server; // ap server allows other devices to connect

/* HTTP server instance. */
cy_http_server_t http_sta_server; // station allows the device to connect to other networks

/*Buffer to store SSID*/
uint8_t wifi_ssid[WIFI_SSID_LEN] = {0};

/*Buffer to store Password*/
uint8_t wifi_pwd[WIFI_PWD_LEN] = {0}; 

/*Buffer to store HTTP data*/
char buffer[BUFFER_LENGTH] = {0};

/* Holds the response handler for HTTP GET and POST request from the client 
* to implement Wi-Fi scan and Wi-Fi connect funtionality. 
*/
cy_resource_dynamic_data_t http_wifi_resource;

/* Flag to indicate if scan has completed.*/
volatile bool scan_complete_flag = false;

/* Flag to indicate if device has been configured. */
volatile bool device_configured = false;

/*Variable to indicate re-configuration request*/
volatile int8_t reconfiguration_request = 0;

/* Flag to indicate status of start value command. */
int verified_data[NUMBER_OF_MOTORS] = {0};

/* Array to store Wi-Fi connect response. */
static char http_wifi_connect_response[WIFI_CONNECT_RESPONSE_LENGTH] = {0};

static mtb_hal_sdio_t sdio_instance;
static cy_stc_sd_host_context_t sdhc_host_context;
static cy_wcm_config_t wcm_config;

int8_t action_array[NUMBER_OF_MOTORS] = {0}; // 0 = don't do anything; 1 - start motor, 2 - update pattern, 3 - test all patterns
int8_t action_index = NUMBER_OF_MOTORS + 1; // Stores the index of the motor
int8_t updated_pattern; // Stores the new pattern id

#if (CY_CFG_PWR_SYS_IDLE_MODE == CY_CFG_PWR_MODE_DEEPSLEEP)

/* SysPm callback parameter structure for SDHC */
static cy_stc_syspm_callback_params_t sdcardDSParams =
{
    .context   = &sdhc_host_context,
    .base      = CYBSP_WIFI_SDIO_HW
};

/* SysPm callback structure for SDHC*/
static cy_stc_syspm_callback_t sdhcDeepSleepCallbackHandler =
{
    .callback           = Cy_SD_Host_DeepSleepCallback,
    .skipMode           = SYSPM_SKIP_MODE,
    .type               = CY_SYSPM_DEEPSLEEP,
    .callbackParams     = &sdcardDSParams,
    .prevItm            = NULL,
    .nextItm            = NULL,
    .order              = SYSPM_CALLBACK_ORDER
};
#endif

/*******************************************************************************
 * Function Name: process_sse_handler
 *******************************************************************************
 * Summary:
 *  Handler for enabling server sent events
 *
 * Parameters:
 *  url_path - Pointer to the HTTP URL path.
 *  url_parameters - Pointer to the HTTP URL query string.
 *  stream - Pointer to the HTTP response stream.
 *  arg - Pointer to the argument passed during HTTP resource registration.
 *  http_message_body - Pointer to the HTTP data from the client.
 *
 * Return:
 *  int32_t - Returns HTTP_REQUEST_HANDLE_SUCCESS if the request from the client
 *  was handled successfully. Otherwise, it returns HTTP_REQUEST_HANDLE_ERROR.
 *
 *******************************************************************************/
int32_t process_sse_handler( const char* url_path, const char* url_parameters,
                                   cy_http_response_stream_t* stream, void* arg,
                                   cy_http_message_body_t* http_message_body )
{
    cy_rslt_t result = CY_RSLT_SUCCESS;

    /* Assign the incoming stream to http_event_stream pointer */
    http_event_stream = stream;

    /* Enable chunked transfer encoding on the HTTP stream */
    result = cy_http_server_response_stream_enable_chunked_transfer( http_event_stream );
    PRINT_AND_ASSERT(result, "HTTP server event failed to enable chunked transfer\r\n");

    result = cy_http_server_response_stream_write_header( http_event_stream, CY_HTTP_200_TYPE,
                                                CHUNKED_CONTENT_LENGTH, CY_HTTP_CACHE_DISABLED,
                                                MIME_TYPE_TEXT_EVENT_STREAM );
    PRINT_AND_ASSERT(result, "HTTP server event failed to write stream header\r\n");

    return result;
}

/*******************************************************************************
 * Function Name: softap_resource_handler
 *******************************************************************************
 * Summary:
 *  Handles HTTP GET, POST, and PUT requests from the client.
 *  HTTP GET sends the HTTP startup webpage as a response to the client. Client is the device connecting to the microcontroller server
 *  HTTP POST extracts the credentials from the HTTP data from the client 
 *  and tries to connect to the AP, or prints the new IP address if the right button is pressed on the webpage.
 *  HTTP PUT sends an error message as a response to the client if the resource
 *  registration is unsuccessful.
 *
 * Parameters:
 *  url_path - Pointer to the HTTP URL path.
 *  url_parameters - Pointer to the HTTP URL query string.
 *  stream - Pointer to the HTTP response stream.
 *  arg - Pointer to the argument passed during HTTP resource registration.
 *  http_message_body - Pointer to the HTTP data from the client.
 *
 * Return:
 *  int32_t - Returns HTTP_REQUEST_HANDLE_SUCCESS if the request from the client
 *  was handled successfully. Otherwise, it returns HTTP_REQUEST_HANDLE_ERROR.
 *
 *******************************************************************************/
int32_t softap_resource_handler(const char *url_path,
                                 const char *url_parameters,
                                 cy_http_response_stream_t *stream,
                                 void *arg,
                                 cy_http_message_body_t *http_message_body)
{
    cy_rslt_t result = CY_RSLT_SUCCESS;
    int32_t status = HTTP_REQUEST_HANDLE_SUCCESS;

    switch (http_message_body->request_type) // accessses the request_type via a pointer
    {
    case CY_HTTP_REQUEST_GET:

        /* If device is not configured send the initial page */
        if(!device_configured)
        {
            /* The start up page of the HTTP client will be sent as an initial response
             * to the GET request.
             */
            result = cy_http_server_response_stream_write_payload(stream, HTTP_SOFTAP_STARTUP_WEBPAGE, sizeof(HTTP_SOFTAP_STARTUP_WEBPAGE) - 1);
            if (CY_RSLT_SUCCESS != result)
            {
                ERR_INFO(("Failed to send the HTTP GET response.\r\n"));
            }
        }
        else
        {
            /* Send the data of the device */
            result = cy_http_server_response_stream_write_payload(stream, SOFTAP_DEVICE_DATA, sizeof(SOFTAP_DEVICE_DATA) - 1);
            if (CY_RSLT_SUCCESS != result)
            {
                ERR_INFO(("Failed to send the HTTP GET response.\n"));
            }
        }
        break;

    case CY_HTTP_REQUEST_POST:

        if(!device_configured)
        {
            /* The device tries to connect to the AP using the credentials sent via HTTP
             * webpage.
             */
            if(!strncmp((char *)http_message_body->data, "Redirect_page", 13))
            {
                /* Set device configured flag to true */
                device_configured = true;
                reconfiguration_request = SERVER_RECONFIGURE_REQUESTED;
                cy_wcm_stop_ap();

                /* Send the HTTP response. */
                result = cy_http_server_response_stream_write_payload(stream, HTTP_HEADER_204, sizeof(HTTP_HEADER_204) - 1);
                if (CY_RSLT_SUCCESS != result)
                {
                    ERR_INFO(("Failed to send the HTTP POST response.\n"));
                }
            }

            else{
                turn_yellow();

                result = wifi_extract_credentials(http_message_body->data, http_message_body->data_length,stream);

                
            }
        }
        else
        {
            /* Compare the input from client. */
            char *data_received = (char *)http_message_body->data;
            size_t len = http_message_body->data_length;

            if (len >= 14) {
                
                // 1. Extract index safely
                char motor_index = data_received[0];
                int idx = motor_index - '1';

                if (idx >= 0 && idx < NUMBER_OF_MOTORS) {
                    // 2. Pointer to command part (NO COPY)
                    char *cmd = &data_received[1];
                    size_t cmd_len = len - 1;

                    if (cmd_len == strlen("_Haptic_Motor") && memcmp(cmd, "_Haptic_Motor", cmd_len) == 0)
                    {
                        turn_yellow();

                        action_array[idx] = 1;
                        action_index = idx;
                    }
                    else if (cmd_len == strlen("_Haptic_Motor_test") &&  memcmp(cmd, "_Haptic_Motor_test", cmd_len) == 0)
                    {
                        turn_yellow();

                        action_array[idx] = 3;
                        action_index = idx;
                    }
                    else if (cmd_len - 1 == strlen("_Haptic_Motor_pattern_") && memcmp(cmd, "_Haptic_Motor_pattern_", cmd_len - 1) == 0)
                    {
                        turn_yellow();

                        action_array[idx] = 2;
                        action_index = idx;
                        updated_pattern = data_received[len - 1] - '0';
                    }
                }
            }

            /* Send the HTTP response. */
            result = cy_http_server_response_stream_write_payload(stream, HTTP_HEADER_204, sizeof(HTTP_HEADER_204) - 1);
            if (CY_RSLT_SUCCESS != result)
            {
                ERR_INFO(("Failed to send the HTTP POST response.\n"));
            }
        }
    break;

    default:
        ERR_INFO(("Received invalid HTTP request method. Supported HTTP methods are GET, POST, and PUT.\n"));
        
        break;

    }

    if (CY_RSLT_SUCCESS != result)
    {
        status = HTTP_REQUEST_HANDLE_ERROR;
    }

    return status;
}

/********************************************************************************
 * Function Name: wifi_extract_credentials
 ********************************************************************************
 * Summary:
 *  The function extracts the credentials entered via HTTP webpage. Switches to STA 
 *  mode then connects to the same credentials.
 *
 * Parameters:
 *  const uint8_t* data : The HTTP data that contains ssid and password that is
 *  entered from the HTTP webpage.
*   uint32_t data_len : The length of the HTTP response.
 *
 * Return:
 *
 *  cy_rslt_t :  Returns CY_RSLT_SUCCESS when the Wifi credentials are are extracted from HTTP webpage
 *
 *******************************************************************************/
cy_rslt_t wifi_extract_credentials(const uint8_t *data, uint32_t data_len, cy_http_response_stream_t *stream)
{
    int8_t ssid_buff_index, buff_index = BUFF_INDEX;
    cy_rslt_t result = CY_RSLT_SUCCESS;
    char *response = http_wifi_connect_response;

    /*decode the url encoded data using the function url_decode()*/
    url_decode(buffer, data);

    if (!strncmp("SSID", buffer, MAX_NUMBER_OF_CHAR))
    {
        /* Extract SSID and Password - skip to SSID*/
        while ((buffer[buff_index++] != EQUALS_OPERATOR_ASCII_VALUE))
            ;

        ssid_buff_index = BUFF_INDEX;
        /*skip '&' */
        while ((buffer[buff_index] != AMPERSAND_OPERATOR_ASCII_VALUE))
            wifi_ssid[ssid_buff_index++] = buffer[buff_index++];
        wifi_ssid[ssid_buff_index] = '\0';

        buff_index++;
        /* skip to Password */
        while ((buffer[buff_index++] != EQUALS_OPERATOR_ASCII_VALUE ))
            ;

        ssid_buff_index = BUFF_INDEX;
        while ((buff_index < data_len))
        {
            if (buffer[buff_index] == AMPERSAND_OPERATOR_ASCII_VALUE)
                break;

            wifi_pwd[ssid_buff_index++] = buffer[buff_index++];
        }
        wifi_pwd[ssid_buff_index] = '\0';
    }
    result = cy_http_server_response_stream_write_payload(stream, WIFI_CONNECT_IN_PROGRESS, sizeof(WIFI_CONNECT_IN_PROGRESS));
    if (CY_RSLT_SUCCESS != result)
    {
        ERR_INFO(("Failed to send the HTTP POST response.\n"));
    }

    result = start_sta_mode();
    if (CY_RSLT_SUCCESS != result)
    {
        sprintf(response, WIFI_CONNECT_RESPONSE_START);
        response += strlen(WIFI_CONNECT_RESPONSE_START);
        sprintf(response, WIFI_CONNECT_FAIL_RESPONSE_END);
        response += strlen(WIFI_CONNECT_FAIL_RESPONSE_END);
        result = cy_http_server_response_stream_write_payload(stream, http_wifi_connect_response, sizeof(http_wifi_connect_response));
        if (CY_RSLT_SUCCESS != result)
        {
            ERR_INFO(("Failed to send the HTTP POST response.\n"));
        }

        turn_red();
    }
    else
    {
        sprintf(response, WIFI_CONNECT_RESPONSE_START);
        response += strlen(WIFI_CONNECT_RESPONSE_START);
        sprintf(response, WIFI_CONNECT_SUCCESS_RESPONSE_END);
        response += strlen(WIFI_CONNECT_SUCCESS_RESPONSE_END);
        result = cy_http_server_response_stream_write_payload(stream, http_wifi_connect_response, sizeof(http_wifi_connect_response));
        if (CY_RSLT_SUCCESS != result)
        {
            ERR_INFO(("Failed to send the HTTP POST response.\n"));
        }

        turn_green();

    }
    return result;
}

/********************************************************************************
 * Function Name: start_ap_mode
 ********************************************************************************
 * Summary:
 *  The function configures device in Concurrent AP + STA mode and initialises
 *  a SoftAP with the given credentials (SOFTAP_SSID, SOFTAP_PASSWORD and  security
 *  CY_WCM_SOFTAP_PASSWORD_WPA2_AES_PSK). 
 *
 * Parameters:
 *  void
 *
 * Return:
 *  cy_rslt_t: Returns CY_RSLT_SUCCESS if the SoftAP is started successfully,
 *  a WCM error code otherwise.
 *
 *******************************************************************************/
cy_rslt_t start_ap_mode(void)
{
    cy_rslt_t result;
    cy_wcm_ap_config_t ap_conf;
    cy_wcm_ip_address_t ipv4_addr;

    memset(&ap_conf, VALUE_TO_BE_FILLED, sizeof(cy_wcm_ap_config_t));
    memset(&ipv4_addr, VALUE_TO_BE_FILLED, sizeof(cy_wcm_ip_address_t));

    ap_conf.channel = AP_CHANNEL;
    memcpy(ap_conf.ap_credentials.SSID, SOFTAP_SSID, strlen(SOFTAP_SSID) + NUMBER_OF_BYTES);
    memcpy(ap_conf.ap_credentials.password, SOFTAP_PASSWORD, strlen(SOFTAP_PASSWORD) + NUMBER_OF_BYTES);
    ap_conf.ap_credentials.security = SOFTAP_SECURITY_TYPE;
    ap_conf.ip_settings.ip_address = ap_sta_mode_ip_settings.ip_address;
    ap_conf.ip_settings.netmask = ap_sta_mode_ip_settings.netmask;
    ap_conf.ip_settings.gateway = ap_sta_mode_ip_settings.gateway;

    result = cy_wcm_start_ap(&ap_conf);
    PRINT_AND_ASSERT(result, "cy_wcm_start_ap failed...! \n");

    /* Get IPV4 address for AP */
    result = cy_wcm_get_ip_addr(CY_WCM_INTERFACE_TYPE_AP, &ipv4_addr);
    PRINT_AND_ASSERT(result, "cy_wcm_get_ip_addr failed...! \n");

    return result;
}

/*******************************************************************************
 * Function Name: start_sta_mode
 *******************************************************************************
 * Summary:
 *  The function attempts to connect to Wi-Fi until a connection is made or
 *  MAX_WIFI_RETRY_COUNT attempts have been made.
 * 
 * Parameters:
 *  void
 *
 * Return:
 *  cy_rslt_t: Returns CY_RSLT_SUCCESS if the HTTP server is configured
 *  successfully, otherwise, it returns CY_RSLT_TYPE_ERROR.
 *
 *******************************************************************************/
cy_rslt_t start_sta_mode()
{
    cy_rslt_t result;
    cy_wcm_connect_params_t connect_param;
    cy_wcm_ip_address_t ip_address;
    bool wifi_conct_stat = false;

    /*Disconnect from the currently connected AP if any*/
    wifi_conct_stat = cy_wcm_is_connected_to_ap();
    if(wifi_conct_stat)
    {
        cy_wcm_disconnect_ap();
    }

    memset(&connect_param, VALUE_TO_BE_FILLED, sizeof(cy_wcm_connect_params_t));
    memset(&ip_address, VALUE_TO_BE_FILLED, sizeof(cy_wcm_ip_address_t));
   
    memcpy(connect_param.ap_credentials.SSID, wifi_ssid, sizeof(wifi_ssid));
    memcpy(connect_param.ap_credentials.password, wifi_pwd, sizeof(wifi_pwd));
    connect_param.ap_credentials.security = CY_WCM_SECURITY_WPA2_AES_PSK;

    /* Attempt to connect to Wi-Fi until a connection is made or
     * MAX_WIFI_RETRY_COUNT attempts have been made.
     */
    for (uint32_t conn_retries = 0; conn_retries < MAX_WIFI_RETRY_COUNT; conn_retries++)
    {
        result = cy_wcm_connect_ap(&connect_param, &ip_address);
        if (result == CY_RSLT_SUCCESS)
        {
            APP_INFO(("Successfully connected to Wi-Fi network '%s'.\n", connect_param.ap_credentials.SSID));
            break;
        }
        ERR_INFO(("Connection to Wi-Fi network failed with error code %d. Retrying in %d ms...\n", (int)result, WIFI_CONN_RETRY_INTERVAL_MSEC));

        vTaskDelay(pdMS_TO_TICKS(WIFI_CONN_RETRY_INTERVAL_MSEC));
    }

    return result;
}

/*******************************************************************************
 * Function Name: configure_http_server
 *******************************************************************************
 * Summary:
 *  The function registers a softap_resource_handler to handle HTTP requests 
 *  received by http_ap_server. 
 *
 * Parameters:
 *  void
 *
 * Return:
 *  cy_rslt_t: Returns CY_RSLT_SUCCESS if the HTTP server is configured
 *  successfully, otherwise, it returns CY_RSLT_TYPE_ERROR.
 *
 *******************************************************************************/
cy_rslt_t configure_http_server(void)
{
    cy_rslt_t result = CY_RSLT_SUCCESS;
    cy_wcm_ip_address_t ip_addr;

    /* Holds the response handler for HTTP GET and POST request from the client. */
    cy_resource_dynamic_data_t http_get_post_resource;

    /* IP address of SoftAp. */
    result = cy_wcm_get_ip_addr(CY_WCM_INTERFACE_TYPE_AP, &ip_addr);
    PRINT_AND_ASSERT(result, "cy_wcm_get_ip_addr failed for creating HTTP server...! \n");

    http_server_ip_address.ip_address.ip.v4 = ip_addr.ip.v4;
    http_server_ip_address.ip_address.version = CY_SOCKET_IP_VER_V4;

    /* Add IP address information to network interface object. */
    nw_interface.object = (void *)&http_server_ip_address;
    nw_interface.type = CY_NW_INF_TYPE_WIFI;

    /* Initialize secure socket library. */
    result = cy_http_server_network_init();

    /* Allocate memory needed for secure HTTP server. */
    result = cy_http_server_create(&nw_interface, HTTP_PORT, MAX_SOCKETS, NULL, &http_ap_server);
    PRINT_AND_ASSERT(result, "Failed to allocate memory for the HTTP server.\n");

    /* Configure dynamic resource handler. */
    http_get_post_resource.resource_handler = softap_resource_handler;
    http_get_post_resource.arg = NULL;

    /* Register all the resources with the secure HTTP server. */
    result = cy_http_server_register_resource(http_ap_server,
                                              (uint8_t *)"/",
                                              (uint8_t *)"text/html",
                                              CY_DYNAMIC_URL_CONTENT,
                                              &http_get_post_resource);
    PRINT_AND_ASSERT(result, "Failed to register a resource.\n");

    return result;
}

/*******************************************************************************
 * Function Name: reconfigure_http_server
 *******************************************************************************
 * Summary:
 * The function deletes the existing HTTP server instance (http_ap_server), and 
 * starts a new HTTP server instance (http_sta_server). After registering 
 * dynamic URL handler (process_sse_handler and http_get_post_resource) to handle 
 * the HTTP GET, POST, and PUT requests.
 *
 * Parameters:
 *  void
 *
 * Return:
 *  cy_rslt_t: Returns CY_RSLT_SUCCESS if the HTTP server is configured
 *  successfully, otherwise, it returns CY_RSLT_TYPE_ERROR.
 *
 *******************************************************************************/
cy_rslt_t reconfigure_http_server(void)
{
    cy_rslt_t result = CY_RSLT_SUCCESS;
    cy_wcm_ip_address_t ip_addr;

    /* Holds the response handler for HTTP GET and POST request from the client. */
    cy_resource_dynamic_data_t http_get_post_resource;

    /* Holds the response handler for dynamic SSE resource. */
    cy_resource_dynamic_data_t dynamic_sse_resource;

    /* Restart HTTP server using the new ip address. */
    result = cy_http_server_stop( http_ap_server );
    PRINT_AND_ASSERT(result, "Failed to stop HTTP server.\n");

    /* Delete the HTTP server object */
    result = cy_http_server_delete( http_ap_server );
    PRINT_AND_ASSERT(result, "Failed to delete HTTP server.\n");

    /* Deinitialize the network socket */
    result = cy_http_server_network_deinit();
    PRINT_AND_ASSERT(result, "Failed to deinit server.\n");

    /* IP address of SoftAp. */
    result = cy_wcm_get_ip_addr(CY_WCM_INTERFACE_TYPE_STA, &ip_addr);
    PRINT_AND_ASSERT(result, "cy_wcm_get_ip_addr failed for creating HTTP server...! \n");

    http_server_ip_address.ip_address.ip.v4 = ip_addr.ip.v4;
    http_server_ip_address.ip_address.version = CY_SOCKET_IP_VER_V4;

    /* Add IP address information to network interface object. */
    nw_interface.object = (void *)&http_server_ip_address;
    nw_interface.type = CY_NW_INF_TYPE_WIFI;

    /* Initialize secure socket library. */
    result = cy_http_server_network_init();

    /* Allocate memory needed for secure HTTP server. */
    result = cy_http_server_create(&nw_interface, HTTP_PORT, MAX_SOCKETS, NULL, &http_sta_server);
    PRINT_AND_ASSERT(result, "Failed to allocate memory for the HTTP server.\n");

    /* Configure server sent events*/
    dynamic_sse_resource.resource_handler = process_sse_handler;
    dynamic_sse_resource.arg = NULL;
    result = cy_http_server_register_resource( http_sta_server,
                                                (uint8_t*) "/events",
                                                (uint8_t*)"text/event-stream",
                                                CY_RAW_DYNAMIC_URL_CONTENT,
                                                &dynamic_sse_resource);
    PRINT_AND_ASSERT(result, "Failed to register a resource.\n");
    
    /* Configure dynamic resource handler. */
    http_get_post_resource.resource_handler = softap_resource_handler;
    http_get_post_resource.arg = NULL;

    /* Register all the resources with the secure HTTP server. */
    result = cy_http_server_register_resource(http_sta_server,
                                              (uint8_t *)"/",
                                              (uint8_t *)"text/html",
                                              CY_DYNAMIC_URL_CONTENT,
                                              &http_get_post_resource);
    PRINT_AND_ASSERT(result, "Failed to register a resource.\n");

    /* Start the HTTP server. */
    result = cy_http_server_start(http_sta_server);
    PRINT_AND_ASSERT(result, "Failed to start the HTTP server.\n");
   
    return result;
}

/*******************************************************************************
* Function Name: url_decode
********************************************************************************
*
* Summary:
* This function is used to decode the url encoded HTTP data received.
*
* Parameters:
* char* dst: Pointer to to whch decoded data should be copied.
* const uint8_t* src: Pointer to url encoded data .
*
* Return:
* void: Returns void .
*
*******************************************************************************/
void url_decode(char *dst, const uint8_t *src)
{
    char current_char, next_char;
    /* Ensure that the received character is a valid character. */
    while ((*src) && ((*src) < VALID_CHARACTER_ASCII_VALUE))
    {
        /* URL encoding replaces unsafe ASCII characters with a "%" followed 
         * by two hexadecimal digits. Check for character "%" followed by
         * two hexadecimal digits to decode unsafe ASCII characters.
         */
        if ((*src == MODUS_OPERATOR_ASCII_VALUE) && ((current_char = src[1]) && (next_char = src[2])) && (isxdigit(current_char) && isxdigit(next_char)))
        {
            if (current_char >= SMALL_LETTER_A_ASCII_VALUE)
            {
                current_char -= SMALL_LETTER_A_ASCII_VALUE - CAPITAL_LETTER_A_ASCII_VALUE;
            }
            if (current_char >= CAPITAL_LETTER_A_ASCII_VALUE)
            {
                current_char -= (CAPITAL_LETTER_A_ASCII_VALUE - LF_OPERATOR_ASCII_VALUE);
            }
            else
            {
                current_char -= NUMBER_ZERO_ASCII_VALUE;
            }
            if (next_char >= SMALL_LETTER_A_ASCII_VALUE)
            {
                next_char -= SMALL_LETTER_A_ASCII_VALUE - CAPITAL_LETTER_A_ASCII_VALUE;
            }
            if (next_char >= CAPITAL_LETTER_A_ASCII_VALUE)
            {
                next_char -= (CAPITAL_LETTER_A_ASCII_VALUE - LF_OPERATOR_ASCII_VALUE);
            }
            else
            {
                next_char -= NUMBER_ZERO_ASCII_VALUE ;
            }
            *dst++ = DLE_OPERATOR_ASCII_VALUE * current_char + next_char;
            src += URL_DECODE_ASCII_OFFSET_VALUE;
        }
        /* A space character is URL encoded as "+". Decode space character. */
        else if (*src == PLUS_OPERATOR_ASCII_VALUE)
        {
            *dst++ = SPACE_CHARACTER_ASCII_VALUE;
            src++;
        }
        /* Decode other characters. */
        else
        {
            *dst++ = *src++;
        }

    }

    *dst++ = NULL_CHARACTER_ASCII_VALUE;
}

/*******************************************************************************
* Function Name: sdio_interrupt_handler
********************************************************************************
* Summary:
* Interrupt handler function for SDIO instance.
*******************************************************************************/
static void sdio_interrupt_handler(void)
{
    mtb_hal_sdio_process_interrupt(&sdio_instance);
}

/*******************************************************************************
* Function Name: host_wake_interrupt_handler
********************************************************************************
* Summary:
* Interrupt handler function for the host wake up input pin.
*******************************************************************************/
static void host_wake_interrupt_handler(void)
{
    mtb_hal_gpio_process_interrupt(&wcm_config.wifi_host_wake_pin);
}

/*******************************************************************************
* Function Name: app_sdio_init
********************************************************************************
* Summary:
* This function configures and initializes the SDIO instance used in
* communication between the host MCU and the wireless device.
*******************************************************************************/
static void app_sdio_init(void)
{
    cy_rslt_t result;
    mtb_hal_sdio_cfg_t sdio_hal_cfg;

    cy_stc_sysint_t sdio_intr_cfg =
    {
        .intrSrc = CYBSP_WIFI_SDIO_IRQ,
        .intrPriority = APP_SDIO_INTERRUPT_PRIORITY
    };

    cy_stc_sysint_t host_wake_intr_cfg =
    {
            .intrSrc = CYBSP_WIFI_HOST_WAKE_IRQ,
            .intrPriority = APP_HOST_WAKE_INTERRUPT_PRIORITY
    };

    /* Initialize the SDIO interrupt and specify the interrupt handler. */
    cy_en_sysint_status_t interrupt_init_status = Cy_SysInt_Init(&sdio_intr_cfg, sdio_interrupt_handler);

    /* SDIO interrupt initialization failed. Stop program execution. */
    if(CY_SYSINT_SUCCESS != interrupt_init_status)
    {
        handle_app_error();
    }

    /* Enable NVIC interrupt. */
    NVIC_EnableIRQ(CYBSP_WIFI_SDIO_IRQ);

    /* Setup SDIO using the HAL object and desired configuration */
    result = mtb_hal_sdio_setup(&sdio_instance, &CYBSP_WIFI_SDIO_sdio_hal_config, NULL, &sdhc_host_context);

    /* SDIO setup failed. Stop program execution. */
    if(CY_RSLT_SUCCESS != result)
    {
        handle_app_error();
    }

    /* Initialize and Enable SD HOST */
    Cy_SD_Host_Enable(CYBSP_WIFI_SDIO_HW);
    Cy_SD_Host_Init(CYBSP_WIFI_SDIO_HW, CYBSP_WIFI_SDIO_sdio_hal_config.host_config, &sdhc_host_context);
    Cy_SD_Host_SetHostBusWidth(CYBSP_WIFI_SDIO_HW, CY_SD_HOST_BUS_WIDTH_4_BIT);

    sdio_hal_cfg.frequencyhal_hz = APP_SDIO_FREQUENCY_HZ;
    sdio_hal_cfg.block_size = SDHC_SDIO_64BYTES_BLOCK;

    /* Configure SDIO */
    mtb_hal_sdio_configure(&sdio_instance, &sdio_hal_cfg);

#if (CY_CFG_PWR_SYS_IDLE_MODE == CY_CFG_PWR_MODE_DEEPSLEEP)
    /* SDHC SysPm callback registration */
    Cy_SysPm_RegisterCallback(&sdhcDeepSleepCallbackHandler);
#endif /* (CY_CFG_PWR_SYS_IDLE_MODE == CY_CFG_PWR_MODE_DEEPSLEEP) */

    /* Setup GPIO using the HAL object for WIFI WL REG ON  */
    mtb_hal_gpio_setup(&wcm_config.wifi_wl_pin, CYBSP_WIFI_WL_REG_ON_PORT_NUM, CYBSP_WIFI_WL_REG_ON_PIN);

    /* Setup GPIO using the HAL object for WIFI HOST WAKE PIN  */
    mtb_hal_gpio_setup(&wcm_config.wifi_host_wake_pin, CYBSP_WIFI_HOST_WAKE_PORT_NUM, CYBSP_WIFI_HOST_WAKE_PIN);

    /* Initialize the Host wakeup interrupt and specify the interrupt handler. */
    cy_en_sysint_status_t interrupt_init_status_host_wake =  Cy_SysInt_Init(&host_wake_intr_cfg, host_wake_interrupt_handler);

    /* Host wake up interrupt initialization failed. Stop program execution. */
    if(CY_SYSINT_SUCCESS != interrupt_init_status_host_wake)
    {
        handle_app_error();
    }

    /* Enable NVIC interrupt. */
    NVIC_EnableIRQ(CYBSP_WIFI_HOST_WAKE_IRQ);
}

/*******************************************************************************
* Function Name: server_task
********************************************************************************
* Summary:
*  Task that initializes the device as SoftAp, and starts the HTTP server
*
* Parameters:
*  arg - Unused.
*
* Return:
*  None.
*
*******************************************************************************/
void server_task(void *arg)
{
    cy_rslt_t result = CY_RSLT_SUCCESS;
    (void)arg;

    app_sdio_init();

    /* Initialize the Wi-Fi device as a STA.*/
    wcm_config.interface = CY_WCM_INTERFACE_TYPE_AP_STA;
    wcm_config.wifi_interface_instance = &sdio_instance;
   
    /* Initialize the Wi-Fi device, Wi-Fi transport, and lwIP network stack.*/
    result = cy_wcm_init(&wcm_config);

    if(CY_RSLT_SUCCESS != result )
    {
        printf("Failed to initialize Wi-Fi Connection Manager.\n");
        handle_app_error();
    }
    
    result = start_ap_mode();
    PRINT_AND_ASSERT(result, "start SoftAP failed...!\n");

    result = configure_http_server();
    PRINT_AND_ASSERT(result, "Failed to configure the HTTP server...!\n");

    /* Start the HTTP server. */
    result = cy_http_server_start(http_ap_server);
    PRINT_AND_ASSERT(result, "Failed to start the HTTP server.\n");

    display_configuration();

    /* Waits for queue message to register a new HTTP page resource.*/
    while (true)
    {
        if(SERVER_RECONFIGURED == reconfiguration_request)
        {

            /* Initiate next scan */
            if (action_index != NUMBER_OF_MOTORS + 1){
                if(action_array[action_index] == 1)
                {
                    start_motor(action_index);
                    action_array[action_index] = 0;
                    action_index = NUMBER_OF_MOTORS + 1;

                    turn_green();
                }
                else if(action_array[action_index] == 2)
                {
                    update_pattern(action_index, updated_pattern);
                    action_array[action_index] = 0;
                    action_index = NUMBER_OF_MOTORS + 1;

                    turn_green();
                }
                else if(action_array[action_index] == 3)
                {
                    test_all(action_index);
                    action_array[action_index] = 0;
                    action_index = NUMBER_OF_MOTORS + 1;

                    turn_green();
                }
            }

        }

        if(SERVER_RECONFIGURE_REQUESTED == reconfiguration_request)
        {
            reconfigure_http_server();
            display_configuration();
            reconfiguration_request = SERVER_RECONFIGURED;
        }
    }
}

/*******************************************************************************
* Function Name: display_configuration
********************************************************************************
* Summary:
*  Displays details for configuring device on serial terminal.
*
* Parameters:
*  void
*
* Return:
*  void
*
*******************************************************************************/
void display_configuration(void)
{
    cy_wcm_ip_address_t ip_address;
    cy_rslt_t result = CY_RSLT_SUCCESS;

    uint32_t ip_addr;
    char display_ip_buffer[DISPLAY_BUFFER_LENGTH];
    char http_url[URL_LENGTH]={0};

    if(CHECK_CONDITION == reconfiguration_request)
    {
        /* IP address of SoftAp. */
        result = cy_wcm_get_ip_addr(CY_WCM_INTERFACE_TYPE_AP, &ip_address);
        PRINT_AND_ASSERT(result, "Failed to retrieveSoftAP IP address\n");

        /*Print message to connect to that ip address*/
        ip_addr = ip_address.ip.v4;
        sprintf(display_ip_buffer, "%u.%u.%u.%u",  (unsigned char) ( ( ip_addr >> BYTE_SHIFT_0 ) & IP_ADDR_MASK ),
                (unsigned char) ( ( ip_addr >> BYTE_SHIFT_1 ) & IP_ADDR_MASK ),
                (unsigned char) ( ( ip_addr >> BYTE_SHIFT_2 ) & IP_ADDR_MASK ),
                (unsigned char) ( ( ip_addr >> BYTE_SHIFT_3 ) & IP_ADDR_MASK ));

        sprintf(http_url, "http://%s:%d", display_ip_buffer, HTTP_PORT);

        APP_INFO(("********************************************************************************************\r\n"));
        APP_INFO(("Using another device, connect to the following Wi-Fi network:\r\n"));
        APP_INFO(("SSID    : %s\r\n", SOFTAP_SSID));
        APP_INFO(("Password: %s\r\n", SOFTAP_PASSWORD));
        APP_INFO(("Open a web browser of your choice and enter the URL %s\r\n", http_url));
        APP_INFO(("This opens up the the home page for web server application.\r\n"));
        APP_INFO(("Enter the name and password of an existing Wi-Fi network and click the button \r\n"));
        APP_INFO(("If the success page loads, click the \"Display Device Data\" button to control the actuator(s) \r\n"));
        APP_INFO(("If the fail page loads, click the button to enter new credentials \r\n"));
        APP_INFO(("********************************************************************************************\r\n"));
    }

    else
    {
        /*Variable to store associated AP informations. */
        cy_wcm_associated_ap_info_t associated_ap_info;

        /* IP address of STA. */
        result = cy_wcm_get_ip_addr(CY_WCM_INTERFACE_TYPE_STA, &ip_address);
        PRINT_AND_ASSERT(result, "Failed to retrieveSoftAP IP address\n");

        /*Print message to connect to that ip address*/
        ip_addr = ip_address.ip.v4;
        sprintf(display_ip_buffer, "%u.%u.%u.%u",  (unsigned char) ( ( ip_addr >> BYTE_SHIFT_0 ) & IP_ADDR_MASK ),
                (unsigned char) ( ( ip_addr >> BYTE_SHIFT_1 ) & IP_ADDR_MASK ),
                (unsigned char) ( ( ip_addr >> BYTE_SHIFT_2 ) & IP_ADDR_MASK ),
                (unsigned char) ( ( ip_addr >> BYTE_SHIFT_3 ) & IP_ADDR_MASK ));
                
        sprintf(http_url, "http://%s:%d", display_ip_buffer, HTTP_PORT);
        
        /*Get the associated AP informations. */
        cy_wcm_get_associated_ap_info(&associated_ap_info);

        /* \x1b[2J\x1b[;H - ANSI ESC sequence to clear screen. */
        APP_INFO(("\x1b[2J\x1b[;H"));
        APP_INFO(("******************************************************************\r\n"));
        APP_INFO(("On a device connected to the '%s' Wi-Fi network, \r\n", associated_ap_info.SSID));
        APP_INFO(("Open a web browser and go to: %s\r\n", http_url));
        APP_INFO(("Press the button to activate the haptic motor(s).\r\n"));
        APP_INFO(("******************************************************************\r\n"));
    }
}

/* [] END OF FILE */
