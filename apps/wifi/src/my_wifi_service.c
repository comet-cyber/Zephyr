
#include "my_wifi_service.h"

void whd_custom_read_hardware(void)
{
    whd_interface_t ifp = airoc_wifi_get_whd_interface();
    if (ifp == NULL)
    {
        printk("Failed to get WHD interface\n");
        return;
    }

    char wifi_version[128];
    char clm_version[128];
    whd_mac_t mac;

    whd_wifi_get_wifi_version(ifp, wifi_version, sizeof(wifi_version));
    if (wifi_version[0] != '\0')
    {
        printk("WLAN Firmware Version: %s\n", wifi_version);
    }
    else
    {
        printk("Failed to get WLAN firmware version\n");
    }

    whd_wifi_get_clm_version(ifp, clm_version, sizeof(clm_version));
    if (clm_version[0] != '\0')
    {
        printk("CLM Version: %s\n", clm_version);
    }
    else
    {
        printk("Failed to get CLM version\n");
    }

    whd_wifi_get_mac_address(ifp, &mac);
    if (mac.octet[0] != 0)
    {
        printk("MAC Address: %02x:%02x:%02x:%02x:%02x:%02x\n", mac.octet[0], mac.octet[1], mac.octet[2], mac.octet[3], mac.octet[4], mac.octet[5]);
    }
    else
    {
        printk("Failed to get MAC address\n");
    }
}

void wifi_scan_result_handler(struct net_mgmt_event_callback *cb,
                              uint64_t mgmt_event,
                              struct net_if *iface)
{
    switch(mgmt_event)
    {
        case NET_EVENT_WIFI_SCAN_RESULT:
            {
                struct wifi_scan_result *scan_result = (struct wifi_scan_result *)cb->info;
                printk("Scan Result: SSID: %.*s\n"
                       "channel: %d\n"
                       "BSSID: %02x:%02x:%02x:%02x:%02x:%02x\n"
                       "RSSI: %d\n"
                       "security: %s\n",
                       scan_result->ssid_length,
                       scan_result->ssid,
                       scan_result->channel,
                       scan_result->mac[0], scan_result->mac[1], scan_result->mac[2],
                       scan_result->mac[3], scan_result->mac[4], scan_result->mac[5],
                       scan_result->rssi,
                       wifi_security_txt(scan_result->security));
            }
            break;

        case NET_EVENT_WIFI_SCAN_DONE:
            printk("=== 扫描全部完成！ ===\n");
            break;
        case NET_EVENT_WIFI_CONNECT_RESULT:
            {
                struct wifi_status *status = (struct wifi_status *)cb->info;
                if (status->status == WIFI_STATUS_CONN_SUCCESS)
                {
                    printk("=== 连接成功！ ===\n");
                }
                else
                {
                    printk("=== 连接失败，错误码：%d ===\n", status->status);
                }
            }
            break;
        case NET_EVENT_WIFI_DISCONNECT_RESULT:
            {
                struct wifi_status *status = (struct wifi_status *)cb->info;
                printk("=== 已断开连接，原因码：%d ===\n", status->status);
            }
            break;
        default:
            break;
    }
}

void ipv4_mgmt_event_handler(struct net_mgmt_event_callback *cb,
                             uint64_t mgmt_event,
                             struct net_if *iface)
{
    if (mgmt_event != NET_EVENT_IPV4_ADDR_ADD)
    {
        return;
    }
    struct net_if_config *cfg = net_if_get_config(iface);
    if (cfg == NULL || cfg->ip.ipv4 == NULL)
    {
        return;
    }
    for (int i = 0; i < NET_IF_MAX_IPV4_ADDR; i++)
    {
        /* 过滤掉非 DHCP 分配的地址槽位 */
        if (cfg->ip.ipv4->unicast[i].ipv4.addr_type != NET_ADDR_DHCP)
        {
            continue;
        }

        char ip_buf[NET_IPV4_ADDR_LEN];
        char mask_buf[NET_IPV4_ADDR_LEN];
        char gw_buf[NET_IPV4_ADDR_LEN];

        /* [Zephyr 公开调用 API] 将二进制 IP、掩码、网关转为点分十进制字符串打印 */
        printk("=== DHCPv4 分配成功！ ===\n"
               "  本机 IP : %s\n"
               "  子网掩码: %s\n"
               "  默认网关: %s\n"
               "  租期时间: %u 秒\n",
               net_addr_ntop(NET_AF_INET,
                             &cfg->ip.ipv4->unicast[i].ipv4.address.in_addr,
                             ip_buf, sizeof(ip_buf)),
               net_addr_ntop(NET_AF_INET,
                             &cfg->ip.ipv4->unicast[i].netmask,
                             mask_buf, sizeof(mask_buf)),
               net_addr_ntop(NET_AF_INET,
                             &cfg->ip.ipv4->gw,
                             gw_buf, sizeof(gw_buf)),
               cfg->dhcpv4.lease_time);
    }
}                             