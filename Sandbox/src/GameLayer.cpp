#include "hzpch.h"
#include "GameLayer.h"

GameLayer::GameLayer()
	: Layer("GameLayer"),
	m_CameraController(1280.0f / 720.0f, true),
	m_UICamera(0.0f, 1280.0f, 720.0f, 0.0f)
{
}

void GameLayer::OnAttach()
{
	// use this for objects used globally
}

void GameLayer::LoadLevel(int level)
{
	// use this for level specific objects
}

void GameLayer::OnUpdate(LiteEngine::Timestep ts)
{
	
}

void GameLayer::OnEvent(LiteEngine::Event& e)
{
	
}

// Understand the given two funtions after studying camera guide uploaded in docs

glm::vec2 GameLayer::ScreenToWorld(float mx, float my) const
{
	if (m_WindowWidth == 0.0f || m_WindowHeight == 0.0f)
		return { 0.0f, 0.0f };

	float ndcX = (2.0f * mx) / m_WindowWidth - 1.0f;
	float ndcY = 1.0f - (2.0f * my) / m_WindowHeight;

	glm::mat4 invVP = glm::inverse(m_CameraController.GetCamera().GetViewProjectionMatrix());
	glm::vec4 world = invVP * glm::vec4(ndcX, ndcY, 0.0f, 1.0f);
	return { world.x, world.y };
}

glm::vec2 GameLayer::ScreenToUI(float mx, float my) const
{
	if (m_WindowWidth == 0.0f || m_WindowHeight == 0.0f)
		return { 0.0f, 0.0f };

	return { mx * (1280.0f / m_WindowWidth), my * (720.0f / m_WindowHeight) };
}