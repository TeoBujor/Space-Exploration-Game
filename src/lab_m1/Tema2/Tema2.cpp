#include "lab_m1/Tema2/Tema2.h"
#include "lab_m1/Tema2/Shapes.h"

#include <vector>
#include <string>
#include <iostream>

using namespace std;
using namespace m1;


/*
 *  To find out more about `FrameStart`, `Update`, `FrameEnd`
 *  and the order in which they are called, see `world.acpp`.
 */


Tema2::Tema2()
{
}


Tema2::~Tema2()
{
}


void Tema2::Init()
{
    renderCameraTarget = false;

    camera = new implemented::Camera();
    camera->Set(glm::vec3(0, 2, 30), glm::vec3(0, 1, 0), glm::vec3(0, 1, 0));

   
    Mesh* mesh;

    mesh = new Mesh("box");
    mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "box.obj");
    meshes[mesh->GetMeshID()] = mesh;
    
    mesh = new Mesh("sphere");
    mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "sphere.obj");
    meshes[mesh->GetMeshID()] = mesh;
    
    glm::vec3 default_corner = glm::vec3(0, 0, 0);
    Mesh* con = forme::Con("con", default_corner, 2, glm::vec3(0.6, 0.2, 1), true);
    AddMeshToList(con);

    Mesh* prisma_triunghiulara = forme::prisma_triunghiulara_dreptunghica("prisma_triunghiulara",
        default_corner, 2, glm::vec3(1, 0, 0), true);
    AddMeshToList(prisma_triunghiulara);


    length = 6.0f;
    height = 3.0f;


    // TODO(student): After you implement the changing of the projection
    // parameters, remove hardcodings of these parameters
    fov = RADIANS(60);
    projectionMatrix = glm::perspective(fov, window->props.aspectRatio, 0.01f, 200.0f);
    // glm::mat4 Projection = glm::ortho(float left, float right, float bottom, float top, float zNear, float zFar);
    //backend = *new Backend();
}


void Tema2::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);
}


