#pragma once

#include "snap.h"
#include <vector>
#include <cstdint>
#include <optional>
#include <span>

namespace snap_cpp {

/**
 * @brief C++ wrapper for the snap_status_t enum.
 */
enum class Status : int8_t
{
	Idle          = SNAP_STATUS_IDLE,
	Incomplete    = SNAP_STATUS_INCOMPLETE,
	Valid         = SNAP_STATUS_VALID,
	ErrorHash     = SNAP_STATUS_ERROR_HASH,
	ErrorOverflow = SNAP_STATUS_ERROR_OVERFLOW,
};

/**
 * @brief C++ wrapper for the snap_header_t struct.
 */
struct Header
{
	snap_hdb2_dab_t dab;
	snap_hdb2_sab_t sab;
	snap_hdb2_pfb_t pfb;
	snap_hdb2_ack_t ack;
	snap_hdb1_cmd_t cmd;
	snap_hdb1_edm_t edm;
	snap_hdb1_ndb_t ndb;

	Header() = default;
	Header(const snap_header_t& c_header);
	snap_header_t to_c_header() const;
};

/**
 * @brief C++ wrapper for the snap_fields_t struct, used for encapsulation.
 */
struct Fields
{
	Header        header;
	uint32_t      destAddress  = 0;
	uint32_t      sourceAddress = 0;
	uint32_t      protocolFlags = 0;
	std::span<const uint8_t> data;
	bool          paddingAfter = true;
};

/**
 * @brief Main class for the libSNAP C++ wrapper.
 *
 * This class encapsulates a snap_frame_t and its buffer, providing an
 * object-oriented interface to the libSNAP C library.
 */
class Snap
{
public:
	/**
	 * @brief Constructs a Snap object.
	 *
	 * @param buffer The buffer to be used for the frame. The buffer must remain valid for the lifetime of this object.
	 */
	Snap(std::span<uint8_t> buffer);

	// Delete copy constructor and assignment operator
	Snap(const Snap&) = delete;
	Snap& operator=(const Snap&) = delete;

	// Default move constructor and assignment operator
	Snap(Snap&&) = default;
	Snap& operator=(Snap&&) = default;

	/**
	 * @brief Resets the frame to its initial state.
	 */
	void reset();

	/**
	 * @brief Encapsulates data into a frame.
	 *
	 * @param fields The fields to be encapsulated.
	 * @return The status of the encapsulation.
	 */
	Status encapsulate(const Fields& fields);

	/**
	 * @brief Decodes a single byte.
	 *
	 * @param byte The byte to decode.
	 * @return The status of the decoding process.
	 */
	Status decode(uint8_t byte);

	/**
	 * @brief Decodes a sequence of bytes.
	 *
	 * @param bytes The bytes to decode.
	 * @return The status of the decoding process after the last byte.
	 */
	Status decode(std::span<const uint8_t> bytes);

	/**
	 * @brief Gets the current status of the frame.
	 */
	Status getStatus() const;

	/**
	 * @brief Gets the current size of the frame in the buffer.
	 */
	uint16_t getFrameSize() const;

	/**
	 * @brief Gets the maximum size of the buffer.
	 */
	uint16_t getBufferSize() const;

	/**
	 * @brief Gets the expected full size of the frame based on its header.
	 */
	uint16_t getFullFrameSize() const;

	/**
	 * @brief Gets a read-only view of the frame buffer.
	 */
	std::span<const uint8_t> getFrameBuffer() const;

	/**
	 * @brief Gets the header from the frame.
	 *
	 * @return The header, or std::nullopt if the header is not available.
	 */
	std::optional<Header> getHeader() const;

	/**
	 * @brief Gets the destination address from the frame.
	 *
	 * @return The destination address, or std::nullopt if not available.
	 */
	std::optional<uint32_t> getDestAddress() const;

	/**
	 * @brief Gets the source address from the frame.
	 *
	 * @return The source address, or std::nullopt if not available.
	 */
	std::optional<uint32_t> getSourceAddress() const;

	/**
	 * @brief Gets the protocol flags from the frame.
	 *
	 * @return The protocol flags, or std::nullopt if not available.
	 */
	std::optional<uint32_t> getProtocolFlags() const;

	/**
	 * @brief Gets the data payload from the frame.
	 *
	 * @return A vector containing the data, or std::nullopt if not available.
	 */
	std::optional<std::vector<uint8_t>> getData() const;

	/**
	 * @brief Gets the hash value from the frame.
	 *
	 * @return The hash value, or std::nullopt if not available.
	 */
	std::optional<uint32_t> getHash() const;

	/**
	 * @brief Removes padding bytes from a data payload.
	 *
	 * @param data The data payload.
	 * @param paddingAfter True if padding is after the data, false if before.
	 * @return The size of the data without padding.
	 */
	static uint16_t removePaddingBytes(std::span<uint8_t> data, bool paddingAfter);

	/**
	 * @brief Gets the NDB value for a given data size.
	 */
	static snap_hdb1_ndb_t getNdbFromDataSize(uint16_t dataSize);

	/**
	 * @brief Gets the data size for a given NDB value.
	 */
	static uint16_t getDataSizeFromNdb(uint8_t ndb);

	/**
	 * @brief Gets the hash size for a given EDM value.
	 */
	static uint8_t getHashSizeFromEdm(uint8_t edm);

	/**
	 * @brief Calculates the 8-bit checksum of a data buffer.
	 */
	static uint8_t calculateChecksum8(std::span<const uint8_t> data);

	/**
	 * @brief Calculates the 8-bit CRC of a data buffer.
	 */
	static uint8_t calculateCrc8(std::span<const uint8_t> data);

	/**
	 * @brief Calculates the 16-bit CRC of a data buffer.
	 */
	static uint16_t calculateCrc16(std::span<const uint8_t> data);

	/**
	 * @brief Calculates the 32-bit CRC of a data buffer.
	 */
	static uint32_t calculateCrc32(std::span<const uint8_t> data);

private:
	snap_frame_t frame_;
};

} // namespace snap_cpp