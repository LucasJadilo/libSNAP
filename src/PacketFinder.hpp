#pragma once

#include "libSnap.hpp"
#include <functional>
#include <optional>
#include <vector>
#include <cstdint>
#include <utility> // For std::pair

namespace libSnap {

/**
 * @brief A utility class to find SNAP frames in a continuous byte stream.
 *
 * This class wraps the low-level Snap::decode state machine and provides a
 * simple, callback-based interface for processing streams of data. It can
 * also filter incoming packets based on user-defined criteria.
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
     * @brief Registers a callback to be invoked when a valid, unfiltered frame is found.
     */
    void onValidFrame(OnValidFrameCallback callback);

    /**
     * @brief Registers a callback to be invoked on a decoding error.
     */
    void onError(OnErrorCallback callback);

    // --- Filter Configuration Methods ---

    /**
     * @brief Sets a filter for the destination address.
     * If set, only packets matching the address after the mask is applied,
     * or the broadcast address (0), will be accepted.
     * @param address The destination address pattern to accept.
     * @param mask The bitmask to apply. Bits set to 1 are compared, bits set to 0 are ignored.
     */
    void setDestAddressFilter(uint32_t address, uint32_t mask = 0xFFFFFFFF);

    /**
     * @brief Sets a filter for the error detection method (EDM).
     * If set, only packets using one of the specified EDMs will be accepted.
     * @param accepted_edms A vector of acceptable EDM types from `snap_hdb1_edm_t`.
     */
    void setErrorDetectionFilter(const std::vector<snap_hdb1_edm_t>& accepted_edms);

    /**
     * @brief Sets a filter for the protocol-specific flags.
     * If set, only packets with flags matching the given pattern after applying the mask
     * will be accepted.
     * @param flags The required flag pattern to check for.
     * @param mask A bitmask to apply to the packet's flags before comparing. Defaults to all bits.
     */
    void setProtocolFlagsFilter(uint32_t flags, uint32_t mask = 0xFFFFFFFF);
    
    /**
     * @brief Clears all configured filters, allowing all valid packets to be accepted.
     */
    void clearFilters();

    /**
     * @brief Processes a chunk of incoming bytes from a stream.
     *
     * This method feeds the bytes into the internal decoder. The registered
     * callbacks will be invoked synchronously as soon as a complete frame
     * that passes all filters or an error is detected.
     *
     * @param data A span representing the chunk of raw bytes to process.
     */
    void process(std::span<const uint8_t> data);

private:
    Snap& snap_instance_;
    OnValidFrameCallback valid_frame_handler_;
    OnErrorCallback error_handler_;

    // --- Filter State ---
    std::optional<std::pair<uint32_t, uint32_t>> filter_dest_address_;
    std::optional<std::vector<snap_hdb1_edm_t>> filter_edms_;
    std::optional<std::pair<uint32_t, uint32_t>> filter_protocol_flags_;

    /**
     * @brief Checks if the current frame in snap_instance_ passes all active filters.
     * @return True if the packet should be accepted, false otherwise.
     */
    bool passesFilters();
};

} // namespace libSnap