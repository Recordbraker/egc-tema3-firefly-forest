#include "lab_m1/Tema3/Tema3.h"
#include <vector>
#include <string>
#include <random>
#include <glm/gtc/type_ptr.hpp>

using namespace std;
using namespace m1;

Tema3::Tema3() {}
Tema3::~Tema3() {}

// initializare scena
void Tema3::Init()
{
    LoadTextures();
    LoadMeshes();
    LoadShaders();
    GetSceneCamera()->SetPosition(glm::vec3(0, 6, 15));
    GetSceneCamera()->SetRotation(glm::vec3(-0.2f, 0, 0));
    GetSceneCamera()->Update();
    GenerateTreePositions();
    InitFireflies();
}

// incarca texturile pt teren, copaci si cookie
void Tema3::LoadTextures()
{
    const string textureLoc = PATH_JOIN(window->props.selfDir, RESOURCE_PATH::TEXTURES);

    Texture2D* texGround = new Texture2D();
    texGround->Load2D(PATH_JOIN(textureLoc, "snow.jpg").c_str(), GL_REPEAT);
    mapTextures["ground"] = texGround;

    Texture2D* texWood = new Texture2D();
    texWood->Load2D(PATH_JOIN(textureLoc, "wood.jpg").c_str(), GL_REPEAT);
    mapTextures["trunk"] = texWood;

    Texture2D* texLeaves = new Texture2D();
    texLeaves->Load2D(PATH_JOIN(textureLoc, "leaves.jpg").c_str(), GL_REPEAT);
    mapTextures["leaves"] = texLeaves;

    Texture2D* texDog = new Texture2D();
    texDog->Load2D(PATH_JOIN(textureLoc, "caine.jpg").c_str(), GL_REPEAT);
    mapTextures["cookie_dog"] = texDog;

    Texture2D* texCat = new Texture2D();
    texCat->Load2D(PATH_JOIN(textureLoc, "pisica.jpg").c_str(), GL_REPEAT);
    mapTextures["cookie_cat"] = texCat;
}

// incarca meshuri din fisiere si creaza cilindru + con
void Tema3::LoadMeshes()
{
    Mesh* meshPlane = new Mesh("plane");
    meshPlane->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "plane50.obj");
    meshes[meshPlane->GetMeshID()] = meshPlane;

    Mesh* meshBox = new Mesh("box");
    meshBox->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "box.obj");
    meshes[meshBox->GetMeshID()] = meshBox;

    Mesh* meshSphere = new Mesh("sphere");
    meshSphere->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "sphere.obj");
    meshes[meshSphere->GetMeshID()] = meshSphere;

    CreateCylinderMesh();
    CreateConeMesh();
}

// genereaza cilindru procedural pt trunchi
void Tema3::CreateCylinderMesh()
{
    vector<VertexFormat> vertices;
    vector<unsigned int> indices;
    int slices = 20;

    // peretii cilindrului - 2 vertecsi pe felie (jos si sus)
    // parcurgem fiecare felie si cream vertices pt baza si varf
    for (int i = 0; i < slices; i++) {
        float angle = 2.0f * 3.14159f * i / slices;
        float x = cos(angle);
        float z = sin(angle);
        vertices.emplace_back(glm::vec3(x, 0, z), glm::vec3(1), glm::vec3(x, 0, z), glm::vec2(i / (float)slices, 0));
        vertices.emplace_back(glm::vec3(x, 1, z), glm::vec3(1), glm::vec3(x, 0, z), glm::vec2(i / (float)slices, 1));
    }

    // punct central pt capacul de sus
    int topCenterIdx = (int)vertices.size();
    vertices.emplace_back(glm::vec3(0, 1, 0), glm::vec3(1), glm::vec3(0, 1, 0), glm::vec2(0.5f, 0.5f));

    // triunghiuri pt pereti + capac
    // pt fiecare felie cream 2 triunghiuri pt perete si 1 pt capac
    for (int i = 0; i < slices; i++) {
        int next = (i + 1) % slices;
        indices.push_back(i * 2);
        indices.push_back(next * 2);
        indices.push_back(i * 2 + 1);
        indices.push_back(next * 2);
        indices.push_back(next * 2 + 1);
        indices.push_back(i * 2 + 1);
        indices.push_back(topCenterIdx);
        indices.push_back(i * 2 + 1);
        indices.push_back(next * 2 + 1);
    }

    CreateMesh("cylinder", vertices, indices);
}