void Tema2::Update(float deltaTimeSeconds)
{
    glm::vec3 pozitia_rachetei = camera->GetTargetPosition() + camera->forward * glm::vec3(4) - camera->up * glm::vec3(2);
    //camera->position()
    backend.rezolva_coliziuni(pozitia_rachetei, camera->position);
    backend.curata_obiectele_distruse(pozitia_rachetei);


    glm::mat4 modelMatrix, modelMatrixSateliti, modelMatrixAux;
    int i;
    for (Planeta &planeta : backend.planete) {
        planeta.unghi += planeta.viteza * deltaTimeSeconds;
        modelMatrix = glm::mat4(1);
        modelMatrix = glm::rotate(modelMatrix, RADIANS(planeta.unghi), glm::vec3(0, 1, 0));
        modelMatrix = glm::translate(modelMatrix, glm::vec3(planeta.raza, 0, 0));
        modelMatrixAux = modelMatrix;
        modelMatrix = glm::scale(modelMatrix, glm::vec3(planeta.dim));
        RenderMesh(meshes["sphere"], shaders["Color"], glm::vec3(planeta.R, planeta.G, planeta.B), modelMatrix);
        for (Planeta& satelit : planeta.sateliti) {
            satelit.unghi += satelit.viteza * deltaTimeSeconds;
            modelMatrixSateliti = modelMatrixAux;
            modelMatrixSateliti = glm::rotate(modelMatrixSateliti, RADIANS(satelit.unghi), glm::vec3(0, 1, 0));
            modelMatrixSateliti = glm::translate(modelMatrixSateliti, glm::vec3(satelit.raza, 0, 0));
            modelMatrixSateliti = glm::scale(modelMatrixSateliti, glm::vec3(satelit.dim));
            RenderMesh(meshes["sphere"], shaders["Color"], glm::vec3(satelit.R, satelit.G, satelit.B), modelMatrixSateliti);
        }
        
    }

    for (Planeta& asteroid : backend.asteroizi) {
        asteroid.x += asteroid.vector_viteza[0] * deltaTimeSeconds;
        asteroid.y += asteroid.vector_viteza[1] * deltaTimeSeconds;
        asteroid.z += asteroid.vector_viteza[2] * deltaTimeSeconds;

        // verific daca s-au atins marginile hartii
        if ((asteroid.x >= 100 && asteroid.vector_viteza[0] > 0) ||
            (asteroid.x <= -100 && asteroid.vector_viteza[0] < 0))
            asteroid.vector_viteza[0] *= -1;
        if ((asteroid.y >= 10 && asteroid.vector_viteza[1] > 0) ||
            (asteroid.y <= -10 && asteroid.vector_viteza[1] < 0))
            asteroid.vector_viteza[1] *= -1;
        if ((asteroid.z >= 100 && asteroid.vector_viteza[2] > 0) ||
            (asteroid.z <= -100 && asteroid.vector_viteza[2] < 0))
            asteroid.vector_viteza[2] *= -1;

        modelMatrix = glm::mat4(1);
        //modelMatrix = glm::rotate(modelMatrix, RADIANS(planeta.unghi), glm::vec3(0, 1, 0));
        modelMatrix = glm::translate(modelMatrix, glm::vec3(asteroid.x, asteroid.y, asteroid.z));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(asteroid.dim));
        RenderMesh(meshes["sphere"], shaders["Color"], glm::vec3(asteroid.R, asteroid.G, asteroid.B), modelMatrix);

    }


    for (Planeta& nava_autonoma : backend.nave_autonome) {
        nava_autonoma.x += nava_autonoma.vector_viteza[0] * deltaTimeSeconds;
        //nava_autonoma.y += nava_autonoma.vector_viteza[1] * deltaTimeSeconds;
        nava_autonoma.z += nava_autonoma.vector_viteza[2] * deltaTimeSeconds;

        // verific daca s-au atins marginile hartii
        if ((nava_autonoma.x >= 100 && nava_autonoma.vector_viteza[0] > 0) ||
            (nava_autonoma.x <= -100 && nava_autonoma.vector_viteza[0] < 0))
            nava_autonoma.vector_viteza[0] *= -1;
        //if ((nava_autonoma.y >= 100 && nava_autonoma.vector_viteza[1] > 0) ||
        //    (nava_autonoma.y <= -100 && nava_autonoma.vector_viteza[1] < 0))
        //    nava_autonoma.vector_viteza[1] *= -1;
        if ((nava_autonoma.z >= 100 && nava_autonoma.vector_viteza[2] > 0) ||
            (nava_autonoma.z <= -100 && nava_autonoma.vector_viteza[2] < 0))
            nava_autonoma.vector_viteza[2] *= -1;

        deseneaza_racheta(glm::vec3(nava_autonoma.x, nava_autonoma.y, nava_autonoma.z), 
            nava_autonoma.vector_viteza, nava_autonoma.R, nava_autonoma.G, nava_autonoma.B);

    }


    for (Planeta& proiectil : backend.proiectile) {
        proiectil.x += proiectil.vector_viteza[0] * deltaTimeSeconds;
        proiectil.y += proiectil.vector_viteza[1] * deltaTimeSeconds;
        proiectil.z += proiectil.vector_viteza[2] * deltaTimeSeconds;
        proiectil.timp_ramas -= deltaTimeSeconds;
        modelMatrix = glm::mat4(1);
        //modelMatrix = glm::rotate(modelMatrix, RADIANS(planeta.unghi), glm::vec3(0, 1, 0));
        modelMatrix = glm::translate(modelMatrix, glm::vec3(proiectil.x, proiectil.y, proiectil.z));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(proiectil.dim));
        RenderMesh(meshes["sphere"], shaders["Color"], glm::vec3(proiectil.R, proiectil.G, proiectil.B), modelMatrix);

    }



    deseneaza_racheta(glm::vec3(0, 0, 20), glm::vec3(1, 0, 1), 1, 0, 0);
    

    // Render the camera target. This is useful for understanding where
    // the rotation point is, when moving in third-person camera mode.
    //if (renderCameraTarget)
    //{
        deseneaza_racheta(pozitia_rachetei, camera->forward, 1, 0, 0);
    //}


}


