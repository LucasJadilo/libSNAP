#include "snap_cpp.hpp"
#include <iostream>
#include <vector>
#include <cstdint>
#include <numeric>
#include <iomanip>

// Provide the required user hash function implementation for the C library
extern "C" {
    uint32_t snap_calculateUserHash(const uint8_t *data, const uint16_t size)
    {
        // This is a dummy implementation. 
        // For a real application, replace this with your actual hash algorithm.
        (void)data;
        (void)size;
        return 0;
    }
}

// Function to print a span of bytes as hex
void print_hex(std::span<const uint8_t> data) {
    for (uint8_t byte : data) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(byte) << " ";
    }
    std::cout << std::dec << std::endl;
}

int main() {
    // Create a buffer for the Snap instance
    std::vector<uint8_t> buffer(256);
    snap_cpp::Snap snap(buffer);

    // 1. Encapsulation Example
    std::cout << "--- Encapsulation Example --- " << std::endl;
    std::vector<uint8_t> my_data = {0x01, 0x02, 0x03, 0x04, 0x05};
    snap_cpp::Header fields_header;
    fields_header.dab = SNAP_HDB2_DAB_1BYTE_DEST_ADDRESS;
    fields_header.sab = SNAP_HDB2_SAB_1BYTE_SOURCE_ADDRESS;
    fields_header.pfb = SNAP_HDB2_PFB_NO_PROTOCOL_FLAGS;
    fields_header.ack = SNAP_HDB2_ACK_NOT_REQUESTED;
    fields_header.cmd = SNAP_HDB1_CMD_MODE_DISABLED;
    fields_header.edm = SNAP_HDB1_EDM_16BIT_CRC;
    fields_header.ndb = snap_cpp::Snap::getNdbFromDataSize(my_data.size());

    snap_cpp::Fields fields = {
        .header = fields_header,
        .destAddress = 0xAA,
        .sourceAddress = 0xBB,
        .data = my_data
    };

    snap_cpp::Status status = snap.encapsulate(fields);

    if (status == snap_cpp::Status::Valid) {
        std::cout << "Encapsulation successful." << std::endl;
        std::cout << "Frame size: " << snap.getFrameSize() << std::endl;
        std::cout << "Frame data: ";
        print_hex(snap.getFrameBuffer());
    } else {
        std::cerr << "Encapsulation failed with status: " << static_cast<int>(status) << std::endl;
        return 1;
    }

    // 2. Decapsulation Example
    std::cout << "\n--- Decapsulation Example --- " << std::endl;
    
    // Get the encapsulated frame data to decode it
    std::vector<uint8_t> encoded_frame(snap.getFrameBuffer().begin(), snap.getFrameBuffer().end());
    
    // Reset the snap instance to decode the frame
    snap.reset();

    status = snap.decode(encoded_frame);

    if (status == snap_cpp::Status::Valid) {
        std::cout << "Decoding successful." << std::endl;

        auto header = snap.getHeader();
        if (header) {
            std::cout << "Header: DAB=" << header->dab << ", SAB=" << header->sab << ", EDM=" << header->edm << std::endl;
        }

        auto dest = snap.getDestAddress();
        if (dest) {
            std::cout << "Destination Address: 0x" << std::hex << *dest << std::dec << std::endl;
        }

        auto src = snap.getSourceAddress();
        if (src) {
            std::cout << "Source Address: 0x" << std::hex << *src << std::dec << std::endl;
        }

        auto data = snap.getData();
        if (data) {
            std::cout << "Data: ";
            print_hex(*data);

            // Verify data integrity
            if (*data == my_data) {
                std::cout << "Decoded data matches original data." << std::endl;
            } else {
                std::cerr << "Data mismatch!" << std::endl;
            }
        }

    } else {
        std::cerr << "Decoding failed with status: " << static_cast<int>(status) << std::endl;
        return 1;
    }

    // 3. CRC Calculation Example
    std::cout << "\n--- CRC Calculation Example --- " << std::endl;
    std::vector<uint8_t> crc_data = {'t', 'e', 's', 't'};
    uint16_t crc = snap_cpp::Snap::calculateCrc16(crc_data);
    std::cout << "CRC-16 for 'test' is: 0x" << std::hex << crc << std::dec << std::endl;

    return 0;
}