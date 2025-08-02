#include "snap_cpp.hpp"
#include <stdexcept>

namespace snap_cpp {

Header::Header(const snap_header_t& c_header) : 
    dab(static_cast<snap_hdb2_dab_t>(c_header.dab)),
    sab(static_cast<snap_hdb2_sab_t>(c_header.sab)),
    pfb(static_cast<snap_hdb2_pfb_t>(c_header.pfb)),
    ack(static_cast<snap_hdb2_ack_t>(c_header.ack)),
    cmd(static_cast<snap_hdb1_cmd_t>(c_header.cmd)),
    edm(static_cast<snap_hdb1_edm_t>(c_header.edm)),
    ndb(static_cast<snap_hdb1_ndb_t>(c_header.ndb))
{}

snap_header_t Header::to_c_header() const {
    snap_header_t c_header;
    c_header.dab = dab;
    c_header.sab = sab;
    c_header.pfb = pfb;
    c_header.ack = ack;
    c_header.cmd = cmd;
    c_header.edm = edm;
    c_header.ndb = ndb;
    return c_header;
}

Snap::Snap(std::span<uint8_t> buffer)
{
    if (snap_init(&frame_, buffer.data(), buffer.size()) < 0) {
        throw std::runtime_error("Failed to initialize snap frame");
    }
}

void Snap::reset() {
    snap_reset(&frame_);
}

Status Snap::encapsulate(const Fields& fields) {
    snap_fields_t c_fields;
    c_fields.header = fields.header.to_c_header();
    c_fields.destAddress = fields.destAddress;
    c_fields.sourceAddress = fields.sourceAddress;
    c_fields.protocolFlags = fields.protocolFlags;
    c_fields.data = const_cast<uint8_t*>(fields.data.data());
    c_fields.dataSize = fields.data.size();
    c_fields.paddingAfter = fields.paddingAfter;

    return static_cast<Status>(snap_encapsulate(&frame_, &c_fields));
}

Status Snap::decode(uint8_t byte) {
    return static_cast<Status>(snap_decode(&frame_, byte));
}

Status Snap::decode(std::span<const uint8_t> bytes) {
    Status last_status = Status::Idle;
    for (uint8_t byte : bytes) {
        last_status = decode(byte);
    }
    return last_status;
}

Status Snap::getStatus() const {
    return static_cast<Status>(frame_.status);
}

uint16_t Snap::getFrameSize() const {
    return snap_getFrameSize(&frame_);
}

uint16_t Snap::getBufferSize() const {
    return snap_getBufferSize(&frame_);
}

uint16_t Snap::getFullFrameSize() const {
    return snap_getFullFrameSize(&frame_);
}

std::span<const uint8_t> Snap::getFrameBuffer() const {
    return std::span<const uint8_t>(frame_.buffer, frame_.size);
}

std::optional<Header> Snap::getHeader() const {
    snap_header_t c_header;
    if (snap_getHeader(&frame_, &c_header) > 0) {
        return Header(c_header);
    }
    return std::nullopt;
}

std::optional<uint32_t> Snap::getDestAddress() const {
    uint32_t destAddress;
    if (snap_getDestAddress(&frame_, &destAddress) > 0) {
        return destAddress;
    }
    return std::nullopt;
}

std::optional<uint32_t> Snap::getSourceAddress() const {
    uint32_t sourceAddress;
    if (snap_getSourceAddress(&frame_, &sourceAddress) > 0) {
        return sourceAddress;
    }
    return std::nullopt;
}

std::optional<uint32_t> Snap::getProtocolFlags() const {
    uint32_t protocolFlags;
    if (snap_getProtocolFlags(&frame_, &protocolFlags) > 0) {
        return protocolFlags;
    }
    return std::nullopt;
}

std::optional<std::vector<uint8_t>> Snap::getData() const {
    uint16_t dataSize = snap_getDataSize(&frame_);
    if (dataSize > 0) {
        std::vector<uint8_t> data(dataSize);
        if (snap_getData(&frame_, data.data()) > 0) {
            return data;
        }
    }
    return std::nullopt;
}

std::optional<uint32_t> Snap::getHash() const {
    uint32_t hash;
    if (snap_getHash(&frame_, &hash) > 0) {
        return hash;
    }
    return std::nullopt;
}

uint16_t Snap::removePaddingBytes(std::span<uint8_t> data, bool paddingAfter) {
    return snap_removePaddingBytes(data.data(), data.size(), paddingAfter);
}

snap_hdb1_ndb_t Snap::getNdbFromDataSize(uint16_t dataSize) {
    return static_cast<snap_hdb1_ndb_t>(snap_getNdbFromDataSize(dataSize));
}

uint16_t Snap::getDataSizeFromNdb(uint8_t ndb) {
    return snap_getDataSizeFromNdb(ndb);
}

uint8_t Snap::getHashSizeFromEdm(uint8_t edm) {
    return snap_getHashSizeFromEdm(edm);
}

uint8_t Snap::calculateChecksum8(std::span<const uint8_t> data) {
    return snap_calculateChecksum8(data.data(), data.size());
}

uint8_t Snap::calculateCrc8(std::span<const uint8_t> data) {
    return snap_calculateCrc8(data.data(), data.size());
}

uint16_t Snap::calculateCrc16(std::span<const uint8_t> data) {
    return snap_calculateCrc16(data.data(), data.size());
}

uint32_t Snap::calculateCrc32(std::span<const uint8_t> data) {
    return snap_calculateCrc32(data.data(), data.size());
}

} // namespace snap_cpp