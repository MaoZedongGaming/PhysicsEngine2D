#include "rendering.hpp"
#include "physics_world.hpp"
#include "raylib.h"
#include "rlgl.h"
#include <algorithm>

namespace physics {

	PhysicsCamera::PhysicsCamera(Vec const& centre, int w, int h) : screenWidth(w), screenHeight(h) {
		worldCentre = centre;
		updateFrustrum();
	}

	bool PhysicsCamera::ViewFrustrum::contains(Vec const& worldPos) const {
		return (worldPos.x() >= left && worldPos.y() >= bottom
			&& worldPos.x() <= right && worldPos.y() <= top);
	}

	bool PhysicsCamera::ViewFrustrum::contains(AABB const& aabb) const {
		return (left <= aabb.min.x() && right >= aabb.max.x() && bottom <= aabb.min.y() && top >= aabb.max.y());
	}

	bool PhysicsCamera::ViewFrustrum::overlaps(AABB const& aabb) const {
		return (left <= aabb.max.x() && right >= aabb.min.x() && bottom <= aabb.max.y() && top >= aabb.min.y());
	}

	Vector2 PhysicsCamera::worldToScreen(Vec const& worldPos) const {
		Vec relative = worldPos - worldCentre;
		float screenX = relative.x() * worldZoom;
		float screenY = relative.y() * worldZoom;
		screenX += screenWidth / 2.0f;
		screenY = (screenHeight / 2.0f) - screenY;
		return Vector2{ screenX, screenY };
	}

	Vec PhysicsCamera::screenToWorld(Vector2 const& screenPos) const {
		Vec worldPos;
		worldPos.x() = (screenPos.x - screenWidth / 2.0f);
		worldPos.y() = (screenHeight / 2.0f - screenPos.y);
		worldPos /= worldZoom;
		return (worldPos + worldCentre);
	}

	void PhysicsCamera::updateFrustrum() {
		float worldWidth = screenWidth / worldZoom;
		float worldHeight = screenHeight / worldZoom;
		frustrum = ViewFrustrum{
			worldCentre.x() - worldWidth / 2,
			worldCentre.x() + worldWidth / 2,
			worldCentre.y() - worldHeight / 2,
			worldCentre.y() + worldHeight / 2
		};
	}

	void PhysicsCamera::moveTo(Vec const& newCentre) {
		if (worldCentre == newCentre)
			return;
		worldCentre = newCentre;
		updateFrustrum();
	}

	void PhysicsCamera::zoomTo(float newZoom) {
		if (worldZoom == newZoom)
			return;
		worldZoom = newZoom;
		updateFrustrum();
	}

	PhysicsTextureRenderer::PhysicsTextureRenderer(PhysicsCamera const& camera) {
		canvas = LoadRenderTexture(camera.screenWidth, camera.screenHeight);
		canvasImage = GenImageColor(camera.screenWidth, camera.screenHeight, BLANK);
	}

	PhysicsTextureRenderer::~PhysicsTextureRenderer() {
		UnloadRenderTexture(canvas);
		UnloadImage(canvasImage);
	}

	void PhysicsTextureRenderer::drawPixel(PhysicsCamera const& camera, Vec const& worldPos, int radius, Color const& color) {
		Vector2 screenPos = camera.worldToScreen(worldPos);
		if (radius > 1.0f)
			ImageDrawCircleV(&canvasImage, screenPos, radius, color);
		else
			ImageDrawPixelV(&canvasImage, screenPos, color);
		dirty = true;
	}

	void PhysicsTextureRenderer::drawLine(PhysicsCamera const& camera, Vec const& from, Vec const& to, int thick, Color const& color) {
		Vector2 screen0 = camera.worldToScreen(from), screen1 = camera.worldToScreen(to);
		if (thick > 1.0f)
			ImageDrawLineEx(&canvasImage, screen0, screen1, thick, color);
		else
			ImageDrawLineV(&canvasImage, screen0, screen1, color);
		dirty = true;
	}

