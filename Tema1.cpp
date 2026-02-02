#include "lab_m2/Tema1/Tema1.h"

#include <vector>
#include <cmath>
#include <iostream>

using namespace std;
using namespace m2;

Tema1::Tema1()
{
}

Tema1::~Tema1()
{
}

void Tema1::Init()
{
    // initializare camera
    {
        auto camera = GetSceneCamera();
        // pozitionare in coltul stanga, sus
        glm::vec3 startPos = glm::vec3(-1.5f, 1.8f, 1.8f);

        camera->SetPositionAndRotation(startPos,
            glm::quat(glm::vec3(-20.0f * TO_RADIANS, -35.0f * TO_RADIANS, 0)));

        camera->Update();
    }

    // dimensiuni masa
    {
        tableWidth = 2.2f;
        tableDepth = 1.0f;
        tableThickness = 0.22f;
        legHeight = 0.7f;
        legRadiusTop = 0.105f;
        legRadiusBottom = 0.045f;
    }

    // dimensiuni TV (carcasa + ecran)
    {
        tvWidth = 0.5f;
        tvHeight = 0.5f;
        tvDepth = 0.5f;

        screenWidth = 0.80f * tvWidth;
        screenHeight = 0.65f * tvHeight;
    }

    // dimensiuni lampa
    {
        lampBaseHeight = 0.55f;
        lampBaseRadiusBottom = 0.14f;
        lampBaseRadiusTop = 0.022f;

        lampShadeHeight = 0.28f;
        lampShadeRadius = 0.15f;
    }

    // dimensiuni vaza
    {
        vaseHeight = 0.38f;
        vaseBaseRadius = 0.08f;
        vaseBulgeRadius = 0.145f;
        vaseMouthRadius = 0.06f;

        lightDir = glm::normalize(glm::vec3(-0.5f, -1.0f, -0.3f));
        lightColor = glm::vec3(1.0f);
        ambientColor = glm::vec3(0.25f);
    }

    
    // textura lemn
    {
        Texture2D* texture = new Texture2D();
        texture->Load2D(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::TEXTURES, "wood_Table.png").c_str(), GL_REPEAT);
        textureWoodID = texture->GetTextureID();
    }

    // textura vaza
    {
        Texture2D* texture = new Texture2D();
        texture->Load2D(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::TEXTURES, "vase.png").c_str(), GL_REPEAT);
        textureVaseID = texture->GetTextureID();
    }

    // textura pentru baza lampii
    {
        Texture2D* texture = new Texture2D();
        texture->Load2D(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::TEXTURES, "base_Lamp.jpg").c_str(), GL_REPEAT);
        textureBaseLampID = texture->GetTextureID();
    }

    // textura pentru abajurul lampii
    {
        Texture2D* texture = new Texture2D();
        texture->Load2D(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::TEXTURES, "shadeLamp.jpg").c_str(), GL_REPEAT);
        textureShadeLampID = texture->GetTextureID();
    }

    // texturi camera
    {
        Texture2D* texture = new Texture2D();
        texture->Load2D(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::TEXTURES, "floor.png").c_str(), GL_REPEAT);
        textureFloorID = texture->GetTextureID();
    }
    {
        Texture2D* texture = new Texture2D();
        texture->Load2D(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::TEXTURES, "wall.png").c_str(), GL_REPEAT);
        textureWallID = texture->GetTextureID();
    }
    {
        Texture2D* texture = new Texture2D();
        texture->Load2D(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::TEXTURES, "ceiling.png").c_str(), GL_REPEAT);
        textureCeilingID = texture->GetTextureID();
    }

    // textura carcasa TV
    {
        Texture2D* texture = new Texture2D();
        texture->Load2D(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::TEXTURES, "TV_case.png").c_str(), GL_REPEAT);
        textureTvCaseID = texture->GetTextureID();
    }
    
    // shaderul de generare
    {
        Shader* shader = new Shader("GenerateShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Generate_VS.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Generate_GS.glsl"), GL_GEOMETRY_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Generate_FS.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    // shader lampa
    {
        Shader* shader = new Shader("LampShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Generate_VS.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Generate_FS.glsl"), GL_FRAGMENT_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Lamp_GS.glsl"), GL_GEOMETRY_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    // shader ecran TV
    {
        Shader* shader = new Shader("ScreenShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Generate_VS.glsl"), GL_VERTEX_SHADER); // VS Generic
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Generate_FS.glsl"), GL_FRAGMENT_SHADER); // FS Generic (suporta texturi)
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Screen_GS.glsl"), GL_GEOMETRY_SHADER); // GS Custom
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    {
        Shader* shader = new Shader("TranslateShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Generate_VS.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Generate_FS.glsl"), GL_FRAGMENT_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Translate_GS.glsl"), GL_GEOMETRY_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    {
        Shader* shader = new Shader("CapShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Cap_VS.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Cap_GS.glsl"), GL_GEOMETRY_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Generate_FS.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    // mesh bec
    {
        Mesh* mesh = new Mesh("sphere");
        mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "sphere.obj");
        meshes[mesh->GetMeshID()] = mesh;
    }

    // shader bec
    {
        Shader* shader = new Shader("BulbShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Table_VS.glsl"), GL_VERTEX_SHADER); // Putem refolosi Table_VS (simplu)
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Bulb_FS.glsl"), GL_FRAGMENT_SHADER); // FS Nou
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    // shader masa
    {
        Shader* shader = new Shader("TableShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Table_VS.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Generate_FS.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    // generam mesh-urile scenei
    {
        // masa
        meshes[CreateTableLeg()->GetMeshID()] = CreateTableLeg();
        meshes[CreateTableSide()->GetMeshID()] = CreateTableSide();
        meshes[CreateTableCap()->GetMeshID()] = CreateTableCap();

        // TV
        Mesh* tvCase = CreateTvCase();
        meshes[tvCase->GetMeshID()] = tvCase;

        Mesh* tvScreen = CreateTvScreen();
        meshes[tvScreen->GetMeshID()] = tvScreen;

        // lampa
        Mesh* lampBase = CreateLampBase();
        meshes[lampBase->GetMeshID()] = lampBase;

        Mesh* lampShade = CreateLampShade();
        meshes[lampShade->GetMeshID()] = lampShade;

        // vaza
        Mesh* vase = CreateVase();
        meshes[vase->GetMeshID()] = vase;

        // camera
        Mesh* room = CreateRoom();
        meshes[room->GetMeshID()] = room;
    }

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE); // pentru interiorul obiectelor

    // shaderele artificiilor
    {
        Shader* shader = new Shader("ParticleShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Particle_VS.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Particle_GS.glsl"), GL_GEOMETRY_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "Tema1", "shaders", "Particle_FS.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    // particule si FBO
    InitParticles();
    InitFramebuffer();

    InitShadowMap();
}

void Tema1::FrameStart()
{
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Tema1::Update(float deltaTimeSeconds)
{
    DrawParticlesToFramebuffer();

    // configuram lumina
    float centerOffsetZ = 1.0f;
    float zMasa1 = 0.0f + centerOffsetZ;
    float zMasa2 = -2.0f + centerOffsetZ;
    float tableSurfaceY = 0.92f;
    float halfW = 1.1f; float halfD = 0.5f;

    // sursa
    lightPosition = glm::vec3(halfW - 0.4f, tableSurfaceY + lampBaseHeight - 0.075f, zMasa1 + halfD - 0.35f);
    // tinta
    glm::vec3 lampTarget = glm::vec3(0.0f, tableSurfaceY - 0.3f, zMasa2);
    lightDirection = glm::normalize(lampTarget - lightPosition);

    glm::mat4 lightProjection = glm::perspective(glm::radians(90.0f), 1.0f, 0.1f, 20.0f);
    glm::mat4 lightView = glm::lookAt(lightPosition, lightPosition + lightDirection, glm::vec3(0, 1, 0));

    // matricea globala
    globalLightSpaceMatrix = lightProjection * lightView;

    // shadow pass
    renderShadowPass = true;
    glBindFramebuffer(GL_FRAMEBUFFER, shadowMapFBO);
    glViewport(0, 0, shadowMapResolution, shadowMapResolution);
    glClear(GL_DEPTH_BUFFER_BIT);

    // generarea scenei
    RenderFullScene(true, lightView, lightProjection, globalLightSpaceMatrix);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // lightning pass
    renderShadowPass = false;
    glm::ivec2 resolution = window->GetResolution();
    glViewport(0, 0, resolution.x, resolution.y);
    glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    RenderFullScene(false, GetSceneCamera()->GetViewMatrix(), GetSceneCamera()->GetProjectionMatrix(), globalLightSpaceMatrix);
}

void Tema1::FrameEnd()
{
    //DrawCoordinateSystem();
}

void Tema1::InitParticles()
{
    // generam date initiale
    vector<Particle> data(numParticles);
    for (int i = 0; i < numParticles; i++) {
        data[i].position = glm::vec4(0, -0.8, 0, 1);
        data[i].velocity = glm::vec4(0);
        data[i].color = glm::vec4(1);
        data[i].lifetime = -1.0f;
        data[i].type = 0;
    }

    glGenBuffers(1, &particleSSBO);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, particleSSBO);
    glBufferData(GL_SHADER_STORAGE_BUFFER, numParticles * sizeof(Particle), data.data(), GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, particleSSBO);

    glGenVertexArrays(1, &particleVAO);
}

void Tema1::InitFramebuffer()
{
    // rezolutie textura TV
    int texW = 512, texH = 512;

    glGenFramebuffers(1, &tvFramebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, tvFramebuffer);

    // textura
    glGenTextures(1, &tvTexture);
    glBindTexture(GL_TEXTURE_2D, tvTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, texW, texH, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tvTexture, 0);

    // verificare
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        cout << "Error: TV Framebuffer not complete!" << endl;

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Tema1::DrawParticlesToFramebuffer()
{
    glBindFramebuffer(GL_FRAMEBUFFER, tvFramebuffer);
    glViewport(0, 0, 512, 512);

    // fundal negru
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    Shader* shader = shaders["ParticleShader"];
    shader->Use();

    float time = (float)Engine::GetElapsedTime();
    glUniform1f(glGetUniformLocation(shader->program, "time"), time);

    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, particleSSBO);
    glBindVertexArray(particleVAO);

    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);

    glDrawArrays(GL_POINTS, 0, numParticles);

    glDisable(GL_BLEND);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Tema1::RenderRoomPanel(unsigned int textureID, const glm::mat4& modelMatrix, float width, float length, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
    Shader* shader = shaders["CapShader"];
    if (!shader || !shader->program) return;

    shader->Use();

    // matrici standard
    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    // iluminare
    glUniform3fv(glGetUniformLocation(shader->program, "lightDir"), 1, glm::value_ptr(lightDirection));
    glUniform3fv(glGetUniformLocation(shader->program, "lightColor"), 1, glm::value_ptr(lightColor));
    glUniform3fv(glGetUniformLocation(shader->program, "ambientColor"), 1, glm::value_ptr(ambientColor));
    glUniform3fv(glGetUniformLocation(shader->program, "lightPos"), 1, glm::value_ptr(lightPosition));

    glUniform1f(glGetUniformLocation(shader->program, "time"), (float)Engine::GetElapsedTime());

    glUniform1i(glGetUniformLocation(shader->program, "isShadowPass"), renderShadowPass ? 1 : 0);
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(globalLightSpaceMatrix));

    // textura de umbre
    if (!renderShadowPass) {
        glActiveTexture(GL_TEXTURE5);
        glBindTexture(GL_TEXTURE_2D, depthMapTexture);
        glUniform1i(glGetUniformLocation(shader->program, "shadowMap"), 5);
    }

    // dimensiuni
    glUniform1f(glGetUniformLocation(shader->program, "capWidth"), width);
    glUniform1f(glGetUniformLocation(shader->program, "capDepth"), length);

    // textura
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glUniform1i(glGetUniformLocation(shader->program, "uTexture"), 0);
    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 1);

    // desenare
    glBindVertexArray(meshes["table_cap"]->GetBuffers()->m_VAO);
    glDrawArrays(GL_POINTS, 0, 1);

    // reset
    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 0);
}

