#include "moveformcontrol.h"
#include <GLFW/glfw3.h>

MoveFormControl::MoveFormControl(GLFWwindow* window, Camera* camera, Game* game)
    : Controls(window, camera),
    m_game(game),
    rightPressed(false),
    leftPressed(false),
    downPressed(false)
{
    m_form = m_game->getForm();
}

void MoveFormControl::update(float deltaTime)
{
    m_form = m_game->getForm();

    if (!m_form) return;

    if (glfwGetKey(m_Window, GLFW_KEY_RIGHT) == GLFW_PRESS ||
        glfwGetKey(m_Window, GLFW_KEY_D) == GLFW_PRESS)
    {
        if (!rightPressed)
        {
            auto cubes = m_form->getPositionsCubes();
            bool canMove = true;
            for (auto &c : cubes) {
                if (m_game->grille[c.y][c.x+1] != 0) canMove = false;
            }
            if (canMove) {
                m_form->positionForme.x += 1;
                m_form->getObjet()->position.x = m_form->positionForme.x;
            }
        }
        rightPressed = true;
    }
    else rightPressed = false;

    if (glfwGetKey(m_Window, GLFW_KEY_LEFT) == GLFW_PRESS ||
        glfwGetKey(m_Window, GLFW_KEY_A) == GLFW_PRESS)
    {
        if (!leftPressed)
        {
            auto cubes = m_form->getPositionsCubes();
            bool canMove = true;
            for (auto &c : cubes) {
                if (m_game->grille[c.y][c.x-1] != 0) canMove = false;
            }
            if (canMove) {
                m_form->positionForme.x -= 1;
                m_form->getObjet()->position.x = m_form->positionForme.x;
            }
        }
        leftPressed = true;
    }
    else leftPressed = false;

    if (glfwGetKey(m_Window, GLFW_KEY_DOWN) == GLFW_PRESS ||
        glfwGetKey(m_Window, GLFW_KEY_S) == GLFW_PRESS)
    {
        if (!downPressed)
        {
            auto cubes = m_form->getPositionsCubes();
            bool canMove = true;
            for (auto &c : cubes) {
                if (m_game->grille[c.y-1][c.x] != 0) canMove = false;
            }
            if (canMove) {
                m_form->positionForme.y -= 1;
                m_form->getObjet()->position.y = m_form->positionForme.y;
            }
        }
        downPressed = true;
    }
    else downPressed = false;
}
