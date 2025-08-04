#include "PacketFinder.hpp"
#include <algorithm> // For std::find

namespace libSnap {

PacketFinder::PacketFinder(Snap& snap_instance)
    : snap_instance_(snap_instance) {
    // Ensure the snap instance is in a clean state initially.
    snap_instance_.reset();
}

void PacketFinder::onValidFrame(OnValidFrameCallback callback) {
    valid_frame_handler_ = std::move(callback);
}

void PacketFinder::onError(OnErrorCallback callback) {
    error_handler_ = std::move(callback);
}

void PacketFinder::setDestAddressFilter(uint32_t address, uint32_t mask) {
    filter_dest_address_ = {address, mask};
}

void PacketFinder::setErrorDetectionFilter(const std::vector<snap_hdb1_edm_t>& accepted_edms) {
    filter_edms_ = accepted_edms;
}

void PacketFinder::setProtocolFlagsFilter(uint32_t flags, uint32_t mask) {
    filter_protocol_flags_ = {flags, mask};
}

void PacketFinder::clearFilters() {
    filter_dest_address_.reset();
    filter_edms_.reset();
    filter_protocol_flags_.reset();
}

bool PacketFinder::passesFilters() {
    // 1. Check Destination Address Filter
    if (filter_dest_address_) {
        auto dest_addr = snap_instance_.getDestAddress();
        
        // Fail if filter is set but packet has no address field.
        if (!dest_addr) {
            return false;
        }

        // A broadcast packet should always pass the address filter.
        // If it's not a broadcast, then we apply the filter logic.
        if (*dest_addr != SNAP_BROADCAST_ADDRESS) {
            const auto& [filter_addr, filter_mask] = *filter_dest_address_;
            if ((*dest_addr & filter_mask) != (filter_addr & filter_mask)) {
                return false; // Masked addresses do not match.
            }
        }
    }
    
    // Get header once for the remaining filters if needed.
    std::optional<Header> header;

    // 2. Check Error Detection Filter
    if (filter_edms_ && !filter_edms_->empty()) {
        header = snap_instance_.getHeader();
        // This should always succeed for a valid packet, but we check to be safe.
        if (!header) return false; 
        
        const auto& accepted_list = *filter_edms_;
        // Check if the packet's EDM is in the list of accepted EDMs.
        if (std::find(accepted_list.begin(), accepted_list.end(), header->edm) == accepted_list.end()) {
            return false;
        }
    }

    // 3. Check Protocol Flags Filter
    if (filter_protocol_flags_) {
        auto pfb = snap_instance_.getProtocolFlags();
        // Reject if filter is set but packet has no protocol flags field.
        if (!pfb) {
            return false;
        }
        
        const auto& [flags, mask] = *filter_protocol_flags_;
        // Check if the masked flags match the required pattern.
        if ((*pfb & mask) != (flags & mask)) {
            return false;
        }
    }

    return true; // All active filters passed
}

void PacketFinder::process(std::span<const uint8_t> data) {
    for (const uint8_t byte : data) {
        const Status status = snap_instance_.decode(byte);

        if (status == Status::Valid) {
            // Before invoking the handler, check if the frame passes filters.
            if (passesFilters()) {
                if (valid_frame_handler_) {
                    valid_frame_handler_(snap_instance_);
                }
            }
            // Always reset after a valid frame, whether it was filtered or not,
            // to start looking for the next one.
            snap_instance_.reset();
        }
        else if (status < Status::Idle) { // Any error status
            if (error_handler_) {
                error_handler_(status);
            }
            // Automatically reset after an error to recover and find the next frame.
            snap_instance_.reset();
        }
        // If status is Idle or Incomplete, we do nothing and continue feeding bytes.
    }
}

} // namespace libSnap