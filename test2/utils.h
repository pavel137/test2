#pragma once

#include <string_view>

namespace Utils
{
	template <typename T>
	T &OffsetRef(void *instance, std::ptrdiff_t offset)
	{
		return reinterpret_cast<T &>(static_cast<std::byte *>(instance)[offset]);
	}

	struct Address
	{
		std::uint8_t *bytes = nullptr;

		template <typename T>
		T As(std::ptrdiff_t offset = 0) const
		{
			return reinterpret_cast<T>(bytes + offset);
		}

		Address Add(std::ptrdiff_t offset) const
		{
			return Address(bytes + offset);
		}

		Address ResolveRel32(std::ptrdiff_t offset = 0, std::ptrdiff_t instructionEnd = 0) const
		{
			if (!instructionEnd)
			{
				instructionEnd = offset + 4;
			}
			std::int32_t displacement;
			std::memcpy(&displacement, bytes + offset, sizeof displacement);
			return Address(bytes + instructionEnd + displacement);
		}

		Address ResolveCallRel32() const
		{
			if (*bytes != 0xE8)
			{
				std::abort();
			}
			return ResolveRel32(1);
		}
	};

	Address FindSignature(const char *moduleName, std::string_view signature);
}