void Tema2::FrameEnd()
{
    DrawCoordinateSystem(camera->GetViewMatrix(), projectionMatrix);
}


void Tema2::RenderMesh(Mesh * mesh, Shader * shader, glm::vec3 color, const glm::mat4 & modelMatrix)
{
    if (!mesh || !shader || !shader->program)
        return;

    // Render an object using the specified shader and the specified position
    shader->Use();
    glUniform3f(shader->GetUniformLocation("color"), color[0], color[1], color[2]);
    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(camera->GetViewMatrix()));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    mesh->Render();
}




/*
 *  These are callback functions. To find more about callbacks and
 *  how they behave, see `input_controller.h`.
 */


void Tema2::OnInputUpdate(float deltaTime, int mods)
{
    
        float cameraSpeed = 3.0f;

        if (window->KeyHold(GLFW_KEY_W)) {
            // TODO(student): Translate the camera forward
            camera->MoveForward(deltaTime * 30);
        }

        if (window->KeyHold(GLFW_KEY_Q)) {
            // TODO(student): Translate the camera to the left
            camera->TranslateRight(deltaTime * -5);
        }

        if (window->KeyHold(GLFW_KEY_S)) {
            // TODO(student): Translate the camera backward
            camera->MoveForward(deltaTime * (- 5));
        }

        if (window->KeyHold(GLFW_KEY_E)) {
            // TODO(student): Translate the camera to the right
            camera->TranslateRight(deltaTime * 5);
        }

        if (window->KeyHold(GLFW_KEY_LEFT_SHIFT)) {
            // TODO(student): Translate the camera downward
            camera->TranslateUpward(deltaTime * -30);
        }

        if (window->KeyHold(GLFW_KEY_Z)) {
            // TODO(student): Translate the camera upward
            camera->TranslateUpward(deltaTime * 30);
        }


        //if (window->KeyHold(GLFW_KEY_A)) {
        //    // TODO(student): Rotate the camera in first-person mode around
        //    // OX and OY using `deltaX` and `deltaY`. Use the sensitivity
        //    // variables for setting up the rotation speed.
        //    //camera->RotateFirstPerson_OX(deltaY * sensivityOX * -10);
        //    camera->RotateFirstPerson_OY(deltaTime * -10);
        //}
        //if (window->KeyHold(GLFW_KEY_D)) {
        //    // TODO(student): Rotate the camera in first-person mode around
        //    // OX and OY using `deltaX` and `deltaY`. Use the sensitivity
        //    // variables for setting up the rotation speed.
        //    //camera->RotateFirstPerson_OX(deltaY * sensivityOX * -10);
        //    camera->RotateFirstPerson_OY(deltaTime * 10);
        //}


        if (window->KeyHold(GLFW_KEY_A)) {
            // TODO(student): Rotate the camera in first-person mode around
            // OX and OY using `deltaX` and `deltaY`. Use the sensitivity
            // variables for setting up the rotation speed.
            //camera->RotateFirstPerson_OX(deltaY * sensivityOX * -10);
            camera->RotateThirdPerson_OY(deltaTime * 5);
        }
        if (window->KeyHold(GLFW_KEY_D)) {
            // TODO(student): Rotate the camera in first-person mode around
            // OX and OY using `deltaX` and `deltaY`. Use the sensitivity
            // variables for setting up the rotation speed.
            //camera->RotateFirstPerson_OX(deltaY * sensivityOX * -10);
            camera->RotateThirdPerson_OY(deltaTime * -5);
        }

        //if (window->GetSpecialKeyState() & GLFW_MOD_CONTROL) {
        //    renderCameraTarget = true;
        //    // TODO(student): Rotate the camera in third-person mode around
        //    // OX and OY using `deltaX` and `deltaY`. Use the sensitivity
        //    // variables for setting up the rotation speed.
        //    camera->RotateThirdPerson_OX(deltaY * sensivityOX * -10);
        //    camera->RotateThirdPerson_OY(deltaX * sensivityOY * -10);

        //}




    // TODO(student): Change projection parameters. Declare any extra
    // variables you might need in the class header. Inspect this file
    // for any hardcoded projection arguments (can you find any?) and
    // replace them with those extra variables.
    if (window->KeyHold(GLFW_KEY_K)) {
        // TODO(student): Translate the camera upward
        fov += deltaTime * 2;
        projectionMatrix = glm::perspective(fov, window->props.aspectRatio, 0.01f, 200.0f);

    }
    if (window->KeyHold(GLFW_KEY_I)) {
        // TODO(student): Translate the camera upward
        fov -= deltaTime * 2;
        projectionMatrix = glm::perspective(fov, window->props.aspectRatio, 0.01f, 200.0f);
    }



    if (window->KeyHold(GLFW_KEY_J)) {
        // TODO(student): Translate the camera upward
        length += deltaTime * 3;
        height = length / 2;
        projectionMatrix = glm::ortho(-length, length, -height, height, 0.01f, 200.0f);

    }
    if (window->KeyHold(GLFW_KEY_L)) {
        // TODO(student): Translate the camera upward
        length -= deltaTime * 3;
        height = length / 2;
        projectionMatrix = glm::ortho(-length, length, -height, height, 0.01f, 200.0f);
    }


}


