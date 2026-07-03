/******************************************************************************
* File Name: html_web_page.h
*
* Description: This file contains the HTML pages that the server will host and
*              macros required for http transaction.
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
#ifndef HTML_WEB_PAGE_H_
#define HTML_WEB_PAGE_H_

/*******************************************************************************
* Macros
******************************************************************************/
/* Company Logo */
#define LOGO \
    "<style>" \
        ".container { " \
            "position: relative; " \
        "}" \
        ".topleft{" \
            "position: absolute; " \
            "top: 8px; " \
            "left: 16px; "\
            "font-size: 18px; " \
        "}" \
        "img {" \
            "width : auto; " \
            "height: auto;" \
        "}" \
    "</style>" \
    "<div class=\"container\"> "\
    "<img alt=\"logo.png\" "\
    "src=\"data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAATkAAABcBAMAAADngd+fAA" \
           "AAD1BMVEX///8VWJbiOlVtkLHIxNm177myAAAEAklEQVR4AezBgQAAAACAoP2pF6kCA" \
           "ABmxgxw29VhMO4WHwArHABlOQBpOIAJvv+ZnmPolnbbwn9Dev2EPNJK3m+fHZPRlmRf" \
           "JMKvh7aRwSvKXAsMryg0NnhFdcmKyvCSIupf1DgVErnzjJMkp8KJ0p2WLJJqhtPkR6L" \
           "hPfvfPOxIdSZe9iHS9JGdV/5Lj+xiOEVX7z2851qIkHr4rRbadFqrKNz4sYpOkAY4qD" \
           "XNX1unmk6zDtM7nZLR9Fu6hehU89CGcEc1HcJhurdHOqrFp1gXoKL7sqp80LuObPNHR" \
           "0V9NQHQgsZ6MohmbnYdG10XOxr0xiVIvV6JGGAx2LKjMUp0LbqF9nXcS4tEk+aO/aI3" \
           "EPdA5dcwLORwbhYWNjpSleiAesvRW5OzfQP4ZaOvt4f0kRKY5iIquEpAQJPeKKSuNjr" \
           "LrmGeWoUdKzrWON/pBriQUF8cUS6rVcM7EqlWUrp4VZSZeHErcVkxDSJIcxw6DY3RlS" \
           "u6qSPWfGB0rlyLK2vSq99iw7tHYdn9SJqIYOn1Pk5ArAGQ4OI6/XRoth3c6RgrumFHW" \
           "4Z9qfa1vENhqNT1G91C7hMdd4Xucozu8kHXP9E5pOkrOkxpnW+3Oa1p5R2HXA27FiIQ" \
           "TT5A3Ohwo7PJgJbuD96RaqNzn+lu6e2W0k1/vFUDZVLsaaMnoysf9+pdAbMudPr9Qlz" \
           "2EP8zXX+ULhU85dPr3TvTYMs4CG90qLHes7rEYl6n4U/eORH5wbtk3qW3is7U0YQidz" \
           "ogLnRDAes1p5tA1xYODONvvTNU+IYOtO20qKkInuimZLbvfWd0pSPjFDWzAVsu1NCiG" \
           "3/cs6qDe7aic3C50yFtdD0UusXy2EQZOge6bM278L13eiHf593UnHdIpr2IVDx/ors4" \
           "8647Nu/s/PS9dxcb55FWmo54B7RrMhct21LT9epX9ayQOLQPUOO3dLg/z4jgEF2kTfv" \
           "N9pyt6dC+stCDudtsvHCn657oLDvrmmZoVbY+fA5I1RmlriwSG123obsjR2OGbyWsAe" \
           "Xw+c7ES32++1JoyaEpr4J/kDTPxhOg6az/K0Y4rEczuvRIt9JjtbIwewx5CygIeQyIE" \
           "vLoOaCwHDHvMB6OT5V9Si8fAlXAEHzmMAbPOWD2cMV8zXqFEHL2oxwxz/NBuAA/a42b" \
           "Ukyg8tkrXQjjqDBidNd89Uo3+qx0DE3lw3jY7FBMd7GlDlLolEV8HtU29c5flVKCmoq" \
           "Z4Tw8+1sP4vHZ72SbxhlcG68UVgBOxWvZlw8PHhGBc3X1JvneNx/+75faX79zx/wC75" \
           "SNwRSC4MYlcv/I1i/C96QALyH8ClDgdYTy4Jr81x4cEwAAACAMsn9qM+wHlgEAAADAA" \
           "To83zvHyP+JAAAAAElFTkSuQmCC\" /> " \
           "<div class=\"topleft\"></div> " \
    "</div>"

