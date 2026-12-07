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
#define SPROP_XYZE						(1<<7)
#define SPROP_INSIDEARRAY				(1<<8)
#define SPROP_PROXY_ALWAYS_YES			(1<<9)
#define SPROP_CHANGES_OFTEN				(1<<10)
#define SPROP_IS_A_VECTOR_ELEM			(1<<11)
#define SPROP_COLLAPSIBLE				(1<<12)
#define SPROP_COORD_MP					(1<<13)
#define SPROP_COORD_MP_LOWPRECISION 	(1<<14)
#define SPROP_COORD_MP_INTEGRAL			(1<<15)
#define SPROP_ENCODED_AGAINST_TICKCOUNT	(1<<16)

#define FTYPEDESC_GLOBAL				0x0001
#define FTYPEDESC_SAVE					0x0002
#define FTYPEDESC_KEY					0x0004
#define FTYPEDESC_INPUT					0x0008
#define FTYPEDESC_OUTPUT				0x0010
#define FTYPEDESC_FUNCTIONTABLE			0x0020
#define FTYPEDESC_PTR					0x0040
#define FTYPEDESC_OVERRIDE				0x0080
#define FTYPEDESC_INSENDTABLE			0x0100
#define FTYPEDESC_PRIVATE				0x0200
#define FTYPEDESC_NOERRORCHECK			0x0400
#define FTYPEDESC_MODELINDEX			0x0800
#define FTYPEDESC_INDEX					0x1000
#define FTYPEDESC_VIEW_OTHER_PLAYER		0x2000
#define FTYPEDESC_VIEW_OWN_TEAM			0x4000
#define FTYPEDESC_VIEW_NEVER			0x8000

typedef enum
{
	FIELD_VOID = 0,
	FIELD_FLOAT,
	FIELD_STRING,
	FIELD_VECTOR,
	FIELD_QUATERNION,
	FIELD_INTEGER,
	FIELD_BOOLEAN,
	FIELD_SHORT,
	FIELD_CHARACTER,
	FIELD_COLOR32,
	FIELD_EMBEDDED,
	FIELD_CUSTOM,
	FIELD_CLASSPTR,
	FIELD_EHANDLE,
	FIELD_EDICT,
	FIELD_POSITION_VECTOR,
	FIELD_TIME,
	FIELD_TICK,
	FIELD_MODELNAME,
	FIELD_SOUNDNAME,
	FIELD_INPUT,
	FIELD_FUNCTION,
	FIELD_VMATRIX,
	FIELD_VMATRIX_WORLDSPACE,
	FIELD_MATRIX3X4_WORLDSPACE,
	FIELD_INTERVAL,
	FIELD_MODELINDEX,
	FIELD_MATERIALINDEX,
	FIELD_VECTOR2D,
	FIELD_TYPECOUNT,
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
	std::byte pad4[0x4];
	int m_Flags;
	std::byte pad8[0x8];
	void *m_DataTableProxyFn;
	SendTable *m_pDataTable;
	int m_Offset;
	std::byte padC[0xC];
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
	std::byte pad18[0x18];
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
	int fieldOffset1;
	unsigned short fieldSize;
	short flags;
	const char *externalName;
	std::byte pad10[0x10];
	datamap_t *td;
	int fieldSizeInBytes;
	std::byte pad14[0x14];

	bool IsPointer()
	{
		return flags & FTYPEDESC_PTR;
	}
};

inline int DecodeSendPropOffset(int offset)
{
	return offset;
}
