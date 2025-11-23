#ifndef GAME_H
#define GAME_H

#include <algorithm>

#include "renderer.h"
#include "camera.h"
#include "terrain.h"
#include "forme.h"

class Game
{
private:
    float accumulatedTime;
    Renderer renderer;
    Camera cam;
    Terrain* terrain;
    Forme* m_form;
    Object* o_terrain;
    Object* o_forme;
    Shader* s_terrain;
    Shader* s_forme;
    std::vector<Cube*> liste_cubes;
    bool gameOver = false;
public:
    int grille[16][12];
    Game(Renderer renderer, Camera cam);
    ~Game();
    void update(float deltaTime);
    void createForm();
    Forme* getForm();
    void drawForm();
    void ajouterCubes();
    void clearFullLines();
    bool checkGameOver();
    void drawGameOverScreen();
};

#endif
