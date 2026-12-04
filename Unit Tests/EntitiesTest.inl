#pragma once

class EntitiesTest : public::testing::Test 
{
};

class CountingEntity : public GameEntity
{
public:
	void Draw() const override { ++m_draw_count; }
	void RegisterPhysics(PhysicsWorld& _world) override {}
	int GetDrawCount() const { return m_draw_count; }

private:
	mutable int m_draw_count = 0;
};

template <typename T>
concept CanCreateEntity = requires(SceneObjects _scene)
{
	_scene.createEntity<T>();
};