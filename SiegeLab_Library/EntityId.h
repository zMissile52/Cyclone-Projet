#ifndef SIEGELAB_LIBRARY_ENTITYID_H_
#define SIEGELAB_LIBRARY_ENTITYID_H_

struct EntityId
{
	int slot = -1;
	int generation = 0;


	bool operator==(const EntityId& _id) const {
		return _id.generation == generation && _id.slot == slot;
	}

	bool operator!=(const EntityId& _id) const {
		return _id.generation != generation || _id.slot != slot;
	}
};

#endif