	void PhysicsTextureRenderer::flush() {
		if (dirty) {
			UpdateTexture(canvas.texture, canvasImage.data);
			dirty = false;
		}
		DrawTexture(canvas.texture, 0, 0, WHITE);
		ImageClearBackground(&canvasImage, BLANK);
		dirty = true;
	}

	PhysicsBatchRenderer::PhysicsBatchRenderer(std::size_t i, std::size_t j) {
		thin.from.resize(j);
		thin.to.resize(j);
		thin.colours.resize(j);
		thick.from.resize(j);
		thick.to.resize(j);
		thick.colours.resize(j);
		thick.thickness.resize(j);
		point.centres.resize(i);
		circle.centres.resize(i);
		circle.radii.resize(i);
	}
	
	void PhysicsBatchRenderer::resetCount() {
		thin.count = 0;
		thick.count = 0;
		point.count = 0;
		circle.count = 0;
	}

	float TensionVisualiser::smoothStep(float edge0, float edge1, float x) {
		x = std::clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
		return x * x * (3 - 2 * x);
	}

	Color TensionVisualiser::getColor(float ratio, float maxRatio) {
		float t = (ratio - 1.0f) / (maxRatio - 1.0f);
		t = std::clamp(t, -1.0f, 1.0f);
		t = (t > 0) ? smoothStep(0, 1, t) : -smoothStep(0, 1, -t);
		if (t < 0) {
			//compressed spring
			float intensity = 1.0f + t;
			return Color{ 0,0, (unsigned char)(intensity * 255), 255 };
		}
		else {
			return Color{ (unsigned char)(255 * t), 0, 0, 255 };
		}
	}

	Color TensionVisualiser::getColorLog(float ratio, float maxRatio) {
		float logStrain = logf(ratio);
		float t = logStrain / logf(maxRatio);
		t = std::clamp(t, -1.0f, 1.0f);
		t = (t > 0) ? smoothStep(0, 1, t) : -smoothStep(0, 1, -t);
		if (t < 0) {
			//compressed spring
			float intensity = 1.0f + t;
			return Color{ 0,0, (unsigned char)(intensity * 255), 255 };
		}
		else {
			return Color{ (unsigned char)(255 * t), 0, 0, 255 };
		}
	}

	void drawParticles(PhysicsCamera const& camera, Particles const& particles, Color const& colour) {
		for (std::size_t i = 0; i < particles.count; ++i) {
			if (!camera.frustrum.contains(particles.positions[i]))
				continue;
			Vector2 screenPos = camera.worldToScreen(particles.positions[i]);
			DrawCircleV(screenPos, 1.0f*camera.worldZoom, colour);
		}
	}

	void drawParticlesTexture(PhysicsCamera const& camera, PhysicsTextureRenderer& textureRenderer, Particles const& particles, Color const& colour) {
		for (std::size_t i = 0; i < particles.count; ++i) {
			if (!camera.frustrum.contains(particles.positions[i]))
				continue;
			textureRenderer.drawPixel(camera, particles.positions[i], 0.01f * camera.worldZoom, colour);
		}
	}

	void drawParticlesBatch(PhysicsCamera const& camera, Particles const& particles, Color const& colour) {
		PhysicsBatchRenderer renderer(particles.count, 0);
		renderer.resetCount();
		for (std::size_t i = 0; i < particles.count; ++i) {
			if (!camera.frustrum.contains(particles.positions[i]))
				continue;
			if (0.01f * camera.worldZoom) {
				renderer.circle.centres[renderer.circle.count] = camera.worldToScreen(particles.positions[i]);
				renderer.circle.radii[renderer.circle.count] = 0.01f * camera.worldZoom;
				++renderer.circle.count;
			}
			else {
				renderer.point.centres[renderer.point.count] = camera.worldToScreen(particles.positions[i]);
				++renderer.point.count;
			}
		}
		for (std::size_t i = 0; i < renderer.circle.count; ++i)
			DrawCircleV(renderer.circle.centres[i], renderer.circle.radii[i], colour);
		for (std::size_t i = 0; i < renderer.point.count; ++i)
			DrawPixelV(renderer.point.centres[i],  colour);
	}

