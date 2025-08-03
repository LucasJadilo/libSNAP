#include "PacketFinder.hpp"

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

void PacketFinder::process(std::span<const uint8_t> data) {
    for (const uint8_t byte : data) {
        const Status status = snap_instance_.decode(byte);

        if (status == Status::Valid) {
            if (valid_frame_handler_) {
                // Invoke the callback with the snap instance containing the valid frame.
                valid_frame_handler_(snap_instance_);
            }
            // Automatically reset to look for the next frame in the stream.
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
