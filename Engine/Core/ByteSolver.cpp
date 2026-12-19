#include "ByteSolver.hpp"
#include <stdexcept>
#include "string.h"

using namespace VSGE;

void ByteSolver::Copy(void* dest, uint32 size) 
{
	if (mOffset + size > mSize) 
	{
		throw std::runtime_error(
			"ByteSolver: read of " + std::to_string(size) +
			" bytes at offset " + std::to_string(mOffset) +
			" exceeds buffer size " + std::to_string(mSize)
		);
	}
	
	memcpy(dest, mBytes + mOffset, size);
	mOffset += size;
}

std::string ByteSolver::ReadNextString() 
{
	if (mOffset >= mSize) {
		throw std::runtime_error("ByteSolver: offset " + std::to_string(mOffset) +
			" is greater or equal to size " + std::to_string(mSize)
		);
	}

	// how many bytes remain?
	size_t remaining = mSize - mOffset;

	byte* startPtr = mBytes + mOffset;
	// Find first 0 string terminator
	void* zeroPtr = memchr(startPtr, '\0', remaining);

	if (zeroPtr == nullptr) {
		// All strings should be terminated
		// Something is wrong
		throw std::runtime_error("ByteSolver: String terminator is missing on end of stream");
	}

	// length of resulting string
	std::size_t len = static_cast<byte*>(zeroPtr) - startPtr;

	// move cursor
	mOffset += len + 1;

	return std::string((char*)startPtr, len);
}

bool ByteSolver::end() const
{
	return mOffset >= mSize;
}

uint64 ByteSolver::offset() const
{
	return mOffset;
}

void ByteSolver::move(uint32 offset)
{
	mOffset += offset;
}

byte* ByteSolver::current()
{
	return mBytes + mOffset;
}

Guid ByteSolver::GetGuid()
{
	Guid id;
	Copy(&id, sizeof(Guid));
	return id;
}