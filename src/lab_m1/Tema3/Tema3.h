#pragma once

#include "components/simple_scene.h"
#include "components/transform.h"
#include "core/gpu/mesh.h"

#include <vector>
#include <string>
#include <unordered_map>

namespace m1
{
    class Tema3 : public gfxc::SimpleScene
    {
    public:
        Tema3();
        ~Tema3();

        void Init() override;

    private:
        // structura pt un licurici
        struct Firefly
        {
            glm::vec3 center;
            float radius;
            float omega;
            float phase;

            float baseHeight;
            float vertAmp;
            float vertOmega;
            float vertPhase;

            glm::vec3 color;

            float baseIntensity;
            float pulseOmega;
            float pulsePhase;

            float intensity;
            glm::vec3 position;
        };

        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void LoadTextures();
        void LoadMeshes();
        void LoadShaders();
        void CreateCylinderMesh();
        void CreateConeMesh();
        Mesh* CreateMesh(const char* name, const std::vector<VertexFormat>& vertices,
            const std::vector<unsigned int>& indices);

        void RenderSimpleMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix,
            Texture2D* texture1 = nullptr, int objectType = 0,
            const glm::vec3& emissiveColor = glm::vec3(0));
        void RenderGround();
        void RenderTrees();
        void RenderTree(glm::vec3 position);
        void RenderTower(glm::vec3 position);
        void RenderSpotlightLamps(glm::vec3 towerPos, float sweepOffset);

        void InitFireflies();
        void UpdateFireflies(float t);
        void RenderFireflies();
        void GenerateTreePositions();

        float ComputeSweepOffset();
        void SetupSpotlightUniforms(Shader* shader, float time, float sweepOffset);
        void SetupCookieTextures(Shader* shader);

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

        std::unordered_map<std::string, Texture2D*> mapTextures;
        std::vector<glm::vec3> treePositions;  // pozitiile copacilor

        // parametri copac
        float treeTrunkHeight = 4.26f;
        float treeTrunkThickness = 0.16f;
        float treeStartHeight = 1.5f;
        float treeLayerSpacing = 0.45f;
        float treeBaseWidth = 2.0f;
        float treeWidthDecay = 0.3f;
        float treeBoxHeight = 0.34f;
        float treeDepth = 0.4f;
        int treeNumLayers = 6;

        // licurici
        std::vector<Firefly> fireflies;
        glm::vec2 fireflyAreaMin = glm::vec2(-18.0f, -18.0f);
        glm::vec2 fireflyAreaMax = glm::vec2(18.0f, 18.0f);
        int maxLights = 32;

        // spotlights
        bool animatieSpotlights = false;  // P activeaza
        bool texturaActiva = false;       // O schimba textura

        // pozitii si rotatii spoturi

        glm::vec3 spotlightPos[2] = {
            glm::vec3(1.925f, 5.75f, 0.0f),
            glm::vec3(-1.925f, 5.75f, 0.0f)
        };

        glm::vec2 spotlightRot[2] = {
            glm::vec2(-45.0f, 90.0f),
            glm::vec2(-45.0f, -90.0f)
        };

        const float SWEEP_RANGE = 35.0f;
        const float SWEEP_SPEED = 0.5f;
    };
}
