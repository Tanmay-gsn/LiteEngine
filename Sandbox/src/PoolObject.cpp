#include "hzpch.h"
#include "PoolObject.h"

PoolObject::PoolObject(glm::vec2 pos, glm::vec2 size, glm::vec4 col,
	LiteEngine::Ref<LiteEngine::Texture2D> sprite, glm::vec2 vel)
	: Position(pos), Size(size),Color(col), Sprite(sprite), Velocity(vel)
{
}

void PoolObject::Update(float dt)
{
	Position += Velocity * dt;
}
void PoolObject::Draw()
{
	if (!Active)
		return;
	if (Sprite)
		LiteEngine::Renderer2D::DrawQuad(Position, Size, Sprite, Color);
	else
		LiteEngine::Renderer2D::DrawQuad(Position, Size, Color);
}