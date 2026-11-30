#include <zephyr/kernel.h>
#include <zephyr/init.h>
#include <zephyr/sys/printk.h>
#include <whd_wifi_api.h>


#include "my_wifi_service.h"

#define WIFI_SSID "Redmi_514"
#define WIFI_PSK "51466666"

struct wifi_connect_req_params cnx_params = {
    .ssid = (const uint8_t *)WIFI_SSID,
    .ssid_length = sizeof(WIFI_SSID) - 1,
    .psk = (const uint8_t *)WIFI_PSK,
    .psk_length = sizeof(WIFI_PSK) - 1,
    .channel = WIFI_CHANNEL_ANY, // 自动匹配信道（或直接填 6）
    .band = WIFI_FREQ_BAND_2_4_GHZ,
    .security = WIFI_SECURITY_TYPE_PSK, // 对应刚才扫出来的 WPA2-PSK
};


int main(){

    /* 1. 获取默认 Wi-Fi STA 网卡对象（记得判空 if (iface == NULL)） */
    struct net_if *iface = net_if_get_wifi_sta();

    /* 2. 初始化并添加刚才写的回调结构体 */
    net_mgmt_init_event_callback(&wifi_cb, wifi_scan_result_handler,
                                 NET_EVENT_WIFI_SCAN_RESULT | NET_EVENT_WIFI_SCAN_DONE | NET_EVENT_WIFI_CONNECT_RESULT | NET_EVENT_WIFI_DISCONNECT_RESULT);
    net_mgmt_add_event_callback(&wifi_cb);
    net_mgmt_init_event_callback(&ipv4_cb, ipv4_mgmt_event_handler,
                                 NET_EVENT_IPV4_ADDR_ADD);
    net_mgmt_add_event_callback(&ipv4_cb);
    /* 3. 下发扫描请求（传 NULL, 0 表示用默认全信道主动扫描；返回 0 代表启动成功） */
//    int ret = net_mgmt(NET_REQUEST_WIFI_SCAN, iface, NULL, 0);
    int ret = net_mgmt(NET_REQUEST_WIFI_CONNECT, iface,
                       &cnx_params, sizeof(struct wifi_connect_req_params));
    if (ret != 0)
    {
        printk("发起连接请求失败，返回值: %d\n", ret);
    }
    else
    {
        printk("连接请求已下发，正在四次握手...\n");
    }

    return 0;
} 
