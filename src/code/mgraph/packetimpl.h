// The members of mgraph::Packet<T> that the packet types' units define out of line (shared by the units that instantiate them)
#ifndef MGRAPH_PACKETIMPL_H
#define MGRAPH_PACKETIMPL_H

#include "code/mgraph/nodes.h"

namespace mgraph
{
	// The packet folds the values of its channels into one again
	template<class T> void Packet<T>::Slot0(int count, om::Allocator* allocator)
	{
		if (blocks != 0)
		{
			value = blocks->data[255];
			om::ReleaseFrom(allocator, blocks, sizeof(PacketBlock<T>), 4);
			blocks = 0;
			unknown4 = count + 1;
		}
	}
	template<class T> T* Packet<T>::GetData()
	{
		if (blocks == 0)
		{
			return 0;
		}
		return blocks->data;
	}
	template<class T> const T* Packet<T>::GetData() const
	{
		if (blocks == 0)
		{
			return 0;
		}
		return blocks->data;
	}
	template<class T> void Packet<T>::Assign(const Packet& other, int count, om::Allocator* allocator)
	{
		if (blocks != 0)
		{
			om::ReleaseFrom(allocator, blocks, sizeof(PacketBlock<T>), 4);
			blocks = 0;
		}
		if (other.blocks != 0 && other.blocks->data != 0)
		{
			blocks = new (allocator) PacketBlock<T>;
			for (unsigned int i = 0; i < 256; i++)
			{
				GetData()[i] = other.GetData()[i];
			}
			unknown4 = count;
		}
		else
		{
			value = other.value;
			unknown4 = count;
		}
	}
}

#endif