void Tema1::RenderTableLegInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
    if (!mesh || !shader || !shader->program) return;
    shader->Use();

    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    glUniform3fv(glGetUniformLocation(shader->program, "lightDir"), 1, glm::value_ptr(lightDirection));
    glUniform3fv(glGetUniformLocation(shader->program, "lightColor"), 1, glm::value_ptr(lightColor));
    glUniform3fv(glGetUniformLocation(shader->program, "ambientColor"), 1, glm::value_ptr(ambientColor));
    glUniform3fv(glGetUniformLocation(shader->program, "lightPos"), 1, glm::value_ptr(lightPosition));

    glUniform1f(glGetUniformLocation(shader->program, "time"), (float)Engine::GetElapsedTime());

    glUniform1i(glGetUniformLocation(shader->program, "isShadowPass"), renderShadowPass ? 1 : 0);
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(globalLightSpaceMatrix));

    if (!renderShadowPass) {
        glActiveTexture(GL_TEXTURE5);
        glBindTexture(GL_TEXTURE_2D, depthMapTexture);
        glUniform1i(glGetUniformLocation(shader->program, "shadowMap"), 5);
    }

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureWoodID);
    glUniform1i(glGetUniformLocation(shader->program, "uTexture"), 0);
    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 1);

    // parametri generare
    int instances = 40;
    int stacks = 30;
    glUniform1i(glGetUniformLocation(shader->program, "num_instances"), instances);
    glUniform1i(glGetUniformLocation(shader->program, "num_vertical"), stacks);
    glUniform1i(glGetUniformLocation(shader->program, "surfaceType"), 0);

    // puncte Bezier
    float h = legHeight; float rTop = legRadiusTop; float rBot = legRadiusBottom;
    glm::vec3 p0(rBot, -h, 0); glm::vec3 p1(rBot * 1.1f, -h * 0.5f, 0);
    glm::vec3 p2(rTop * 0.9f, -h * 0.2f, 0); glm::vec3 p3(rTop, 0, 0);
    glUniform3fv(glGetUniformLocation(shader->program, "P0"), 1, glm::value_ptr(p0));
    glUniform3fv(glGetUniformLocation(shader->program, "P1"), 1, glm::value_ptr(p1));
    glUniform3fv(glGetUniformLocation(shader->program, "P2"), 1, glm::value_ptr(p2));
    glUniform3fv(glGetUniformLocation(shader->program, "P3"), 1, glm::value_ptr(p3));

    glBindVertexArray(mesh->GetBuffers()->m_VAO);
    glDrawElementsInstanced(mesh->GetDrawMode(), static_cast<int>(mesh->indices.size()), GL_UNSIGNED_INT, 0, instances);

    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 0);
}

