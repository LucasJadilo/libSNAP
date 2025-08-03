/**
 * @file example_finder.cpp
 * @brief Demonstrates how to use the PacketFinder utility to process a byte stream.
 */
#include <iostream>
#include <vector>
#include <iomanip>
#include "libSnap.hpp"
#include "PacketFinder.hpp"

// Callback function to handle a valid packet
void handle_valid_packet(libSnap::Snap& snap) {
    std::cout << "\n--- Valid Packet Found! ---" << std::endl;
    if (auto dest = snap.getDestAddress()) {
        std::cout << "Destination: 0x" << std::hex << *dest << std::dec << std::endl;
    }
    if (auto data = snap.getData()) {
        std::cout << "Data (" << data->size() << " bytes): ";
        for (uint8_t byte : *data) {
            std::cout << "0x" << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(byte) << " ";
        }
        std::cout << std::dec << std::endl;
    }
    std::cout << "---------------------------\n" << std::endl;
}

// Callback function to handle a decoding error
void handle_decode_error(libSnap::Status status) {
    std::cerr << "\n--- Decoding Error Detected ---" << std::endl;
    std::cerr << "Error status: " << static_cast<int>(status) << " (This is expected for the intentionally bad packet)" << std::endl;
    std::cerr << "-----------------------------\n" << std::endl;
}

int main() {
    std::cout << "--- PacketFinder Example ---" << std::endl;

    // 1. Create a buffer and a Snap instance for the finder to use
    std::vector<uint8_t> buffer(256);
    libSnap::Snap mySnap(buffer);

    // 2. Instantiate the PacketFinder and register our callbacks
    libSnap::PacketFinder finder(mySnap);
    finder.onValidFrame(handle_valid_packet);
    finder.onError(handle_decode_error);

    // 3. Simulate a raw data stream from a serial port or network.
    // This stream contains: garbage, a known-good valid packet, another valid
    // packet, an intentionally bad packet, and an incomplete packet.
    std::vector<uint8_t> stream_chunk = {
        0xFF, 0xFF,                                                       // Garbage bytes, will be ignored
        0x54, 0x91, 0x44, 0x12, 0x34, 0x56, 0xde, 0xad, 0xbe, 0xef, 0x9c, 0x87, // Packet 1 (Valid, from builder example)
        0x54, 0x00, 0x21, 0xFF, 0x20,                                     // Packet 2 (Valid, No Dest, Data: 0xFF, Checksum8)
        0x54, 0x00, 0x21, 0xFF, 0xBB,                                     // Packet 3 (Intentionally bad checksum)
        0x54, 0x80, 0x32,                                                 // Incomplete packet, will be ignored
    };

    std::cout << "Processing stream chunk..." << std::endl;
    finder.process(stream_chunk);
    std::cout << "Stream processing finished." << std::endl;

    return 0;
}
