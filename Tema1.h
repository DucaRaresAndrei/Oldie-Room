#pragma once

#include "components/simple_scene.h"
#include "core/gpu/texture2D.h"

namespace m2
{
    // structura particula in SSBO
    struct Particle {
        glm::vec4 position;
        glm::vec4 velocity;
        glm::vec4 color;
        float lifetime;
        float type; // 0 = lansare, 1 = explozie
        float padding[2];
    };

    class Tema1 : public gfxc::SimpleScene
    {
    public:
        Tema1();
        ~Tema1();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

        // camera
        Mesh* CreateRoom();
        void RenderRoomPanel(unsigned int textureID, const glm::mat4& modelMatrix, float width, float height, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix);

        // masa
        Mesh* CreateTableSide(); // blat 
        Mesh* CreateTableLeg(); // picior
        Mesh* CreateTableCap();
        void RenderTableLegInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix);
        void RenderTableSideInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, float length, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix);
        void RenderTableCornerInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix);
        void RenderTableCap(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix);

        // TV
        Mesh* CreateTvCase(); // carcasa
        Mesh* CreateTvScreen(); // ecranul
        void RenderTvCaseFaces(const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix);
        void RenderTvScreenInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix);

        // lampa
        Mesh* CreateLampBase(); // baza
        Mesh* CreateLampShade(); // abajurul
        void RenderLampBaseInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix);
        void RenderLampShadeInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix);

        // vaza
        Mesh* CreateVase();
        void RenderVaseInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix);

        // artificii
        void InitParticles();
        void InitFramebuffer();
        void DrawParticlesToFramebuffer();

        // desenarea scenei
        void InitShadowMap();
        void RenderFullScene(bool isShadowPass, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, const glm::mat4& lightSpaceMatrix); // Functie helper pentru a desena toata scena cu un shader dat

    private:
        glm::vec3 lightDir;
        glm::vec3 lightColor;
        glm::vec3 ambientColor;

        // dimensiuni masa
        float tableWidth;
        float tableDepth;
        float tableThickness; // grosimea blaturilor
        float legHeight;
        float legRadiusBottom;
        float legRadiusTop;

        // dimensiuni TV
        float tvWidth;
        float tvHeight;
        float tvDepth;
        float screenWidth;
        float screenHeight;

        // dimensiuni lampa
        // dimensiuni baza lampa
        float lampBaseHeight;
        float lampBaseRadiusBottom;
        float lampBaseRadiusTop;

        // dimensiuni abajur
        float lampShadeHeight;
        float lampShadeRadius;

        // dimensiuni vaza
        float vaseHeight;
        float vaseBaseRadius;
        float vaseBulgeRadius;
        float vaseMouthRadius;

        // artificii
        unsigned int particleSSBO;
        unsigned int particleVAO;
        int numParticles = 1000;

        // framebuffer pentru ecranul televizorului
        unsigned int tvFramebuffer;

        // texturi
        unsigned int tvTexture;
        unsigned int tvDepthTexture;
        unsigned int textureWoodID;
        unsigned int textureVaseID;
        unsigned int textureBaseLampID;
        unsigned int textureShadeLampID;
        unsigned int textureFloorID;
        unsigned int textureWallID;
        unsigned int textureCeilingID;
        unsigned int textureTvCaseID;

        // umbre
        unsigned int shadowMapFBO;
        unsigned int depthMapTexture;
        unsigned int shadowMapResolution = 2048;

        // iluminare
        glm::vec3 lightPosition;
        glm::vec3 lightDirection;
        float lightCutoffAngle = 30.0f;

        glm::mat4 globalLightSpaceMatrix;
        bool renderShadowPass;
    };
}