void Tema1::RenderTableSideInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, float length, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
    if (!mesh || !shader || !shader->program) return;
    shader->Use();

    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    glUniform3fv(glGetUniformLocation(shader->program, "lightDir"), 1, glm::value_ptr(lightDirection));
    glUniform3fv(glGetUniformLocation(shader->program, "lightColor"), 1, glm::value_ptr(lightColor));
    glUniform3fv(glGetUniformLocation(shader->program, "ambientColor"), 1, glm::value_ptr(ambientColor));
    glUniform3fv(glGetUniformLocation(shader->program, "lightPos"), 1, glm::value_ptr(lightPosition)); 

    glUniform1f(glGetUniformLocation(shader->program, "time"), (float)Engine::GetElapsedTime());

    glUniform1i(glGetUniformLocation(shader->program, "isShadowPass"), renderShadowPass ? 1 : 0);
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(globalLightSpaceMatrix));

    if (!renderShadowPass) {
        glActiveTexture(GL_TEXTURE5);
        glBindTexture(GL_TEXTURE_2D, depthMapTexture);
        glUniform1i(glGetUniformLocation(shader->program, "shadowMap"), 5);
    }

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureWoodID);
    glUniform1i(glGetUniformLocation(shader->program, "uTexture"), 0);
    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 1);


    int instances = 40;
    int stacks = 20;
    glUniform1i(glGetUniformLocation(shader->program, "num_instances"), instances);
    glUniform1i(glGetUniformLocation(shader->program, "num_vertical"), stacks);

    glUniform1f(glGetUniformLocation(shader->program, "length"), length);

    // profil latura
    float thick = tableThickness;
    float bulge = 0.05f;

    glm::vec3 p0(0.0f, -thick, 0.0f);
    glm::vec3 p1(bulge, -thick * 0.8f, 0.0f);
    glm::vec3 p2(bulge, -thick * 0.2f, 0.0f);
    glm::vec3 p3(0.0f, 0.0f, 0.0f);

    glUniform3fv(glGetUniformLocation(shader->program, "P0"), 1, glm::value_ptr(p0));
    glUniform3fv(glGetUniformLocation(shader->program, "P1"), 1, glm::value_ptr(p1));
    glUniform3fv(glGetUniformLocation(shader->program, "P2"), 1, glm::value_ptr(p2));
    glUniform3fv(glGetUniformLocation(shader->program, "P3"), 1, glm::value_ptr(p3));

    glBindVertexArray(mesh->GetBuffers()->m_VAO);
    glDrawElementsInstanced(mesh->GetDrawMode(), static_cast<int>(mesh->indices.size()), GL_UNSIGNED_INT, 0, instances);

    // reset
    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 0);
}

void Tema1::RenderTableCornerInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
    if (!mesh || !shader || !shader->program) return;
    shader->Use();

    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    glUniform3fv(glGetUniformLocation(shader->program, "lightDir"), 1, glm::value_ptr(lightDirection));
    glUniform3fv(glGetUniformLocation(shader->program, "lightColor"), 1, glm::value_ptr(lightColor));
    glUniform3fv(glGetUniformLocation(shader->program, "ambientColor"), 1, glm::value_ptr(ambientColor));
    glUniform3fv(glGetUniformLocation(shader->program, "lightPos"), 1, glm::value_ptr(lightPosition)); 

    glUniform1f(glGetUniformLocation(shader->program, "time"), (float)Engine::GetElapsedTime());

    glUniform1i(glGetUniformLocation(shader->program, "isShadowPass"), renderShadowPass ? 1 : 0);
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(globalLightSpaceMatrix));

    if (!renderShadowPass) {
        glActiveTexture(GL_TEXTURE5);
        glBindTexture(GL_TEXTURE_2D, depthMapTexture);
        glUniform1i(glGetUniformLocation(shader->program, "shadowMap"), 5);
    }

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureWoodID);
    glUniform1i(glGetUniformLocation(shader->program, "uTexture"), 0);
    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 1);

    int instances = 10;
    int stacks = 20;

    glUniform1i(glGetUniformLocation(shader->program, "num_instances"), instances);
    glUniform1i(glGetUniformLocation(shader->program, "num_vertical"), stacks);

    glUniform1f(glGetUniformLocation(shader->program, "max_angle"), glm::half_pi<float>());

    float thick = tableThickness;
    float bulge = 0.05f;

    glm::vec3 p0(0.0f, -thick, 0.0f);
    glm::vec3 p1(bulge, -thick * 0.8f, 0.0f);
    glm::vec3 p2(bulge, -thick * 0.2f, 0.0f);
    glm::vec3 p3(0.0f, 0.0f, 0.0f);

    glUniform3fv(glGetUniformLocation(shader->program, "P0"), 1, glm::value_ptr(p0));
    glUniform3fv(glGetUniformLocation(shader->program, "P1"), 1, glm::value_ptr(p1));
    glUniform3fv(glGetUniformLocation(shader->program, "P2"), 1, glm::value_ptr(p2));
    glUniform3fv(glGetUniformLocation(shader->program, "P3"), 1, glm::value_ptr(p3));

    glBindVertexArray(mesh->GetBuffers()->m_VAO);
    glDrawElementsInstanced(mesh->GetDrawMode(), static_cast<int>(mesh->indices.size()), GL_UNSIGNED_INT, 0, instances);

    // reset
    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 0);
    glUniform1f(glGetUniformLocation(shader->program, "max_angle"), 0.0f);
}

