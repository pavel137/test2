#pragma once

class IMemAlloc
{
public:
	virtual void *Alloc(std::size_t nSize) = 0;
	virtual void *Realloc(void *pMem, std::size_t nSize) = 0;
	virtual void Free(void *pMem) = 0;
	virtual void *Expand(void *pMem, std::size_t nSize) = 0;

	virtual void *Alloc(std::size_t nSize, const char *pFileName, int nLine) = 0;
	virtual void *Realloc(void *pMem, std::size_t nSize, const char *pFileName, int nLine) = 0;
	virtual void Free(void *pMem, const char *pFileName, int nLine) = 0;
	virtual void *Expand(void *pMem, std::size_t nSize, const char *pFileName, int nLine) = 0;

	virtual void *AllocAlign(std::size_t nSize, std::size_t alignment) = 0;
	virtual void *AllocAlign(std::size_t nSize, std::size_t alignment, const char *pFileName, int nLine) = 0;
	virtual void *ReallocAlign(void *pMem, std::size_t nSize, std::size_t alignment) = 0;
	virtual std::size_t GetSize(void *pMem) = 0;
};

IMemAlloc *GetMemAlloc();
