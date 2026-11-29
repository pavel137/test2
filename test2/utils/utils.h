#pragma once
#include <cstdint>

struct Address
{
	uint8_t *bytes = nullptr;

	template <typename T>
	T As(ptrdiff_t offset = 0) const
	{
		return (T)(bytes + offset);
	}

	Address Add(ptrdiff_t offset) const
	{
		return { bytes + offset };
	}

	Address ResolveRel32(ptrdiff_t offset = 0, ptrdiff_t instructionEnd = 0) const
	{
		if (!bytes)
		{
			return {};
		}
		if (!instructionEnd)
		{
			instructionEnd = offset + 4;
		}
		int32_t displacement = *(int32_t *)(bytes + offset);
		return { bytes + instructionEnd + displacement };
	}
};

void TrimSpaces(char *text);
Address FindSignature(const char *moduleName, const char *signature);