void Tema1::RenderTableCap(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
    if (!mesh || !shader || !shader->program) return;

    shader->Use();

    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    glUniform3fv(glGetUniformLocation(shader->program, "lightDir"), 1, glm::value_ptr(lightDirection));
    glUniform3fv(glGetUniformLocation(shader->program, "lightColor"), 1, glm::value_ptr(lightColor));
    glUniform3fv(glGetUniformLocation(shader->program, "ambientColor"), 1, glm::value_ptr(ambientColor));
    glUniform3fv(glGetUniformLocation(shader->program, "lightPos"), 1, glm::value_ptr(lightPosition)); 

    glUniform1f(glGetUniformLocation(shader->program, "time"), (float)Engine::GetElapsedTime());

    glUniform1i(glGetUniformLocation(shader->program, "isShadowPass"), renderShadowPass ? 1 : 0);
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(globalLightSpaceMatrix));

    if (!renderShadowPass) {
        glActiveTexture(GL_TEXTURE5);
        glBindTexture(GL_TEXTURE_2D, depthMapTexture);
        glUniform1i(glGetUniformLocation(shader->program, "shadowMap"), 5);
    }

    glUniform1f(glGetUniformLocation(shader->program, "capWidth"), tableWidth);
    glUniform1f(glGetUniformLocation(shader->program, "capDepth"), tableDepth);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureWoodID);
    glUniform1i(glGetUniformLocation(shader->program, "uTexture"), 0);
    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 1);

    glBindVertexArray(mesh->GetBuffers()->m_VAO);
    glDrawArrays(GL_POINTS, 0, 1);

    // reset
    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 0);
}

void Tema1::RenderVaseInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
    if (!mesh || !shader || !shader->program) return;

    shader->Use();

    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    glUniform3fv(glGetUniformLocation(shader->program, "lightDir"), 1, glm::value_ptr(lightDirection));
    glUniform3fv(glGetUniformLocation(shader->program, "lightColor"), 1, glm::value_ptr(lightColor));
    glUniform3fv(glGetUniformLocation(shader->program, "ambientColor"), 1, glm::value_ptr(ambientColor));
    glUniform3fv(glGetUniformLocation(shader->program, "lightPos"), 1, glm::value_ptr(lightPosition)); 

    glUniform1f(glGetUniformLocation(shader->program, "time"), (float)Engine::GetElapsedTime());

    glUniform1i(glGetUniformLocation(shader->program, "isShadowPass"), renderShadowPass ? 1 : 0);
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(globalLightSpaceMatrix));

    if (!renderShadowPass) {
        glActiveTexture(GL_TEXTURE5);
        glBindTexture(GL_TEXTURE_2D, depthMapTexture);
        glUniform1i(glGetUniformLocation(shader->program, "shadowMap"), 5);
    }

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureVaseID);
    glUniform1i(glGetUniformLocation(shader->program, "uTexture"), 0);
    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 1);

    int instances = 60;
    int stacks = 35;

    glUniform1i(glGetUniformLocation(shader->program, "num_instances"), instances);
    glUniform1i(glGetUniformLocation(shader->program, "num_vertical"), stacks);

    float h = vaseHeight;
    float r0 = vaseBaseRadius;
    float r1 = vaseBaseRadius * 0.55f;
    float r2 = vaseBulgeRadius * 1.5f;
    float r3 = vaseMouthRadius;

    glm::vec3 p0(r0, 0, 0);
    glm::vec3 p1(r1, h * 0.2f, 0);
    glm::vec3 p2(r2, h * 0.7f, 0);
    glm::vec3 p3(r3, h, 0);

    glUniform3fv(glGetUniformLocation(shader->program, "P0"), 1, glm::value_ptr(p0));
    glUniform3fv(glGetUniformLocation(shader->program, "P1"), 1, glm::value_ptr(p1));
    glUniform3fv(glGetUniformLocation(shader->program, "P2"), 1, glm::value_ptr(p2));
    glUniform3fv(glGetUniformLocation(shader->program, "P3"), 1, glm::value_ptr(p3));

    // desenam 1 linie, dar de instances ori
    glBindVertexArray(mesh->GetBuffers()->m_VAO);
    glDrawElementsInstanced(mesh->GetDrawMode(), static_cast<int>(mesh->indices.size()), GL_UNSIGNED_INT, 0, instances);

    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 0);
}

void Tema1::RenderLampBaseInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
    if (!mesh || !shader || !shader->program) return;

    shader->Use();

    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    glUniform3fv(glGetUniformLocation(shader->program, "lightDir"), 1, glm::value_ptr(lightDirection));
    glUniform3fv(glGetUniformLocation(shader->program, "lightColor"), 1, glm::value_ptr(lightColor));
    glUniform3fv(glGetUniformLocation(shader->program, "ambientColor"), 1, glm::value_ptr(ambientColor));
    glUniform3fv(glGetUniformLocation(shader->program, "lightPos"), 1, glm::value_ptr(lightPosition));

    glUniform1f(glGetUniformLocation(shader->program, "time"), (float)Engine::GetElapsedTime());

    glUniform1i(glGetUniformLocation(shader->program, "isShadowPass"), renderShadowPass ? 1 : 0);
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(globalLightSpaceMatrix));

    if (!renderShadowPass) {
        glActiveTexture(GL_TEXTURE5);
        glBindTexture(GL_TEXTURE_2D, depthMapTexture);
        glUniform1i(glGetUniformLocation(shader->program, "shadowMap"), 5);
    }

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureBaseLampID);
    glUniform1i(glGetUniformLocation(shader->program, "uTexture"), 0);
    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 1);

    int instances = 60; int stacks = 35;
    glUniform1i(glGetUniformLocation(shader->program, "num_instances"), instances);
    glUniform1i(glGetUniformLocation(shader->program, "num_vertical"), stacks);

    glUniform1i(glGetUniformLocation(shader->program, "objectType"), 0);

    glBindVertexArray(mesh->GetBuffers()->m_VAO);
    glDrawElementsInstanced(mesh->GetDrawMode(), static_cast<int>(mesh->indices.size()), GL_UNSIGNED_INT, 0, instances);

    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 0);
}

void Tema1::RenderLampShadeInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
    if (!mesh || !shader || !shader->program) return;
    shader->Use();

    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    glUniform3fv(glGetUniformLocation(shader->program, "lightDir"), 1, glm::value_ptr(lightDirection));
    glUniform3fv(glGetUniformLocation(shader->program, "lightColor"), 1, glm::value_ptr(lightColor));
    glUniform3fv(glGetUniformLocation(shader->program, "ambientColor"), 1, glm::value_ptr(ambientColor));
    glUniform3fv(glGetUniformLocation(shader->program, "lightPos"), 1, glm::value_ptr(lightPosition));

    glUniform1f(glGetUniformLocation(shader->program, "time"), (float)Engine::GetElapsedTime());

    glUniform1i(glGetUniformLocation(shader->program, "isShadowPass"), renderShadowPass ? 1 : 0);
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(globalLightSpaceMatrix));

    if (!renderShadowPass) {
        glActiveTexture(GL_TEXTURE5);
        glBindTexture(GL_TEXTURE_2D, depthMapTexture);
        glUniform1i(glGetUniformLocation(shader->program, "shadowMap"), 5);
    }

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureShadeLampID);
    glUniform1i(glGetUniformLocation(shader->program, "uTexture"), 0);
    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 1);

    int instances = 60;
    int stacks = 35;
    glUniform1i(glGetUniformLocation(shader->program, "num_instances"), instances);
    glUniform1i(glGetUniformLocation(shader->program, "num_vertical"), stacks);

    glUniform1i(glGetUniformLocation(shader->program, "objectType"), 1);

    glBindVertexArray(mesh->GetBuffers()->m_VAO);
    glDrawElementsInstanced(mesh->GetDrawMode(), static_cast<int>(mesh->indices.size()), GL_UNSIGNED_INT, 0, instances);

    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 0);
}

