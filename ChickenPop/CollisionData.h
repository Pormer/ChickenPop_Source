#pragma once
class Collider;

struct CollisionData {
	Collider* const target;
	Vec2 hitPoint;
	Vec2 normal;
};