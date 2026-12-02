#ifndef SIEGELAB_LIBRARY_OBJECTPOOL_H_
#define SIEGELAB_LIBRARY_OBJECTPOOL_H_

#include <array>
#include <stdexcept>
#include <functional>
#include "EntityId.h"

template <typename T, size_t Capacity>
class ObjectPool
{
	struct Slot
	{
		T* value = nullptr;
		int generation = 0;
	};
private:
	std::array<Slot, Capacity> m_objects;

public:
	ObjectPool();

	template<typename P>
	EntityId Create();

	T* Get(const EntityId& _i) const; //TODO : remplace les int des index par l'entityID (regarde le doc)

	void Destroy(const EntityId& _i);

	void Clear();

	int GetGenerationSlot(const EntityId& id);
	
	//void ForEach(std::function<void(T&)> _l);

};

#endif


#include "ObjectPool.inl"
