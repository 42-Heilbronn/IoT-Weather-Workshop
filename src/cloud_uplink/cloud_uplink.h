#ifndef CLOUD_UPLINK_H
#define CLOUD_UPLINK_H
#include "Arduino_JSON.h"
#include "HTTPClient.h"
#include "WiFi.h"
#include "WiFiClientSecure.h"
#include "../log.h"

#define HTTP_STATUS_OK 200
#define HTTP_STATUS_CREATED 201

class CloudUplink
{
public:
    struct SensorData
    {
        float temperature;
        float humidity;
        float pressure;
        float windSpeed;
        float windDirection;
        float rainIntensity;
    };

    CloudUplink(const String& _domainName, const String& _stationApiKey);

    /*
        Gets station data and updates location via the API
    */
    bool updateLocation(double longitude, double latitude);

    /*
        Uploads sensor data to the cloud
    */
    bool uploadData(const SensorData& sensorData);

private:
    int postJSON(const String& path, const JSONVar& body, JSONVar* response);
    int patchJSON(const String& path, const JSONVar& body, JSONVar* response);
    int getJSON(const String& path, JSONVar* response);
    int requestJSON(const char* method, const String& path, const JSONVar& body, JSONVar* response);

    String stationApiKey;
    String domainName;
    int stationId;
};

#endif