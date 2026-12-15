#include "hzpch.h"
#include "GameLayer.h"

GameLayer::GameLayer()
	: Layer("GameLayer"), m_Camera(0.0f, 1280.0f, 720.0f, 0.0f)
{
}

void GameLayer::OnAttach()
{
	LiteEngine::Ref<LiteEngine::Texture2D> ballTex = LiteEngine::Texture2D::Create("assets/textures/LP_logo_circle.png");

	m_Player = GameObject({ 200.0f, 360.0f }, { 70.0f, 70.0f }, { 0.2f, 0.8f, 1.0f, 1.0f });
	m_Ball = GameObject({ 640.0f, 360.0f }, { 50.0f, 50.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, ballTex);

	m_Objects.push_back(GameObject({ 400.0f, 200.0f }, { 80.0f, 80.0f }, { 0.3f, 0.9f, 0.4f, 1.0f }));
	m_Objects.push_back(GameObject({ 900.0f, 500.0f }, { 80.0f, 80.0f }, { 0.3f, 0.9f, 0.4f, 1.0f }));
}

void GameLayer::Reset()
{
	m_Player.Position = { 200.0f, 360.0f };
	m_Player.Velocity = { 0.0f, 0.0f };
	m_Ball.Position = { 640.0f, 360.0f };
	m_Ball.Velocity = { 0.0f, 0.0f };
	m_IsDragging = false;
	m_Paused = false;
}

void GameLayer::OnUpdate(LiteEngine::Timestep ts)
{
	float dt = std::min((float)ts, 0.05f);

	if (!m_Paused)
	{
		float speed = 400.0f;
		m_Player.Velocity = { 0.0f, 0.0f };
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_A)) m_Player.Velocity.x = -speed;
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_D)) m_Player.Velocity.x = speed;
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_W)) m_Player.Velocity.y = -speed;
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_S)) m_Player.Velocity.y = speed;

		m_Player.Update(dt);

		glm::vec2 halfP = m_Player.Size * 0.5f;
		m_Player.Position.x = glm::clamp(m_Player.Position.x, halfP.x, 1280.0f - halfP.x);
		m_Player.Position.y = glm::clamp(m_Player.Position.y, halfP.y, 720.0f - halfP.y);

		for (auto& obj : m_Objects)
			ResolvePlayerCollision(obj);

		m_Ball.Update(dt);
		m_Ball.Velocity *= std::max(0.0f, 1.0f - 0.5f * dt);
		if (glm::length(m_Ball.Velocity) < 10.0f)
			m_Ball.Velocity = { 0.0f, 0.0f };

		float radius = m_Ball.Size.x * 0.5f;
		if (m_Ball.Position.x - radius < 0.0f)
		{
			m_Ball.Position.x = radius;
			m_Ball.Velocity.x = -m_Ball.Velocity.x;
			m_Ball.Velocity *= 0.75f;
		}
		else if (m_Ball.Position.x + radius > 1280.0f)
		{
			m_Ball.Position.x = 1280.0f - radius;
			m_Ball.Velocity.x = -m_Ball.Velocity.x;
			m_Ball.Velocity *= 0.75f;
		}

		if (m_Ball.Position.y - radius < 0.0f)
		{
			m_Ball.Position.y = radius;
			m_Ball.Velocity.y = -m_Ball.Velocity.y;
			m_Ball.Velocity *= 0.75f;
		}
		else if (m_Ball.Position.y + radius > 720.0f)
		{
			m_Ball.Position.y = 720.0f - radius;
			m_Ball.Velocity.y = -m_Ball.Velocity.y;
			m_Ball.Velocity *= 0.75f;
		}

		for (auto& obj : m_Objects)
			ResolveBallCollision(obj);

		ResolveBallCollision(m_Player);
	}

	LiteEngine::RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.12f, 1.0f });
	LiteEngine::RenderCommand::Clear();

	LiteEngine::Renderer2D::BeginScene(m_Camera);

	for (auto& obj : m_Objects)
		obj.Draw();

	m_Player.Draw();
	m_Ball.Draw();

	LiteEngine::Renderer2D::EndScene();
}

