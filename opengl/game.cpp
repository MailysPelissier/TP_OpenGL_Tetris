#include "game.h"

Game::Game(Renderer renderer, Camera cam)
    : grille{
             {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
             {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
             {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
             {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
             {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
             {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
             {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
             {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
             {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
             {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
             {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
             {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
             {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
             {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
             {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
             {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}
      },
    accumulatedTime(0.0f),
    renderer(renderer),
    cam(cam)
{
    terrain = new Terrain();
    o_terrain = terrain->getObjet();
    s_terrain = terrain->getShader();
    createForm();
    liste_cubes = {};
}

Game::~Game() {
    delete terrain;
    delete m_form;
    for (Cube* c : liste_cubes) delete c;
}

void Game::update(float deltaTime)
{
    if (!m_form) return;
    if (gameOver) return;

    accumulatedTime += deltaTime;
    while (accumulatedTime >= 1.0f)
    {
        auto cubes = m_form->getPositionsCubes();
        bool canMove = true;
        for (auto &c : cubes) {
            if (grille[c.y-1][c.x] != 0) canMove = false;
        }
        if (canMove) {
            m_form->positionForme.y -= 1;
            m_form->getObjet()->position.y = m_form->positionForme.y;
        }
        else {
            ajouterCubes();
            clearFullLines();
            if (checkGameOver()) {
                gameOver = true;
                return;
            }
            delete m_form;
            createForm();
        }
        accumulatedTime -= 1.0f;
    }
}

void Game::createForm() {
    m_form = new Forme();
    o_forme = m_form->getObjet();
    s_forme = m_form->getShader();
}

Forme* Game::getForm() {
    return m_form;
}

void Game::drawForm() {
    glm::mat4 v = cam.getViewMatrix();
    glm::mat4 p = cam.getProjectionMatrix();

    renderer.Clear();

    glm::mat4 mat_terrain = o_terrain->GetModelMatrix();
    glm::mat4 mvp_terrain = p * v * mat_terrain;
    s_terrain->Bind();
    s_terrain->setUniformMat4f("MVP", mvp_terrain);
    renderer.Draw(o_terrain, s_terrain);

    for (Cube* cube : liste_cubes) {
        Object* obj = cube->getObjet();
        Shader* shd = cube->getShader();
        glm::mat4 mat_cube = obj->GetModelMatrix();
        glm::mat4 mvp_cube = p * v * mat_cube;
        shd->Bind();
        shd->setUniformMat4f("MVP", mvp_cube);
        renderer.Draw(obj, shd);
    }

    if (!gameOver) {
        glm::mat4 mat_forme = o_forme->GetModelMatrix();
        glm::mat4 mvp_forme = p * v * mat_forme;
        s_forme->Bind();
        s_forme->setUniformMat4f("MVP", mvp_forme);
        renderer.Draw(o_forme, s_forme);
    }
    else {
        drawGameOverScreen();
    }

}

void Game::ajouterCubes() {
    auto cubes = m_form->getPositionsCubes();
    for (auto &c : cubes) {
        grille[c.y][c.x] = 1;
        Cube* cube = new Cube(c.x, c.y, m_form->color);
        liste_cubes.push_back(cube);
    }
}

void Game::clearFullLines()
{
    for (int y = 1; y < 15; y++)
    {
        bool full = true;
        for (int x = 1; x < 11; x++) {
            if (grille[y][x] == 0) {
                full = false;
                break;
            }
        }

        if (!full) continue;

        // 1. effacer la ligne
        for (int x = 1; x < 11; x++)
            grille[y][x] = 0;

        // 2. descendre les cubes visuellement
        for (Cube* c : liste_cubes) {
            if ((int)c->y == y) {
                c->y = -1;
            }
        }
        // supprimer définitivement les cubes de cette ligne
        liste_cubes.erase(
            std::remove_if(liste_cubes.begin(), liste_cubes.end(),
                           [](Cube* c){ return c->y == -1; }),
            liste_cubes.end()
        );

        // 3. décaler toutes les lignes au-dessus
        for (int yy = y; yy < 15; yy++) {
            for (int x = 1; x < 11; x++)
                grille[yy][x] = grille[yy+1][x];
        }

        // 4. remettre une ligne vide en haut (ligne 15)
        for (int x = 1; x < 11; x++)
            grille[15][x] = 0;

        // 5. descendre aussi les cubes au-dessus
        for (Cube* c : liste_cubes) {
            if (c->y > y) { // cubes situés au-dessus
                c->y -= 1;
                c->getObjet()->position.y -= 1;
            }
        }

        y--;
    }
}

bool Game::checkGameOver()
{
    for (Cube* c : liste_cubes)
    {
        if (c->y >= 13) {  // dépasse la zone de jeu
            return true;
        }
    }
    return false;
}

void Game::drawGameOverScreen() {
    glClearColor(0.8f, 0.0f, 0.0f, 1.0f);
}
