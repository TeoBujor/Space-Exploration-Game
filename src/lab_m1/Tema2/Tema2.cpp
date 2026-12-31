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
    camera->Set(glm::vec3(0, 2, 30), glm::vec3(0, 0, 20), glm::vec3(0, 1, 0));

   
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

    Mesh* inel = forme::Inel("inel", default_corner, 1.4, glm::vec3(1, 0.6, 0), true);
    AddMeshToList(inel);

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
    glm::vec3 pozitia_rachetei = camera->position + camera->forward * glm::vec3(7) - camera->up * glm::vec3(2);
    //camera->position()
    backend.rezolva_coliziuni(pozitia_rachetei, camera->position);

    glm::mat4 modelMatrix, modelMatrixSateliti, modelMatrixAux, modelMatrixInel;
    int i;

    // desenez tepii soarelui
    for (i = 0; i < 360; i += 10) {
        modelMatrix = glm::mat4(1);
        modelMatrix = glm::rotate(modelMatrix, RADIANS(i + backend.planete.front().unghi), glm::vec3(0, 1, 0));
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, 0, 6));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.15, 0.15, 0.4));
        RenderMesh(meshes["con"], shaders["Color"], glm::vec3(1, 0.6, 0), modelMatrix);
    }

    for (Planeta &planeta : backend.planete) {
        planeta.unghi += planeta.viteza * deltaTimeSeconds;
        modelMatrix = glm::mat4(1);
        modelMatrix = glm::rotate(modelMatrix, RADIANS(planeta.unghi), glm::vec3(0, 1, 0));
        modelMatrix = glm::translate(modelMatrix, glm::vec3(planeta.raza, 0, 0));
        modelMatrixAux = modelMatrix;
        modelMatrix = glm::scale(modelMatrix, glm::vec3(planeta.dim));
        RenderMesh(meshes["sphere"], shaders["Color"], glm::vec3(planeta.R, planeta.G, planeta.B), modelMatrix);

        // desenez inelul pentru a doua planeta
        if (planeta.inel == 2) {
            modelMatrixInel = modelMatrixAux;
            modelMatrixInel = glm::rotate(modelMatrixInel, RADIANS(70), glm::vec3(1, 0, 0));
            //modelMatrix = glm::translate(modelMatrix, glm::vec3(0, 0, 20));
            modelMatrixInel = glm::scale(modelMatrixInel, glm::vec3(1.4, 1.4, 1));
            RenderMesh(meshes["inel"], shaders["VertexColor"], glm::vec3(0, 0, 0), modelMatrixInel);
        }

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
        if ((asteroid.y >= 100 && asteroid.vector_viteza[1] > 0) ||
            (asteroid.y <= -100 && asteroid.vector_viteza[1] < 0))
            asteroid.vector_viteza[1] *= -1;
        if ((asteroid.z >= 100 && asteroid.vector_viteza[2] > 0) ||
            (asteroid.z <= -100 && asteroid.vector_viteza[2] < 0))
            asteroid.vector_viteza[2] *= -1;

        modelMatrix = glm::mat4(1);
        //modelMatrix = glm::rotate(modelMatrix, RADIANS(planeta.unghi), glm::vec3(0, 1, 0));
        modelMatrix = glm::translate(modelMatrix, glm::vec3(asteroid.x, asteroid.y, asteroid.z));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(asteroid.dim));
        RenderMesh(meshes["sphere"], shaders["Color"], glm::vec3(asteroid.R, asteroid.G, asteroid.B), modelMatrix);

        if (asteroid.distrus) {
            asteroid.dim -= asteroid.dim * 1.4 * deltaTimeSeconds;
            asteroid.timp_ramas -= deltaTimeSeconds;
        }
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
            nava_autonoma.vector_viteza, nava_autonoma.dim, nava_autonoma.R, nava_autonoma.G, nava_autonoma.B);

        if (nava_autonoma.distrus) {
            nava_autonoma.dim -= nava_autonoma.dim * 3 * deltaTimeSeconds;
            nava_autonoma.timp_ramas -= deltaTimeSeconds;
        }
    }


    for (Planeta& proiectil : backend.proiectile) {
        proiectil.x += proiectil.vector_viteza[0] * deltaTimeSeconds;
        proiectil.y += proiectil.vector_viteza[1] * deltaTimeSeconds;
        proiectil.z += proiectil.vector_viteza[2] * deltaTimeSeconds;
        proiectil.timp_ramas -= deltaTimeSeconds;
        modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, glm::vec3(proiectil.x, proiectil.y, proiectil.z));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(proiectil.dim));
        RenderMesh(meshes["sphere"], shaders["Color"], glm::vec3(proiectil.R, proiectil.G, proiectil.B), modelMatrix);

    }


    if (backend.viata_jucator > 0) {
        deseneaza_racheta(pozitia_rachetei, glm::vec3(camera->forward[0], 0, camera->forward[2]), 2.45, 1.0, 0.0, 0.0);

        //camera->MoveForward(deltaTimeSeconds * backend.viteza[0]);
        //camera->TranslateRight(deltaTimeSeconds * backend.viteza[1]);
        //camera->TranslateUpward(deltaTimeSeconds * backend.viteza[2]);

        camera->position += backend.viteza * deltaTimeSeconds;
        
        // deseneaza bara de viata
        modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, camera->position +
            camera->forward * glm::vec3(1) + 
            camera->up * glm::vec3(-0.451) +
            camera->right * glm::vec3(-0.93));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.02f, 0.2f, 0.02f));
        RenderMesh(meshes["box"], shaders["Color"], glm::vec3(1, 0, 0), modelMatrix);
        modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, camera->position +
            camera->forward * glm::vec3(1) +
            camera->up * glm::vec3(-0.45) - glm::vec3(0, 0.2 * (1 - backend.viata_jucator / 100.0) / 2, 0) +
            camera->right * glm::vec3(-0.93));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.025, 0.2 * backend.viata_jucator / 100.0, 0.025));
        RenderMesh(meshes["box"], shaders["Color"], glm::vec3(0, 1, 0), modelMatrix);
    }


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
    
        glm::vec3 acceleratie = glm::vec3(0, 0, 0);

        if (backend.viata_jucator > 0) {
            if (window->KeyHold(GLFW_KEY_W)) {
                // TODO(student): Translate the camera forward
                acceleratie += glm::vec3(1, 0, 0);
            }
            if (window->KeyHold(GLFW_KEY_S)) {
                // TODO(student): Translate the camera backward
                acceleratie += glm::vec3(-1, 0, 0);
            }
            if (window->KeyHold(GLFW_KEY_E)) {
                // TODO(student): Translate the camera to the right
                acceleratie += glm::vec3(0, 1, 0);
            }
            if (window->KeyHold(GLFW_KEY_Q)) {
                // TODO(student): Translate the camera to the left
                acceleratie += glm::vec3(0, -1, 0);
            }
            if (window->KeyHold(GLFW_KEY_LEFT_SHIFT)) {
                // TODO(student): Translate the camera downward
                acceleratie += glm::vec3(0, 0, 1);
            }
            if (window->KeyHold(GLFW_KEY_Z)) {
                // TODO(student): Translate the camera upward
                acceleratie += glm::vec3(0, 0, -1);
            }

            if (glm::length(acceleratie) > 0.0001f) {
                acceleratie = glm::normalize(acceleratie);
            }
            acceleratie = 
                glm::vec3(acceleratie[0]) * glm::normalize(glm::vec3(camera->forward[0], 0, camera->forward[2])) +
                glm::vec3(acceleratie[1]) * camera->right +
                glm::vec3(0, acceleratie[2], 0);

            int T_acceleratia_data_de_propulsoare = 20;
            backend.viteza += acceleratie * glm::vec3(T_acceleratia_data_de_propulsoare) * deltaTime;
            float viteza_maxima = 30;
            if (glm::length(backend.viteza) > viteza_maxima) {
                cout << "viteza = " << glm::length(backend.viteza) << "\n";
                backend.viteza = glm::normalize(backend.viteza) * viteza_maxima;
                cout << "viteza = " << glm::length(backend.viteza) << "\n";
            }

            float B_intensitatea_franarii = 25;
            if (window->KeyHold(GLFW_KEY_SPACE))
                if (B_intensitatea_franarii * deltaTime < glm::length(backend.viteza)) {
                    backend.viteza -= glm::normalize(backend.viteza) * B_intensitatea_franarii * deltaTime;
                    cout << "viteza = " << glm::length(backend.viteza) << "\n";
                }
                else {
                    backend.viteza *= 0;
                    cout << "viteza = " << glm::length(backend.viteza) << "\n";

                }
            if (window->KeyHold(GLFW_KEY_A)) {
                camera->RotateThirdPerson_OY(deltaTime * 2);
            }
            if (window->KeyHold(GLFW_KEY_D)) {
                camera->RotateThirdPerson_OY(deltaTime * -2);
            }
        }
        else
        {
            if (window->KeyHold(GLFW_KEY_W)) {
                // TODO(student): Translate the camera forward
                camera->MoveForward(deltaTime * 30);
            }
            if (window->KeyHold(GLFW_KEY_S)) {
                // TODO(student): Translate the camera backward
                camera->MoveForward(deltaTime * (- 30));
            }
            if (window->KeyHold(GLFW_KEY_E)) {
                // TODO(student): Translate the camera to the right
                camera->TranslateRight(deltaTime * 30);
            }
            if (window->KeyHold(GLFW_KEY_Q)) {
                // TODO(student): Translate the camera to the left
                camera->TranslateRight(deltaTime * -30);
            }
            if (window->KeyHold(GLFW_KEY_LEFT_SHIFT)) {
                // TODO(student): Translate the camera downward
                camera->TranslateUpward(deltaTime * 30);
            }
            if (window->KeyHold(GLFW_KEY_Z)) {
                // TODO(student): Translate the camera upward
                camera->TranslateUpward(deltaTime * -30);
            }
            if (window->KeyHold(GLFW_KEY_A)) {
                camera->RotateFirstPerson_OY(deltaTime * 2);
            }
            if (window->KeyHold(GLFW_KEY_D)) {
                camera->RotateFirstPerson_OY(deltaTime * -2);
            }
        }
}


