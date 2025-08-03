#pragma once

#include "libSnap.hpp"
#include <functional>

namespace libSnap {

/**
 * @brief A utility class to find SNAP frames in a continuous byte stream.
 *
 * This class wraps the low-level Snap::decode state machine and provides a
 * simple, callback-based interface for processing streams of data, such as
 * those from a serial port or network socket.
 */
class PacketFinder {
public:
    /**
     * @brief Callback function type for when a valid frame is found.
     * The Snap reference provides access to the complete, valid frame.
     */
    using OnValidFrameCallback = std::function<void(Snap&)>;

    /**
     * @brief Callback function type for when a decoding error occurs.
     * The Status provides the error type (e.g., ErrorHash, ErrorOverflow).
     */
    using OnErrorCallback = std::function<void(Status)>;

    /**
     * @brief Constructs a PacketFinder.
     * @param snap_instance A reference to a Snap object that will be used
     * internally for decoding. This object's buffer
     * determines the max frame size.
     */
    PacketFinder(Snap& snap_instance);

    /**
     * @brief Registers a callback to be invoked when a valid frame is found.
     */
    void onValidFrame(OnValidFrameCallback callback);

    /**
     * @brief Registers a callback to be invoked on a decoding error.
     */
    void onError(OnErrorCallback callback);

    /**
     * @brief Processes a chunk of incoming bytes from a stream.
     *
     * This method feeds the bytes into the internal decoder. The registered
     * callbacks will be invoked synchronously as soon as a complete frame
     * or an error is detected. This method can handle multiple frames
     * within a single data chunk.
     *
     * @param data A span representing the chunk of raw bytes to process.
     */
    void process(std::span<const uint8_t> data);

private:
    Snap& snap_instance_;
    OnValidFrameCallback valid_frame_handler_;
    OnErrorCallback error_handler_;
};

} // namespace libSnap
