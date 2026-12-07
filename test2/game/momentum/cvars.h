#pragma once

#include <bit>

typedef int CVarDLLIdentifier_t;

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
#define FCVAR_GAMEDLL_FOR_REMOTE_CLIENTS (1 << 10)
#define FCVAR_UNLOGGED (1 << 11)
#define FCVAR_NEVER_AS_STRING (1 << 12)
#define FCVAR_REPLICATED (1 << 13)
#define FCVAR_CHEAT (1 << 14)
#define FCVAR_SS (1 << 15)
#define FCVAR_DEMO (1 << 16)
#define FCVAR_DONTRECORD (1 << 17)
#define FCVAR_SS_ADDED (1 << 18)
#define FCVAR_RELEASE (1 << 19)
#define FCVAR_RELOAD_MATERIALS (1 << 20)
#define FCVAR_RELOAD_TEXTURES (1 << 21)
#define FCVAR_NOT_CONNECTED (1 << 22)
#define FCVAR_MATERIAL_SYSTEM_THREAD (1 << 23)
#define FCVAR_ARCHIVE_GAMECONSOLE (1 << 24)
#define FCVAR_ACCESSIBLE_FROM_THREADS (1 << 25)
#define FCVAR_SERVER_CAN_EXECUTE (1 << 28)
#define FCVAR_SERVER_CANNOT_QUERY (1 << 29)
#define FCVAR_CLIENTCMD_CAN_EXECUTE (1 << 30)
#define FCVAR_MATERIAL_THREAD_MASK (FCVAR_RELOAD_MATERIALS | FCVAR_RELOAD_TEXTURES | FCVAR_MATERIAL_SYSTEM_THREAD)

struct Color
{
	std::uint8_t r, g, b, a;
};

class ConCommand;
class IConsoleDisplayFunc;
class ICvarQuery;
class IConVar;

struct CVarChangeCallback_t
{
	std::uintptr_t context;
	void (*invoke)(void *context, IConVar *var, const char *pOldValue);
};

class ConCommandBase
{
public:
	virtual ~ConCommandBase() = default;
	virtual bool IsCommand() const = 0;
	virtual bool IsFlagSet(int flags) const = 0;
	virtual void AddFlags(int flags) = 0;
	virtual void RemoveFlags(int flags) = 0;
	virtual int GetFlags() const = 0;
	virtual const char *GetName() const = 0;
	virtual const char *GetHelpText() const = 0;
	virtual bool IsRegistered() const = 0;
	virtual CVarDLLIdentifier_t GetDLLIdentifier() const = 0;
	virtual void Create(const char *pName, const char *pHelpString, int flags) = 0;
	virtual void Init() = 0;

	ConCommandBase *m_pNext;
	bool m_bRegistered;
	const char *m_pszName;
	const char *m_pszHelpString;
	int m_nFlags;
};

class IConVar
{
public:
	void SetValue(Color value) { SetPackedColorValue(std::bit_cast<std::uint32_t>(value)); }
	void SetValue(int value) { SetIntValue(value); }
	void SetValue(float value) { SetFloatValue(value); }
	void SetValue(const char *value) { SetStringValue(value); }

private:
	virtual void SetPackedColorValue(std::uint32_t value) = 0;
	virtual void SetIntValue(int value) = 0;
	virtual void SetFloatValue(float value) = 0;
	virtual void SetStringValue(const char *value) = 0;

public:
	virtual const char *GetName() const = 0;
	virtual const char *GetBaseName() const = 0;
	virtual bool IsFlagSet(int flags) const = 0;
	virtual int GetSplitScreenPlayerSlot() const = 0;
};

class ConVar : public ConCommandBase, public IConVar
{
public:
	using ConCommandBase::GetName;
	using ConCommandBase::IsFlagSet;

	virtual float GetFloat() const = 0;
	virtual int GetInt() const = 0;

	const char *GetString() const
	{
		if (m_nFlags & FCVAR_NEVER_AS_STRING)
			return "FCVAR_NEVER_AS_STRING";
		return m_pParent->m_pszString ? m_pParent->m_pszString : "";
	}

	bool GetBool() const
	{
		return GetInt() != 0;
	}

	void SetFloatDirect(float value)
	{
		m_pParent->m_nEncodedFloat = EncodeValue(value);
	}

	void SetIntDirect(int value)
	{
		m_pParent->m_nEncodedInt = EncodeValue(value);
	}

	const char *GetDefault() const { return m_pParent->m_pszDefaultValue; }

	bool GetMin(float &value) const
	{
		value = m_pParent->m_fMinVal;
		return m_pParent->m_bHasMin;
	}