// genereaza con procedural pt acoperis
void Tema3::CreateConeMesh()
{
    vector<VertexFormat> vertices;
    vector<unsigned int> indices;
    int slices = 20;

    // varful conului
    vertices.emplace_back(glm::vec3(0, 1, 0), glm::vec3(1), glm::vec3(0, 1, 0), glm::vec2(0.5f, 0.5f));
    // centrul bazei
    vertices.emplace_back(glm::vec3(0, 0, 0), glm::vec3(1), glm::vec3(0, -1, 0), glm::vec2(0.5f, 0.5f));

    // cercul bazei
    // cream vertices pe circumferinta bazei conului
    for (int i = 0; i < slices; i++) {
        float angle = 2.0f * 3.14159f * i / slices;
        float x = cos(angle);
        float z = sin(angle);
        vertices.emplace_back(glm::vec3(x, 0, z), glm::vec3(1), glm::vec3(x, 0, z), glm::vec2(i / (float)slices, 0));
    }

    // triunghiuri pt suprafata laterala si baza
    // pt fiecare felie cream triunghi lateral (varf->baza) si triunghi pt baza
    int baseRingStart = 2;
    for (int i = 0; i < slices; i++) {
        int next = (i + 1) % slices;
        // lateral
        indices.push_back(0);
        indices.push_back(baseRingStart + next);
        indices.push_back(baseRingStart + i);
        // baza
        indices.push_back(1);
        indices.push_back(baseRingStart + i);
        indices.push_back(baseRingStart + next);
    }

    CreateMesh("cone", vertices, indices);
}

// creaza mesh din vertices si indices
Mesh* Tema3::CreateMesh(const char* name, const std::vector<VertexFormat>& vertices,
    const std::vector<unsigned int>& indices)
{
    // creare VAO
    unsigned int VAO = 0;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    // buffer pt vertices
    unsigned int VBO = 0;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices[0]) * vertices.size(), &vertices[0], GL_STATIC_DRAW);

    // buffer pt indices
    unsigned int IBO = 0;
    glGenBuffers(1, &IBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices[0]) * indices.size(), &indices[0], GL_STATIC_DRAW);

    // layout: pozitie, normala, texcoord
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(VertexFormat), 0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(VertexFormat), (void*)(sizeof(glm::vec3)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(VertexFormat), (void*)(2 * sizeof(glm::vec3)));

    glBindVertexArray(0);

    meshes[name] = new Mesh(name);
    meshes[name]->InitFromBuffer(VAO, static_cast<unsigned int>(indices.size()));
    meshes[name]->indices = indices;
    return meshes[name];
}

void Tema3::LoadShaders()
{
    Shader* shader = new Shader("Tema3Shader");
    shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema3", "shaders", "VertexShader.glsl"), GL_VERTEX_SHADER);
    shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema3", "shaders", "FragmentShader.glsl"), GL_FRAGMENT_SHADER);
    shader->CreateAndLink();
    shaders[shader->GetName()] = shader;
}

