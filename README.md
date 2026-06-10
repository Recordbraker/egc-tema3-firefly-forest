# EGC Tema 3 - Firefly Forest

Tema 3 la Elemente de Grafica pe Calculator, realizata in C++ si OpenGL pe framework-ul de laborator EGC.

Proiectul este o scena 3D nocturna intr-o padure cu zapada, copaci animati, licurici care lumineaza scena, turn central cu reflectoare si proiectii de textura pe teren. Accentul este pe iluminare, texturare, shader-e si efecte vizuale dinamice.

## Demo

<video controls width="100%" preload="metadata" src="https://raw.githubusercontent.com/Recordbraker/egc-tema3-firefly-forest/main/assets/demo/demo-tema3.mp4">
  Demo Tema 3
</video>

## Ce face proiectul

Scena are un teren texturat cu zapada, o padure construita din copaci compusi, un turn central si licurici animati care se misca pe orbite diferite. Licuricii nu sunt doar obiecte vizuale: fiecare functioneaza si ca sursa de lumina punctiforma, cu intensitate pulsatorie.

Turnul are doua spotlights animate, care se rotesc periodic si proiecteaza o textura pe teren prin mecanica de light cookie. Textura proiectata poate fi schimbata in timpul rularii. In shader este implementata iluminare Phong, atenuare pentru luminile punctiforme, proiectie de cookie pentru spotlights si ceata pentru atmosfera.

Vegetatia are o animatie subtila de vant calculata in vertex shader. Pentru geometrie, proiectul foloseste atat mesh-uri din framework, cat si mesh-uri create procedural in cod, cum ar fi cilindrul si conul.

## Functionalitati implementate

- teren mare texturat cu zapada
- copaci compusi din trunchi si coroana stratificata
- turn central construit din elemente simple
- licurici animati cu miscare orbitala
- intensitate pulsatorie pentru licurici
- licuricii sunt folositi ca point lights in shader
- doua spotlights pe turn
- animatie sweep pentru spotlights
- light cookies proiectate pe teren
- comutare intre doua texturi cookie
- iluminare Phong: ambient, diffuse si specular
- atenuare pentru lumini
- ceata atmosferica in fragment shader
- animatie de vant in vertex shader
- mesh procedural pentru cilindru
- mesh procedural pentru con
- texturi custom pentru zapada, lemn, frunze si cookie-uri

## Controale

- P: porneste / opreste animatia reflectoarelor
- O: schimba textura proiectata de light cookie

## Detalii de implementare

Codul scenei este impartit intre `Tema3.cpp/.h` si `Environment.cpp`. Initializarea incarca texturile, mesh-urile si shader-ele, apoi genereaza pozitiile copacilor si parametrii licuricilor.

Shader-ul principal este in:

- `shaders/VertexShader.glsl`
- `shaders/FragmentShader.glsl`

Vertex shader-ul aplica transformarea MVP si animatia de vant pentru obiectele de vegetatie. Fragment shader-ul calculeaza iluminarea finala folosind luminile punctiforme ale licuricilor, cele doua spotlights, textura obiectului, cookie-ul proiectat si factorul de ceata.

Licuricii sunt generati cu parametri diferiti pentru centru, raza, viteza unghiulara, faza, inaltime si pulsatie. Astfel miscarea lor pare organica, dar ramane determinista datorita seed-ului fix.

## Structura repo

```text
src/
  main.cpp
  lab_m1/
    lab_list.h
    Tema3/
      Tema3.cpp/.h
      Environment.cpp
      shaders/
        VertexShader.glsl
        FragmentShader.glsl
assets/
  demo/
    demo-tema3.mp4
  textures/
    snow.jpg
    wood.jpg
    leaves.jpg
    caine.jpg
    pisica.jpg
```

## Rulare

Repo-ul contine doar codul propriu, media pentru prezentare si texturile custom necesare, nu framework-ul complet EGC.

1. Deschide framework-ul EGC complet.
2. Copiaza continutul folderului `src/` din acest repo peste folderul `src/` din framework.
3. Copiaza continutul folderului `assets/` din acest repo peste folderul `assets/` din framework.
4. Build si run din proiectul framework-ului.

`src/main.cpp` este deja setat pe:

```cpp
World *world = new m1::Tema3();
```

Enunt oficial: https://ocw.cs.pub.ro/courses/egc/teme/2025/03
