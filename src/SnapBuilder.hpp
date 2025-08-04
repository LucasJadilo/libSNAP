#include "libSnap.hpp"

namespace libSnap {

class SnapBuilder {
public:
    /**
     * @brief Constructs a builder for a given Snap object.
     * @param snap_instance The Snap object where the frame will be built.
     */
    SnapBuilder(Snap& snap_instance);

    // --- Configuration Methods ---

    SnapBuilder& withDestAddress(uint32_t address);
    SnapBuilder& withSourceAddress(uint32_t address);
    SnapBuilder& withProtocolFlags(uint32_t flags);

    SnapBuilder& withData(std::span<const uint8_t> data, bool paddingAfter = true);
    SnapBuilder& withErrorDetection(snap_hdb1_edm_t edm);
    SnapBuilder& withAckRequest(snap_hdb2_ack_t ack);
    SnapBuilder& withCommandMode(bool enabled = true);

    /**
     * @brief Assembles the frame with the specified options and encapsulates it.
     * @return The status of the encapsulation.
     */
    Status build();

private:
    Snap& snap_instance_;
    Fields fields_;

    // Helper to automatically set address field sizes
    uint8_t getAddressSize(uint32_t address);
};

} // namespace libSnap