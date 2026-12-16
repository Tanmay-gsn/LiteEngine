#include "hzpch.h"
#include "OrthographicCameraController.h"

#include "LiteEngine/Core/Input.h"
#include "LiteEngine/Core/KeyCodes.h"

#include <algorithm>

namespace LiteEngine {

	OrthographicCameraController::OrthographicCameraController(float aspectRatio, bool rotation)
		: m_AspectRatio(aspectRatio), m_Camera(-m_AspectRatio * m_ZoomLevel, m_AspectRatio* m_ZoomLevel, -m_ZoomLevel, m_ZoomLevel), m_Rotation(rotation)
	{
	}

	void OrthographicCameraController::OnUpdate(Timestep ts)
	{
		if (Input::IsKeyPressed(LE_KEY_A))
			m_CameraPosition.x -= m_CameraTranslationSpeed * ts;
		else if (Input::IsKeyPressed(LE_KEY_D))
			m_CameraPosition.x += m_CameraTranslationSpeed * ts;

		if (Input::IsKeyPressed(LE_KEY_W))
			m_CameraPosition.y += m_CameraTranslationSpeed * ts;
		else if (Input::IsKeyPressed(LE_KEY_S))
			m_CameraPosition.y -= m_CameraTranslationSpeed * ts;

		if (m_Rotation)
		{
			if (Input::IsKeyPressed(LE_KEY_Q))
				m_CameraRotation += m_CameraRotationSpeed * ts;
			if (Input::IsKeyPressed(LE_KEY_E))
				m_CameraRotation -= m_CameraRotationSpeed * ts;

			m_Camera.SetRotation(m_CameraRotation);
		}

		m_Camera.SetPosition(m_CameraPosition);
		m_CameraTranslationSpeed = m_ZoomLevel;
	}

	void OrthographicCameraController::OnEvent(Event& e)
	{
		EventDispatcher dispatcher(e);
		dispatcher.Dispatch<MouseScrolledEvent>(LE_BIND_EVENT_FN(OrthographicCameraController::OnMouseScrolled));
		dispatcher.Dispatch<WindowResizeEvent>(LE_BIND_EVENT_FN(OrthographicCameraController::OnWindowResized));
	}

	void OrthographicCameraController::SetZoomLevel(float level)
	{
		m_ZoomLevel = std::max(level, 0.25f);
		CalculateProjection();
	}

	void OrthographicCameraController::SetPosition(const glm::vec3& position)
	{
		m_CameraPosition = position;
		m_Camera.SetPosition(m_CameraPosition);
	}

	void OrthographicCameraController::SetRotation(float rotation)
	{
		m_CameraRotation = rotation;
		m_Camera.SetRotation(m_CameraRotation);
	}

	void OrthographicCameraController::Reset()
	{
		SetPosition({ 0.0f, 0.0f, 0.0f });
		SetRotation(0.0f);
		SetZoomLevel(1.0f);
	}

	void OrthographicCameraController::CalculateProjection()
	{
		m_Camera.SetProjection(-m_AspectRatio * m_ZoomLevel, m_AspectRatio * m_ZoomLevel, -m_ZoomLevel, m_ZoomLevel);
	}

	bool OrthographicCameraController::OnMouseScrolled(MouseScrolledEvent& e)
	{
		SetZoomLevel(m_ZoomLevel - e.GetYOffset() * 0.25f);
		return false;
	}

	bool OrthographicCameraController::OnWindowResized(WindowResizeEvent& e)
	{
		if (e.GetWidth() == 0 || e.GetHeight() == 0)
			return false;

		m_AspectRatio = (float)e.GetWidth() / (float)e.GetHeight();
		CalculateProjection();
		return false;
	}

}