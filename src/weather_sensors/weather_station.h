#ifndef WEATHER_STATION
#define WEATHER_STATION
#include "../gps/gps.h"
#include "SparkFun_Weather_Meter_Kit_Arduino_Library.h"
#include "BMP280.h"
#include "SHT31.h"
#include "../log.h"

#define GPS_TX_PIN 17
#define GPS_RX_PIN 16

#define WIND_SPEED_PIN 33
#define WIND_DIRECTION_PIN 34 
#define RAIN_METER_PIN 32

class WeatherStation
{
public:
    typedef SFEWeatherMeterKit WeatherMeter;

    WeatherStation();

    /*
        Initializes and starts sensor readings
    */
    void begin();

    /*
        Updates sensor data - to be called in a loop
    */
    void update();

    /*
        Retrieve sensor data
    */

    float       getTemperature();
    float       getHumidity();
    uint32_t    getAirPressure();
    float       getWindSpeed();
    float       getWindDirection();
    float       getRainIntensity();

    /*
        Returns GPS module reference
    */
    GPS&  getGps();

    /*
        Logs current sensor data 
    */
    void logData();
private:
    GPS             gps;
    WeatherMeter    weatherMeter;
    BMP280          bmpSensor;
    SHT31           shtSensor;
    uint32_t        lastUpdate;
};

#endif