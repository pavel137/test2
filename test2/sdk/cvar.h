#pragma once

typedef int CVarDLLIdentifier_t;
typedef void *(*CreateInterfaceFn)(const char *pName, int *pReturnCode);

#define FCVAR_NONE 0
#define FCVAR_UNREGISTERED (1 << 0)
#define FCVAR_DEVELOPMENTONLY (1 << 1)
#define FCVAR_GAMEDLL (1 << 2)
#define FCVAR_CLIENTDLL (1 << 3)
#define FCVAR_HIDDEN (1 << 4)
#define FCVAR_PROTECTED (1 << 5)
#define FCVAR_SPONLY (1 << 6)
#define FCVAR_ARCHIVE (1 << 7)
#define FCVAR_NOTIFY (1 << 8)
#define FCVAR_USERINFO (1 << 9)
#define FCVAR_PRINTABLEONLY (1 << 10)
#define FCVAR_UNLOGGED (1 << 11)
#define FCVAR_NEVER_AS_STRING (1 << 12)
#define FCVAR_REPLICATED (1 << 13)
#define FCVAR_CHEAT (1 << 14)
#define FCVAR_INTERNAL_USE (1 << 15)
#define FCVAR_DEMO (1 << 16)
#define FCVAR_DONTRECORD (1 << 17)
#define FCVAR_ALLOWED_IN_COMPETITIVE (1 << 18)
#define FCVAR_RELOAD_MATERIALS (1 << 20)
#define FCVAR_RELOAD_TEXTURES (1 << 21)
#define FCVAR_NOT_CONNECTED (1 << 22)
#define FCVAR_MATERIAL_SYSTEM_THREAD (1 << 23)
#define FCVAR_ARCHIVE_XBOX (1 << 24)
#define FCVAR_ACCESSIBLE_FROM_THREADS (1 << 25)
#define FCVAR_SERVER_CAN_EXECUTE (1 << 28)
#define FCVAR_SERVER_CANNOT_QUERY (1 << 29)
#define FCVAR_CLIENTCMD_CAN_EXECUTE (1 << 30)

class ConCommandBase;
class ConVar;
class IConVar;

typedef void (*FnChangeCallback_t)(IConVar *var, const char *pOldValue, float flOldValue);

class ConCommandBase
{
public:
	virtual ~ConCommandBase() { }
	virtual bool IsCommand() const = 0;
	virtual bool IsFlagSet(int flag) const = 0;
	virtual void AddFlags(int flags) = 0;
	virtual const char *GetName() const = 0;
	virtual const char *GetHelpText() const = 0;
	virtual bool IsRegistered() const = 0;
	virtual CVarDLLIdentifier_t GetDLLIdentifier() const = 0;
	virtual void CreateBase(const char *pName, const char *pHelpString = 0, int flags = 0) = 0;
	virtual void Init() = 0;

public:
	ConCommandBase *m_pNext;
	bool m_bRegistered;
	const char *m_pszName;
	const char *m_pszHelpString;
	int m_nFlags;
};

class IConVar
{
public:
	virtual void SetValue(const char *pValue) = 0;
	virtual void SetValue(float flValue) = 0;
	virtual void SetValue(int nValue) = 0;
	virtual const char *GetName() const = 0;
	virtual bool IsFlagSet(int nFlag) const = 0;
};

class ConVar : public ConCommandBase, public IConVar
{
public:
	virtual ~ConVar() { }

	virtual bool IsCommand() const override
	{
		return false;
	}
	virtual bool IsFlagSet(int flag) const override
	{
		const ConVar *parent = m_pParent ? m_pParent : this;
		return (parent->m_nFlags & flag) != 0;
	}
	virtual void AddFlags(int flags) override
	{
		ConVar *parent = m_pParent ? m_pParent : this;
		parent->m_nFlags |= flags;
	}
	void RemoveFlags(int flags)
	{
		ConVar *parent = m_pParent ? m_pParent : this;
		parent->m_nFlags &= ~flags;
	}
	virtual const char *GetName() const override
	{
		const ConVar *parent = m_pParent ? m_pParent : this;
		return parent->m_pszName;
	}
	virtual const char *GetHelpText() const override
	{
		const ConVar *parent = m_pParent ? m_pParent : this;
		return parent->m_pszHelpString;
	}
	virtual bool IsRegistered() const override
	{
		const ConVar *parent = m_pParent ? m_pParent : this;
		return parent->m_bRegistered;
	}
	virtual CVarDLLIdentifier_t GetDLLIdentifier() const override
	{
		return 0;
	}
	virtual void CreateBase(const char *pName, const char *pHelpString = 0, int flags = 0) override { }
	virtual void Init() override { }

