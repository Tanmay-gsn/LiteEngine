#pragma once
#include "LiteEngine.h"
#include "GameObject.h"


class GameLayer : public LiteEngine::Layer
{
public:
	GameLayer();

	void OnAttach() override;
	void OnUpdate(LiteEngine::Timestep ts) override;
	void OnEvent(LiteEngine::Event& e) override;

private:
	void LoadLevel(int level);
	glm::vec2 ScreenToWorld(float mx, float my) const;
	glm::vec2 ScreenToUI(float mx, float my) const;

private:
	// World camera (centered world units, +Y is UP) & fixed UI camera (1280x720 pixels, +Y is DOWN)
	LiteEngine::OrthographicCameraController m_CameraController; // We use this camera for movement
	LiteEngine::OrthographicCamera m_UICamera; // We use this camera for fixed screens(menu etc.)

	// while writing beginscene(&camera) pass cameras correspondingly

	float m_WindowWidth = 1280.0f;
	float m_WindowHeight = 720.0f;

};
/*
	Tasks:
		-> Use camera controller for camera funtionalities 
			(toggle separate camera mode)
			(clicking an object to pan camera onto it)
			(moving camera around)
			(reset caemra back)
			(rotate camera using rotate mode) ->(basically press R to enable rotation and now your mouse movement will help
			you rotate)
		-> Understand some corresponding camera engine code as well
			(Now apply smooth scrolling and rotation -> holding shift while rotating should rotate it slowly with more control)
			(Holding ctrl while rotating should snap it to nearest (lets say +15 degree but standard) angle)
		-> Render main and pause menu and handle level selection as well.
		-> Dont hardcode texture rendering (I mean if the gameobject is rendered with texture, the size of 
			the object should not be hardcoded to texture dimensions but instead using texture attributes only,
			try to find out information and render menus proportionality)
			(we have Texture <- Texture2D <- OpenGLTexture)
		-> use a repeated tiled global texture bg so even when my camera zooms out its visible(clamp
			camera zoom out so that i never escape this texture)
*/