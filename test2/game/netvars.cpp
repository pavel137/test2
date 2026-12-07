#include "game/netvars.h"

#include <cstdlib>

#include "game/sdk.h"
#include "datatables.h"

namespace
{
	void MergeOffset(std::ptrdiff_t &result, std::ptrdiff_t offset)
	{
		if (offset == 0)
		{
			return;
		}

		if (result != 0 && result != offset)
		{
			std::abort();
		}

		result = offset;
	}

	std::ptrdiff_t FindDatamapOffset(datamap_t &map, std::string_view fieldName, std::ptrdiff_t base)
	{
		for (datamap_t *current = &map; current; current = current->baseMap)
		{
			for (int i = 0; i < current->dataNumFields; i++)
			{
				typedescription_t *field = &current->dataDesc[i];
				if (field->fieldType == FIELD_INPUT || field->fieldType == FIELD_FUNCTION)
				{
					continue;
				}

				std::ptrdiff_t offset = base + field->fieldOffset;
				if (field->fieldName && fieldName == field->fieldName)
				{
					return offset;
				}

				if (field->fieldType == FIELD_EMBEDDED && field->td && !field->IsPointer())
				{
					std::ptrdiff_t nested = FindDatamapOffset(*field->td, fieldName, offset);
					if (nested != -1)
					{
						return nested;
					}
				}
			}
		}

		return -1;
	}

	std::ptrdiff_t FindOffset(SendTable &table, std::string_view property, std::ptrdiff_t base)
	{
		std::ptrdiff_t result = 0;
		SendTable *baseTable = nullptr;

		for (int i = 0; i < table.m_nProps; i++)
		{
			SendProp *prop = &table.m_pProps[i];
			if (!prop->m_pVarName || (prop->m_Flags & (SPROP_EXCLUDE | SPROP_INSIDEARRAY)))
			{
				continue;
			}
			if (prop->m_Type == DPT_DataTable && !prop->m_pDataTable)
			{
				continue;
			}

			int relative = DecodeSendPropOffset(prop->m_Offset);
			std::ptrdiff_t offset = base + relative;
			if (prop->m_Type == DPT_DataTable)
			{
				if (relative == 0 && std::string_view(prop->m_pVarName) == "baseclass")
				{
					baseTable = prop->m_pDataTable;
					continue;
				}

				MergeOffset(result, FindOffset(*prop->m_pDataTable, property, offset));
			}
			else if (property == prop->m_pVarName)
			{
				if (offset <= 0)
				{
					std::abort();
				}

				MergeOffset(result, offset);
			}
		}

		if (result == 0 && baseTable)
		{
			return FindOffset(*baseTable, property, base);
		}

		return result;
	}

	std::ptrdiff_t FindOffset(RecvTable &table, std::string_view property, std::ptrdiff_t base)
	{
		std::ptrdiff_t result = 0;
		RecvTable *baseTable = nullptr;

		for (int i = 0; i < table.m_nProps; i++)
		{
			RecvProp *prop = &table.m_pProps[i];
			if (!prop->m_pVarName || (prop->m_Flags & (SPROP_EXCLUDE | SPROP_INSIDEARRAY)))
			{
				continue;
			}
			if (prop->m_RecvType == DPT_DataTable && !prop->m_pDataTable)
			{
				continue;
			}

			if (prop->m_RecvType == DPT_DataTable)
			{
				if (prop->m_Offset == 0 && std::string_view(prop->m_pVarName) == "baseclass")
				{
					baseTable = prop->m_pDataTable;
					continue;
				}

				MergeOffset(result, FindOffset(*prop->m_pDataTable, property, base + prop->m_Offset));
			}
			else if (property == prop->m_pVarName)
			{
				std::ptrdiff_t offset = base + prop->m_Offset;
				if (offset <= 0)
				{
					std::abort();
				}

				MergeOffset(result, offset);
			}
		}

		if (result == 0 && baseTable)
		{
			return FindOffset(*baseTable, property, base);
		}

		return result;
	}
}

namespace Netvars
{
	datamap_t *GetDataDescMap(void *instance)
	{
		using GetDataDescMapFn = datamap_t *(*)(void *);
		GetDataDescMapFn *vtable = *reinterpret_cast<GetDataDescMapFn **>(instance);
		return vtable[Offsets::dataDescMapIdx](instance);
	}

	std::ptrdiff_t GetDatamapOffset(datamap_t &map, std::string_view fieldName)
	{
		std::ptrdiff_t offset = FindDatamapOffset(map, fieldName, 0);
		if (offset == -1)
		{
			std::abort();
		}

		return offset;
	}

	std::ptrdiff_t GetOffset(std::string_view tableName, std::string_view property, bool server)
	{
		std::ptrdiff_t offset = 0;
		auto findInClasses = [&](auto *cls, auto tableMember)
		{
			for (; cls; cls = cls->m_pNext)
			{
				auto *table = cls->*tableMember;
				if (table && table->m_pNetTableName && tableName == table->m_pNetTableName)
				{
					offset = FindOffset(*table, property, 0);
					break;
				}
			}
		};

		if (server)
		{
			findInClasses(Interfaces::serverGameDLL->GetAllServerClasses(), &ServerClass::m_pTable);
		}
		else
		{
			findInClasses(Interfaces::client->GetAllClasses(), &ClientClass::m_pRecvTable);
		}

		if (offset == 0)
		{
			std::abort();
		}

		return offset;
	}
}
