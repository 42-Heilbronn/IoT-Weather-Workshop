#include <log.h>
#include <weather_radio/weather_radio.h>
#include <wlan/wlan.h>
#include <cloud_uplink/cloud_uplink.h>

#define WLAN_SSID "wlan-ssid"
#define WLAN_PASSWORD "wlan-password"

#define BACKEND_DOMAIN "http://backend.domain"
#define BACKEND_API_KEY "supersecret"

#define UPLOAD_TIMEOUT 10

WeatherRadio radio;
CloudUplink uplink(BACKEND_DOMAIN, BACKEND_API_KEY);

void onDeviceJoined(double longitude, double latitude)
{
    LOG("WEATHER-RADIO", "Device joined - located at %f %f", latitude, longitude);
    while (!ensureWifiConnected(-1))
        LOG("WLAN", "No connection - continuing wait to register device");
    if (!uplink.updateLocation(longitude, latitude))
      LOG("UPLINK", "Failed to register with the cloud");
    else
      LOG("UPLINK", "Weather station online!");
}

void onDataReceived(const WeatherSensorData& data)
{
    LOG("WEATHER-RADIO", "Data recieved:\nTemp %f\nHum %f\nPressure %f\nWindSpeed %f\nWindDir %f\nRain %f", data.temperature, data.humidity, data.pressure, data.windSpeed, data.windDirection, data.rainIntensity);
    if (!ensureWifiConnected(UPLOAD_TIMEOUT * 1000))
    {
        LOG("WLAN", "No connection - discarding data");
        return;
    }
    CloudUplink::SensorData sensorData = {};

    sensorData.humidity = data.humidity;
    sensorData.temperature = data.temperature;
    sensorData.pressure = data.pressure;
    sensorData.rainIntensity = data.rainIntensity;
    sensorData.windDirection = data.windDirection;
    sensorData.windSpeed = data.windSpeed;
    if (!uplink.uploadData(sensorData))
      LOG("CLOUD", "Sensor data upload failed!");
    else
      LOG("CLOUD", "Sensor data upload sucessfull");
}

bool ensureWifiConnected(uint32_t timeout)
{
    uint32_t time = millis();

    while (wlan.getStatus() != WLAN::WLAN_READY)
    {
        if (millis() - time > timeout)
            return false;
        delay(500);
    }
    return true;
}

void setup()
{
    Serial.begin(115200);
    LOG("HUB", "Hello world");

    LOG("HUB", "Initiating WLAN connection....");
    wlan.connect(WLAN_SSID, WLAN_PASSWORD);

    radio.begin();
    radio.registerJoinCallback(onDeviceJoined);
    radio.registerDataCallback(onDataReceived);
    if (!radio.createHub())
    {
        LOG("WEATHER-RADIO", "Failed to create hub!");
        while (true)
            delay(1000);        
    }
    LOG("WEATHER-RADIO", "Hub listening...");
}

void loop()
{
    radio.processPackets();
    wlan.handle();
    delay(100);
}