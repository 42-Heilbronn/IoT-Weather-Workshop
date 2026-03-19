#include "gps.h"

#define LOG(level, msg, ...) Serial.printf("[" level "] " msg "\n" , ##__VA_ARGS__)

GPS::GPS(uint8_t _rxPin, uint8_t _txPin) : serial(2), longitude(4242), latitude(4242)
{
    rxPin = _rxPin;
    txPin = _txPin;
}

void GPS::begin()
{
    this->serial.begin(9600, SERIAL_8N1, rxPin, txPin);
}

bool GPS::querySerialData()
{
    while (this->serial.available() > 0)
    {
        char c = this->serial.read();
        if (this->engine.encode(c))
            return true;
    }
    return false;
}

void GPS::update()
{
    this->querySerialData();
    if (this->engine.location.isUpdated())
    {
        this->latitude = this->engine.location.lat();
        this->longitude = this->engine.location.lng();
    }
}

void GPS::findSatellites()
{
    uint32_t start = millis();
    uint32_t startSearch = millis();
    while (this->engine.satellites.value() < 1)
    {
        this->querySerialData();
        // if (this->querySerialData())
        //     LOG("GPS", "Got data!");
        // if (this->engine.location.isValid())
        //     LOG("GPS", "Got location");
        delay(100);
        if (millis() - start > 1000)
        {
            Serial.print(".");
            start = millis();
        }
        if (millis() - startSearch > 8000 && engine.charsProcessed() < 10)
        {
            Serial.print("\n");
            Serial.println("No GPS detected: check wiring");
            while(true)
            delay(1000);
        }
    }
    Serial.print("\n");
}

uint32_t GPS::getSatelliteCount()
{
    return this->engine.satellites.value();
}

uint32_t GPS::getPrecision()
{
    if (!this->engine.hdop.isValid())
        return -1;
    return this->engine.hdop.value();
}

bool GPS::getLocation(double &_longitude, double& _latitude)
{
    if (longitude > 180 || longitude < -180)
        return false;
    if (latitude > 90 || latitude < -90)
        return false;
    _longitude = longitude;
    _latitude = latitude;
    return true;
}
