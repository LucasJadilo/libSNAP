/**
 * @file example_builder.cpp
 * @brief Demonstrates how to use the SnapBuilder utility.
 */
#include <iostream>
#include <vector>
#include <iomanip>
#include "libSnap.hpp"
#include "SnapBuilder.hpp"

// Helper function to print a frame's buffer content
void print_frame(std::span<const uint8_t> frame_buffer) {
    std::cout << "Frame (" << frame_buffer.size() << " bytes): ";
    for (uint8_t byte : frame_buffer) {
        std::cout << "0x" << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(byte) << " ";
    }
    std::cout << std::dec << std::endl;
}

int main() {
    std::cout << "--- SnapBuilder Example ---" << std::endl;

    // 1. Create a buffer and a Snap instance to work with
    std::vector<uint8_t> buffer(100);
    libSnap::Snap mySnap(buffer);

    // 2. Create a payload
    uint8_t payload[] = {0xDE, 0xAD, 0xBE, 0xEF};

    // 3. Use the SnapBuilder to construct a frame
    libSnap::SnapBuilder builder(mySnap);

    libSnap::Status status = builder.withDestAddress(0x1234)
                                    .withSourceAddress(0x56)
                                    .withData(payload)
                                    .withErrorDetection(SNAP_HDB1_EDM_16BIT_CRC)
                                    .withAckRequest(SNAP_HDB2_ACK_REQUESTED)
                                    .build();

    // 4. Check the result and print the frame
    if (status == libSnap::Status::Valid) {
        std::cout << "Successfully built a frame!" << std::endl;
        print_frame(mySnap.getFrameBuffer());

        // You can also verify the contents
        if (auto dest = mySnap.getDestAddress()) {
            std::cout << "Destination Address: 0x" << std::hex << *dest << std::dec << std::endl;
        }
        if (auto crc = mySnap.getHash()) {
            std::cout << "Calculated CRC16: 0x" << std::hex << *crc << std::dec << std::endl;
        }

    } else {
        std::cerr << "Failed to build frame. Status: " << static_cast<int>(status) << std::endl;
    }

    return 0;
}
