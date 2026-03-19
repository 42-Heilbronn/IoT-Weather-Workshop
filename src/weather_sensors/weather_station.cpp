#include "weather_station.h"

WeatherStation::WeatherStation() : gps(GPS_RX_PIN, GPS_TX_PIN), weatherMeter(WIND_DIRECTION_PIN, WIND_SPEED_PIN, RAIN_METER_PIN), bmpSensor()
{
    lastUpdate = 0;
}

void WeatherStation::begin()
{
    gps.begin();
    Wire.begin();
    shtSensor.begin();
    bmpSensor.begin();
    weatherMeter.begin();
}

void WeatherStation::update()
{
    uint32_t now = millis();

    gps.update();
    if (lastUpdate - now < 1000)
        return;
    shtSensor.read();
    lastUpdate = now;
}

float WeatherStation::getTemperature()
{
    return shtSensor.getTemperature();
}

float WeatherStation::getHumidity()
{   
    return shtSensor.getHumidity();
}

uint32_t WeatherStation::getAirPressure()
{
    return bmpSensor.getPressure();
}

float WeatherStation::getWindSpeed()
{
    return weatherMeter.getWindSpeed();
}

float WeatherStation::getWindDirection()
{
    return weatherMeter.getWindDirection();
}

float WeatherStation::getRainIntensity()
{
    return weatherMeter.getTotalRainfall();
}

GPS& WeatherStation::getGps()
{
    return gps;
}

void WeatherStation::logData()
{
    LOG("WEATHER STATION", "Temperature: %f", getTemperature());
    LOG("WEATHER STATION", "Humidity: %f", getHumidity());
    LOG("WEATHER STATION", "Air Pressure: %f", (float)getAirPressure() * 0.01);
    LOG("WEATHER STATION", "Wind Speed: %f", getWindSpeed());
    LOG("WEATHER STATION", "Wind Direction: %f", getWindDirection());
    LOG("WEATHER STATION", "Rain Intensity: %f", getRainIntensity());
}

