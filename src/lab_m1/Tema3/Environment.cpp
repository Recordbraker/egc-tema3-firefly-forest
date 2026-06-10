#include "lab_m1/Tema3/Tema3.h"
#include <random>

using namespace std;
using namespace m1;

void Tema3::GenerateTreePositions()
{
    treePositions.clear();
    
    // copaci aproape de turn
    treePositions.push_back(glm::vec3(-6.0f, 0, -8.0f));
    treePositions.push_back(glm::vec3(-8.5f, 0, -3.0f));
    treePositions.push_back(glm::vec3(-9.0f, 0, 3.5f));
    treePositions.push_back(glm::vec3(-6.5f, 0, 7.5f));
    treePositions.push_back(glm::vec3(0.0f, 0, 9.0f));
    treePositions.push_back(glm::vec3(6.0f, 0, 7.0f));
    treePositions.push_back(glm::vec3(8.5f, 0, 2.5f));
    treePositions.push_back(glm::vec3(8.0f, 0, -4.0f));
    treePositions.push_back(glm::vec3(5.0f, 0, -8.5f));
    treePositions.push_back(glm::vec3(-1.0f, 0, -9.5f));
    
    // copaci mai departati
    treePositions.push_back(glm::vec3(-12.0f, 0, -10.0f));
    treePositions.push_back(glm::vec3(-14.0f, 0, -2.0f));
    treePositions.push_back(glm::vec3(-13.0f, 0, 6.0f));
    treePositions.push_back(glm::vec3(-8.0f, 0, 12.0f));
    treePositions.push_back(glm::vec3(2.0f, 0, 14.0f));
    treePositions.push_back(glm::vec3(10.0f, 0, 11.0f));
    treePositions.push_back(glm::vec3(14.0f, 0, 4.0f));
    treePositions.push_back(glm::vec3(13.0f, 0, -5.0f));
    treePositions.push_back(glm::vec3(8.0f, 0, -12.0f));
    treePositions.push_back(glm::vec3(-3.0f, 0, -14.0f));
    
    // cativa pe margine
    treePositions.push_back(glm::vec3(-16.0f, 0, 10.0f));
    treePositions.push_back(glm::vec3(16.0f, 0, -10.0f));
    treePositions.push_back(glm::vec3(-4.0f, 0, 16.0f));
    treePositions.push_back(glm::vec3(5.0f, 0, -16.0f));
}

void Tema3::RenderTrees()
{
    // parcurgem toti copacii si ii desenam
    for (const auto& pos : treePositions) {
        RenderTree(pos);
    }
}

void Tema3::RenderTree(glm::vec3 position)
{
    // rotatie unica pt fiecare copac bazata pe pozitie
    // asa arata diferit fiecare copac
    float treeRotation = fmod(position.x * 73.0f + position.z * 137.0f, 360.0f);
    
    // trunchi
    glm::mat4 modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, position);
    modelMatrix = glm::rotate(modelMatrix, glm::radians(treeRotation), glm::vec3(0, 1, 0));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(treeTrunkThickness, treeTrunkHeight, treeTrunkThickness));
    RenderSimpleMesh(meshes["cylinder"], shaders["Tema3Shader"], modelMatrix, mapTextures["trunk"], 1);

    // frunze - straturi de boxuri care se micsoreaza spre varf
    float currentWidth = treeBaseWidth;
    // pt fiecare strat cream un box mai mic decat cel anterior
    for (int i = 0; i < treeNumLayers; i++) {
        glm::mat4 leafMatrix = glm::mat4(1);
        leafMatrix = glm::translate(leafMatrix, position + glm::vec3(0, treeStartHeight + i * treeLayerSpacing, 0));
        leafMatrix = glm::rotate(leafMatrix, glm::radians(treeRotation), glm::vec3(0, 1, 0));
        leafMatrix = glm::scale(leafMatrix, glm::vec3(currentWidth, treeBoxHeight, treeDepth));
        RenderSimpleMesh(meshes["box"], shaders["Tema3Shader"], leafMatrix, mapTextures["leaves"], 2);
        currentWidth -= treeWidthDecay;
    }
}

