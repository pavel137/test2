#include "utils.h"

#include <algorithm>
#include <charconv>
#include <vector>
#include <windows.h>

namespace Utils
{
	Address FindSignature(const char *moduleName, std::string_view signature)
	{
		HMODULE module = GetModuleHandleA(moduleName);
		if (!module)
		{
			std::abort();
		}

		std::uint8_t *base = reinterpret_cast<std::uint8_t *>(module);
		IMAGE_DOS_HEADER *dosHeader = reinterpret_cast<IMAGE_DOS_HEADER *>(base);
		IMAGE_NT_HEADERS *ntHeaders = reinterpret_cast<IMAGE_NT_HEADERS *>(base + dosHeader->e_lfanew);

		std::vector<int> pattern;
		pattern.reserve(64);

		std::size_t position = 0;
		while ((position = signature.find_first_not_of(" \t", position)) != std::string_view::npos)
		{
			std::size_t tokenEnd = signature.find_first_of(" \t", position);
			std::string_view token = signature.substr(position, tokenEnd - position);
			if (token == "?" || token == "??")
			{
				pattern.push_back(-1);
			}
			else
			{
				if (token.size() != 2)
				{
					std::abort();
				}

				std::uint8_t byteValue = 0;
				auto [parsedEnd, ec] = std::from_chars(token.data(), token.data() + token.size(), byteValue, 16);
				if (ec != std::errc() || parsedEnd != token.data() + token.size())
				{
					std::abort();
				}

				pattern.push_back(byteValue);
			}

			position = tokenEnd;
		}

		if (pattern.empty())
		{
			std::abort();
		}

		std::uint8_t *match = nullptr;
		constexpr DWORD requiredFlags = IMAGE_SCN_MEM_READ | IMAGE_SCN_MEM_EXECUTE;
		IMAGE_SECTION_HEADER *sections = IMAGE_FIRST_SECTION(ntHeaders);

		auto matchByte = [](std::uint8_t byte, int expected)
		{
			return expected == -1 || byte == expected;
		};

		for (std::size_t i = 0; i < ntHeaders->FileHeader.NumberOfSections; i++)
		{
			IMAGE_SECTION_HEADER &section = sections[i];
			if ((section.Characteristics & requiredFlags) != requiredFlags)
			{
				continue;
			}

			std::uint8_t *begin = base + section.VirtualAddress;
			std::uint8_t *sectionEnd = begin + section.Misc.VirtualSize;
			std::uint8_t *found = std::search(begin, sectionEnd, pattern.begin(), pattern.end(), matchByte);
			if (found == sectionEnd)
			{
				continue;
			}

			if (match || std::search(found + 1, sectionEnd, pattern.begin(), pattern.end(), matchByte) != sectionEnd)
			{
				std::abort();
			}

			match = found;
		}

		if (!match)
		{
			std::abort();
		}

		return Address(match);
	}
}
