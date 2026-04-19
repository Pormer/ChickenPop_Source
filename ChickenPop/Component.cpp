#include "pch.h"
#include "Component.h"

Component::Component()
	: m_owner(nullptr)
	, m_renderOrder(0)
{
	
}

Component::~Component()
{
}
