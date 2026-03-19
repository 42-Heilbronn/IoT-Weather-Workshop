#include "weather_radio.h"

WeatherRadio::WeatherRadio()
{

}

bool WeatherRadio::begin()
{
    if (!LoRa.begin())
    {
        LOG("WEATHER-RADIO", "LoRa begin failed: %s", LoRaNode::radioLibErrStr(LoRa.getStatus()).c_str());
        return false;
    }
    return true;
}

bool WeatherRadio::join(double longitude, double latitude)
{
    size_t staNameLen;
    uint8_t buffer[MAX_NODE_PACKET_SIZE];
    RadioPacket* packet;
    size_t packetSize = MAX_NODE_PACKET_SIZE;
    
    packet = reinterpret_cast<RadioPacket*>(buffer);
    memset(buffer, 0, MAX_NODE_PACKET_SIZE);
    packet->hdr.type = WPACKET_TYPE_JOIN;
    if (!LoRa.send(buffer, WPACKET_SIZE_JOIN))
    {
        LOG("WEATHER-RADIO", "LoRa send failed: %s", LoRaNode::radioLibErrStr(LoRa.getStatus()).c_str());
        return false;
    }
    LOG("WEATHER-RADIO", "Join request sent");
    memset(buffer, 0, MAX_NODE_PACKET_SIZE);
    if (!LoRa.receive(buffer, packetSize))
    {
        LOG("WEATHER-RADIO", "LoRa receive failed: %s", LoRaNode::radioLibErrStr(LoRa.getStatus()).c_str());
        return false;
    }
    LOG("WEATHER-RADIO", "Accept recieved");
    if (packet->hdr.type != WPACKET_TYPE_ACCEPT)
    {
        LOG("WEATHER-RADIO", "No accept package!");
        return false;
    }
    memset(buffer, 0, MAX_NODE_PACKET_SIZE);
    packet->hdr.type = WPACKET_TYPE_POSITION;
    packet->position.longitude = longitude;
    packet->position.latitude = latitude;
    if (!LoRa.send(buffer, WPACKET_SIZE_POSITION))
    {
        LOG("WEATHER-RADIO", "LoRa send failed: %s", LoRaNode::radioLibErrStr(LoRa.getStatus()).c_str());
        return false;
    }
    LOG("WEATHER-RADIO", "Position sent");
    memset(buffer, 0, MAX_NODE_PACKET_SIZE);
    return true;
}

bool WeatherRadio::sendData(const WeatherSensorData& weatherData)
{
    RadioPacket packet;

    memset(&packet, 0, sizeof(RadioPacket));
    memcpy(&packet.weather.data, &weatherData, sizeof(WeatherSensorData));
    packet.hdr.type = WPACKET_TYPE_WDATA;
    if (!LoRa.send(reinterpret_cast<const uint8_t*>(&packet), WPACKET_SIZE_WDATA))
    {
        LOG("WEATHER-RADIO", "LoRa send failed: %s", LoRaNode::radioLibErrStr(LoRa.getStatus()).c_str());
        return false;
    }
    return true;
}

bool WeatherRadio::createHub()
{
    if (!LoRa.listen())
    {
        LOG("WEATHER-RADIO", "LoRa listen failed: %s", LoRaNode::radioLibErrStr(LoRa.getStatus()).c_str());
        return false;
    }
    return true;
}

void WeatherRadio::registerJoinCallback(DevJoinProc joinProc)
{
    onDeviceJoin = joinProc;
}

void WeatherRadio::registerDataCallback(DataRecievedProc receivedProc)
{
    onDataReceived = receivedProc;
}

void WeatherRadio::processPackets()
{
    RadioPacket* packet;
    uint8_t buffer[MAX_NODE_PACKET_SIZE];
    size_t packetSize = MAX_NODE_PACKET_SIZE;

    packet = reinterpret_cast<RadioPacket*>(buffer);
    if (!LoRa.packetReceived())
        return;
    LOG("WEATHER-RADIO", "Packet recieved...");
    memset(buffer, 0, MAX_NODE_PACKET_SIZE);
    if (!LoRa.readPacket(buffer, packetSize))
    {
        LOG("WEATHER-RADIO", "readPacket failed: %s", LoRaNode::radioLibErrStr(LoRa.getStatus()).c_str());
        return;
    }
    LOG("WEATHER-RADIO", "Packet read type: %i", packet->hdr.type);

    // Validate packet type before processing
    if (packet->hdr.type != WPACKET_TYPE_JOIN &&
        packet->hdr.type != WPACKET_TYPE_WDATA &&
        packet->hdr.type != WPACKET_TYPE_ACCEPT &&
        packet->hdr.type != WPACKET_TYPE_POSITION)
    {
        LOG("WEATHER-RADIO", "Received invalid packet type (%i) - rejecting!", packet->hdr.type);
        return;
    }

    switch (packet->hdr.type)
    {
    case WPACKET_TYPE_JOIN:
        this->handleJoin(packet);
        break;
    case WPACKET_TYPE_WDATA:
        this->handleData(packet);
        break;
    default:
        LOG("WEATHER-RADIO", "Received packet type (%i) not handled in hub mode", packet->hdr.type);
        break;
    }
}

void WeatherRadio::handleJoin(RadioPacket* packet)
{
    size_t packetSize = MAX_NODE_PACKET_SIZE;

    LOG("WEATHER-RADIO", "Handling join");
    memset(packet, 0, MAX_NODE_PACKET_SIZE);
    LOG("WEATHER-RADIO", "Cleared & Copied buffer");
    packet->hdr.type = WPACKET_TYPE_ACCEPT;
    packet->accept.magic = WACCEPT_PACKET_MAGIC;
    LoRa.stopListening();
    if (!LoRa.send(reinterpret_cast<const uint8_t*>(packet), WPACKET_SIZE_ACCEPT))
    {
        LOG("LoRa", "LoRa send failed: %s", LoRaNode::radioLibErrStr(LoRa.getStatus()).c_str());
        return;
    }
    LOG("WEATHER-RADIO", "Sent accept..");
    if (!LoRa.receive(reinterpret_cast<uint8_t*>(packet), packetSize))
    {
        LOG("LoRa", "LoRa receive failed: %s", LoRaNode::radioLibErrStr(LoRa.getStatus()).c_str());
        return;
    }
    LOG("WEATHER-RADIO", "Recieved position");
    if (!LoRa.listen())
        LOG("LoRa", "LoRa listen failed: %s", LoRaNode::radioLibErrStr(LoRa.getStatus()).c_str());
    if (packet->hdr.type != WPACKET_TYPE_POSITION)
        return;
    if (this->onDeviceJoin)
        this->onDeviceJoin(packet->position.longitude, packet->position.latitude);    
}

void WeatherRadio::handleData(RadioPacket* packet)
{
    if (this->onDataReceived)
        this->onDataReceived(packet->weather.data); 
}
