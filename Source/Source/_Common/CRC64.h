#pragma once

namespace wbqt
{
	const unsigned long long POLY = 0xC96C5795D7870F42;
	class CRC64
	{
	private:
		static unsigned long long mTable[256];
		static bool mInitialized;

		static void InitTable();
	public:
		unsigned long long Compute(const unsigned char* data, unsigned int size);

	};
}