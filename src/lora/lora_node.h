#ifndef LORA_NODE
#define LORA_NODE
#include "RadioLib.h"
#include "CRC.h"

#define PIN_CHIP_SELECT 5
#define PIN_RESET 14
#define PIN_DIO1 2
#define PIN_BUSY 35

#define MAX_NODE_PACKET_SIZE 50
#define MAX_LORA_PACKET_SIZE 256

class LoRaNode
{
public:
#pragma pack(push, 1)
    struct NodePacketHdr
    {
        uint8_t     magic;
        uint16_t    crc;
    };

    struct NodePacket
    {
        NodePacketHdr   hdr;
        uint8_t         data[MAX_NODE_PACKET_SIZE];
    };
#pragma pack(pop)
   
    LoRaNode();

    /*
        Initializes LoRa Node
    */
    bool begin();

    /*
        Blocking recieve
        Starts recieving until a timeout the length of 100 LoRa symbols happens or a packet arrives
    */
    bool receive(uint8_t* buffer, size_t& size);
    bool receive(String& str);

    /*
        Blocking send
        Sends the data and returns on completion
    */
    bool send(const uint8_t* buffer, size_t size);
    bool send(String& str);

    /*
        Async recieve
        Starts recieving
    */
    bool listen();
    void stopListening();

    /*
        Set packet magic
    */
    void    setMagic(uint8_t _magic);

    /*
        Get packet magic
    */
    uint8_t getMagic();

    /*
        Get packet magic
    */
    int     getStatus();

    /*
        Returns wether a packet has been asyncronically recieved
    */
    bool    packetReceived();

    /*
        Reads the packet asyncronically recieved
    */
    bool    readPacket(String& str);
    bool    readPacket(uint8_t* buffer, size_t& size);

    /*
        Converts RadioLib error codes to human readable strings
    */
    static inline String radioLibErrStr(int16_t err) {
        switch (err) {
            case RADIOLIB_ERR_NONE:            return F("OK");

            // Common receive/transmit/runtime errors
            #if defined(RADIOLIB_ERR_CRC_MISMATCH)
            case RADIOLIB_ERR_CRC_MISMATCH:    return F("CRC mismatch");
            #endif
            #if defined(RADIOLIB_ERR_PACKET_TOO_LONG)
            case RADIOLIB_ERR_PACKET_TOO_LONG: return F("Packet too long");
            #endif
            #if defined(RADIOLIB_ERR_RX_TIMEOUT)
            case RADIOLIB_ERR_RX_TIMEOUT:      return F("RX timeout");
            #endif
            #if defined(RADIOLIB_ERR_INVALID_BANDWIDTH)
            case RADIOLIB_ERR_INVALID_BANDWIDTH: return F("Invalid bandwidth");
            #endif
            #if defined(RADIOLIB_ERR_INVALID_SPREADING_FACTOR)
            case RADIOLIB_ERR_INVALID_SPREADING_FACTOR: return F("Invalid spreading factor");
            #endif
            #if defined(RADIOLIB_ERR_INVALID_CODING_RATE)
            case RADIOLIB_ERR_INVALID_CODING_RATE: return F("Invalid coding rate");
            #endif
            #if defined(RADIOLIB_ERR_INVALID_FREQUENCY)
            case RADIOLIB_ERR_INVALID_FREQUENCY: return F("Invalid frequency");
            #endif
            #if defined(RADIOLIB_ERR_INVALID_OUTPUT_POWER)
            case RADIOLIB_ERR_INVALID_OUTPUT_POWER: return F("Invalid output power");
            #endif
            #if defined(RADIOLIB_ERR_INVALID_BIT_RATE)
            case RADIOLIB_ERR_INVALID_BIT_RATE: return F("Invalid bit rate");
            #endif

            // Hardware / init
            #if defined(RADIOLIB_ERR_CHIP_NOT_FOUND)
            case RADIOLIB_ERR_CHIP_NOT_FOUND:  return F("Chip not found");
            #endif
            #if defined(RADIOLIB_ERR_SPI_WRITE_FAILED)
            case RADIOLIB_ERR_SPI_WRITE_FAILED:return F("SPI write failed");
            #endif
            #if defined(RADIOLIB_ERR_SPI_CMD_TIMEOUT)
            case RADIOLIB_ERR_SPI_CMD_TIMEOUT: return F("SPI command timeout");
            #endif
            #if defined(RADIOLIB_ERR_WRONG_MODEM)
            case RADIOLIB_ERR_WRONG_MODEM:     return F("Wrong modem");
            #endif

            // DIO/IRQ / miscellaneous
            #if defined(RADIOLIB_ERR_UNKNOWN)
            case RADIOLIB_ERR_UNKNOWN:         return F("Unknown error");
            #endif
            #if defined(RADIOLIB_ERR_INVALID_CRYSTAL_FREQ)
            case RADIOLIB_ERR_INVALID_CRYSTAL_FREQ: return F("Invalid crystal freq");
            #endif
            #if defined(RADIOLIB_ERR_INVALID_RSSI_OFFSET)
            case RADIOLIB_ERR_INVALID_RSSI_OFFSET: return F("Invalid RSSI offset");
            #endif
            #if defined(RADIOLIB_ERR_INVALID_ENCODING)
            case RADIOLIB_ERR_INVALID_ENCODING: return F("Invalid encoding");
            #endif
            default:
            return String(F("ERR(")) + String(err) + String(F(")"));
        }
    }
private:
    static void onReceive();

    SX1262  radio;
    int     status;
    uint8_t magic;
    bool    received;
};

extern LoRaNode LoRa;

#endif