/* Landing page, user input Wi-Fi network and credentials */
#define HTTP_SOFTAP_STARTUP_WEBPAGE \
              "<!DOCTYPE html>" \
              "<html>" \
              "<head>" \
              "<title>Wi-Fi Web Server Demo</title>" \
              "</head>" LOGO \
              "<body>" \
                "<h1 style=\"text-align: center\" >Web Server Demo - Home Page</h1>" \
                "<form method=\"post\">" \
                    "<fieldset>" \
                        "<legend>Enter Credentials</legend>" \
                        "<label><b>SSID </b></label></br>"\
                        "<input type=\"text\" placeholder=\"Enter SSID\" name=\"SSID\" size=\"30\" /></br></br>" \
                        "<label><b> Password</b></label></br>"\
                        "<input type=\"password\" placeholder=\"Enter Password\" name=\"Password\" size=\"30\" minlength=\"8\" /></br></br>" \
                        "<input type=\"submit\" name=\"submit\" value=\"Connect to Wi-Fi\"/></br></br>" \
                    "</fieldset>" \
                    "</br>" \
                "</form>" \
              "</body>" \
              "</html>"
            
/* HTML Page - Indicates connecting to AP whose credentials are entered is in progress.*/
#define WIFI_CONNECT_IN_PROGRESS \
    "<html>" \
    "<body>" \
        "<h1 id=\"wifi_stat\">Trying to connect to Wi-Fi. Please wait...</h1>" \
    "</body>" \
    "</html>"

/* HTML Page - Indicates Wi-Fi connection status.*/
#define WIFI_CONNECT_RESPONSE_START \
    "<html>" \
    "<script>" \
        "function wifi_cnt(){ " \
            "let wifi_obj = document.getElementById(\"wifi_stat\");" \
            "wifi_obj.remove();" \
            "}" \
        "wifi_cnt();" \
    "</script>" \
    "<body>" 

#define WIFI_CONNECT_FAIL_RESPONSE_END \
    "<h1>Failed to connect to Wi-Fi</h1>" \
    "<form action=\"/\" method=\"get\">" \
        "<fieldset>" \
            "<p>Click the button to redirect to homepage...</p>" \
            "<input type=\"submit\" name=\"submit\" value=\"Return to Home Page\"/></br></br>" \
        "</fieldset>" \
        "</br>" \
    "</form>" \
    "</body>" \
    "</html>"

#define WIFI_CONNECT_SUCCESS_RESPONSE_END \
    "<h1>Successfully connected to Wi-Fi</h1>" \
    "<form action=\"/\" method=\"get\">" \
        "<fieldset>" \
            "<p>Click the button to redirect to homepage...</p>" \
            "<input type=\"submit\" name=\"submit\" value=\"Return to Home Page\"/></br></br>" \
        "</fieldset>" \
        "</br>" \
    "</form>" \
    "<fieldset>" \
        "<p>Click the button and navigate to the new IP address printed in the Serial Monitor to load the page which controls the device...</p>" \
        "<button type=\"button\" onclick=\"device_page()\"id=\"device_page_btn\">Display Device Data</button> " \
    "</fieldset>" \
    "<script>" \
        " function btn_disable_function() {" \
            " let device_page_btn_id = document.getElementById(\"device_page_btn\");" \
            " device_page_btn_id.innerText = \"Please Wait...\";" \
            " device_page_btn_id.disabled = true;" \
            " setTimeout(function()" \
            " {" \
                " device_page_btn_id.innerText = \"Display Device Data\";" \
                " device_page_btn_id.disabled = false;" \
                " },1000);" \
            " }" \
        "function device_page() { " \
            "  btn_disable_function();" \
            "  let xhttp = new XMLHttpRequest(); " \
            "  xhttp.onreadystatechange = function() { " \
                "  if (this.readyState === 4 && this.status == 200) { " \
                "  } " \
            "  }; " \
            "xhttp.open(\"POST\", \"/\", true); " \
            "xhttp.setRequestHeader(\"Content-type\", \"application/x-www-form-urlencoded\"); "\
            "xhttp.send(\"Redirect_page\"); " \
        "} "\
    "</script>" \
    "</body>" \
    "</html>"

