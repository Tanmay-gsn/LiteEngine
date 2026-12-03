#include "hzpch.h"
#include "game.h"

Game::Game()
	: Layer("Game"),
	  m_Camera(0.0f, 1280.0f, 720.0f, 0.0f),
	  m_Position(640.0f, 360.0f),
	  m_Size(80.0f, 80.0f),
	  m_Color1(0.2f, 0.8f, 1.0f, 1.0f),
	  m_Color2(1.0f, 0.5f, 0.2f, 1.0f),
	  m_Speed(400.0f),
	  mul(1),
	  status(0)
{
}

void Game::OnUpdate(LiteEngine::Timestep ts)
{
	float dt = std::min((float)ts, 0.05f);

	if (LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT) || LiteEngine::Input::IsKeyPressed(LE_KEY_RIGHT_SHIFT)) mul = 2;
	else mul = 1;

	// if (LiteEngine::Input::IsKeyPressed(LE_KEY_SPACE)) status ^= 1;

	if (LiteEngine::Input::IsKeyPressed(LE_KEY_A) || LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT)) m_Position.x -= m_Speed * dt * mul;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_D) || LiteEngine::Input::IsKeyPressed(LE_KEY_RIGHT)) m_Position.x += m_Speed * dt * mul;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_W) || LiteEngine::Input::IsKeyPressed(LE_KEY_UP)) m_Position.y -= m_Speed * dt * mul;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_S) || LiteEngine::Input::IsKeyPressed(LE_KEY_DOWN)) m_Position.y += m_Speed * dt * mul;

	float halfW = m_Size.x * 0.5f;
	float halfH = m_Size.y * 0.5f;

	m_Position.x = glm::clamp(m_Position.x, halfW, 1280.0f - halfW);
	m_Position.y = glm::clamp(m_Position.y, halfH, 720.0f - halfH);

	LiteEngine::RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.12f, 1.0f });
	LiteEngine::RenderCommand::Clear();

	LiteEngine::Renderer2D::BeginScene(m_Camera);   
	if(status == 1) LiteEngine::Renderer2D::DrawQuad(m_Position, m_Size, m_Color1);
	else  LiteEngine::Renderer2D::DrawQuad(m_Position, m_Size, m_Color2);
	LiteEngine::Renderer2D::EndScene();
}

void Game::OnEvent(LiteEngine::Event& e)
{
	if (e.GetEventType() == LiteEngine::EventType::KeyPressed)
	{
		LiteEngine::KeyPressedEvent& keyEvent = static_cast<LiteEngine::KeyPressedEvent&>(e);

		if (keyEvent.GetKeyCode() == LE_KEY_SPACE && keyEvent.GetRepeatCount() == 0)
		{
			status ^= 1;
		}
	}
}
/*
	Tasks :
    1) add movement using arrow keys
	2) shift key to double movement speed
	3) space bar to  change color
	4) dont let the sqaure escpe the screen
*/