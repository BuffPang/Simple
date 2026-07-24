#ifndef __MEMPOOLER__
#define __MEMPOOLER__

#pragma	once
#include <assert.h>
#include <list>
#include "xutil.h"

template <class T>	class MemPooler
{
	struct BlockNode
	{
		BlockNode* pNext;
		BlockNode() { pNext = nullptr; }
	};

	protected:
	BlockNode* m_pFreeList;
	std::list<void*> m_ListOfMemBlockPtr;
	int m_nNumOfBlock;
	int m_nListBlockSize;
	int m_nAllocCount;
	CRITICAL_SECTION m_cs;

	public:
	explicit MemPooler(const int nNumOfBlock) : m_pFreeList(nullptr), m_nNumOfBlock(nNumOfBlock), m_nAllocCount(0)
	{
#ifdef __VERIFY_MEMPOOL
		return;
#endif
		assert(nNumOfBlock > 0);
		m_nListBlockSize = sizeof(BlockNode) + sizeof(T);
		InitializeCriticalSectionAndSpinCount(&m_cs, 2000);
		Create();
	}

	~MemPooler() { Destroy(); }

	T* Alloc()
	{
#ifdef __VERIFY_MEMPOOL
		return (T*) ::operator new(sizeof(T));
#endif

		BlockNode* pNode = nullptr;
		T* lpMem = nullptr;
		EnterCriticalSection(&m_cs);

		if (!m_pFreeList) { Create(); }

		pNode = m_pFreeList;
		m_pFreeList = m_pFreeList->pNext;
		m_nAllocCount++;
		lpMem = reinterpret_cast<T*>(pNode + 1);
		LeaveCriticalSection(&m_cs);
		return lpMem;
	}

	BOOL Free(T* lpMem)
	{
#ifdef __VERIFY_MEMPOOL
		::operator delete(lpMem);
		return TRUE;
#endif

		BlockNode* pNode = nullptr;

		EnterCriticalSection(&m_cs);
		pNode = (reinterpret_cast<BlockNode*>(lpMem)) - 1;
		if (m_nAllocCount > 0)
		{
			pNode->pNext = m_pFreeList;
			m_pFreeList = pNode;
			m_nAllocCount--;
		}
#ifndef __VM_R3
		::memset(lpMem, 0, sizeof(T));
#endif

		LeaveCriticalSection(&m_cs);
		return true;
	}

	protected:
	void Create()
	{
#ifdef __VERIFY_MEMPOOL
		return;
#endif
		const size_t AllocationSize = m_nListBlockSize * m_nNumOfBlock;
		void* pMemBlock = VirtualAlloc(nullptr, AllocationSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
		if (!pMemBlock) { Error("bad alloc"); }

		m_ListOfMemBlockPtr.push_back(pMemBlock);
		BlockNode* pNode = reinterpret_cast<BlockNode*>(pMemBlock);

#if _WIN64
		pNode = reinterpret_cast<BlockNode*>((reinterpret_cast<__int64>(pNode)) + (m_nNumOfBlock - 1) * (m_nListBlockSize));	// set pNode to last
#else
		pNode = reinterpret_cast<BlockNode*>((reinterpret_cast<__int32>(pNode)) + (m_nNumOfBlock - 1) * (m_nListBlockSize));	// set pNode to last
#endif

		for (int i = m_nNumOfBlock - 1; i >= 0; i--)
		{
			pNode->pNext = m_pFreeList;
			m_pFreeList = pNode;
#if _WIN64
			pNode = reinterpret_cast<BlockNode*>((reinterpret_cast<__int64>(pNode)) - m_nListBlockSize);
#else
			pNode = reinterpret_cast<BlockNode*>((reinterpret_cast<__int32>(pNode)) - m_nListBlockSize);
#endif
		}
	}

	void Destroy()
	{
#ifdef __VERIFY_MEMPOOL
		return;
#endif
		for (std::list<void*>::iterator i = m_ListOfMemBlockPtr.begin(); i != m_ListOfMemBlockPtr.end(); ++i) { VirtualFree(*i, 0, MEM_RELEASE); }
		m_ListOfMemBlockPtr.clear();
		DeleteCriticalSection(&m_cs);
	}
};

#endif