void Tema2::OnKeyPress(int key, int mods)
{
    // Add key press event
    if (key == GLFW_KEY_SPACE && backend.viata_jucator > 0)
    {
        Planeta proiectil = *new Planeta(camera->position + camera->forward * glm::vec3(7 + 2.5) - camera->up * glm::vec3(2),
            glm::vec3(camera->forward[0], 0, camera->forward[2]));
        backend.proiectile.push_back(proiectil);
    }

    if (key == GLFW_KEY_R)
    {
        backend = *new Backend();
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
    if (backend.viata_jucator > 0) {
        Planeta proiectil = *new Planeta(camera->position + camera->forward * glm::vec3(7 + 2.5) - camera->up * glm::vec3(2),
            glm::vec3(camera->forward[0], 0, camera->forward[2]));
        backend.proiectile.push_back(proiectil);
    }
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


void Tema2::deseneaza_racheta(glm::vec3 position, glm::vec3 orientation, float dim, float R, float G, float B) {

    glm::mat4 modelMatrix, modelMatrixUniv;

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

    modelMatrixUniv = glm::mat4(1);
    modelMatrixUniv = glm::translate(modelMatrixUniv, position);
    modelMatrixUniv = glm::rotate(modelMatrixUniv, unghi, glm::vec3(0, 1, 0)); 

    // desenez racheta
    // corpul
    modelMatrix = modelMatrixUniv;
    modelMatrix = glm::scale(modelMatrix, glm::vec3(3, 0.5, 1.2));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(dim / 2.45, dim / 2.45, dim / 2.45));
    RenderMesh(meshes["box"], shaders["Color"], glm::vec3(0.3, 0.4, 0.6), modelMatrix);

    // cockpit
    modelMatrix = modelMatrixUniv;
    modelMatrix = glm::translate(modelMatrix, glm::vec3(0.7, 0.3, 0));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(dim / 2.45, dim / 2.45, dim / 2.45));
    RenderMesh(meshes["sphere"], shaders["Color"], glm::vec3(0.2, 0.8, 1), modelMatrix);


    // propulsoare
    modelMatrix = modelMatrixUniv;
    modelMatrix = glm::translate(modelMatrix, glm::vec3(-2.2, 0.1, -0.3));
    modelMatrix = glm::rotate(modelMatrix, RADIANS(90.0f), glm::vec3(0, 1, 0));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(0.15, 0.15, 0.4));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(dim / 2.45, dim / 2.45, dim / 2.45));
    RenderMesh(meshes["con"], shaders["VertexColor"], glm::vec3(0, 0, 0), modelMatrix);
    modelMatrix = modelMatrixUniv;
    modelMatrix = glm::translate(modelMatrix, glm::vec3(-2.2, 0.1, 0.3));
    modelMatrix = glm::rotate(modelMatrix, RADIANS(90.0f), glm::vec3(0, 1, 0));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(0.15, 0.15, 0.4));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(dim / 2.45, dim / 2.45, dim / 2.45));
    RenderMesh(meshes["con"], shaders["VertexColor"], glm::vec3(0, 0, 0), modelMatrix);

    // aripi
    modelMatrix = modelMatrixUniv;
    modelMatrix = glm::translate(modelMatrix, glm::vec3(-1.4, 0.1, 0));
    modelMatrix = glm::rotate(modelMatrix, RADIANS(90.0f), glm::vec3(1, 0, 0));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(1, 1, 0.1));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(dim / 2.45, dim / 2.45, dim / 2.45));
    RenderMesh(meshes["prisma_triunghiulara"], shaders["Color"], glm::vec3(R, G, B), modelMatrix);
    modelMatrix = modelMatrixUniv;
    modelMatrix = glm::translate(modelMatrix, glm::vec3(-1.4, 0, 0));
    modelMatrix = glm::rotate(modelMatrix, RADIANS(-90.0f), glm::vec3(1, 0, 0));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(1, 1, 0.1));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(dim / 2.45, dim / 2.45, dim / 2.45));
    RenderMesh(meshes["prisma_triunghiulara"], shaders["Color"], glm::vec3(R, G, B), modelMatrix);

}