void GameLayer::OnEvent(LiteEngine::Event& e)
{
	if (e.GetEventType() == LiteEngine::EventType::KeyPressed)
	{
		auto& keyEvent = static_cast<LiteEngine::KeyPressedEvent&>(e);
		if (keyEvent.GetRepeatCount() == 0)
		{
			if (keyEvent.GetKeyCode() == LE_KEY_P)
			{
				m_Paused = !m_Paused;
				m_IsDragging = false;
			}
			else if (keyEvent.GetKeyCode() == LE_KEY_R)
			{
				Reset();
			}
		}
	}
	else if (!m_Paused && e.GetEventType() == LiteEngine::EventType::MouseButtonPressed)
	{
		auto& mouseEvent = static_cast<LiteEngine::MouseButtonPressedEvent&>(e);
		if (mouseEvent.GetMouseButton() == LE_MOUSE_BUTTON_LEFT)
		{
			auto [mx, my] = LiteEngine::Input::GetMousePosition();
			glm::vec2 dragStart(mx, my);
			if (glm::length(dragStart - m_Ball.Position) > m_Ball.Size.x/2.0f) return;
			m_DragStart = dragStart;
			m_IsDragging = true;
		}
	}
	else if (!m_Paused && m_IsDragging && e.GetEventType() == LiteEngine::EventType::MouseButtonReleased)
	{
		auto& mouseEvent = static_cast<LiteEngine::MouseButtonReleasedEvent&>(e);
		if (mouseEvent.GetMouseButton() == LE_MOUSE_BUTTON_LEFT)
		{
			auto [mx, my] = LiteEngine::Input::GetMousePosition();
			glm::vec2 drag = m_DragStart - glm::vec2(mx, my); 

			float power = 3.0f;
			glm::vec2 launchVel = drag * power;
			float maxSpeed = 1000.0f;
			if (glm::length(launchVel) > maxSpeed)
				launchVel = glm::normalize(launchVel) * maxSpeed;

			m_Ball.Velocity = launchVel;
			m_IsDragging = false;
		}
	}
}

Direction GameLayer::VectorDirection(glm::vec2 target)
{
	if (glm::length(target) == 0.0f)
		return UP;

	glm::vec2 compass[] = {
		{  0.0f,  1.0f }, // UP
		{  1.0f,  0.0f }, // RIGHT
		{  0.0f, -1.0f }, // DOWN
		{ -1.0f,  0.0f }  // LEFT
	};

	float max = 0.0f;
	unsigned int bestMatch = 0;
	glm::vec2 norm = glm::normalize(target);

	for (unsigned int i = 0; i < 4; i++)
	{
		float dot = glm::dot(norm, compass[i]);
		if (dot > max)
		{
			max = dot;
			bestMatch = i;
		}
	}
	return (Direction)bestMatch;
}

Collision GameLayer::CheckBallCollision(const GameObject& ball, const GameObject& box)
{
	float radius = ball.Size.x * 0.5f;
	glm::vec2 halfExtents = box.Size * 0.5f;

	glm::vec2 diff = ball.Position - box.Position;
	glm::vec2 clamped = glm::clamp(diff, -halfExtents, halfExtents);
	glm::vec2 closest = box.Position + clamped;
	diff = closest - ball.Position;

	if (glm::length(diff) <= radius)
		return std::make_tuple(true, VectorDirection(diff), diff);

	return std::make_tuple(false, UP, glm::vec2(0.0f, 0.0f));
}

void GameLayer::ResolveBallCollision(const GameObject& box)
{
	Collision col = CheckBallCollision(m_Ball, box);
	if (!std::get<0>(col))
		return;

	Direction dir = std::get<1>(col);
	glm::vec2 diff = std::get<2>(col);
	float radius = m_Ball.Size.x * 0.5f;

	if (dir == LEFT || dir == RIGHT)
	{
		m_Ball.Velocity.x = -m_Ball.Velocity.x;
		float penetration = radius - std::abs(diff.x);
		m_Ball.Position.x += (dir == LEFT) ? penetration : -penetration;
	}
	else
	{
		m_Ball.Velocity.y = -m_Ball.Velocity.y;
		float penetration = radius - std::abs(diff.y);
		m_Ball.Position.y += (dir == UP) ? -penetration : penetration;
	}

	m_Ball.Velocity *= 0.7f;
}

void GameLayer::ResolvePlayerCollision(const GameObject& box)
{
	float dx = m_Player.Position.x - box.Position.x;
	float dy = m_Player.Position.y - box.Position.y;
	float overlapX = (m_Player.Size.x + box.Size.x) * 0.5f - std::abs(dx);
	float overlapY = (m_Player.Size.y + box.Size.y) * 0.5f - std::abs(dy);

	if (overlapX > 0.0f && overlapY > 0.0f)
	{
		if (overlapX < overlapY)
			m_Player.Position.x += (dx > 0.0f) ? overlapX : -overlapX;
		else
			m_Player.Position.y += (dy > 0.0f) ? overlapY : -overlapY;
	}
}