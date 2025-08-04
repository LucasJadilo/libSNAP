#include "SnapBuilder.hpp"

namespace libSnap {

SnapBuilder::SnapBuilder(Snap& snap_instance) : snap_instance_(snap_instance) {
    // Initialize with default values
    fields_.header = {}; 
}

uint8_t SnapBuilder::getAddressSize(uint32_t address) {
    if (address == 0) return 0;
    if (address <= 0xFF) return 1;
    if (address <= 0xFFFF) return 2;
    return 3;
}

SnapBuilder& SnapBuilder::withDestAddress(uint32_t address) {
    fields_.destAddress = address;
    fields_.header.dab = static_cast<snap_hdb2_dab_t>(getAddressSize(address));
    return *this;
}

SnapBuilder& SnapBuilder::withSourceAddress(uint32_t address) {
    fields_.sourceAddress = address;
    fields_.header.sab = static_cast<snap_hdb2_sab_t>(getAddressSize(address));
    return *this;
}

SnapBuilder& SnapBuilder::withProtocolFlags(uint32_t flags) {
    fields_.protocolFlags = flags;
    fields_.header.pfb = static_cast<snap_hdb2_pfb_t>(getAddressSize(flags));
    return *this;
}

SnapBuilder& SnapBuilder::withData(std::span<const uint8_t> data, bool paddingAfter) {
    fields_.data = data;
    fields_.paddingAfter = paddingAfter;
    // NDB is calculated internally by snap_encapsulate, so we don't set it here.
    return *this;
}

SnapBuilder& SnapBuilder::withErrorDetection(snap_hdb1_edm_t edm) {
    fields_.header.edm = edm;
    return *this;
}

SnapBuilder& SnapBuilder::withAckRequest(snap_hdb2_ack_t ack) {
    fields_.header.ack = ack;
    return *this;
}

SnapBuilder& SnapBuilder::withCommandMode(bool enabled) {
    fields_.header.cmd = enabled ? SNAP_HDB1_CMD_MODE_ENABLED : SNAP_HDB1_CMD_MODE_DISABLED;
    return *this;
}

Status SnapBuilder::build() {
    return snap_instance_.encapsulate(fields_);
}

} // namespace libSnap