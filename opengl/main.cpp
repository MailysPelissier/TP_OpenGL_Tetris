#include <iostream>
#include <vector>
#include <math.h>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "glm/glm.hpp"

#include "renderer.h"
#include "camera.h"
#include "game.h"
#include "moveformcontrol.h"


int main()
{

    // Initialisation de rand()
    srand(time(NULL));


    //Initialisation de GLFW

    if(!glfwInit())
    {
        fprintf(stderr,  "Failed to initialize GLFW\n");
        return  -1;
    }

    glfwWindowHint(GLFW_SAMPLES,  4);  //antialiasing
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,  3);  //version  3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,  3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,  GLFW_OPENGL_CORE_PROFILE);  //version  core

    // Cull triangles which normal is not towards the camera
    glEnable(GL_CULL_FACE);


    // Création de la fenêtre

    // Définition  de  la  taille  de  la  fenêtre, avec une taille écrite en dur
    int  width = 600;
    int  height = 600;

    // Adapter la taille de la fenêtre à l'écran
    GLFWmonitor* primary = glfwGetPrimaryMonitor();
    glfwGetMonitorWorkarea(primary,nullptr,nullptr,&width,&height);

    // Enfin  on  crée  la  fenêtre
    GLFWwindow*  window  =  glfwCreateWindow(width,height,"OpenGL_API",NULL,NULL);
    glfwSwapInterval(1);

    // On  vérifie  que  l'initialisation  a  bien  marché
    if  (window==NULL)
    {
        fprintf(stderr,  "Erreur lors de la création de la fénêtre\n");
        glfwTerminate();
        return  -1;
    }

    // Enfin  on  définit  la  fenêtre  créée  comme  la  fenêtre  sur  laquelle  on  va  dessiner
    glfwMakeContextCurrent(window);


    // Initialisation  de  GLEW
    glewExperimental=true;
    if  (glewInit()  !=  GLEW_OK)
    {
        fprintf(stderr,  "Erreur lors de l'initialisation de GLEW\n");
        return  -1;
    }


    // On autorise les tests de profondeur
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    // Assure  que  l'on  peut  capturer  les  touches  de  clavier
    glfwSetInputMode(window,  GLFW_STICKY_KEYS,  GL_TRUE);

    // Couleur de fond
    glClearColor(0.0f,  0.0f,  1.0f,  0.0f);


    // Initialisation
    Renderer renderer;
    Camera cam(width, height);
    Game game(renderer, cam);
    MoveFormControl controls(window, &cam, &game);

    // Initialisation des varaibles liées au temps
    float lastTime = glfwGetTime();
    float currentTime, deltaTime;


    // Boucle de rendu

    while(glfwGetKey(window,  GLFW_KEY_ESCAPE)  !=  GLFW_PRESS  &&  !glfwWindowShouldClose(window))
    {

        // Variables liées au temps
        currentTime = glfwGetTime();
        deltaTime = currentTime-lastTime;
        lastTime = currentTime;

        // Update caméra et contrôles
        controls.update(deltaTime);
        game.update(deltaTime);
        cam.computeMatrices(width, height);
        game.drawForm();

        // Partie  rafraichissement  de  l'image  et  des  évènements
        // Swap  buffers : frame  refresh
        glfwSwapBuffers(window);
        // Get  the  events
        glfwPollEvents();

    }
    glfwTerminate();

    return 0;
}
