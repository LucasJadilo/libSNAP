/**
 * @file example_finder.cpp
 * @brief Demonstrates how to use the PacketFinder utility and its filtering features.
 */
#include <iostream>
#include <vector>
#include <iomanip>
#include "libSnap.hpp"
#include "PacketFinder.hpp"

// Callback function to handle a valid packet
void handle_valid_packet(libSnap::Snap &snap)
{
	std::cout << "\n--- [Callback] Valid Packet Found! ---" << std::endl;
	if (auto dest = snap.getDestAddress())
	{
		std::cout << "    Destination: 0x" << std::hex << *dest << std::dec << std::endl;
	}
	else
	{
		std::cout << "    Destination: None" << std::endl;
	}
	if (auto header = snap.getHeader())
	{
		std::cout << "    EDM: " << static_cast<int>(header->edm) << std::endl;
	}
	if (auto data = snap.getData())
	{
		std::cout << "    Data (" << data->size() << " bytes): ";
		for (uint8_t byte : *data)
		{
			std::cout << "0x" << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(byte) << " ";
		}
		std::cout << std::dec << std::endl;
	}
	std::cout << "--------------------------------------\n" << std::endl;
}

// Callback function to handle a decoding error
void handle_decode_error(libSnap::Status status)
{
	std::cerr << "\n--- [Callback] Decoding Error Detected ---" << std::endl;
	std::cerr << "    Error status: " << static_cast<int>(status)
			  << " (This is expected for the intentionally bad packet)" << std::endl;
	std::cerr << "----------------------------------------\n" << std::endl;
}

int main()
{
	std::cout << "========== PacketFinder Filtering Example ==========\n" << std::endl;

	// 1. Create a buffer and a Snap instance for the finder to use
	std::vector<uint8_t> buffer(256);
	libSnap::Snap mySnap(buffer);

	// 2. Instantiate the PacketFinder and register our callbacks
	libSnap::PacketFinder finder(mySnap);
	finder.onValidFrame(handle_valid_packet);
	finder.onError(handle_decode_error);

	// 3. Simulate a raw data stream from a serial port or network.
	// This stream contains: garbage, two different valid packets, an intentionally
	// bad packet, and an incomplete packet.
	// Packet 1: Dest 0x1234, EDM CRC-16
	// Packet 2: No Dest, EDM Checksum8
	std::vector<uint8_t> stream_chunk = {
		0xFF, 0xFF,																// Garbage bytes
		0x54, 0x91, 0x44, 0x12, 0x34, 0x56, 0xde, 0xad, 0xbe, 0xef, 0x9c, 0x87, // Packet 1 (Valid)
		0x54, 0x00, 0x21, 0xFF, 0x20,											// Packet 2 (Valid)
		0x54, 0x00, 0x21, 0xFF, 0xBB,											// Packet 3 (Bad checksum)
		0x54, 0x80, 0x32,														// Incomplete packet
	};

	// --- Test 1: No filters (default behavior) ---
	std::cout << "--- Test 1: No Filters ---" << std::endl;
	std::cout << "Expected: Packet 1 and Packet 2 will be found." << std::endl;
	mySnap.reset(); // Reset state machine for a clean run
	finder.process(stream_chunk);
	std::cout << "--- End of Test 1 ---\n" << std::endl;

	// --- Test 2: Filter by exact destination address ---
	std::cout << "--- Test 2: Filter by Destination Address (0x1234) ---" << std::endl;
	std::cout << "Expected: Only Packet 1 will be found." << std::endl;
	mySnap.reset(); // Reset state machine for a clean run
	finder.setDestAddressFilter(0x1234);
	finder.process(stream_chunk);
	finder.clearFilters(); // Clear filters for the next test
	std::cout << "--- End of Test 2 ---\n" << std::endl;

	// --- Test 3: Filter by destination address with a mask ---
	std::cout << "--- Test 3: Filter by Address with Mask (Addr: 0x1200, Mask: 0xFF00) ---" << std::endl;
	std::cout << "Expected: Only Packet 1 (addr 0x1234) will be found." << std::endl;
	mySnap.reset(); // Reset state machine for a clean run
	finder.setDestAddressFilter(0x1200, 0xFF00);
	finder.process(stream_chunk);
	finder.clearFilters();
	std::cout << "--- End of Test 3 ---\n" << std::endl;

	// --- Test 4: Filter by Error Detection Method ---
	std::cout << "--- Test 4: Filter by Error Detection Method (Checksum-8) ---" << std::endl;
	std::cout << "Expected: Only Packet 2 will be found." << std::endl;
	mySnap.reset(); // Reset state machine for a clean run
	finder.setErrorDetectionFilter({SNAP_HDB1_EDM_8BIT_CHECKSUM});
	finder.process(stream_chunk);
	finder.clearFilters();
	std::cout << "--- End of Test 4 ---\n" << std::endl;

	std::cout << "========== Example Finished ==========" << std::endl;

	return 0;
}
