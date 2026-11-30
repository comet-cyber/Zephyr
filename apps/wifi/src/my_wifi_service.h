#ifndef MY_WIFI_SERVICE_H
#define MY_WIFI_SERVICE_H

#include <string.h>

#include <zephyr/init.h>
#include <zephyr/sys/printk.h>
#include <whd_wifi_api.h>
#include <airoc_wifi.h>

#include <zephyr/net/net_if.h>
#include <zephyr/net/net_mgmt.h>
#include <zephyr/net/wifi_mgmt.h>

static struct net_mgmt_event_callback wifi_cb;
static struct net_mgmt_event_callback ipv4_cb;
void whd_custom_read_hardware();

void wifi_scan_result_handler(struct net_mgmt_event_callback *cb,
                              uint64_t mgmt_event,
                              struct net_if *iface);

void ipv4_mgmt_event_handler(struct net_mgmt_event_callback *cb,
                             uint64_t mgmt_event,
                             struct net_if *iface);

#endif /* MY_WIFI_SERVICE_H */