	bool GetMax(float &value) const
	{
		value = m_pParent->m_fMaxVal;
		return m_pParent->m_bHasMax;
	}

protected:
	virtual void InternalSetValue(const char *value) = 0;
	virtual bool ClampValue(float &value) = 0;
	virtual void ChangeStringValue(const char *value) = 0;
	virtual void Create(const char *name, const char *defaultValue, int flags,
		const char *help, bool hasMin, float minValue, bool hasMax, float maxValue,
		const CVarChangeCallback_t &changeCallback, const void *completionCallback) = 0;

private:
	std::uint32_t EncodeValue(float value) const
	{
		return std::bit_cast<std::uint32_t>(value) ^ static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(this));
	}

	std::uint32_t EncodeValue(int value) const
	{
		return static_cast<std::uint32_t>(value) ^ static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(this));
	}

	ConVar *m_pParent;
	const char *m_pszDefaultValue;
	char *m_pszString;
	int m_StringLength;
	std::uint32_t m_nEncodedFloat;
	std::uint32_t m_nEncodedInt;
	std::byte pad4[4];
	bool m_bHasMin;
	float m_fMinVal;
	bool m_bHasMax;
	float m_fMaxVal;
	std::byte m_fnChangeCallbacks[0x20];
	std::byte m_CompletionCallbacks[0x20];
};

enum InitReturnVal_t
{
	INIT_FAILED = 0,
	INIT_OK,
	INIT_LAST_VAL,
};

struct AppSystemInfo_t;

class IAppSystem
{
public:
	virtual bool Connect(void *(*factory)(const char *, int *)) = 0;
	virtual void Disconnect() = 0;
	virtual void *QueryInterface(const char *pInterfaceName) = 0;
	virtual InitReturnVal_t Init() = 0;
	virtual void Shutdown() = 0;
	virtual const AppSystemInfo_t *GetDependencies() = 0;
	virtual int GetTier() = 0;
	virtual void Reconnect(void *(*factory)(const char *, int *), const char *pInterfaceName) = 0;
	virtual bool IsSingleton() = 0;
};

class ICVarIteratorInternal
{
public:
	virtual ~ICVarIteratorInternal() = default;
	virtual void SetFirst() = 0;
	virtual void Next() = 0;
	virtual bool IsValid() = 0;
	virtual ConCommandBase *Get() = 0;
};

class ICvar : public IAppSystem
{
public:
	virtual CVarDLLIdentifier_t AllocateDLLIdentifier() = 0;
	virtual void RegisterConCommand(ConCommandBase *pCommandBase, bool allowDuplicate = false) = 0;
	virtual void UnregisterConCommand(ConCommandBase *pCommandBase) = 0;
	virtual void UnregisterConCommands(CVarDLLIdentifier_t id) = 0;
	virtual bool HasCommandLineValue(const char *name) = 0;
	virtual ConCommandBase *FindCommandBase(const char *name) = 0;
	virtual const ConCommandBase *FindCommandBaseConst(const char *name) const = 0;
	virtual ConVar *FindVar(const char *name) = 0;
	virtual ConVar *FindVarWithHandle(const char *name, int &handle) = 0;
	virtual const ConVar *FindVarConst(const char *name) const = 0;
	virtual ConCommand *FindCommand(const char *name) = 0;
	virtual const ConCommand *FindCommandConst(const char *name) const = 0;
	virtual bool IsHandleValid(int handle, const ConCommandBase *command) = 0;
	virtual void InstallGlobalChangeCallback(CVarChangeCallback_t callback) = 0;
	virtual void RemoveGlobalChangeCallback(CVarChangeCallback_t callback) = 0;
	virtual void CallGlobalChangeCallbacks(ConVar *var, const char *oldValue) = 0;
	virtual void InstallConsoleDisplayFunc(IConsoleDisplayFunc *display) = 0;
	virtual void RemoveConsoleDisplayFunc(IConsoleDisplayFunc *display) = 0;
	virtual void ConsoleColorPrintf(const Color &color, const char *format, ...) const = 0;
	virtual void ConsolePrintf(const char *format, ...) const = 0;
	virtual void ConsoleDPrintf(const char *format, ...) const = 0;
	virtual void RevertFlaggedConVars(int flags) = 0;
	virtual void InstallCVarQuery(ICvarQuery *query) = 0;
	virtual void SetMaxSplitScreenSlots(int slots) = 0;
	virtual int GetMaxSplitScreenSlots() const = 0;
	virtual void AddSplitScreenConVars() = 0;
	virtual void RemoveSplitScreenConVars(CVarDLLIdentifier_t id) = 0;
	virtual int GetConsoleDisplayFuncCount() const = 0;
	virtual void GetConsoleText(int index, char *text, std::size_t size) const = 0;
	virtual bool IsMaterialThreadSetAllowed() const = 0;
	virtual void QueueMaterialThreadSetFloat(ConVar *var, float value) = 0;
	virtual void QueueMaterialThreadSetInt(ConVar *var, int value) = 0;
	virtual void QueueMaterialThreadSetString(ConVar *var, const char *value) = 0;
	virtual bool HasQueuedMaterialThreadConVarSets() const = 0;
	virtual int ProcessQueuedMaterialThreadConVarSets() = 0;

private:
	virtual void pad1() = 0;
	virtual void pad2() = 0;

public:
	virtual ICVarIteratorInternal *FactoryInternalIterator() = 0;
};