// curata ecranul la inceputul frame-ului
void Tema3::FrameStart()
{
    glClearColor(0.55f, 0.55f, 0.65f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glm::ivec2 resolution = window->GetResolution();
    glViewport(0, 0, resolution.x, resolution.y);
}

// update + randare scena
void Tema3::Update(float deltaTimeSeconds)
{
    float t = (float)glfwGetTime();
    UpdateFireflies(t);
    RenderGround();
    RenderTrees();
    RenderTower(glm::vec3(0, 0, 0));
    RenderFireflies();
}

void Tema3::FrameEnd() {}

// genereaza licuricii cu parametri random
void Tema3::InitFireflies()
{
    fireflies.clear();

    const int N = 16;                    // cati licurici in total
    const int centerExtra = 6;           // cativa extra langa centru
    const float minCenterDist = 4.0f;    // distanta minima intre ei
    const float keepOutRadius = 2.2f;    // nu spawnam prea aproape de turn

    std::mt19937 rng(42);  // seed fix pt rezultate consistente

    auto rand01 = [&]() -> float {
        return std::uniform_real_distribution<float>(0.0f, 1.0f)(rng);
        };

    // distributii pt parametrii random
    std::uniform_real_distribution<float> dCx(fireflyAreaMin.x, fireflyAreaMax.x);
    std::uniform_real_distribution<float> dCz(fireflyAreaMin.y, fireflyAreaMax.y);
    std::uniform_real_distribution<float> dCenterCx(-7.0f, 7.0f);
    std::uniform_real_distribution<float> dCenterCz(-7.0f, 7.0f);
    std::uniform_real_distribution<float> dR(1.2f, 4.4f);           // raza orbitei
    std::uniform_real_distribution<float> dOmega(0.6f, 1.8f);       // viteza rotatie
    std::uniform_real_distribution<float> dPhase(0.0f, 6.2831853f); // faza initiala
    std::uniform_real_distribution<float> dH(0.6f, 2.4f);
    std::uniform_real_distribution<float> dA(0.15f, 1.0f);
    std::uniform_real_distribution<float> dVOmega(1.2f, 3.6f);
    std::uniform_real_distribution<float> dVPhase(0.0f, 6.2831853f);
    std::uniform_real_distribution<float> dBaseInt(0.20f, 1.10f);
    std::uniform_real_distribution<float> dPulseOmega(1.2f, 3.5f);
    std::uniform_real_distribution<float> dPulsePhase(0.0f, 6.2831853f);

    // verifica daca pozitia e ok (nu prea aproape de turn sau alti licurici)
    auto validCenter = [&](const glm::vec3& c) {
        // daca e prea aproape de centru (turn) respingem
        if (glm::length(glm::vec2(c.x, c.z)) < keepOutRadius) return false;
        // verificam distanta fata de toti licuricii existenti
        for (auto& f : fireflies) {
            float dx = c.x - f.center.x;
            float dz = c.z - f.center.z;
            // daca e prea aproape de altul respingem
            if (dx * dx + dz * dz < minCenterDist * minCenterDist) return false;
        }
        return true;
        };

    // creeaza un licurici cu parametri randomizati
    auto makeOne = [&](glm::vec3 c) {
        Firefly f;
        f.center = c;
        f.radius = dR(rng);
        f.omega = dOmega(rng);
        f.phase = dPhase(rng);
        f.baseHeight = dH(rng);
        f.vertAmp = dA(rng);
        f.vertOmega = dVOmega(rng);
        f.vertPhase = dVPhase(rng);

        // culoare intre galben si verde
        float t = rand01();
        glm::vec3 yellow = glm::vec3(1.0f, 1.0f, 0.12f);
        glm::vec3 green = glm::vec3(0.28f, 1.0f, 0.12f);
        f.color = glm::mix(yellow, green, t);
        f.baseIntensity = dBaseInt(rng);
        f.pulseOmega = dPulseOmega(rng);
        f.pulsePhase = dPulsePhase(rng);
        f.intensity = f.baseIntensity;
        f.position = f.center + glm::vec3(0, 1.5f, 0);
        fireflies.push_back(f);
        };

    // incercam sa plasam N licurici in toata zona
    // while pt ca unele pozitii pot fi invalide si trebuie sa incercam din nou
    int attempts = 0;
    while ((int)fireflies.size() < N && attempts < 7000) {
        attempts++;
        glm::vec3 c(dCx(rng), 0.0f, dCz(rng));
        // doar daca pozitia e valida il adaugam
        if (validCenter(c)) makeOne(c);
    }

    // adaugam cativa extra mai aproape de centru pt densitate
    attempts = 0;
    int added = 0;
    while (added < centerExtra && attempts < 4000) {
        attempts++;
        glm::vec3 c(dCenterCx(rng), 0.0f, dCenterCz(rng));
        if (validCenter(c)) {
            makeOne(c);
            added++;
        }
    }
}

// actualizeaza pozitia si intensitatea licuricilor
void Tema3::UpdateFireflies(float t)
{
    // parcurgem fiecare licurici si ii actualizam pozitia
    for (auto& f : fireflies) {
        // miscare circulara in jurul centrului
        float ang = f.omega * t + f.phase;
        float y = f.baseHeight + f.vertAmp * sinf(f.vertOmega * t + f.vertPhase);
        f.position = glm::vec3(
            f.center.x + f.radius * cosf(ang),
            1.2f + y,
            f.center.z + f.radius * sinf(ang)
        );
        // pulsatie pt intensitate
        float pulse = 0.55f + 0.45f * sinf(f.pulseOmega * t + f.pulsePhase);
        f.intensity = f.baseIntensity * pulse;
    }
}

// deseneaza licuricii ca sfere luminoase
void Tema3::RenderFireflies()
{
    // desenam fiecare licurici ca o sfera mica cu emissive color
    for (size_t i = 0; i < fireflies.size(); i++) {
        const auto& f = fireflies[i];
        glm::mat4 modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, f.position);
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.11f));
        glm::vec3 emissive = f.color * (0.6f + 1.2f * (f.intensity / std::max(f.baseIntensity, 1e-5f)));
        RenderSimpleMesh(meshes["sphere"], shaders["Tema3Shader"], modelMatrix, nullptr, 4, emissive);
    }
}

