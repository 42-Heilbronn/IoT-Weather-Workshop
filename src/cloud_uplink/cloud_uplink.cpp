#include "cloud_uplink.h"
#include <mbedtls/base64.h>

CloudUplink::CloudUplink(const String& _domainName, const String& _stationApiKey) : domainName(_domainName), stationApiKey(_stationApiKey), stationId(0)
{
    unsigned char decoded[512];
    size_t decodedLen;
    JSONVar config;

    this->stationId = 0;
    if (mbedtls_base64_decode(decoded, sizeof(decoded), &decodedLen,
            (const unsigned char*)this->stationApiKey.c_str(), this->stationApiKey.length()) != 0)
    {
        LOG("CLOUD", "Failed to base64 decode station API key");
        return;
    }
    decoded[decodedLen] = '\0';
    config = JSON.parse((char*)decoded);
    if (!JSON.typeof(config).equals("object"))
    {
        LOG("CLOUD", "Station API key is not valid JSON");
        return;
    }
    this->stationId = (int)config["station_id"];
    LOG("CLOUD", "Loaded config for station id: %i", this->stationId);
}

bool CloudUplink::updateLocation(double longitude, double latitude)
{
    JSONVar stationData = { 0 };
    JSONVar response = { 0 };
    int status;

    stationData["longitude"] = longitude;
    stationData["latitude"] = latitude;
    status = this->patchJSON("/api/v1/stations/" + String(this->stationId), stationData, &response);
    if (status != HTTP_STATUS_OK)
        return false;
    return true;    
}

bool CloudUplink::uploadData(const SensorData& sensorData)
{
    JSONVar cloudData;
    int status;

    cloudData["temperature"] = sensorData.temperature;
    cloudData["humidity"] = sensorData.humidity;
    cloudData["pressure"] = sensorData.pressure;
    cloudData["wind_speed"] = sensorData.windSpeed;
    cloudData["wind_direction"] = sensorData.windDirection;
    cloudData["rain_intensity"] = sensorData.rainIntensity;
    status = this->postJSON("/api/v1/weather/" + String(this->stationId), cloudData, NULL);
    if (status != HTTP_STATUS_OK && status != HTTP_STATUS_CREATED)
        return false;
    return true;
}   

int CloudUplink::postJSON(const String& path, const JSONVar& body, JSONVar* response)
{
    return this->requestJSON("POST", path, body, response);
}

int CloudUplink::patchJSON(const String& path, const JSONVar& body, JSONVar* response)
{
    return this->requestJSON("PATCH", path, body, response);
}

int CloudUplink::getJSON(const String& path, JSONVar* response)
{
    WiFiClientSecure client;
    HTTPClient http;
    int statusCode;
    String responseStr;
    int connectionAttempts;

    client.setInsecure();
    connectionAttempts = 0;
    http.setConnectTimeout(8000);
    while (!http.begin(client, this->domainName + path))
    {
        if (connectionAttempts > 5)
        {
            LOG("CLOUD", "begin() failed. heap=%u rssi=%d\n", ESP.getFreeHeap(), WiFi.RSSI());
            return -1;
        }
        connectionAttempts++;
        delay(1000);
        LOG("CLOUD", "Could not connect - retrying...");
    }
    statusCode = http.GET();
    responseStr = http.getString();
    LOG("CLOUD", "GET status: %i", statusCode);
    LOG("CLOUD", "GET response: %s", responseStr.c_str());
    if (response)
        *response = JSON.parse(responseStr);
    http.end();
    return statusCode;
}

int CloudUplink::requestJSON(const char* method, const String& path, const JSONVar& body, JSONVar* response)
{
    WiFiClientSecure client;
    HTTPClient http;
    String jsonString;
    int statusCode;
    String responseStr;
    int connectionAttempts;

    client.setInsecure();
    connectionAttempts = 0;
    jsonString = JSON.stringify(body);
    http.setConnectTimeout(8000);
    while (!http.begin(client, this->domainName + path))
    {
        if (connectionAttempts > 5)
        {
            LOG("CLOUD", "begin() failed. heap=%u rssi=%d\n", ESP.getFreeHeap(), WiFi.RSSI());
            return -1;
        }
        connectionAttempts++;
        delay(1000);
        LOG("CLOUD", "Could not connect - retrying...");
    }
    http.addHeader("Content-Type", "application/json");
    http.addHeader("Authorization", "Bearer " + this->stationApiKey);
    statusCode = http.sendRequest(method, jsonString);
    responseStr = http.getString();
    LOG("CLOUD", "%s status: %i", method, statusCode);
    if (statusCode < 0)
        LOG("CLOUD", "%s error: %s heap=%u rssi=%d", method, HTTPClient::errorToString(statusCode).c_str(), ESP.getFreeHeap(), WiFi.RSSI());
    LOG("CLOUD", "%s response: %s", method, responseStr.c_str());
    if (response)
        *response = JSON.parse(responseStr);
    http.end();
    return statusCode;
}
