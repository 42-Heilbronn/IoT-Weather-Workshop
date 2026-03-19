#include "lora_node.h"

LoRaNode LoRa;

LoRaNode::LoRaNode() : magic(0x42), radio(new Module(PIN_CHIP_SELECT, PIN_DIO1, PIN_RESET, PIN_BUSY)), status(RADIOLIB_ERR_NONE)
{

}

bool LoRaNode::begin()
{
    this->status = this->radio.begin();
    this->radio.setCRC(true);
    this->radio.explicitHeader();
    return this->status == RADIOLIB_ERR_NONE;
}

bool LoRaNode::listen()
{
    this->received = false;
    this->radio.setPacketReceivedAction(onReceive);
    this->status = this->radio.startReceive();
    if (this->status == RADIOLIB_ERR_NONE) 
       return true;
    return false;
}

void LoRaNode::stopListening()
{
    this->radio.standby();
}

bool LoRaNode::receive(uint8_t* buffer, size_t& size)
{
    NodePacket* packet;
    uint8_t packetBuffer[MAX_LORA_PACKET_SIZE];
    uint16_t packetCrc;
    size_t packetSize;

    packet = reinterpret_cast<NodePacket*>(packetBuffer);
    if (size < MAX_NODE_PACKET_SIZE)
    {
        this->status = RADIOLIB_ERR_PACKET_TOO_LONG;
        return false;
    }
    this->status = this->radio.receive(packetBuffer, MAX_LORA_PACKET_SIZE);
    if (this->status != RADIOLIB_ERR_NONE)
        return false;
    if (packet->hdr.magic != this->magic)
    {
        this->status = RADIOLIB_ERR_INVALID_ENCODING;
        return false;
    }
    packetSize = this->radio.getPacketLength(false);
    if (packetSize < sizeof(NodePacketHdr))
    {
        this->status = RADIOLIB_ERR_INVALID_ENCODING;
        return false;
    }    
    packetCrc = packet->hdr.crc;
    packet->hdr.crc = 0;
    if (packetCrc != calcCRC16(packetBuffer, packetSize))
    {
        this->status = RADIOLIB_ERR_CRC_MISMATCH;
        return false;
    }
    packetSize -= sizeof(NodePacketHdr);
    memcpy(buffer, packet->data, packetSize);
    size = packetSize;
    return true;
}

bool LoRaNode::receive(String& str)
{
    uint8_t packetBuffer[MAX_NODE_PACKET_SIZE];
    size_t packetSize;
    bool success;

    packetSize = MAX_NODE_PACKET_SIZE;
    success = this->receive(packetBuffer, packetSize);
    if (!success)
        return false;
    str = String(packetBuffer, packetSize);
    return true;
}

bool LoRaNode::send(const uint8_t* buffer, size_t size)
{
    NodePacket packet;

    if (size > MAX_NODE_PACKET_SIZE)
    {
        this->status = RADIOLIB_ERR_PACKET_TOO_LONG;
        return false;
    }
    memcpy(packet.data, buffer, size);
    packet.hdr.magic = this->magic;
    packet.hdr.crc = 0;
    packet.hdr.crc = calcCRC16(reinterpret_cast<const uint8_t*>(&packet), sizeof(NodePacketHdr) + size);
    this->status = this->radio.transmit(reinterpret_cast<const uint8_t*>(&packet), sizeof(NodePacketHdr) + size);
    return status == RADIOLIB_ERR_NONE;
}

bool LoRaNode::send(String& str)
{
    return this->send(reinterpret_cast<const uint8_t*>(str.c_str()), static_cast<size_t>(str.length()));
}

void LoRaNode::setMagic(uint8_t _magic)
{
    this->magic = _magic;
}

uint8_t LoRaNode::getMagic()
{
    return this->magic;
}

int LoRaNode::getStatus()
{
    return this->status;
}

bool LoRaNode::packetReceived()
{
    return this->received;
}

bool LoRaNode::readPacket(String& str)
{
    uint8_t packetBuffer[MAX_NODE_PACKET_SIZE];
    size_t packetSize;
    bool success;

    packetSize = MAX_NODE_PACKET_SIZE;
    success = this->readPacket(packetBuffer, packetSize);
    if (!success)
        return false;
    str = String(packetBuffer, packetSize);
    return true;
}

bool LoRaNode::readPacket(uint8_t* buffer, size_t& size)
{
    NodePacket* packet;
    uint8_t packetBuffer[MAX_LORA_PACKET_SIZE];
    uint16_t packetCrc;
    size_t packetSize;

    packet = (NodePacket*)packetBuffer;
    if (size < MAX_NODE_PACKET_SIZE)
    {
        this->status = RADIOLIB_ERR_PACKET_TOO_LONG;
        return false;
    }
    this->status = this->radio.readData(packetBuffer, MAX_LORA_PACKET_SIZE);
    LoRa.received = false;
    if (this->status != RADIOLIB_ERR_NONE)
        return false;
    if (packet->hdr.magic != this->magic)
    {
        this->status = RADIOLIB_ERR_INVALID_ENCODING;
        return false;
    }
    packetSize = this->radio.getPacketLength(false);
    if (packetSize < sizeof(NodePacketHdr))
    {
        this->status = RADIOLIB_ERR_INVALID_ENCODING;
        return false;
    }    
    packetCrc = packet->hdr.crc;
    packet->hdr.crc = 0;
    if (packetCrc != calcCRC16(packetBuffer, packetSize))
    {
        this->status = RADIOLIB_ERR_CRC_MISMATCH;
        return false;
    }
    packetSize -= sizeof(NodePacketHdr);
    memcpy(buffer, packet->data, packetSize);
    size = packetSize;
    return true;
}

void LoRaNode::onReceive()
{
    LoRa.received = true;
}