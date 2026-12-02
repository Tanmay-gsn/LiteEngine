#pragma once
#include "LiteEngine.h"
#include "PoolObject.h"

class PoolLayer:public LiteEngine::Layer
{
public:
	PoolLayer();
	
	virtual void OnUpdate(LiteEngine::Timestep ts) override;
private:
	bool CheckCollision(const PoolObject& a,const PoolObject& b);
	LiteEngine::OrthographicCamera m_Camera;
	std::vector<PoolObject> m_Objects;
	PoolObject m_Player;
};