void Tema1::RenderTvScreenInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
    if (!mesh || !shader || !shader->program) return;
    shader->Use();

    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    glUniform3fv(glGetUniformLocation(shader->program, "lightDir"), 1, glm::value_ptr(lightDirection));
    glUniform3fv(glGetUniformLocation(shader->program, "lightColor"), 1, glm::value_ptr(lightColor));
    glUniform3fv(glGetUniformLocation(shader->program, "ambientColor"), 1, glm::value_ptr(ambientColor));
    glUniform3fv(glGetUniformLocation(shader->program, "lightPos"), 1, glm::value_ptr(lightPosition));

    glUniform1f(glGetUniformLocation(shader->program, "time"), (float)Engine::GetElapsedTime());

    glUniform1i(glGetUniformLocation(shader->program, "isShadowPass"), renderShadowPass ? 1 : 0);
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(globalLightSpaceMatrix));

    if (!renderShadowPass) {
        glActiveTexture(GL_TEXTURE5);
        glBindTexture(GL_TEXTURE_2D, depthMapTexture);
        glUniform1i(glGetUniformLocation(shader->program, "shadowMap"), 5);
    }

    int instances = 40;
    int stacks = 30;
    glUniform1i(glGetUniformLocation(shader->program, "num_instances"), instances);
    glUniform1i(glGetUniformLocation(shader->program, "num_vertical"), stacks);

    glUniform1f(glGetUniformLocation(shader->program, "screenHeight"), screenHeight);
    glUniform1f(glGetUniformLocation(shader->program, "screenWidth"), screenWidth);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, tvTexture);
    glUniform1i(glGetUniformLocation(shader->program, "uTexture"), 1);
    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 1);

    glBindVertexArray(mesh->GetBuffers()->m_VAO);
    glDrawElementsInstanced(mesh->GetDrawMode(), static_cast<int>(mesh->indices.size()), GL_UNSIGNED_INT, 0, instances);

    glUniform1i(glGetUniformLocation(shader->program, "hasTexture"), 0);
    glActiveTexture(GL_TEXTURE0);
}

// camera in care se afla scena
Mesh* Tema1::CreateRoom()
{
    // cub
    vector<glm::vec3> positions;
    vector<glm::vec3> normals;
    vector<glm::vec2> texCoords;
    vector<unsigned int> indices;

    float w = 2.0f; // jumatate din latime
    float h = 2.0f; // inaltime
    float d = 2.0f; // jumatate din adancime

    // definim colturile
    glm::vec3 p0(-w, 0, d); // stanga jos fata
    glm::vec3 p1(w, 0, d); // dreapta jos fata
    glm::vec3 p2(w, h, d); // dreapta sus fata
    glm::vec3 p3(-w, h, d); // stanga sus fata
    glm::vec3 p4(-w, 0, -d); // stanga jos spate
    glm::vec3 p5(w, 0, -d); // dreapta jos spate
    glm::vec3 p6(w, h, -d); // dreapta sus spate
    glm::vec3 p7(-w, h, -d); // stanga sus spate

    auto addQuad = [&](glm::vec3 v0, glm::vec3 v1, glm::vec3 v2, glm::vec3 v3, glm::vec3 n) {
        unsigned int start = (unsigned int)positions.size();
        positions.push_back(v0); positions.push_back(v1); positions.push_back(v2); positions.push_back(v3);
        for (int i = 0; i < 4; i++) normals.push_back(n); // normala spre interior
        texCoords.push_back(glm::vec2(0, 0)); texCoords.push_back(glm::vec2(1, 0));
        texCoords.push_back(glm::vec2(1, 1)); texCoords.push_back(glm::vec2(0, 1));

        indices.push_back(start); indices.push_back(start + 1); indices.push_back(start + 2);
        indices.push_back(start); indices.push_back(start + 2); indices.push_back(start + 3);
        };

    // podea
    addQuad(p4, p5, p1, p0, glm::vec3(0, 1, 0));

    // tavan
    addQuad(p3, p2, p6, p7, glm::vec3(0, -1, 0));

    // perete spate
    addQuad(p5, p4, p7, p6, glm::vec3(0, 0, 1));

    // perete fata
    addQuad(p0, p1, p2, p3, glm::vec3(0, 0, -1));

    // perete stanga
    addQuad(p4, p0, p3, p7, glm::vec3(1, 0, 0));

    // perete dreapta
    addQuad(p1, p5, p6, p2, glm::vec3(-1, 0, 0));

    Mesh* mesh = new Mesh("room");
    mesh->InitFromData(positions, normals, texCoords, indices);
    return mesh;
}

// blaturile mesei
Mesh* Tema1::CreateTableSide()
{
    vector<glm::vec3> positions = { glm::vec3(0,0,0), glm::vec3(0,1,0) };
    vector<glm::vec3> normals = { glm::vec3(0,0,1), glm::vec3(0,0,1) };
    vector<glm::vec2> texCoords = { glm::vec2(0,0), glm::vec2(0,1) };
    vector<unsigned int> indices = { 0, 1 };

    Mesh* mesh = new Mesh("table_side");
    mesh->InitFromData(positions, normals, texCoords, indices);
    mesh->SetDrawMode(GL_LINES);
    return mesh;
}

// piciorul mesei
Mesh* Tema1::CreateTableLeg()
{
    vector<glm::vec3> positions = { glm::vec3(0,0,0), glm::vec3(0,1,0) };
    vector<glm::vec3> normals = { glm::vec3(0,1,0), glm::vec3(0,1,0) };
    vector<glm::vec2> texCoords = { glm::vec2(0,0), glm::vec2(0,1) };
    vector<unsigned int> indices = { 0, 1 };

    Mesh* mesh = new Mesh("table_leg");
    mesh->InitFromData(positions, normals, texCoords, indices);
    mesh->SetDrawMode(GL_LINES);
    return mesh;
}

Mesh* Tema1::CreateTableCap()
{
    vector<glm::vec3> positions = { glm::vec3(0,0,0) };
    vector<glm::vec3> normals = { glm::vec3(0,1,0) };
    vector<glm::vec2> texCoords = { glm::vec2(0,0) };
    vector<unsigned int> indices = { 0 };

    Mesh* mesh = new Mesh("table_cap");
    mesh->InitFromData(positions, normals, texCoords, indices);
    mesh->SetDrawMode(GL_POINTS);
    return mesh;
}