	void drawSoftBody(PhysicsCamera const& camera, SoftBody const& sb, Color const& colour) {
		if (!camera.frustrum.overlaps(sb.bounds))
			return;

		drawParticles(camera, sb.particles, colour);

		for (std::size_t i = 0; i < sb.springs.count; ++i) {
			std::size_t from = sb.springs.from[i], to = sb.springs.to[i];
			if (!(camera.frustrum.contains(sb.particles.positions[from]) || camera.frustrum.contains(sb.particles.positions[to])))
				continue;
			Vector2 fromScreenPos = camera.worldToScreen(sb.particles.positions[from]), toScreenPos = camera.worldToScreen(sb.particles.positions[to]);
			float currentLength = (sb.particles.positions[from] - sb.particles.positions[to]).lengthf();
			float ratio = currentLength / sb.springs.lengths[i];

			Color springColour = TensionVisualiser::getColor(ratio);
			float thickness = powf(sb.springs.stiffnesses[i]/100.0f, 0.25f);
			DrawLineEx(fromScreenPos, toScreenPos, thickness, springColour);
		}
	}

	void drawSoftBodyTexture(PhysicsCamera const& camera, PhysicsTextureRenderer& textureRenderer, SoftBody const& sb, Color const& colour) {
		if (!camera.frustrum.overlaps(sb.bounds))
			return;

		drawParticlesTexture(camera, textureRenderer, sb.particles, colour);

		for (std::size_t i = 0; i < sb.springs.count; ++i) {
			std::size_t from = sb.springs.from[i], to = sb.springs.to[i];
			if (!(camera.frustrum.contains(sb.particles.positions[from]) || camera.frustrum.contains(sb.particles.positions[to])))
				continue;

			float currentLength = (sb.particles.positions[from] - sb.particles.positions[to]).lengthf();
			float ratio = currentLength / sb.springs.lengths[i];

			Color springColour = TensionVisualiser::getColor(ratio);
			float thickness = powf(sb.springs.stiffnesses[i]/100.0f, 0.25f);

			textureRenderer.drawLine(camera, sb.particles.positions[from], sb.particles.positions[to], thickness, springColour);
		}

	}

	void drawSoftBodyBatch(PhysicsCamera const& camera, SoftBody const& sb, Color const& colour) {
		if (!camera.frustrum.overlaps(sb.bounds))
			return;

		drawParticles(camera, sb.particles, colour);
		PhysicsBatchRenderer renderer(0, sb.springs.count);
		renderer.resetCount();
		for (std::size_t i = 0; i < sb.springs.count; ++i) {
			std::size_t from = sb.springs.from[i], to = sb.springs.to[i];
			if (!(camera.frustrum.contains(sb.particles.positions[from]) || camera.frustrum.contains(sb.particles.positions[to])))
				continue;
			Vector2 fromScreenPos = camera.worldToScreen(sb.particles.positions[from]), toScreenPos = camera.worldToScreen(sb.particles.positions[to]);
			float currentLength = (sb.particles.positions[from] - sb.particles.positions[to]).lengthf();
			float ratio = currentLength / sb.springs.lengths[i];
			Color springColour = TensionVisualiser::getColor(ratio);
			float thickness = powf(sb.springs.stiffnesses[i]/100.0f, 0.25f);
			if (thickness * camera.worldZoom <= 1.0f) {
				renderer.thin.from[renderer.thin.count] = fromScreenPos;
				renderer.thin.to[renderer.thin.count] = toScreenPos;
				renderer.thin.colours[renderer.thin.count] = springColour;
				++renderer.thin.count;
			}
			else {
				renderer.thick.from[renderer.thick.count] = fromScreenPos;
				renderer.thick.to[renderer.thick.count] = toScreenPos;
				renderer.thick.colours[renderer.thick.count] = springColour;
				renderer.thick.thickness[renderer.thick.count] = thickness * camera.worldZoom;
				++renderer.thick.count;
			}
		}
		rlBegin(RL_LINES);
		for (std::size_t i = 0; i < renderer.thin.count; ++i) {
			rlColor4ub(renderer.thin.colours[i].r, renderer.thin.colours[i].g, renderer.thin.colours[i].b, 255); // Red
			rlVertex2f(renderer.thin.from[i].x, renderer.thin.from[i].y);
			rlVertex2f(renderer.thin.to[i].x, renderer.thin.to[i].y);
		}
		rlEnd();
		for (std::size_t i = 0; i < renderer.thick.count; ++i)
			DrawLineEx(renderer.thick.from[i], renderer.thick.to[i], renderer.thick.thickness[i], renderer.thick.colours[i]);
	}

