#pragma once
#include "LiteEngine.h"
#include "GameObject.h"
#include <tuple>

enum Direction { UP, RIGHT, DOWN, LEFT };
using Collision = std::tuple<bool, Direction, glm::vec2>;

class GameLayer : public LiteEngine::Layer
{
public:
	GameLayer();

	void OnAttach() override;
	void OnUpdate(LiteEngine::Timestep ts) override;
	void OnEvent(LiteEngine::Event& e) override;

private:
	Direction VectorDirection(glm::vec2 target);
	Collision CheckBallCollision(const GameObject& ball, const GameObject& box);
	void ResolveBallCollision(const GameObject& box);
	void ResolvePlayerCollision(const GameObject& box);
	void Reset();

private:
	LiteEngine::OrthographicCamera m_Camera;
	GameObject m_Player;
	GameObject m_Ball;
	std::vector<GameObject> m_Objects;

	bool m_Paused = false;
	bool m_IsDragging = false;
	glm::vec2 m_DragStart = { 0.0f, 0.0f };
};