void Tema2::OnKeyPress(int key, int mods)
{
    // Add key press event
    if (key == GLFW_KEY_T)
    {
        renderCameraTarget = !renderCameraTarget;
    }

    //glm::mat4 Projection = 
    // TODO(student): Switch projections
    if (key == GLFW_KEY_O)
    {
        //renderCameraTarget = !renderCameraTarget;
        projectionMatrix = glm::ortho(-length, length, -height, height, 0.01f, 200.0f);
        // -10, 10, -4, 4

    }
    if (key == GLFW_KEY_P)
    {
        //renderCameraTarget = !renderCameraTarget;
        projectionMatrix = glm::perspective(fov, window->props.aspectRatio, 0.01f, 200.0f);
        //glm::mat4 Projection = glm::perspective(float fov, float aspect, float zNear, float zFar);

    }



}


void Tema2::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void Tema2::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event

    if (window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT))
    {
        float sensivityOX = 0.001f;
        float sensivityOY = 0.001f;

        if (window->GetSpecialKeyState() == 0) {
            renderCameraTarget = false;
            // TODO(student): Rotate the camera in first-person mode around
            // OX and OY using `deltaX` and `deltaY`. Use the sensitivity
            // variables for setting up the rotation speed.
            camera->RotateFirstPerson_OX(deltaY * sensivityOX * - 10);
            camera->RotateFirstPerson_OY(deltaX * sensivityOY * - 10);

        }

        if (window->GetSpecialKeyState() & GLFW_MOD_CONTROL) {
            renderCameraTarget = true;
            // TODO(student): Rotate the camera in third-person mode around
            // OX and OY using `deltaX` and `deltaY`. Use the sensitivity
            // variables for setting up the rotation speed.
            camera->RotateThirdPerson_OX(deltaY * sensivityOX * -10);
            camera->RotateThirdPerson_OY(deltaX * sensivityOY * -10);

        }
    }
}


