#pragma once
#include "physics_fwd.hpp"
#include "math.hpp"
#include "raylib.h"
#include <vector>
#include <utility>

namespace physics {

	struct PhysicsCamera {
		struct ViewFrustrum {
			float left = 0, right = 0, bottom = 0, top = 0;
			bool contains(Vec const& worldPos) const;
			bool contains(AABB const& aabb) const;
			bool overlaps(AABB const& aabb) const;
		};
		//Camera2D screen = { 0 };
		ViewFrustrum frustrum;
		Vec worldCentre;
		int screenWidth = 0;
		int screenHeight = 0;
		float worldZoom = 1.0f;

		PhysicsCamera(Vec const& centre, int w, int h);

		Vector2 worldToScreen(Vec const& worldPos) const;
		Vec screenToWorld(Vector2 const& screenPos) const;
		void updateFrustrum();
		void moveTo(Vec const& newCentre);
		void zoomTo(float newZoom);
	};

	struct TensionVisualiser {
	private:
		static float smoothStep(float edge0, float edge1, float x);
	public:
		static Color getColor(float ratio, float maxRatio = 2.0f);
		static Color getColorLog(float ratio, float maxRatio = 2.0f);
	};

	struct PhysicsTextureRenderer {
		RenderTexture2D canvas;
		Image canvasImage;
		bool dirty = false;
		PhysicsTextureRenderer(PhysicsCamera const& camera);
		~PhysicsTextureRenderer();
		void drawPixel(PhysicsCamera const& camera, Vec const& worldPos, int radius, Color const& colour);
		void drawLine(PhysicsCamera const& camera, Vec const& from, Vec const&, int thick, Color const& colour);
		void flush();
	};

	void drawParticles(PhysicsCamera const& camera, Particles const& particles, Color const& colour);
	void drawSoftBody(PhysicsCamera const& camera, SoftBody const& sb, Color const& colour);
	void drawAABB(PhysicsCamera const& camera, AABB const& aabb, Color const& colour);

	struct PhysicsBatchRenderer {
		struct RectangleType {
			std::vector<Rectangle> rectangles;
			std::size_t count = 0;
		};
		struct pointType {
			std::vector<Vector2> centres;
			std::size_t count = 0;
		};
		struct circleType {
			std::vector<Vector2> centres;
			std::vector<int> radii;
			std::size_t count = 0;
		};
		struct ThinLineType {
			std::vector<Vector2> from, to;
			std::vector<Color> colours;
			std::size_t count = 0;
		};
		struct ThickLineType {
			std::vector<Vector2> from, to;
			std::vector<Color> colours;
			std::vector<float> thickness;
			std::size_t count = 0;
		};
		ThickLineType thick;
		ThinLineType thin;
		circleType circle;
		RectangleType rectangle;
		pointType point;
		/*std::size_t totalPointsCount = 0;
		std::size_t totalLinesCount = 0;*/
		PhysicsBatchRenderer(std::size_t i, std::size_t j);
		void resetCount();
		
	};

	void drawParticlesTexture(PhysicsCamera const& camera, PhysicsTextureRenderer& textureRenderer, Particles const& particles, Color const& colour);
	void drawSoftBodyTexture(PhysicsCamera const& camera, PhysicsTextureRenderer & textureRenderer, SoftBody const& sb, Color const& colour);
	void drawParticlesBatch(PhysicsCamera const& camera, Particles const& particles, Color const& colour);
	void drawSoftBodyBatch(PhysicsCamera const& camera, SoftBody const& sb, Color const& colour);
	void drawWorld(PhysicsCamera const& camera, PhysicsWorld const& world);
}