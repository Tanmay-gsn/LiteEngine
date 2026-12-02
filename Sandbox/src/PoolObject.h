#pragma once
#include "LiteEngine.h"
class PoolObject
{
public:
	glm::vec2 Position = { 0.0, 0.0 };
	glm::vec2 Size = { 50.0f ,50.0f };
	glm::vec4 Color = { 1.0f,1.0f,1.0f,1.0f };
	glm::vec2 Velocity = { 0.0f, 0.0f };
	float Rotation = 0.0f;
	bool Active = true;

	LiteEngine::Ref<LiteEngine::Texture2D> Sprite = 0;

	PoolObject() {}
	PoolObject(glm::vec2 pos, glm::vec2 size, glm::vec4 col,
		LiteEngine::Ref<LiteEngine::Texture2D> sprite = nullptr, glm::vec2 vel = { 0.0f,0.0f });
	virtual ~PoolObject() {};
	virtual void Update(float dt);
	virtual void Draw();
};