// carcasa televizorului
void Tema1::RenderTvCaseFaces(const glm::mat4& modelMatrix, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
    // dimensiunile carcasei TV
    float hw = tvWidth / 2.0f;
    float hh = tvHeight / 2.0f;
    float hd = tvDepth / 2.0f;

    // fata
    {
        glm::mat4 model = glm::translate(modelMatrix, glm::vec3(0, 0, hd));
        model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1, 0, 0));
        RenderRoomPanel(textureTvCaseID, model, tvWidth, tvHeight, viewMatrix, projectionMatrix);
    }

    // spate
    {
        glm::mat4 model = glm::translate(modelMatrix, glm::vec3(0, 0, -hd));
        model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(1, 0, 0));
        RenderRoomPanel(textureTvCaseID, model, tvWidth, tvHeight, viewMatrix, projectionMatrix);
    }

    // stanga
    {
        glm::mat4 model = glm::translate(modelMatrix, glm::vec3(-hw, 0, 0));
        model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0, 0, 1));
        RenderRoomPanel(textureTvCaseID, model, tvHeight, tvDepth, viewMatrix, projectionMatrix);
    }

    // dreapta
    {
        glm::mat4 model = glm::translate(modelMatrix, glm::vec3(hw, 0, 0));
        model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(0, 0, 1));
        RenderRoomPanel(textureTvCaseID, model, tvHeight, tvDepth, viewMatrix, projectionMatrix);
    }

    // sus
    {
        glm::mat4 model = glm::translate(modelMatrix, glm::vec3(0, hh, 0));
        RenderRoomPanel(textureTvCaseID, model, tvWidth, tvDepth, viewMatrix, projectionMatrix);
    }

    // jos
    {
        glm::mat4 model = glm::translate(modelMatrix, glm::vec3(0, -hh, 0));
        model = glm::rotate(model, glm::radians(180.0f), glm::vec3(1, 0, 0));
        RenderRoomPanel(textureTvCaseID, model, tvWidth, tvDepth, viewMatrix, projectionMatrix);
    }
}

Mesh* Tema1::CreateTvCase()
{
    std::vector<glm::vec3> positions;
    std::vector<glm::vec3> normals;
    std::vector<glm::vec2> texCoords;
    std::vector<unsigned int> indices;

    float hw = tvWidth * 0.5f;
    float hh = tvHeight;
    float hd = tvDepth * 0.5f;

    auto addQuad = [&](const glm::vec3& v0,
        const glm::vec3& v1,
        const glm::vec3& v2,
        const glm::vec3& v3,
        const glm::vec3& n)
        {
            unsigned int start = (unsigned int)positions.size();

            positions.push_back(v0);
            positions.push_back(v1);
            positions.push_back(v2);
            positions.push_back(v3);

            for (int i = 0; i < 4; ++i)
                normals.push_back(n);

            texCoords.push_back(glm::vec2(0, 0));
            texCoords.push_back(glm::vec2(1, 0));
            texCoords.push_back(glm::vec2(1, 1));
            texCoords.push_back(glm::vec2(0, 1));

            indices.push_back(start + 0);
            indices.push_back(start + 1);
            indices.push_back(start + 2);

            indices.push_back(start + 0);
            indices.push_back(start + 2);
            indices.push_back(start + 3);
        };

    // fata
    addQuad(glm::vec3(-hw, 0.0f, hd),
        glm::vec3(hw, 0.0f, hd),
        glm::vec3(hw, hh, hd),
        glm::vec3(-hw, hh, hd),
        glm::vec3(0, 0, 1));

    // spate
    addQuad(glm::vec3(hw, 0.0f, -hd),
        glm::vec3(-hw, 0.0f, -hd),
        glm::vec3(-hw, hh, -hd),
        glm::vec3(hw, hh, -hd),
        glm::vec3(0, 0, -1));

    // stanga
    addQuad(glm::vec3(-hw, 0.0f, -hd),
        glm::vec3(-hw, 0.0f, hd),
        glm::vec3(-hw, hh, hd),
        glm::vec3(-hw, hh, -hd),
        glm::vec3(-1, 0, 0));

    // dreapta
    addQuad(glm::vec3(hw, 0.0f, hd),
        glm::vec3(hw, 0.0f, -hd),
        glm::vec3(hw, hh, -hd),
        glm::vec3(hw, hh, hd),
        glm::vec3(1, 0, 0));

    // sus
    addQuad(glm::vec3(-hw, hh, hd),
        glm::vec3(hw, hh, hd),
        glm::vec3(hw, hh, -hd),
        glm::vec3(-hw, hh, -hd),
        glm::vec3(0, 1, 0));

    // jos
    addQuad(glm::vec3(-hw, 0.0f, -hd),
        glm::vec3(hw, 0.0f, -hd),
        glm::vec3(hw, 0.0f, hd),
        glm::vec3(-hw, 0.0f, hd),
        glm::vec3(0, -1, 0));

    Mesh* mesh = new Mesh("tv_case");
    mesh->InitFromData(positions, normals, texCoords, indices);
    return mesh;
}

// ecranul televizorului
Mesh* Tema1::CreateTvScreen()
{
    vector<glm::vec3> positions = { glm::vec3(0,0,0), glm::vec3(0,1,0) };
    vector<glm::vec3> normals = { glm::vec3(0,0,1), glm::vec3(0,0,1) };
    vector<glm::vec2> texCoords = { glm::vec2(0,0), glm::vec2(0,1) };
    vector<unsigned int> indices = { 0, 1 };

    Mesh* mesh = new Mesh("tv_screen");
    mesh->InitFromData(positions, normals, texCoords, indices);
    mesh->SetDrawMode(GL_LINES);
    return mesh;
}

// baza lampei
Mesh* Tema1::CreateLampBase()
{
    vector<glm::vec3> positions = { glm::vec3(0,0,0), glm::vec3(0,1,0) };
    vector<glm::vec3> normals = { glm::vec3(0,1,0), glm::vec3(0,1,0) };
    vector<glm::vec2> texCoords = { glm::vec2(0,0), glm::vec2(0,1) };
    vector<unsigned int> indices = { 0, 1 };

    Mesh* mesh = new Mesh("lamp_base");
    mesh->InitFromData(positions, normals, texCoords, indices);
    mesh->SetDrawMode(GL_LINES);
    return mesh;
}

// abajurul
Mesh* Tema1::CreateLampShade()
{
    vector<glm::vec3> positions = { glm::vec3(0,0,0), glm::vec3(0,1,0) };
    vector<glm::vec3> normals = { glm::vec3(0,1,0), glm::vec3(0,1,0) };
    vector<glm::vec2> texCoords = { glm::vec2(0,0), glm::vec2(0,1) };
    vector<unsigned int> indices = { 0, 1 };

    Mesh* mesh = new Mesh("lamp_shade");
    mesh->InitFromData(positions, normals, texCoords, indices);
    mesh->SetDrawMode(GL_LINES);
    return mesh;
}

