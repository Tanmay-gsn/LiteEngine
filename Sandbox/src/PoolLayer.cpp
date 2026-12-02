#include "hzpch.h"
#include "PoolLayer.h"

PoolLayer::PoolLayer()
	:Layer("PoolLayer"), m_Camera(0.0f, 1280.0f, 720.0f, 0.0f)
{
	m_Player = PoolObject({ 640.0f,360.0f }, { 80.0f,80.0f }, { 0.2f,0.8f,1.0f,1.0f },nullptr,{10.0f,1.0f});
	m_Objects.push_back(PoolObject({ 300.0f, 200.0f }, { 60.0f, 60.0f }, { 0.9f, 0.3f, 0.3f, 1.0f }));
	m_Objects.push_back(PoolObject({ 950.0f, 500.0f }, { 60.0f, 60.0f }, { 0.3f, 0.9f, 0.4f, 1.0f }));
}

void PoolLayer::OnUpdate(LiteEngine::Timestep ts)
{
	float dt = std::min((float)ts, 0.05f);

	float speed = 400.0f;
	//m_Player.Velocity = { 0.0f,0.0f };
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_A)) m_Player.Velocity.x = -speed;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_D)) m_Player.Velocity.x = speed;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_W)) m_Player.Velocity.y = -speed;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_S)) m_Player.Velocity.y = speed;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_RIGHT)) m_Player.Velocity.x = -speed;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT)) m_Player.Velocity.x = speed;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_UP)) m_Player.Velocity.y = -speed;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_DOWN)) m_Player.Velocity.y = speed;

	m_Player.Update(dt);
	for (auto& obj : m_Objects)
		obj.Update(dt);
	LiteEngine::RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.1f, 1.0f });
	LiteEngine::RenderCommand::Clear();

	LiteEngine::Renderer2D::BeginScene(m_Camera);
	for (auto& obj : m_Objects)
	{
		obj.Draw();
		if (obj.Active && CheckCollision(m_Player, obj))
		{
			float i = 10;
			while (i--)
			{
				LiteEngine::Renderer2D::DrawQuad({ 100,100 + i*40 }, { 20 + i,20 + i }, { 1,0 +i/10.0,0+ i/10.0,1 });
			}
		}
	}
	m_Player.Draw();
	LiteEngine::Renderer2D::EndScene();
}

bool PoolLayer::CheckCollision(const PoolObject& a, const PoolObject& b)
{
	bool overlapX = std::abs(a.Position.x - b.Position.x) * 2.0f < (a.Size.x + b.Size.x);
	bool overlapY = std::abs(a.Position.y - b.Position.y) * 2.0f < (a.Size.y + b.Size.y);
	return overlapX && overlapY;
}