	float GetFloat() const
	{
		const ConVar *parent = m_pParent ? m_pParent : this;
		return parent->m_fValue;
	}

	int GetInt() const
	{
		const ConVar *parent = m_pParent ? m_pParent : this;
		return parent->m_nValue;
	}

	bool GetBool() const
	{
		return !!GetInt();
	}

	const char *GetString() const
	{
		if (m_nFlags & FCVAR_NEVER_AS_STRING)
			return "FCVAR_NEVER_AS_STRING";
		const ConVar *parent = m_pParent ? m_pParent : this;
		return parent->m_pszString ? parent->m_pszString : "";
	}

	void SetFloatDirect(float val)
	{
		ConVar *parent = m_pParent ? m_pParent : this;
		parent->m_fValue = val;
	}

	void SetIntDirect(int val)
	{
		ConVar *parent = m_pParent ? m_pParent : this;
		parent->m_nValue = val;
	}

	const char *GetDefault() const
	{
		const ConVar *parent = m_pParent ? m_pParent : this;
		return parent->m_pszDefaultValue;
	}
	bool GetMin(float &minVal) const
	{
		const ConVar *parent = m_pParent ? m_pParent : this;
		minVal = parent->m_fMinVal;
		return parent->m_bHasMin;
	}
	bool GetMax(float &maxVal) const
	{
		const ConVar *parent = m_pParent ? m_pParent : this;
		maxVal = parent->m_fMaxVal;
		return parent->m_bHasMax;
	}

public:
	ConVar *m_pParent;
	const char *m_pszDefaultValue;
	char *m_pszString;
	int m_StringLength;
	float m_fValue;
	int m_nValue;
	bool m_bHasMin;
	float m_fMinVal;
	bool m_bHasMax;
	float m_fMaxVal;
	FnChangeCallback_t m_fnChangeCallback;
};

enum InitReturnVal_t
{
	INIT_FAILED = 0,
	INIT_OK,
	INIT_LAST_VAL,
};

class IAppSystem
{
public:

	virtual bool Connect(CreateInterfaceFn factory) = 0;
	virtual void Disconnect() = 0;
	virtual void *QueryInterface(const char *pInterfaceName) = 0;
	virtual InitReturnVal_t Init() = 0;
	virtual void Shutdown() = 0;
};

class ICvar : public IAppSystem
{
public:
	virtual CVarDLLIdentifier_t AllocateDLLIdentifier() = 0;
	virtual void RegisterConCommand(ConCommandBase *pCommandBase) = 0;
	virtual void UnregisterConCommand(ConCommandBase *pCommandBase) = 0;
	virtual void UnregisterConCommands(CVarDLLIdentifier_t id) = 0;
	virtual const char *GetCommandLineValue(const char *pVariableName) = 0;
	virtual ConCommandBase *FindCommandBase(const char *name) = 0;
	virtual const ConCommandBase *FindCommandBase(const char *name) const = 0;
	virtual ConVar *FindVar(const char *var_name) = 0;
	virtual const ConVar *FindVar(const char *var_name) const = 0;
	virtual void *FindCommand(const char *name) = 0;
	virtual const void *FindCommand(const char *name) const = 0;
	virtual ConCommandBase *GetCommands() = 0;
	virtual const ConCommandBase *GetCommands() const = 0;
	virtual void InstallGlobalChangeCallback(void *callback) = 0;
	virtual void RemoveGlobalChangeCallback(void *callback) = 0;
	virtual void CallGlobalChangeCallbacks(ConVar *var, const char *pOldString, float flOldValue) = 0;
	virtual void InstallConsoleDisplayFunc(void *pDisplayFunc) = 0;
	virtual void RemoveConsoleDisplayFunc(void *pDisplayFunc) = 0;
	virtual void ConsoleColorPrintf(const void *clr, const char *pFormat, ...) = 0;
	virtual void ConsolePrintf(const char *pFormat, ...) = 0;
	virtual void ConsoleDPrintf(const char *pFormat, ...) = 0;
	virtual void RevertFlaggedConVars(int nFlag) = 0;
	virtual void InstallCVarQuery(void *pQuery) = 0;
};
