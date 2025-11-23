#ifndef MOVEFORMCONTROL_H
#define MOVEFORMCONTROL_H

#include "controls.h"
#include "game.h"

class MoveFormControl : public Controls
{
private:
    Forme* m_form;
    Game* m_game;
    bool rightPressed;
    bool leftPressed;
    bool downPressed;
public:
    MoveFormControl(GLFWwindow* window, Camera* camera, Game* game);
    void update(float deltaTime) override;
};

#endif
