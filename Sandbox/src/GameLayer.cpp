#include "hzpch.h"
#include "GameLayer.h"

GameLayer::GameLayer()
	: Layer("GameLayer"), m_Camera(0.0f, 1280.0f, 720.0f, 0.0f)
{
}

void GameLayer::OnAttach()
{
	// use any texture you want
	LiteEngine::Ref<LiteEngine::Texture2D> t = LiteEngine::Texture2D::Create("assets/textures/ball.png");
	// inspect what Ref here is (also study about smart pointers in C++) 
	
	// also see why we need to pass just this small file path and not preface it as "SandBox/assets/textures/ball.png", for this
	// you can right click on Sandbox on the solution explorer -> properties -> debugging -> see the working directly already set to sandbox

	m_Player = GameObject({ 640.0f, 360.0f }, { 70.0f, 70.0f }, { 0.2f, 0.8f, 1.0f, 1.0f });
	m_Objects.push_back(GameObject({ 400.0f, 200.0f }, { 80.0f, 80.0f }, { 0.3f, 0.9f, 0.4f, 1.0f }));
	
}

void GameLayer::OnUpdate(LiteEngine::Timestep ts)
{
	float dt = std::min((float)ts, 0.05f);

	float speed = 400.0f;
	m_Player.Velocity = { 0.0f, 0.0f };

	if (LiteEngine::Input::IsKeyPressed(LE_KEY_A)) m_Player.Velocity.x = -speed;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_D)) m_Player.Velocity.x =  speed;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_W)) m_Player.Velocity.y = -speed;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_S)) m_Player.Velocity.y =  speed;

	m_Player.Update(dt);

	for (auto& obj : m_Objects)
	{
		obj.Update(dt);
	}

	LiteEngine::RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.12f, 1.0f });
	LiteEngine::RenderCommand::Clear();

	LiteEngine::Renderer2D::BeginScene(m_Camera);

	for (auto& obj : m_Objects)
		obj.Draw();

	m_Player.Draw();

	LiteEngine::Renderer2D::EndScene();
}

void GameLayer::OnEvent(LiteEngine::Event& e)
{
	if (e.GetEventType() == LiteEngine::EventType::KeyPressed)
	{
		LiteEngine::KeyPressedEvent& keyEvent = static_cast<LiteEngine::KeyPressedEvent&>(e);
	}
}