// calculeaza offset pt animatia spoturilor
float Tema3::ComputeSweepOffset()
{
    // daca animatia e oprita returnam 0
    if (!animatieSpotlights) return 0.0f;
    float time = (float)glfwGetTime();
    return SWEEP_RANGE * sin(time * SWEEP_SPEED);
}

// randeaza un mesh si trimite uniforme la shader
void Tema3::RenderSimpleMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix,
    Texture2D* texture1, int objectType, const glm::vec3& emissiveColor)
{
    // daca nu avem mesh sau shader valid nu facem nimic
    if (!mesh || !shader || !shader->GetProgramID()) return;

    glUseProgram(shader->program);

    // matrici MVP
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "View"), 1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetViewMatrix()));
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "Projection"), 1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetProjectionMatrix()));
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "Model"), 1, GL_FALSE, glm::value_ptr(modelMatrix));

    // pozitia camerei pt calcule specular
    glm::vec3 cameraPos = GetSceneCamera()->m_transform->GetWorldPosition();
    glUniform3fv(glGetUniformLocation(shader->program, "camera_position"), 1, glm::value_ptr(cameraPos));

    float time = (float)glfwGetTime();
    glUniform1f(glGetUniformLocation(shader->program, "Time"), time);
    glUniform1i(glGetUniformLocation(shader->program, "object_type"), objectType);
    glUniform3fv(glGetUniformLocation(shader->program, "emissive_color"), 1, glm::value_ptr(emissiveColor));

    // trimite datele pt point lights (licurici)
    int n = std::min((int)fireflies.size(), maxLights);
    glUniform1i(glGetUniformLocation(shader->program, "num_point_lights"), n);

    // daca avem licurici trimitem pozitiile si culorile lor la shader
    if (n > 0) {
        std::vector<glm::vec3> pos(n), col(n);
        std::vector<float> intens(n);
        // colectam datele tuturor licuricilor intr-un array
        for (int i = 0; i < n; i++) {
            pos[i] = fireflies[i].position;
            col[i] = fireflies[i].color;
            intens[i] = fireflies[i].intensity;
        }
        glUniform3fv(glGetUniformLocation(shader->program, "point_light_pos[0]"), n, glm::value_ptr(pos[0]));
        glUniform3fv(glGetUniformLocation(shader->program, "point_light_color[0]"), n, glm::value_ptr(col[0]));
        glUniform1fv(glGetUniformLocation(shader->program, "point_light_intensity[0]"), n, &intens[0]);
    }

    float sweepOffset = ComputeSweepOffset();
    SetupSpotlightUniforms(shader, time, sweepOffset);
    SetupCookieTextures(shader);

    // daca avem textura o atasam la shader
    if (texture1) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture1->GetTextureID());
        glUniform1i(glGetUniformLocation(shader->program, "texture_1"), 0);
    }

    glBindVertexArray(mesh->GetBuffers()->m_VAO);
    glDrawElements(mesh->GetDrawMode(), static_cast<int>(mesh->indices.size()), GL_UNSIGNED_INT, 0);
}

