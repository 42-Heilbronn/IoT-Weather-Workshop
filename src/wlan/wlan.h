#ifndef WLAN_H
#define WLAN_H
#include "WiFi.h"
#include "../log.h"

class WLAN
{
public:
    enum WlanStatus
    {
        WLAN_CONNECTING,
        WLAN_CONNECTED,
        WLAN_READY,
        WLAN_DISCONNECTED,
    };

    WLAN();

    /*
        Tries to connect to the network specified with the password provided
    */
    void connect(const char* ssid, const char* password);
    
    /*
        Disconnects any open connection
    */
    void disconnect();    

    /*
        Converts a wl_status_t to text
    */
    const char* statusToStr(wl_status_t status);

    /*
        Returns current connection status
    */
    WlanStatus getStatus();

    /*
        Logs current signal strength in dBm on change
    */
    void logSignalStrength();

    /*
        Must be called from loop() to handle reconnection
    */
    void handle();
private:
    static void callbackConnected(WiFiEvent_t event, WiFiEventInfo_t info);
    static void callbackReceivedIp(WiFiEvent_t event, WiFiEventInfo_t info);
    static void callbackDisconnected(WiFiEvent_t event, WiFiEventInfo_t info);

    String ssid;
    String password;
    bool reconnect;
    bool pendingReconnect;
    WlanStatus status;
};

extern WLAN wlan;

#endif
