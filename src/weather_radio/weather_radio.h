#ifndef WEATHER_RADIO_H
#define WEATHER_RADIO_H
#include "../lora/lora_node.h"
#include "../log.h"

#define WPACKET_TYPE_JOIN 4
#define WPACKET_TYPE_ACCEPT 1
#define WPACKET_TYPE_WDATA 2
#define WPACKET_TYPE_POSITION 3

#define WPACKET_SIZE_JOIN (sizeof(RadioPacketHdr) + 21)
#define WPACKET_SIZE_ACCEPT (sizeof(RadioPacketHdr) + 1)
#define WPACKET_SIZE_WDATA (sizeof(RadioPacketHdr) + sizeof(WeatherSensorData))
#define WPACKET_SIZE_POSITION (sizeof(RadioPacketHdr) + (sizeof(double) * 2))

#define WMAX_STATION_NAME_LEN 20
#ifndef WACCEPT_PACKET_MAGIC
  #define WACCEPT_PACKET_MAGIC 42
#endif

#pragma pack(push, 1)
struct WeatherSensorData
{
    float temperature;
    float humidity;
    float pressure;
    float windSpeed;
    float windDirection;
    float rainIntensity;
};
#pragma pack(pop)

class WeatherRadio
{
public:
    typedef void (*DevJoinProc)(double longitude, double latitude);
    typedef void (*DataRecievedProc)(const WeatherSensorData& weatherData);

#pragma pack(push, 1)
    struct RadioPacketHdr
    {
        uint8_t type;
        uint8_t flags;
    };

    struct RadioPacket
    {
        RadioPacketHdr           hdr;
        union {
            struct {
                WeatherSensorData   data;
            } weather;
            
            struct {
                char name[(WMAX_STATION_NAME_LEN + 1)];
            } join;

            struct {
                double longitude;
                double latitude;
            } position;
            
            struct {
                uint8_t magic;
            } accept;
        };
    };
#pragma pack(pop)

    WeatherRadio();

    /*
        Initializes the weather radio
    */
    bool begin();

    // Node 
    /*
        Tries to join the network with the given station name and position
    */
    bool join(double longitude, double latitude);

    /*
        Blocks until data is send
    */
    bool sendData(const WeatherSensorData& weatherData);
    
    // Hub
    /*
        Creates a hub that listens for stations
    */
    bool createHub();

    /*
        Registers a callback that is called when a new device joins
    */
    void registerJoinCallback(DevJoinProc joinProc);

    /*
        Registers a callback that is called when new data is recieved
    */
    void registerDataCallback(DataRecievedProc receivedProc);

    /*
        To be called in a loop to process incoming packets
    */
    void processPackets();

private:
    void handleJoin(RadioPacket* packet);
    void handleData(RadioPacket* packet);

    DevJoinProc         onDeviceJoin;
    DataRecievedProc    onDataReceived;
};


#endif
