#include "wlan.h"
#include "WiFi.h"

WLAN wlan;

WLAN::WLAN()
{
    reconnect = false;
    pendingReconnect = false;
    status = WLAN_DISCONNECTED;
    WiFi.setSleep(false);
    WiFi.onEvent(callbackConnected, WiFiEvent_t::ARDUINO_EVENT_WIFI_STA_CONNECTED);
    WiFi.onEvent(callbackReceivedIp, WiFiEvent_t::ARDUINO_EVENT_WIFI_STA_GOT_IP);
    WiFi.onEvent(callbackDisconnected, WiFiEvent_t::ARDUINO_EVENT_WIFI_STA_DISCONNECTED);
}

void WLAN::connect(const char* _ssid, const char* _password)
{
    LOG("WLAN", "Trying to connect to ssid: %s", _ssid);
    this->ssid = String(_ssid);
    this->password = String(_password);
    WiFi.mode(WIFI_STA);
    reconnect = false;
    WiFi.disconnect();
    delay(500);
    reconnect = true;
    WiFi.setTxPower(WIFI_POWER_19_5dBm);
    WiFi.begin(this->ssid, this->password);
    status = WLAN_CONNECTING;
}

void WLAN::disconnect()
{
    LOG("WLAN", "Disconnecting...");
    reconnect = false;
    WiFi.disconnect(true);
}

const char* WLAN::statusToStr(wl_status_t status)
{
    switch (status) 
    {
        case WL_IDLE_STATUS:      
            return "Idle";
        case WL_NO_SSID_AVAIL:    
            return "SSID not available";
        case WL_SCAN_COMPLETED:   
            return "Scan completed";
        case WL_CONNECTED:        
            return "Connected";
        case WL_CONNECT_FAILED:   
            return "Connection failed";
        case WL_CONNECTION_LOST:  
            return "Connection lost";
        case WL_DISCONNECTED:     
            return "Disconnected";
        default:                  
            return "Unknown";
    }
}

WLAN::WlanStatus WLAN::getStatus()
{
    return status;
}

void WLAN::logSignalStrength()
{
    static int8_t lastRssi = 0;
    int8_t rssi;

    rssi = WiFi.RSSI();
    if (rssi == lastRssi)
        return;
    lastRssi = rssi;
    LOG("WLAN", "Signal strength: %i dBm", rssi);
}

void WLAN::callbackConnected(WiFiEvent_t event, WiFiEventInfo_t info)
{
    wlan.status = WLAN_CONNECTED;
    LOG("WLAN", "Connected successfully");
}

void WLAN::callbackReceivedIp(WiFiEvent_t event, WiFiEventInfo_t info)
{
    wlan.status = WLAN_READY;
    LOG("WLAN", "Received IP: %s", WiFi.localIP().toString().c_str());
}

void WLAN::callbackDisconnected(WiFiEvent_t event, WiFiEventInfo_t info)
{
    wlan.status = WLAN_DISCONNECTED;
    LOG("WLAN", "Disconnected from WLAN");
    if (!wlan.reconnect)
        return;
    LOG("WLAN", "Lost connection - reason: %i", info.wifi_sta_disconnected.reason);
    wlan.pendingReconnect = true;
}

void WLAN::handle()
{
    if (!pendingReconnect)
        return;
    pendingReconnect = false;
    LOG("WLAN", "Reconnecting...");
    WiFi.begin(ssid, password);
}