void Tema2::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
    //if (button == GLFW_MOUSE_BUTTON_LEFT) {
        Planeta proiectil = *new Planeta(camera->GetTargetPosition() + camera->forward * glm::vec3(4) - camera->up * glm::vec3(2),
            camera->forward);
        backend.proiectile.push_back(proiectil);
    //}

}


void Tema2::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
}


void Tema2::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Tema2::OnWindowResize(int width, int height)
{
}


void Tema2::deseneaza_racheta(glm::vec3 position, glm::vec3 orientation, float R, float G, float B) {

    glm::mat4 modelMatrix;

    // by default, racheta e orientata paralel cu axa Ox
    // calculez unghiul dintre vectorul de orientare si axa Ox
    float unghi = acos(orientation[0] /
        sqrt(orientation[0] * orientation[0] +
            orientation[1] * orientation[1] +
            orientation[2] * orientation[2]));
    // pur si simplu am vazut ca daca ma puneam astfel incat componenta pe Oz e pozitiva
    // racheta era invers fata de cum trebuia sa fie, asa ca am intors-o invers
    if (orientation[2] > 0)
        unghi *= -1;

    // desenez racheta
    // corpul
    modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, position);
    modelMatrix = glm::rotate(modelMatrix, unghi, glm::vec3(0, 1, 0));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(3, 0.5, 1.2));
    RenderMesh(meshes["box"], shaders["Color"], glm::vec3(0.3, 0.4, 0.6), modelMatrix);

    // cockpit
    modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, position);
    modelMatrix = glm::rotate(modelMatrix, unghi, glm::vec3(0, 1, 0));
    modelMatrix = glm::translate(modelMatrix, glm::vec3(0.7, 0.3, 0));
    RenderMesh(meshes["sphere"], shaders["Color"], glm::vec3(0.2, 0.8, 1), modelMatrix);


    // propulsoare
    modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, position);
    modelMatrix = glm::rotate(modelMatrix, unghi, glm::vec3(0, 1, 0));
    modelMatrix = glm::translate(modelMatrix, glm::vec3(-2.2, 0.1, -0.3));
    modelMatrix = glm::rotate(modelMatrix, RADIANS(90.0f), glm::vec3(0, 1, 0));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(0.15, 0.15, 0.4));
    RenderMesh(meshes["con"], shaders["VertexColor"], glm::vec3(0, 0, 0), modelMatrix);
    modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, position);
    modelMatrix = glm::rotate(modelMatrix, unghi, glm::vec3(0, 1, 0));
    modelMatrix = glm::translate(modelMatrix, glm::vec3(-2.2, 0.1, 0.3));
    modelMatrix = glm::rotate(modelMatrix, RADIANS(90.0f), glm::vec3(0, 1, 0));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(0.15, 0.15, 0.4));
    RenderMesh(meshes["con"], shaders["VertexColor"], glm::vec3(0, 0, 0), modelMatrix);

    // aripi
    modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, position);
    modelMatrix = glm::rotate(modelMatrix, unghi, glm::vec3(0, 1, 0));
    modelMatrix = glm::translate(modelMatrix, glm::vec3(-1.4, 0.1, 0));
    modelMatrix = glm::rotate(modelMatrix, RADIANS(90.0f), glm::vec3(1, 0, 0));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(1, 1, 0.1));
    RenderMesh(meshes["prisma_triunghiulara"], shaders["VertexColor"], glm::vec3(0, 0, 0), modelMatrix);
    modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, position);
    modelMatrix = glm::rotate(modelMatrix, unghi, glm::vec3(0, 1, 0));
    modelMatrix = glm::translate(modelMatrix, glm::vec3(-1.4, 0, 0));
    modelMatrix = glm::rotate(modelMatrix, RADIANS(-90.0f), glm::vec3(1, 0, 0));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(1, 1, 0.1));
    RenderMesh(meshes["prisma_triunghiulara"], shaders["VertexColor"], glm::vec3(0, 0, 0), modelMatrix);

}
