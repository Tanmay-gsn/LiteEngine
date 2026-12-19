#pragma once

#include "LiteEngine/Renderer/OrthographicCamera.h"
#include "LiteEngine/Core/Timestep.h"
#include "LiteEngine/Events/ApplicationEvent.h"
#include "LiteEngine/Events/MouseEvent.h"

namespace LiteEngine {

	class OrthographicCameraController
	{
	public:
		OrthographicCameraController(float aspectRatio, bool rotation = false);

		void OnUpdate(Timestep ts);
		void OnEvent(Event& e);

		OrthographicCamera& GetCamera() { return m_Camera; }
		const OrthographicCamera& GetCamera() const { return m_Camera; }

		float GetZoomLevel() const { return m_ZoomLevel; }
		void SetZoomLevel(float level);

		const glm::vec3& GetPosition() const { return m_CameraPosition; }
		void SetPosition(const glm::vec3& position);

		float GetRotation() const { return m_CameraRotation; }
		void SetRotation(float rotation);

		void Reset();

	private:
		void CalculateProjection();
		bool OnMouseScrolled(MouseScrolledEvent& e);
		bool OnWindowResized(WindowResizeEvent& e);

	private:
		float m_AspectRatio;
		float m_ZoomLevel = 1.0f;
		OrthographicCamera m_Camera;

		bool m_Rotation;

		glm::vec3 m_CameraPosition = { 0.0f, 0.0f, 0.0f };
		float m_CameraRotation = 0.0f;
		float m_CameraTranslationSpeed = 1.0f, m_CameraRotationSpeed = 180.0f;
	};

}