Mesh* Tema1::CreateVase()
{
    vector<glm::vec3> positions = { glm::vec3(0,0,0), glm::vec3(0,1,0) };
    vector<glm::vec3> normals = { glm::vec3(0,1,0), glm::vec3(0,1,0) };
    vector<glm::vec2> texCoords = { glm::vec2(0,0), glm::vec2(0,1) };
    vector<unsigned int> indices = { 0, 1 };

    Mesh* mesh = new Mesh("vase");
    mesh->InitFromData(positions, normals, texCoords, indices);
    mesh->SetDrawMode(GL_LINES);
    return mesh;
}

void Tema1::InitShadowMap()
{
    // framebuffer-ul pentru umbre
    glGenFramebuffers(1, &shadowMapFBO);

    // textura de adancime
    glGenTextures(1, &depthMapTexture);
    glBindTexture(GL_TEXTURE_2D, depthMapTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT,
        shadowMapResolution, shadowMapResolution,
        0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);

    // [P]arametri textura[: CLAMP_TO_BORDER pentru a nu avea umbre ciudate in afara conului]
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    // atasam textura la FBO
    glBindFramebuffer(GL_FRAMEBUFFER, shadowMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMapTexture, 0);

    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        cout << "Shadow Map Framebuffer not complete!" << endl;

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Tema1::RenderFullScene(bool isShadowPass, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, const glm::mat4& lightSpaceMatrix)
{
    // lista shaderelor
    std::vector<std::string> shaderNames = {
        "GenerateShader", "TranslateShader", "LampShader", "CapShader", "ScreenShader", "TableShader"
    };

    // uniformele comune pentru toate shaderele
    for (const auto& name : shaderNames) {
        Shader* s = shaders[name];
        if (!s) continue;
        s->Use();

        glUniform1i(glGetUniformLocation(s->program, "isShadowPass"), isShadowPass ? 1 : 0);
        glUniformMatrix4fv(glGetUniformLocation(s->program, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(lightSpaceMatrix));
        glUniform1f(glGetUniformLocation(s->program, "time"), (float)Engine::GetElapsedTime());

        // uniforme de lumina
        glUniform3fv(glGetUniformLocation(s->program, "spotPos"), 1, glm::value_ptr(lightPosition));
        glUniform3fv(glGetUniformLocation(s->program, "spotDir"), 1, glm::value_ptr(lightDirection));
        glUniform3fv(glGetUniformLocation(s->program, "spotColor"), 1, glm::value_ptr(glm::vec3(1.0f)));

        // ambient fara lumina
        glUniform3fv(glGetUniformLocation(s->program, "ambientColor"), 1, glm::value_ptr(glm::vec3(0.02f)));

        if (!isShadowPass) {
            glActiveTexture(GL_TEXTURE10);
            glBindTexture(GL_TEXTURE_2D, depthMapTexture);
            glUniform1i(glGetUniformLocation(s->program, "shadowMap"), 10);
        }
    }


    // desenam obiectele

    // variabile locale
    float roomWidth = 4.0f; float roomDepth = 4.0f; float roomHeight = 2.0f;
    float hw = roomWidth / 2.0f; float hd = roomDepth / 2.0f; float hh = roomHeight;
    float centerOffsetZ = 1.0f;
    float zMasa1 = 0.0f + centerOffsetZ;
    float zMasa2 = -2.0f + centerOffsetZ;
    float tableSurfaceY = legHeight + tableThickness;

    // camera
    // podea
    {
        glm::mat4 model = glm::mat4(1.0f);
        RenderRoomPanel(textureFloorID, model, roomWidth, roomDepth, viewMatrix, projectionMatrix);
    }
    // tavan
    {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(0, hh, 0));
        model = glm::rotate(model, glm::radians(180.0f), glm::vec3(1, 0, 0));
        RenderRoomPanel(textureCeilingID, model, roomWidth, roomDepth, viewMatrix, projectionMatrix);
    }
    // spate
    {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(0, hh / 2.0f, -hd));
        model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1, 0, 0));
        RenderRoomPanel(textureWallID, model, roomWidth, hh, viewMatrix, projectionMatrix);
    }
    // fata
    {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(0, hh / 2.0f, hd));
        model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(1, 0, 0));
        RenderRoomPanel(textureWallID, model, roomWidth, hh, viewMatrix, projectionMatrix);
    }
    // stanga
    {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(-hw, hh / 2.0f, 0));
        model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(0, 0, 1));
        RenderRoomPanel(textureWallID, model, hh, roomDepth, viewMatrix, projectionMatrix);
    }
    // dreapta
    {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(hw, hh / 2.0f, 0));
        model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0, 0, 1));
        RenderRoomPanel(textureWallID, model, hh, roomDepth, viewMatrix, projectionMatrix);
    }


    // TV
    glm::vec3 tvBasePos(0.0f, tableSurfaceY, zMasa2);
    glm::vec3 tvCenterPos = tvBasePos + glm::vec3(0.0f, tvHeight / 2.0f, 0.0f);
    glm::mat4 tvCaseModel = glm::translate(glm::mat4(1.0f), tvCenterPos);
    // randam cele 6 fete ale carcasei
    RenderTvCaseFaces(tvCaseModel, viewMatrix, projectionMatrix);

    // ecran TV
    // centrat pe carcasa
    float screenCenterY = tvHeight * 0.25f;
    float frontOffset = (tvDepth * 0.5f) + 0.001f;
    glm::vec3 screenPos = tvBasePos + glm::vec3(0.0f, screenCenterY, frontOffset);
    glm::mat4 tvScreenModel = glm::translate(glm::mat4(1.0f), screenPos);
    tvScreenModel = glm::scale(tvScreenModel, glm::vec3(1.0f, 1.0f, 0.2f));
    RenderTvScreenInstanced(meshes["tv_screen"], shaders["ScreenShader"], tvScreenModel, viewMatrix, projectionMatrix);


    // mese
    auto DrawTableWithMatrices = [&](float x, float ySurface, float z) {
        float h_w = tableWidth / 2.0f;
        float h_d = tableDepth / 2.0f;
        glm::vec3 center(x, ySurface, z);

        // picioare
        float offsetX = h_w - 0.50f; float offsetZ = h_d - 0.30f;
        glm::vec3 legPos[4] = {
            glm::vec3(-offsetX, 0, -offsetZ), glm::vec3(offsetX, 0, -offsetZ),
            glm::vec3(-offsetX, 0,  offsetZ), glm::vec3(offsetX, 0,  offsetZ)
        };
        for (int i = 0; i < 4; i++) {
            glm::mat4 legModel = glm::translate(glm::mat4(1.0f), center + legPos[i]);
            legModel = glm::translate(legModel, glm::vec3(0, -tableThickness, 0));
            RenderTableLegInstanced(meshes["table_leg"], shaders["GenerateShader"], legModel, viewMatrix, projectionMatrix);
        }

        // laturi
        glm::mat4 sF = glm::translate(glm::mat4(1.0f), center + glm::vec3(0, 0, h_d));
        RenderTableSideInstanced(meshes["table_side"], shaders["TranslateShader"], sF, tableWidth, viewMatrix, projectionMatrix);

        glm::mat4 sB = glm::translate(glm::mat4(1.0f), center + glm::vec3(0, 0, -h_d));
        sB = glm::rotate(sB, glm::radians(180.0f), glm::vec3(0, 1, 0));
        RenderTableSideInstanced(meshes["table_side"], shaders["TranslateShader"], sB, tableWidth, viewMatrix, projectionMatrix);

        glm::mat4 sR = glm::translate(glm::mat4(1.0f), center + glm::vec3(h_w, 0, 0));
        sR = glm::rotate(sR, glm::radians(-90.0f), glm::vec3(0, 1, 0));
        RenderTableSideInstanced(meshes["table_side"], shaders["TranslateShader"], sR, tableDepth, viewMatrix, projectionMatrix);

        glm::mat4 sL = glm::translate(glm::mat4(1.0f), center + glm::vec3(-h_w, 0, 0));
        sL = glm::rotate(sL, glm::radians(90.0f), glm::vec3(0, 1, 0));
        RenderTableSideInstanced(meshes["table_side"], shaders["TranslateShader"], sL, tableDepth, viewMatrix, projectionMatrix);

        // colturi
        glm::mat4 cFD = glm::translate(glm::mat4(1.0f), center + glm::vec3(h_w, 0, h_d));
        cFD = glm::rotate(cFD, glm::radians(180.0f), glm::vec3(0, 1, 0));
        RenderTableCornerInstanced(meshes["table_leg"], shaders["GenerateShader"], cFD, viewMatrix, projectionMatrix);

        glm::mat4 cSD = glm::translate(glm::mat4(1.0f), center + glm::vec3(h_w, 0, -h_d));
        cSD = glm::rotate(cSD, glm::radians(-270.0f), glm::vec3(0, 1, 0));
        RenderTableCornerInstanced(meshes["table_leg"], shaders["GenerateShader"], cSD, viewMatrix, projectionMatrix);

        glm::mat4 cSS = glm::translate(glm::mat4(1.0f), center + glm::vec3(-h_w, 0, -h_d));
        RenderTableCornerInstanced(meshes["table_leg"], shaders["GenerateShader"], cSS, viewMatrix, projectionMatrix);

        glm::mat4 cFS = glm::translate(glm::mat4(1.0f), center + glm::vec3(-h_w, 0, h_d));
        cFS = glm::rotate(cFS, glm::radians(-90.0f), glm::vec3(0, 1, 0));
        RenderTableCornerInstanced(meshes["table_leg"], shaders["GenerateShader"], cFS, viewMatrix, projectionMatrix);

        // capace
        glm::mat4 capTop = glm::translate(glm::mat4(1.0f), center);
        RenderTableCap(meshes["table_cap"], shaders["CapShader"], capTop, viewMatrix, projectionMatrix);

        glm::mat4 capBot = glm::translate(glm::mat4(1.0f), center + glm::vec3(0, -tableThickness, 0));
        capBot = glm::rotate(capBot, glm::radians(180.0f), glm::vec3(1, 0, 0));
        RenderTableCap(meshes["table_cap"], shaders["CapShader"], capBot, viewMatrix, projectionMatrix);
        };

    // desenam mesele
    DrawTableWithMatrices(0.0f, tableSurfaceY, zMasa1);
    DrawTableWithMatrices(0.0f, tableSurfaceY, zMasa2);


    // vaze
    float vaseY = tableSurfaceY;
    float vaseZ = zMasa2;
    float distFromCenter = tableWidth * 0.35f;

    // vaza stanga
    {
        glm::mat4 vaseL = glm::translate(glm::mat4(1.0f), glm::vec3(-distFromCenter, vaseY, vaseZ));
        RenderVaseInstanced(meshes["vase"], shaders["GenerateShader"], vaseL, viewMatrix, projectionMatrix);
    }
    // vaza dreapta
    {
        glm::mat4 vaseR = glm::translate(glm::mat4(1.0f), glm::vec3(distFromCenter, vaseY, vaseZ));
        RenderVaseInstanced(meshes["vase"], shaders["GenerateShader"], vaseR, viewMatrix, projectionMatrix);
    }


    // lampa
    float halfW_Table = tableWidth * 0.5f;
    float halfD_Table = tableDepth * 0.5f;
    glm::vec3 lampBasePos(
        halfW_Table - 0.35f, // dreapta mesei
        tableSurfaceY, // pe blat
        zMasa1 + halfD_Table - 0.25f // coltul dreapta-spate
    );

    // baza
    glm::mat4 lampBaseModel = glm::translate(glm::mat4(1.0f), lampBasePos);
    RenderLampBaseInstanced(meshes["lamp_base"], shaders["LampShader"], lampBaseModel, viewMatrix, projectionMatrix);

    // abajur
    float overlap = 0.01f;
    glm::vec3 shadeAttachPos = lampBasePos + glm::vec3(0.022f, lampBaseHeight - overlap, 0.05f);
    glm::mat4 lampShadeModel = glm::translate(glm::mat4(1.0f), shadeAttachPos);
    lampShadeModel = glm::rotate(lampShadeModel, glm::radians(205.0f), glm::vec3(0, 1, 0));
    lampShadeModel = glm::rotate(lampShadeModel, glm::radians(110.0f), glm::vec3(1, 0, 0));
    RenderLampShadeInstanced(meshes["lamp_shade"], shaders["LampShader"], lampShadeModel, viewMatrix, projectionMatrix);

    // becul
    if (!isShadowPass) {
        Shader* bulbShader = shaders["BulbShader"];
        if (bulbShader) {
            bulbShader->Use();

            glm::mat4 model = glm::translate(glm::mat4(1.0f), lightPosition);
            model = glm::scale(model, glm::vec3(0.1f));

            glUniformMatrix4fv(bulbShader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
            glUniformMatrix4fv(bulbShader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
            glUniformMatrix4fv(bulbShader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(model));

            glUniform3fv(glGetUniformLocation(bulbShader->program, "lightColor"), 1, glm::value_ptr(lightColor));
            glUniform1f(glGetUniformLocation(bulbShader->program, "time"), (float)Engine::GetElapsedTime());

            meshes["sphere"]->Render();
        }
    }
}

// alte helpere
void Tema1::OnInputUpdate(float deltaTime, int mods) {}
void Tema1::OnKeyPress(int key, int mods) {}
void Tema1::OnKeyRelease(int key, int mods) {}
void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) {}
void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) {}
void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) {}
void Tema1::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) {}
void Tema1::OnWindowResize(int width, int height) {}
