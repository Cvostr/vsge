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

std::string ByteSolver::ReadNextString() {
	std::string result;
	byte* bt = mBytes + mOffset;
	while (*bt != '\0') {
		result.push_back(*bt);
		bt++;
		mOffset++;
	}
	mOffset++;

	return result;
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