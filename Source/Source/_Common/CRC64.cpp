#include "stdafx.h"
#include "CRC64.h"

namespace wbqt
{
	bool CRC64::mInitialized = false;
	unsigned long long CRC64::mTable[256];

	void CRC64::InitTable()
	{
		for (int i = 0; i < 256; ++i)
		{
			unsigned long long crc = i;
			for (int j = 0; j < 8; ++j)
			{
				// is current coefficient set?
				if (crc & 1)
				{
					// yes, then assume it gets zero'd
					crc >>= 1;

					// and add rest of the divisor
					crc ^= POLY;
				}
				else
				{
					// no? then move to next coefficient
					crc >>= 1;
				}
			}
			mTable[i] = crc;
		}
		mInitialized = true;
	}

	unsigned long long CRC64::Compute(const unsigned char * data, unsigned int size)
	{
		unsigned long long crc = 0;

		if (!mInitialized)
		{
			InitTable();
		}

		for (unsigned int i = 0; i < size; ++i)
		{
			unsigned char index = data[i] ^ crc;
			unsigned long long lookup = mTable[index];

			crc >>= 8;
			crc ^= lookup;
		}
		return crc;
	}
}