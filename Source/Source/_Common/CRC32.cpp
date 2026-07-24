#include "stdafx.h"
#include "CRC32.h"


namespace wbqt{

	bool CCRC32::mInitialized = false;
	UINT CCRC32::mTable[256];

	void CCRC32::Initialize()
	{
		for (int i = 0; i <= 255; ++i)
		{
			mTable[i] = Reflect(i, 8) << 24;

			for (int pos = 0; pos < 8; ++pos)
				mTable[i] = (mTable[i] << 1) ^ ((mTable[i] & (1 << 31)) ? CRC32_POLYNOMIAL : 0);

			mTable[i] = Reflect(mTable[i], 32);
		}
		mInitialized = true;
	}

	UINT CCRC32::Reflect(UINT reflect, const char chr)
	{
		UINT ret = 0;
		for (int pos = 1; pos <= chr; ++pos)
		{
			if (reflect & 1)
				ret |= (1 << (chr - pos));
			reflect >>= 1;
		}
		return ret;
	}

	UINT CCRC32::Compute(const BYTE *data, UINT length) const
	{
		if (!mInitialized)
			Initialize();

		UINT ret = ~0;
		for (UINT i = 0; i < length; ++i)
			ret = (ret >> 8) ^ mTable[(ret & 255) ^ data[i]];
		return ret ^ ~0;
	}
}