// deseneaza turnul de observatie
void Tema3::RenderTower(glm::vec3 position)
{
    // dimensiuni turn
    float legHeight = 5.5f;
    float legDist = 1.5f;
    float platformThick = 0.6f;
    float roofSupportHeight = 2.0f;

    // pozitiile celor 4 stalpi
    glm::vec3 pillarPos[] = {
        glm::vec3(legDist, 0, legDist),
        glm::vec3(-legDist, 0, legDist),
        glm::vec3(legDist, 0, -legDist),
        glm::vec3(-legDist, 0, -legDist)
    };

    // picioarele turnului
    // desenam 4 stalpi in colturile turnului
    for (int i = 0; i < 4; i++) {
        glm::mat4 modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, position + pillarPos[i] + glm::vec3(0, legHeight / 2.0f, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.2f, legHeight, 0.2f));
        RenderSimpleMesh(meshes["box"], shaders["Tema3Shader"], modelMatrix, mapTextures["trunk"], 3);
    }

    // platforma
    {
        glm::mat4 modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, position + glm::vec3(0, legHeight + 0.2f, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(legDist * 2.2f, platformThick, legDist * 2.2f));
        RenderSimpleMesh(meshes["box"], shaders["Tema3Shader"], modelMatrix, mapTextures["trunk"], 3);
    }

    float platformTop = legHeight + 0.5f;

    // stalpisori pt acoperis
    // 4 stalpi mai subtiri deasupra platformei
    for (int i = 0; i < 4; i++) {
        glm::mat4 modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, position + pillarPos[i] + glm::vec3(0, platformTop + roofSupportHeight / 2.0f, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.15f, roofSupportHeight, 0.15f));
        RenderSimpleMesh(meshes["box"], shaders["Tema3Shader"], modelMatrix, mapTextures["trunk"], 3);
    }

    // acoperis
    {
        glm::mat4 modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, position + glm::vec3(0, platformTop + roofSupportHeight, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(legDist * 1.8f, 1.5f, legDist * 1.8f));
        RenderSimpleMesh(meshes["cone"], shaders["Tema3Shader"], modelMatrix, mapTextures["trunk"], 3);
    }

    float sweepOffset = ComputeSweepOffset();
    RenderSpotlightLamps(position, sweepOffset);
}

// deseneaza lampile spotlight de pe turn
void Tema3::RenderSpotlightLamps(glm::vec3 towerPos, float sweepOffset)
{
    glm::vec3 lampPos[2] = {
        towerPos + spotlightPos[0],
        towerPos + spotlightPos[1]
    };

    // desenam cele 2 lampi (stanga si dreapta)
    for (int i = 0; i < 2; i++) {
        float pitch = glm::radians(spotlightRot[i].x);
        float yaw = glm::radians(spotlightRot[i].y + sweepOffset);

        // roteste lampa dupa directia spotului
        glm::mat4 m = glm::mat4(1);
        m = glm::translate(m, lampPos[i]);
        m = glm::rotate(m, yaw, glm::vec3(0, 1, 0));
        m = glm::rotate(m, -pitch - glm::radians(90.0f), glm::vec3(1, 0, 0));

        // conul lampii
        glm::mat4 coneM = m;
        coneM = glm::scale(coneM, glm::vec3(0.30f, 0.52f, 0.30f));
        RenderSimpleMesh(meshes["cone"], shaders["Tema3Shader"], coneM, mapTextures["trunk"], 5);

        // becul
        glm::mat4 bulbM = m;
        bulbM = glm::translate(bulbM, glm::vec3(0.0f, 0.0f, 0.03f));
        bulbM = glm::scale(bulbM, glm::vec3(0.14f));
        RenderSimpleMesh(meshes["sphere"], shaders["Tema3Shader"], bulbM, nullptr, 4, glm::vec3(1.0f, 0.95f, 0.8f));
    }
}

// deseneaza terenul
void Tema3::RenderGround()
{
    glm::mat4 modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, glm::vec3(0, 0.1f, 0));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(30, 1, 30));
    RenderSimpleMesh(meshes["plane"], shaders["Tema3Shader"], modelMatrix, mapTextures["ground"], 0);
}
