#pragma once
class PhysicsWorldTest : public::testing::Test {
public:
	int GetRegisterNB(PhysicsWorld _pw) { return _pw.m_registrations.size(); };
};