	void drawAABB(PhysicsCamera const& camera, AABB const& aabb, Color const& colour) {
		Vector2 min = camera.worldToScreen(aabb.min), max = camera.worldToScreen(aabb.max);
		Vector2 size;
		size.x = max.x - min.x;
		size.y = max.y - min.y;
		if (size.y < 0) {
			min.y = max.y;
			size.y *= -1;
		}
		DrawRectangleV(min, size, colour);
	}

	void drawWorldSoftBodies(PhysicsCamera const& camera, PhysicsWorld const& world) {
		for (std::size_t i = 0; i < world.softbodyIndexBounds.count; ++i) {
			if (!camera.frustrum.overlaps(world.softbodyIndexBounds.bounds[i]))
				continue;

			for (std::size_t j = world.softbodyIndexBounds.springsStartIndices[i]; j < world.softbodyIndexBounds.springsEndIndices[i]; ++j) {
				std::size_t from = world.springs.from[j], to = world.springs.to[j];
				if (!(camera.frustrum.contains(world.particles.positions[from]) || camera.frustrum.contains(world.particles.positions[to])))
					continue;
				Vector2 fromScreenPos = camera.worldToScreen(world.particles.positions[from]), toScreenPos = camera.worldToScreen(world.particles.positions[to]);
				float currentLength = (world.particles.positions[from] - world.particles.positions[to]).lengthf();
				float ratio = currentLength / world.springs.lengths[j];

				Color springColour = TensionVisualiser::getColor(ratio);
				float thickness = powf(world.springs.stiffnesses[j] / 100.0f, 0.25f);
				DrawLineEx(fromScreenPos, toScreenPos, thickness, springColour);
			}

			for (std::size_t k = world.softbodyIndexBounds.particlesStartIndices[i]; k < world.softbodyIndexBounds.particlesEndIndices[i]; ++k) {
				if (!camera.frustrum.contains(world.particles.positions[k]))
					continue;
				Vector2 screenPos = camera.worldToScreen(world.particles.positions[k]);
				DrawCircleV(screenPos, 1.0f * camera.worldZoom, BLACK);
			}
		}
	}

	void drawWorld(PhysicsCamera const& camera, PhysicsWorld const& world) {

		//drawWorldSoftBodies(camera, world);

		for (std::size_t i = 0; i < world.springs.count; ++i) {
			std::size_t from = world.springs.from[i], to = world.springs.to[i];
			if (!(camera.frustrum.contains(world.particles.positions[from]) || camera.frustrum.contains(world.particles.positions[to])))
				continue;
			Vector2 fromScreenPos = camera.worldToScreen(world.particles.positions[from]), toScreenPos = camera.worldToScreen(world.particles.positions[to]);
			float currentLength = (world.particles.positions[from] - world.particles.positions[to]).lengthf();
			float ratio = currentLength / world.springs.lengths[i];

			Color springColour = TensionVisualiser::getColor(ratio);
			float thickness = powf(world.springs.stiffnesses[i] / 100.0f, 0.25f);
			DrawLineEx(fromScreenPos, toScreenPos, thickness, springColour);
		}

		drawParticles(camera, world.particles, BLACK);

		for (std::size_t i = 0; i < world.aabbs.size(); ++i)
			drawAABB(camera, world.aabbs[i], DARKGRAY);
	}
}