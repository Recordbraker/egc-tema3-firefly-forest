# EGC Tema 3 - Firefly Forest

Tema 3 la Elemente de Grafica pe Calculator, realizata in C++ si OpenGL pe framework-ul de laborator EGC.

Enunt: https://ocw.cs.pub.ro/courses/egc/teme/2025/03

## Descriere

Proiectul implementeaza o scena 3D de padure nocturna cu licurici, ceata, iluminare Phong, spotlights animate si light cookies proiectate pe teren.

## Demo

Video demo: [assets/demo/demo-tema3.mp4](assets/demo/demo-tema3.mp4)

## Functionalitati

- teren texturat si padure construita din copaci procedural / compusi
- turn central cu spotlights
- licurici animati cu miscare orbitala si pulsatie de intensitate
- mai multe point lights active in acelasi frame
- spotlights cu animatie de sweep
- light cookies cu texturi proiectate
- comutare intre doua texturi cookie
- ceata calculata in shader
- shading Phong cu reflexie difuza si speculara
- animatie de vant pentru vegetatie in vertex shader
- mesh-uri procedurale pentru cilindru si con

## Controale

- P: porneste / opreste animatia spotlights
- O: schimba textura proiectata de light cookie

## Structura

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
  textures/
    snow.jpg
    wood.jpg
    leaves.jpg
    caine.jpg
    pisica.jpg
  demo/
    demo-tema3.mp4
```

## Rulare

Repo-ul contine doar codul propriu si asset-urile custom necesare, nu framework-ul complet.

1. Descarca / deschide framework-ul oficial EGC.
2. Copiaza continutul folderului `src/` din acest repo peste folderul `src/` din framework.
3. Copiaza continutul folderului `assets/` din acest repo peste folderul `assets/` din framework.
4. Build si run din proiectul framework-ului.

`src/main.cpp` este deja setat pe:

```cpp
World *world = new m1::Tema3();
```
