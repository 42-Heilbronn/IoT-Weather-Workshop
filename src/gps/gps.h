#ifndef GPS_H
#define GPS_H
#include "TinyGPS++.h"

class GPS
{
public:
    GPS(uint8_t _rxPin, uint8_t _txPin);

    /*
        Initializes connection with GPS module
    */
    void begin();

    /*
        Blocks until the GPS module has found at least 1 satellite
    */
    void findSatellites();

    /*
        Updates internal state
        Should be called in a loop
    */
    void update();

    /*
        Returns the count of satellites in reach
    */
    uint32_t getSatelliteCount();

    /*
        Returns HDOP(Horizontal Dilution of Precision)
        < 1  -> Perfect
        < 5  -> Good
        > 10 -> Really Bad
    */
    uint32_t getPrecision();

    /*
        Returns most recent location
    */
    bool getLocation(double &_longitude, double& _latitude);
private:
    /*
        Reads GPS data from serial connection with GPS module 
    */
    bool querySerialData();

    static constexpr uint8_t uart = 2;
    static constexpr uint8_t baud = 9600;

    uint8_t rxPin;
    uint8_t txPin;
    HardwareSerial  serial;
    TinyGPSPlus     engine;
    double          longitude;
    double          latitude;
};

#endif
