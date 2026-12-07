#pragma once

#include <string_view>

#include "utils.h"

struct RecvTable;
struct SendTable;
struct typedescription_t;
struct datamap_t;

namespace Netvars
{
	std::ptrdiff_t GetOffset(std::string_view tableName, std::string_view property, bool server = false);

	datamap_t *GetDataDescMap(void *instance);
	std::ptrdiff_t GetDatamapOffset(datamap_t &map, std::string_view fieldName);
}

#define NETVAR(type, getter, table, property) \
	type getter() \
	{ \
		static const std::ptrdiff_t offset = Netvars::GetOffset(table, property); \
		return Utils::OffsetRef<type>(this, offset); \
	}

#define SERVER_NETVAR(type, getter, table, property) \
	type getter() \
	{ \
		static const std::ptrdiff_t offset = Netvars::GetOffset(table, property, true); \
		return Utils::OffsetRef<type>(this, offset); \
	}

#define DATAMAP(type, getter, instance, field) \
	type getter() \
	{ \
		void *object = (instance); \
		static const std::ptrdiff_t offset = Netvars::GetDatamapOffset(*Netvars::GetDataDescMap(object), (field)); \
		return Utils::OffsetRef<type>(object, offset); \
	}