// seteaza uniformele pt spoturi
void Tema3::SetupSpotlightUniforms(Shader* shader, float time, float sweepOffset)
{
    glm::vec3 spotPos[2] = { spotlightPos[0], spotlightPos[1] };

    // calculeaza directia fiecarui spot din pitch/yaw
    // convertim unghiurile euler in vector directie
    glm::vec3 spotDir[2];
    for (int i = 0; i < 2; i++) {
        float pitch = glm::radians(spotlightRot[i].x);
        float yaw = glm::radians(spotlightRot[i].y + sweepOffset);
        glm::vec3 dir;
        dir.x = cos(pitch) * sin(yaw);
        dir.y = sin(pitch);
        dir.z = cos(pitch) * cos(yaw);
        spotDir[i] = glm::normalize(dir);
    }

    // parametri lumina
    glm::vec3 spotColor[2] = { glm::vec3(1.0f, 0.98f, 0.88f), glm::vec3(1.0f, 0.98f, 0.88f) };
    float spotIntensity[2] = { 2.20f, 2.20f };
    float innerCut = cos(glm::radians(14.0f));  // unghi interior con lumina
    float outerCut = cos(glm::radians(22.0f));  // unghi exterior (fade)

    glUniform1i(glGetUniformLocation(shader->program, "num_spot_lights"), 2);
    glUniform3fv(glGetUniformLocation(shader->program, "spot_pos[0]"), 2, glm::value_ptr(spotPos[0]));
    glUniform3fv(glGetUniformLocation(shader->program, "spot_dir[0]"), 2, glm::value_ptr(spotDir[0]));
    glUniform3fv(glGetUniformLocation(shader->program, "spot_color[0]"), 2, glm::value_ptr(spotColor[0]));
    glUniform1fv(glGetUniformLocation(shader->program, "spot_intensity[0]"), 2, &spotIntensity[0]);
    glUniform1f(glGetUniformLocation(shader->program, "spot_inner_cut"), innerCut);
    glUniform1f(glGetUniformLocation(shader->program, "spot_outer_cut"), outerCut);

    // matrice view-projection pt proiectia texturii cookie
    // pt fiecare spot calculam matricea de proiectie din perspectiva luminii
    glm::mat4 cookieVP[2];
    for (int i = 0; i < 2; i++) {
        glm::mat4 v = glm::lookAt(spotPos[i], spotPos[i] + spotDir[i], glm::vec3(0, 1, 0));
        glm::mat4 p = glm::perspective(glm::radians(24.0f), 1.0f, 0.2f, 55.0f);
        cookieVP[i] = p * v;
    }

    glUniformMatrix4fv(glGetUniformLocation(shader->program, "cookie_light_vp[0]"), 2, GL_FALSE, glm::value_ptr(cookieVP[0]));
    glUniform1f(glGetUniformLocation(shader->program, "cookie_ground_max_y"), 0.15f);
}

// seteaza texturile cookie pt proiectie
void Tema3::SetupCookieTextures(Shader* shader)
{
    Texture2D* dogTexture = nullptr;
    Texture2D* catTexture = nullptr;

    // cautam texturile in map
    auto it0 = mapTextures.find("cookie_dog");
    if (it0 != mapTextures.end()) dogTexture = it0->second;
    auto it1 = mapTextures.find("cookie_cat");
    if (it1 != mapTextures.end()) catTexture = it1->second;

    // daca avem ambele texturi setam cookie-ul activ
    if (dogTexture && catTexture) {
        // alegem textura in functie de variabila toggle
        Texture2D* activeTexture = texturaActiva ? dogTexture : catTexture;
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, activeTexture->GetTextureID());
        glUniform1i(glGetUniformLocation(shader->program, "cookie_texture0"), 1);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, activeTexture->GetTextureID());
        glUniform1i(glGetUniformLocation(shader->program, "cookie_texture1"), 2);
        glUniform1i(glGetUniformLocation(shader->program, "use_cookie"), 1);
    }
    else {
        glUniform1i(glGetUniformLocation(shader->program, "use_cookie"), 0);
    }
}

void Tema3::OnInputUpdate(float deltaTime, int mods) {}

void Tema3::OnKeyPress(int key, int mods)
{
    // p - porneste/opreste animatia spoturilor
    if (key == GLFW_KEY_P) animatieSpotlights = !animatieSpotlights;

    // o - schimba textura proiectata
    if (key == GLFW_KEY_O) texturaActiva = !texturaActiva;
}

void Tema3::OnKeyRelease(int key, int mods) {}
void Tema3::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) {}
void Tema3::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) {}
void Tema3::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) {}
void Tema3::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) {}
void Tema3::OnWindowResize(int width, int height) {}
