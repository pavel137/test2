#pragma once

struct RecvTable;
struct SendTable;
struct typedescription_t;

#define SPROP_UNSIGNED					(1<<0)
#define SPROP_COORD						(1<<1)
#define SPROP_NOSCALE					(1<<2)
#define SPROP_ROUNDDOWN					(1<<3)
#define SPROP_ROUNDUP					(1<<4)
#define SPROP_NORMAL					(1<<5)
#define SPROP_EXCLUDE					(1<<6)
#define SPROP_INSIDEARRAY				(1<<8)
#define SPROP_PROXY_ALWAYS_YES			(1<<9)
#define SPROP_COLLAPSIBLE				(1<<11)
#define SPROP_COORD_MP					(1<<12)
#define SPROP_COORD_MP_LOWPRECISION 	(1<<13)
#define SPROP_COORD_MP_INTEGRAL			(1<<14)
#define SPROP_CELL_COORD				(1<<15)
#define SPROP_CELL_COORD_LOWPRECISION 	(1<<16)
#define SPROP_CELL_COORD_INTEGRAL		(1<<17)
#define SPROP_CHANGES_OFTEN				(1<<18)
#define SPROP_VARINT					(1<<19)
#define SPROP_ENCODED_AGAINST_TICKCOUNT	(1<<20)

#define FTYPEDESC_GLOBAL				0x0001
#define FTYPEDESC_SAVE					0x0002
#define FTYPEDESC_KEY					0x0004
#define FTYPEDESC_INPUT					0x0008
#define FTYPEDESC_OUTPUT				0x0010
#define FTYPEDESC_FUNCTIONTABLE			0x0020
#define FTYPEDESC_PTR					0x0040

typedef enum
{
	FIELD_VOID = 0,
	FIELD_FLOAT = 1,
	FIELD_STRING = 3,
	FIELD_VECTOR = 4,
	FIELD_INTEGER = 8,
	FIELD_BOOLEAN = 10,
	FIELD_SHORT = 11,
	FIELD_CHARACTER = 12,
	FIELD_COLOR32 = 13,
	FIELD_EMBEDDED = 14,
	FIELD_CUSTOM = 15,
	FIELD_CLASSPTR = 16,
	FIELD_EHANDLE = 17,
	FIELD_EDICT = 18,
	FIELD_POSITION_VECTOR = 19,
	FIELD_TIME = 20,
	FIELD_TICK = 21,
	FIELD_MODELNAME = 22,
	FIELD_SOUNDNAME = 23,
	FIELD_INPUT = 24,
	FIELD_FUNCTION = 25,
	FIELD_VMATRIX = 26,
	FIELD_VMATRIX_WORLDSPACE = 27,
	FIELD_MATRIX3X4_WORLDSPACE = 28,
	FIELD_INTERVAL = 29,
	FIELD_MODELINDEX = 30,
	FIELD_MATERIALINDEX = 31,

} fieldtype_t;

typedef enum
{
	DPT_Int = 0,
	DPT_Float,
	DPT_Vector,
	DPT_VectorXY,
	DPT_String,
	DPT_Array,
	DPT_DataTable,
	DPT_Quaternion,
	DPT_Int64,
	DPT_NUMSendPropTypes

} SendPropType;

struct RecvProp
{
	const char *m_pVarName;
	SendPropType m_RecvType;
	int m_Flags;
	std::byte pad30[0x30];
	RecvTable *m_pDataTable;
	int m_Offset;
	std::byte pad14[0x14];
};

struct SendProp
{
	std::byte pad10[0x10];
	SendPropType m_Type;
	std::byte pad34[0x34];
	const char *m_pVarName;
	std::byte pad8[0x8];
	int m_Flags;
	std::byte padC[0xC];
	void *m_DataTableProxyFn;
	SendTable *m_pDataTable;
	int m_Offset;
	std::byte padC_1[0xC];
};

struct SendTable
{
	SendProp *m_pProps;
	int m_nProps;
	const char *m_pNetTableName;
};

struct RecvTable
{
	RecvProp *m_pProps;
	int m_nProps;
	void *m_pDecoder;
	const char *m_pNetTableName;
};

struct ClientClass
{
	std::byte pad10[0x10];
	const char *m_pNetworkName;
	RecvTable *m_pRecvTable;
	ClientClass *m_pNext;
};

struct ServerClass
{
	const char *m_pNetworkName;
	SendTable *m_pTable;
	ServerClass *m_pNext;
};

struct datamap_t
{
	typedescription_t *dataDesc;
	int dataNumFields;
	const char *dataClassName;
	datamap_t *baseMap;
};

struct typedescription_t
{
	fieldtype_t fieldType;
	const char *fieldName;
	int fieldOffset;
	std::uint32_t fieldSizeAndFlags;
	const char *externalName;
	std::byte pad10[0x10];
	datamap_t *td;
	int fieldSizeInBytes;
	std::byte pad14[0x14];

	bool IsPointer()
	{
		return fieldSizeAndFlags & 0x00200000;
	}
};

inline int DecodeSendPropOffset(int offset)
{
	return ((offset & 0xFFFFF) ^ 0x80000) - 0x80000;
}
