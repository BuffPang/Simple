#pragma once

namespace wbqt
{
	const UINT CRC32_POLYNOMIAL = 0x04C11DB7;

	class CCRC32
	{
	private:
		static bool mInitialized;
		static UINT mTable[256];

		static void Initialize();
		static UINT Reflect(UINT reflect, const char chr);

	public:
		UINT Compute(const BYTE *data, UINT length) const;
	};
}