#include "raylib.h"
#include "engine.hpp"

using namespace physics;
using namespace physics::softbody_manager;
//SI units!!!

int WIDTH = 0, HEIGHT = 0;

const float TARGET_FPS = 120.0f;
const float PHYSICS_DT = 1.0f / TARGET_FPS;

void drawUI(PhysicsCamera const& camera) {
	DrawLine(WIDTH / 2 - 30, HEIGHT / 2, WIDTH / 2 + 30, HEIGHT / 2, BLACK);
	DrawLine(WIDTH / 2, HEIGHT / 2 - 30, WIDTH / 2, HEIGHT / 2 + 30, BLACK);
	DrawText(TextFormat("Camera Zoom: %f", camera.worldZoom), 25, 20, 70, WHITE);
	DrawText(TextFormat("World Position: (%f, %f)", camera.worldCentre.x(), camera.worldCentre.y()), 25, 70+20, 70, WHITE);
	DrawText(TextFormat("Current FPS: %i", GetFPS()), WIDTH - 550, 20, 50, WHITE);
	DrawRectangleLinesEx(Rectangle{ 5, 5, (float)WIDTH - 10, (float)HEIGHT - 10 }, 10, BLACK);
}

void cameraInput(PhysicsCamera& camera) {
	Vec cameraWorldPos = camera.worldCentre;
	float cameraWorldZoom = camera.worldZoom;

	if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
		cameraWorldPos.y() += 20.0f / camera.worldZoom;
	if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
		cameraWorldPos.x() -= 20.0f / camera.worldZoom;
	if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
		cameraWorldPos.y() -= 20.0f / camera.worldZoom;
	if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
		cameraWorldPos.x() += 20.0f / camera.worldZoom; 

	if (IsKeyDown(KEY_R)) {
		cameraWorldPos = Vec({ 0,0 });
		cameraWorldZoom = 1.0f;
	}

	cameraWorldZoom = expf(logf(cameraWorldZoom) + ((float)GetMouseWheelMove() * 0.1f));
	if (cameraWorldZoom > 500.0f) cameraWorldZoom = 500.0f;
	else if (cameraWorldZoom < 0.01f) cameraWorldZoom = 0.01f;

	camera.moveTo(cameraWorldPos);
	camera.zoomTo(cameraWorldZoom);
}

void worldInput(PhysicsCamera const& camera, PhysicsWorld& world) {
	Vec mouseWorldPos = camera.screenToWorld(GetMousePosition());

	static int markedParticleIndex = -1;

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && markedParticleIndex == -1) {
		for (int j = 0; j < world.particles.count; ++j) {
			if ((world.particles.positions[j] - mouseWorldPos).length2() < 10 / camera.worldZoom) {
				markedParticleIndex = j;
			}
		}
	}
	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && markedParticleIndex != -1) {
		/*constexpr float mouseStiffness = 100.0f;
		Vec displacement = world.particles.positions[markedParticleIndex] - mouseWorldPos;
		Vec force = -mouseStiffness * displacement;
		world.particles.accelerations[markedParticleIndex] += force/world.particles.masses[markedParticleIndex];*/
		world.particles.positions[markedParticleIndex] = mouseWorldPos;
	}
	if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)/* && markedParticleIndex != -1*/) {
		/*constexpr float mouseStiffness = 100.0f;
		Vec displacement = world.particles.positions[markedParticleIndex] - mouseWorldPos;
		Vec force = -mouseStiffness * displacement;
		world.particles.accelerations[markedParticleIndex] += force / world.particles.masses[markedParticleIndex];*/
		markedParticleIndex = -1;
	}

}

int main() {
	InitWindow(0, 0, "2D softbodies");
	ToggleFullscreen();
	WIDTH = GetScreenWidth(), HEIGHT = GetScreenHeight();

	PhysicsCamera camera(Vec({ 0,0 }), WIDTH, HEIGHT);
	PhysicsTextureRenderer renderer(camera);
	PhysicsWorld world;

	SoftBody body, body1, body2;
	initWheel(body, Vec({ 50, 30 }), 30, 1000, 10, 300);
	initWheel(body2, Vec({ 12.5f, 30 }), 100, 3000, 10, 20);
	initCrissCross(body1, Vec({ 22.5f, 250.0f }), 1, 1000, 10, 10);
	/*initCrissCross(body, Vec({ 25, 150.0f }), 2, 4000, 5, 10);
	initCrissCross(body2, Vec({ 0, 50.0f }), 20, 6000, 5, 15);*/


	//initRing(body, Vec({0, (float)HEIGHT / 2}), 50, 10, 500, 50);
	//initRing(body, Vec({ 0, 2*50+10 }), 5, 10, 50, 50);
	
	AABB floor;
	floor.min = Vec({ -1000,-100.0f });
	floor.max = Vec({ 1000, 0.0f });

	world.push_back(body);
	world.push_back(body1);
	world.push_back(body2);
	world.aabbs.push_back(floor);

	//SetTargetFPS(60);
	float accumulator = 0;
	int maxFPS = 0;
	float meanFPS = 60;
	int totalFrames = 0;

	while (WindowShouldClose() == false) {
		++totalFrames;
		maxFPS = std::max(GetFPS(), maxFPS);
		meanFPS = ((totalFrames * meanFPS) + GetFPS()) / (float)(totalFrames + 1);

		float frametime = GetFrameTime();
		accumulator += frametime;
		while (accumulator >= PHYSICS_DT) {
			updateWorld(world, PHYSICS_DT);
			accumulator -= PHYSICS_DT;
		}

		cameraInput(camera);
		worldInput(camera, world);

		BeginDrawing();
			ClearBackground(GRAY);
			drawWorld(camera, world);
			//renderer.flush();
			drawUI(camera);
			DrawText(TextFormat("Max FPS: %i", maxFPS), WIDTH - 550, 70, 50, WHITE);
			DrawText(TextFormat("Mean FPS: %f", meanFPS), WIDTH - 550, 120, 50, WHITE);
		EndDrawing();
	}
	CloseWindow();
}