/* HTML Device Data Page - Data */
#define SOFTAP_DEVICE_DATA \
        "<!DOCTYPE html> " \
        "<html>" \
        "<head><title>Wi-Fi Web Server Demo Device Status</title></head>" \
        "<body>" \
            "<h1 style=\"text-align: center\" > Device Data Logger </h1>" LOGO \
            "<br><br>" \
            "<fieldset>" \
            "<legend>Press the button(s)</legend>" \
            "<p>Click to start or stop the haptic actuator</p>" \
            "<p>Commands related to button 1</p>" \
            "<button type=\"button\" onclick=\"start_haptic(1, 'start_btn_1')\" id=\"start_btn_1\">Start motor 1</button> " \
            "<select id=\"list_1\" onchange=\"update_pattern(parseInt(this.value), 1)\"> " \
                "<option value=\"1\">Normal Pattern</option> " \
                "<option value=\"2\">Strong Pattern</option> " \
                "<option value=\"3\">Soft Pattern</option> " \
            "</select> " \
            "<button type=\"button\" onclick=\"test_haptic(1, 'test_btn_1')\" id=\"test_btn_1\">Test all patterns</button> " \
            "</br>" \
            "<p>Commands related to button 2</p>" \
            "<button type=\"button\" onclick=\"start_haptic(2, 'start_btn_2')\" id=\"start_btn_2\">Start motor 2</button> " \
            "<select id=\"list_2\" onchange=\"update_pattern(parseInt(this.value), 2)\"> " \
                "<option value=\"1\">Normal Pattern</option> " \
                "<option value=\"2\">Strong Pattern</option> " \
                "<option value=\"3\">Soft Pattern</option> " \
            "</select> " \
            "<button type=\"button\" onclick=\"test_haptic(2, 'test_btn_2')\" id=\"test_btn_2\">Test all patterns</button> " \
            "</br>" \
            "</fieldset>" \
            "<script>" \
                "function btn_disable_function(motor_id, btn_ID) {" \
                    " let btn = document.getElementById(btn_ID);" \
                    " btn.innerText = \"Wait...\";" \
                    " btn.disabled = true;" \
                    " let button_type = btn_ID.slice(0, 4);" \
                    " if (button_type == \"test\") {" \
                        " setTimeout(function()" \
                        " {" \
                            " btn.innerText = \"Test all patterns\";" \
                            " btn.disabled = false;" \
                            " },2000);" \
                    " }" \
                    "else {" \
                        " setTimeout(function()" \
                        " {" \
                            " btn.innerText = `Start motor ${motor_id}`;" \
                            " btn.disabled = false;" \
                            " },1000);" \
                    "}" \
                "}" \
                "function start_haptic(motor_id, btn_id) { " \
                    " btn_disable_function(motor_id, btn_id);" \
                    " let xhttp = new XMLHttpRequest(); "\
                    " xhttp.onreadystatechange = function() { "\
                        "   if (this.readyState === 4 && this.status == 200) { " \
                            "   } "\
                        "}; "\
                    "xhttp.open(\"POST\", \"/\", true); "\
                    "xhttp.setRequestHeader(\"Content-type\", \"application/x-www-form-urlencoded\"); "\
                    "xhttp.send(`${motor_id}_Haptic_Motor`);"\
                "} "\
                "function update_pattern(pattern, motor_id) { " \
                    " let xhttp = new XMLHttpRequest(); "\
                    " xhttp.onreadystatechange = function() { "\
                        "   if (this.readyState === 4 && this.status == 200) { " \
                            "   } "\
                        "}; "\
                    "xhttp.open(\"POST\", \"/\", true); "\
                    "xhttp.setRequestHeader(\"Content-type\", \"application/x-www-form-urlencoded\"); "\
                    "xhttp.send(`${motor_id}_Haptic_Motor_pattern_${pattern}`);"\
                "} "\
                "function test_haptic(motor_id, btn_id) { " \
                    " btn_disable_function(motor_id, btn_id);" \
                    " let xhttp = new XMLHttpRequest(); "\
                    " xhttp.onreadystatechange = function() { "\
                        "   if (this.readyState === 4 && this.status == 200) { " \
                            "   } "\
                        "}; "\
                    "xhttp.open(\"POST\", \"/\", true); "\
                    "xhttp.setRequestHeader(\"Content-type\", \"application/x-www-form-urlencoded\"); "\
                    "xhttp.send(`${motor_id}_Haptic_Motor_test`);"\
                "} "\
            "</script>" \
        "</body>" \
        "</html>"

#endif /* HTTP_PAGES_H_ */
/* [] END OF FILE */