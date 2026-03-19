#include <log.h>
#include <weather_radio/weather_radio.h>
#include <weather_sensors/weather_station.h>

#define STATION_NAME "DevTestStation"
#define TRANSMITION_INTERVAL 10 //Every x seconds
#define JOIN_INTERVAL 10 //Every x seconds

WeatherRadio radio;
WeatherStation station;
int state;

void setup()
{
    Serial.begin(115200);
    LOG("NODE", "Hello world");
    
    if (!radio.begin())
    {
        while (true)
            delay(1000);
    }
    station.begin();
    LOG("NODE", "Setup Complete");
}

void loop()
{
    uint32_t satelliteCount = 0;
    static uint32_t lastSatelliteCount = 42424242;

    station.update();
    satelliteCount = station.getGps().getSatelliteCount();
    if (satelliteCount != lastSatelliteCount)
    {
        lastSatelliteCount = satelliteCount;
        LOG("GPS", "Satellite count: %i", satelliteCount);
    }
    switch (state)
    {
    case 0:
        if (satelliteCount == 0)
        {
            delay(100);
            return;
        }
        joinRadio();
        break;
    case 1:
        transmitSensorData();
    default:
        break;
    }
    delay(100);
}

void joinRadio()
{
    static uint32_t lastJoinTry = 0;
    double  longitude, latitude;
    uint32_t now;
    
    now = millis();
    if (lastJoinTry && now - lastJoinTry < (JOIN_INTERVAL * 1000))
        return;
    lastJoinTry = now;
    if (!station.getGps().getLocation(longitude, latitude))
        return;
    if (radio.join(STATION_NAME, longitude, latitude))
    {
        LOG("WEATHER-RADIO", "Joined hub...");
        state = 1;
    }
    else
        LOG("WEATHER-RADIO", "Failed to join hub!");
    return;
}

void transmitSensorData()
{
    static uint32_t lastTransmission = 0;
    WeatherSensorData sensorData;
    uint32_t now;

    now = millis();
    if (now - lastTransmission < (TRANSMITION_INTERVAL * 1000))
        return;
    lastTransmission = now;
    sensorData.humidity = station.getHumidity();
    sensorData.pressure = station.getAirPressure();
    sensorData.rainIntensity = station.getRainIntensity();
    sensorData.temperature = station.getTemperature();
    sensorData.windDirection = station.getWindDirection();
    sensorData.windSpeed = station.getWindSpeed();
    if (!radio.sendData(sensorData))
        LOG("WEATHER-RADIO", "Failed to transmit data");
    else
        LOG("WEATHER-RADIO", "Data send");
}
