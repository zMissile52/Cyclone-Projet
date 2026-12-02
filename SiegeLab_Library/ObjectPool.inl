#pragma once
#include <assert.h>
#include <type_traits>

template<typename T, size_t Capacity>
inline ObjectPool<T, Capacity>::ObjectPool()
{
	static_assert(Capacity > 0, "");
}

template<typename T, size_t Capacity>
inline T* ObjectPool<T, Capacity>::Get(const EntityId& _i) const
{
	assert(!(_i.slot >= m_objects.size()));

	if (_i.slot < 0 || m_objects[_i.slot].generation != _i.generation)
		return nullptr;
	return m_objects[_i.slot].value;
}

template<typename T, size_t Capacity>
inline void ObjectPool<T, Capacity>::Destroy(const EntityId& _i)
{
	if (_i.slot < 0 || _i.slot >= Capacity) return;

	if (m_objects[_i.slot].value) {
		m_objects[_i.slot].value = nullptr;
		m_objects[_i.slot].generation++;
	}
}

template<typename T, size_t Capacity>
inline void ObjectPool<T, Capacity>::Clear()
{
	for (uint32_t i = 0; i < Capacity; i++) {
		m_objects[i].value = nullptr;
		m_objects[i].generation = 0;
	}
}

template<typename T, size_t Capacity>
inline void ObjectPool<T, Capacity>::ForEach(std::function<void(T&)> _l)
{
	for (int i = 0; i < Capacity; i++) {
		if (m_objects[i] != nullptr) {
			_l(m_objects[i].value);
		}
	}
}


template<typename T, size_t Capacity>
template<typename P>
inline EntityId ObjectPool<T, Capacity>::Create()
{
	for (int i = 0; i < Capacity; i++) {

		Slot& slot = m_objects[i];
		if (!slot.value)
		{
			slot.value = new P{};
			return EntityId(i, slot.generation);
		}
	}
	return EntityId(-1, -1);
}

template<typename T, size_t Capacity>
int ObjectPool<T, Capacity>::GetGenerationSlot(const EntityId& id) {
	return m_objects[id.slot].generation;
}