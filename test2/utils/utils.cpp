#include "utils/utils.h"
#include <windows.h>
#include <charconv>
#include <cstring>
#include <optional>
#include <vector>

void TrimSpaces(char *text)
{
	char *trimmedStart = text;
	while (*trimmedStart == ' ')
		++trimmedStart;

	std::size_t length = strlen(trimmedStart);
	while (length > 0 && trimmedStart[length - 1] == ' ')
		--length;

	if (trimmedStart != text)
		memmove(text, trimmedStart, length);
	text[length] = '\0';
}

Address FindSignature(const char *moduleName, const char *signature)
{
	if (!moduleName || !signature)
		return {};

	HMODULE module = GetModuleHandleA(moduleName);
	if (!module)
		return {};

	auto *base = reinterpret_cast<uint8_t *>(module);
	auto *dosHeader = reinterpret_cast<IMAGE_DOS_HEADER *>(base);
	if (dosHeader->e_magic != IMAGE_DOS_SIGNATURE)
		return {};

	auto *ntHeaders = reinterpret_cast<IMAGE_NT_HEADERS *>(base + dosHeader->e_lfanew);
	if (ntHeaders->Signature != IMAGE_NT_SIGNATURE)
		return {};

	std::vector<std::optional<uint8_t>> patternBytes;
	patternBytes.reserve(64);
	for (const char *cursor = signature; *cursor != '\0';)
	{
		if (*cursor == ' ' || *cursor == '\t')
		{
			++cursor;
			continue;
		}
		if (*cursor == '?')
		{
			++cursor;
			if (*cursor == '?')
				++cursor;
			patternBytes.push_back(std::nullopt);
		}
		else
		{
			if (!cursor[1])
				return {};
			uint8_t byteValue = 0;
			auto [tokenEnd, ec] = std::from_chars(cursor, cursor + 2, byteValue, 16);
			if (ec != std::errc{} || tokenEnd != cursor + 2)
				return {};
			patternBytes.push_back(byteValue);
			cursor = tokenEnd;
		}

		if (*cursor && *cursor != ' ' && *cursor != '\t')
			return {};
	}

	size_t patternSize = patternBytes.size();
	if (!patternSize)
		return {};

	Address match{};
	constexpr DWORD required = IMAGE_SCN_MEM_READ | IMAGE_SCN_MEM_EXECUTE;
	IMAGE_SECTION_HEADER *section = IMAGE_FIRST_SECTION(ntHeaders);
	for (unsigned int i = 0; i < ntHeaders->FileHeader.NumberOfSections; ++i, ++section)
	{
		size_t sectionSize = section->Misc.VirtualSize;
		if ((section->Characteristics & required) != required || sectionSize < patternSize)
			continue;

		uint8_t *code = base + section->VirtualAddress;
		for (size_t offset = 0; offset <= sectionSize - patternSize; ++offset)
		{
			size_t j = 0;
			while (j < patternSize && (!patternBytes[j] || *patternBytes[j] == code[offset + j]))
				++j;
			if (j != patternSize)
				continue;
			if (match.bytes)
				return {};
			match.bytes = code + offset;
		}
	}

	return match;
}
