#include "lab_m1/Tema1/Tema1.h"
#include "Backend.h"

#include <vector>
#include <iostream>

#include "lab_m1/Tema1/transform2D.h"
#include "lab_m1/Tema1/desene.h"

using namespace std;
using namespace m1;
using namespace desene;


/*
 *  To find out more about `FrameStart`, `Update`, `FrameEnd`
 *  and the order in which they are called, see `world.cpp`.
 */


Tema1::Tema1()
{
}


Tema1::~Tema1()
{
}


void Tema1::Init()
{
    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);


    selected_table = -1;
    selected = -1;

    mijlocX = window->GetResolution().x / 2.0;

    y_player_hand = 110;
    y_computer_hand = 500;

    x_min_player = window->GetResolution().x / 10;
    x_max_player = x_min_player * 9;
    
    y_min_player = window->GetResolution().y / 6 * 2;
    y_max_player = window->GetResolution().y / 6 * 3;

    

    glm::vec3 default_corner = glm::vec3(0, 0, 0);
    glm::vec3 player_table_pos = glm::vec3(x_min_player, y_min_player, 0);
    glm::vec3 computer_table_pos = glm::vec3(x_min_player, y_max_player, 0);


    Mesh* timer_fundal = desene::CreateRectangle("timer_fundal", default_corner,
        latime_carte * 0.5, lungime_carte, glm::vec3(1, 0.1, 0), true);
    AddMeshToList(timer_fundal);
    Mesh* timer = desene::CreateRectangle("timer", default_corner,
        latime_carte * 0.5, lungime_carte, glm::vec3(0.1, 1, 0), true);
    AddMeshToList(timer);


    Mesh* trunchi_sageata = desene::CreateRectangle("trunchi_sageata", default_corner,
        latime_carte * 0.2, lungime_carte * 0.5, glm::vec3(1, 0.1, 0), true);
    AddMeshToList(trunchi_sageata);
    Mesh* cap_sageata = desene::CreateTriangle("cap_sageata", default_corner,
        latime_carte * 0.2, glm::vec3(1, 0.1, 0), true);
    AddMeshToList(cap_sageata);

    Mesh* attack_charge = desene::CreateRectangle("attack_charge", default_corner,
        latime_carte * 1.1, lungime_carte * 1.1, glm::vec3(1, 0.7, 0.4), true);
    AddMeshToList(attack_charge);

    Mesh* end_round_button = desene::CreateRectangle("end_round_button", default_corner,
        100, 100, glm::vec3(0, 0.5, 0), true);
    AddMeshToList(end_round_button);

    
    Mesh* life_unit = desene::Heart("life_unit", default_corner,
        latime_carte * 0.1, glm::vec3(0, 0.5, 0), true);
    AddMeshToList(life_unit);
    Mesh* attack_unit = desene::Sword("attack_unit", default_corner,
        latime_carte * 3, glm::vec3(1, 0, 0), true);
    AddMeshToList(attack_unit);
    Mesh* mana_unit_card = desene::Circle("mana_unit_card", default_corner,
        latime_carte * 0.06, glm::vec3(0.2, 0.6, 1), true);
    AddMeshToList(mana_unit_card);

    // as putea sa afisez mana separat daca nu mai incape pe carte
    Mesh* mana_unit = desene::CreateRectangle("mana_unit", default_corner,
        latime_carte / 10, latime_carte / 10, glm::vec3(0.2, 0.6, 1), true);
    AddMeshToList(mana_unit);
    Mesh* mana_unit_used = desene::CreateRectangle("mana_unit_used", default_corner,
        latime_carte / 10, latime_carte / 10, glm::vec3(1, 1, 1), true);
    AddMeshToList(mana_unit_used);
    Mesh* mana_unit_blocked = desene::CreateRectangle("mana_unit_blocked", default_corner,
        latime_carte / 10, latime_carte / 10, glm::vec3(0, 0, 0), true);
    AddMeshToList(mana_unit_blocked);


    Mesh* player_table = desene::CreateRectangle("player_table", player_table_pos,
        x_max_player - x_min_player, y_max_player - y_min_player, glm::vec3(0, 0.7, 0), true);
    AddMeshToList(player_table);

    Mesh* computer_table = desene::CreateRectangle("computer_table", computer_table_pos, 
        x_max_player - x_min_player, y_max_player - y_min_player, glm::vec3(0.7, 0, 0), true);
    AddMeshToList(computer_table);

    // adaug cate un Mesh pentru fiecare tip de carte
    Mesh* carte1 = desene::Carte1("carte1", default_corner, true);
    AddMeshToList(carte1);
    Mesh* carte2 = desene::Carte2("carte2", default_corner, true);
    AddMeshToList(carte2);
    Mesh* carte3 = desene::Carte3("carte3", default_corner, true);
    AddMeshToList(carte3);
    Mesh* carte4 = desene::Carte4("carte4", default_corner, true);
    AddMeshToList(carte4);
    Mesh* carte5 = desene::Carte5("carte5", default_corner, true);
    AddMeshToList(carte5);
    Mesh* carte6 = desene::Carte6("carte6", default_corner, true);
    AddMeshToList(carte6);
    Mesh* carte7 = desene::Carte7("carte7", default_corner, true);
    AddMeshToList(carte7);
    Mesh* carte8 = desene::Carte8("carte8", default_corner, true);
    AddMeshToList(carte8);
    Mesh* carte9 = desene::Carte9("carte9", default_corner, true);
    AddMeshToList(carte9);

    Mesh* carte_intoarsa = desene::CreateRectangle("carte_intoarsa", default_corner, desene::latime_carte, desene::lungime_carte, glm::vec3(0.4, 0.4, 0.4), true);
    AddMeshToList(carte_intoarsa);

}


void Tema1::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(0, 0.3, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);
}


void Tema1::Update(float deltaTimeSeconds)
{
    if (backend.joc_incheiat) {
        // desen de finalizare a jocului
        if (backend.castigator == 0) {
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(window->GetResolution().x / 2, 100);
            modelMatrix *= transform2D::Rotate(3.14 / 4);
            modelMatrix *= transform2D::Scale(2, 3.5);
            RenderMesh2D(meshes["timer"], shaders["VertexColor"], modelMatrix);
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(window->GetResolution().x / 2, 100);
            modelMatrix *= transform2D::Rotate(-3.14 / 4);
            modelMatrix *= transform2D::Scale(2, 3.5);
            RenderMesh2D(meshes["timer"], shaders["VertexColor"], modelMatrix);
        }
        else
        {
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(window->GetResolution().x / 2 + 150, 100);
            modelMatrix *= transform2D::Rotate(3.14 / 4);
            modelMatrix *= transform2D::Scale(2, 4);
            RenderMesh2D(meshes["timer_fundal"], shaders["VertexColor"], modelMatrix);
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(window->GetResolution().x / 2 - 130, 140);
            modelMatrix *= transform2D::Rotate(-3.14 / 4);
            modelMatrix *= transform2D::Scale(2, 4);
            RenderMesh2D(meshes["timer_fundal"], shaders["VertexColor"], modelMatrix);
        }

        return;
    }

    // primul frame are un deltaTime prea mare de 0.5 si lanseaza toate cartile spre stanga
    if (deltaTimeSeconds > 0.1)
        deltaTimeSeconds = 0.01;

    // chestia pe care o afisezi aici prima va ramane in prim plan

    // desenez sageata
    float x_sageata, y_sageata = y_max_player - lungime_carte / 8;
    if (selected_table != -1) {

        x_sageata = mijlocX - (backend.player_table.size() / 2.0 - selected_table) * (latime_carte * 1.4);
        x_sageata -= 0.5 * latime_carte;
        float lungime = sqrt((selectedY + 20 - y_sageata) * (selectedY + 20 - y_sageata) +
                            (selectedX + 20 - x_sageata) * (selectedX + 20 - x_sageata));
        float unghi = atan(((selectedY + 20) - y_sageata) / ((selectedX + 20) - x_sageata));
        float inverted;
        if (selectedX + 20 >= x_sageata)
            inverted = 3.14;
        else
            inverted = 0;

        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(x_sageata, y_sageata);
        modelMatrix *= transform2D::Translate(latime_carte * 0.1, 0);
        modelMatrix *= transform2D::Rotate(unghi + 3.14 / 2 + inverted);
        modelMatrix *= transform2D::Scale(1, lungime / (lungime_carte * 0.5));
        modelMatrix *= transform2D::Translate(- latime_carte * 0.1, 0);
        RenderMesh2D(meshes["trunchi_sageata"], shaders["VertexColor"], modelMatrix);

        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(x_sageata, y_sageata);
        // il rotesc apoi il pun inapoi
        modelMatrix *= transform2D::Translate(latime_carte * 0.1, 0);
        modelMatrix *= transform2D::Rotate(unghi + 3.14 / 2 + inverted);
        // il pun pe pozitia de la capatul trunchiului inainte sa il rotesc
        modelMatrix *= transform2D::Translate(0, lungime);
        modelMatrix *= transform2D::Translate(-latime_carte * 0.1, 0);
        // il fac mai mare
        modelMatrix *= transform2D::Translate(latime_carte * 0.1, latime_carte * 0.05);
        modelMatrix *= transform2D::Scale(3, 5);
        modelMatrix *= transform2D::Translate(-latime_carte * 0.1, -latime_carte * 0.05);
        RenderMesh2D(meshes["cap_sageata"], shaders["VertexColor"], modelMatrix);
    }


    // afisez player hand
    int x;
    x = mijlocX - (backend.player_hand.size() / 2.0) * (latime_carte * 1.4);
    // folosesc variabilla asta la button press
    x_player_hand = x;

    // distanta dintre oricare doua carti va fi de latime_carte * 1.4
    // asta e un offset pentru ca eu aloc blocului alea mari de latime x 1.4
    // iar prima carte s-ar desenea fix in stanga blocului fara acest offset
    // si toate celelalte
    x += latime_carte * 0.2;
    int i = 0;

    for (Carte &carte : backend.player_hand) {
        modelMatrix = glm::mat3(1);
        i ++;

        if (selected == i) {
            // urmareste mouseul
            modelMatrix *= transform2D::Translate(selectedX, selectedY);

            // fa-o putin mai mare
            modelMatrix *= transform2D::Translate(-latime_carte / 2, -lungime_carte / 2);
            modelMatrix *= transform2D::Scale(1.3, 1.3);
            modelMatrix *= transform2D::Translate(latime_carte / 2, lungime_carte / 2);
        }
        else {
            if (abs(carte.x - x) > 5 || abs(carte.y - y_player_hand) > 5) {
                carte.x -= (carte.x - x) * deltaTimeSeconds * 7 ;
                carte.y -= (carte.y - y_player_hand) * deltaTimeSeconds * 7;

                modelMatrix *= transform2D::Translate(carte.x, carte.y);
            }
            else {
                modelMatrix *= transform2D::Translate(x, y_player_hand);
                carte.x = x;
                carte.y = y_player_hand;
            }
        }
        // efect de hover
        if (selected != i && logic_mouse_x > x && logic_mouse_x < x + latime_carte * 1.4 &&
            logic_mouse_y > y_player_hand && logic_mouse_y < y_player_hand + lungime_carte) {
            modelMatrix *= transform2D::Translate(-latime_carte / 2, -lungime_carte / 2);
            modelMatrix *= transform2D::Scale(1.05, 1.05);
            modelMatrix *= transform2D::Translate(latime_carte / 2, lungime_carte / 2);
        }


        // unitatile de viata si atac
        glm::mat3 modelMatrixUnits;
        int line = 0, column = 0;
        for (int unitate = 0; unitate < carte.attack; unitate++) {
            if (unitate % 6 == 0)
                line += lungime_carte * 0.1;
            column = unitate % 6;
            modelMatrixUnits = modelMatrix;
            modelMatrixUnits *= transform2D::Translate(
                latime_carte * 0.08 + column * latime_carte * 0.2,
                lungime_carte * 0.3 - line);
            RenderMesh2D(meshes["attack_unit"], shaders["VertexColor"], modelMatrixUnits);
        }
        line = 0, column = 0;
        for (int unitate = 0; unitate < carte.life; unitate++) {
            if (unitate % 4 == 0)
                line += lungime_carte * 0.18;
            column = unitate % 4;
            modelMatrixUnits = modelMatrix;
            modelMatrixUnits *= transform2D::Translate(
                latime_carte * 0.12 + column * latime_carte * 0.25,
                lungime_carte * 1.04 - line);
            RenderMesh2D(meshes["life_unit"], shaders["VertexColor"], modelMatrixUnits);
        }
        line = 0, column = 0;
        for (int unitate = 0; unitate < carte.mana; unitate++) {
            if (unitate % 6 == 0)
                line += lungime_carte * 0.1;
            column = unitate % 6;
            modelMatrixUnits = modelMatrix;
            modelMatrixUnits *= transform2D::Translate(
                latime_carte * 0.1 + column * latime_carte * 0.2,
                lungime_carte * 0.15 - line);
            RenderMesh2D(meshes["mana_unit_card"], shaders["VertexColor"], modelMatrixUnits);
        }


        // switch cu tipul cartii 
        switch (carte.tip) {
            case 1:
                RenderMesh2D(meshes["carte1"], shaders["VertexColor"], modelMatrix);
                break;
            case 2:
                RenderMesh2D(meshes["carte2"], shaders["VertexColor"], modelMatrix);
                break;
            case 3:
                RenderMesh2D(meshes["carte3"], shaders["VertexColor"], modelMatrix);
                break;
            case 4:
                RenderMesh2D(meshes["carte4"], shaders["VertexColor"], modelMatrix);
                break;
            case 5:
                RenderMesh2D(meshes["carte5"], shaders["VertexColor"], modelMatrix);
                break;
            case 6:
                RenderMesh2D(meshes["carte6"], shaders["VertexColor"], modelMatrix);
                break;
            case 7:
                RenderMesh2D(meshes["carte7"], shaders["VertexColor"], modelMatrix);
                break;
            case 8:
                RenderMesh2D(meshes["carte8"], shaders["VertexColor"], modelMatrix);
                break;
            case 9:
                RenderMesh2D(meshes["carte9"], shaders["VertexColor"], modelMatrix);
                break;
        }
        x += latime_carte * 1.4;
    }


    // desenez computer hand
    x = mijlocX - (backend.computer_hand.size() / 2.0) * (latime_carte * 1.4);
    x += latime_carte * 0.2;

    for (Carte &carte : backend.computer_hand) {
        modelMatrix = glm::mat3(1);

        if (abs(carte.x - x) > 5 || abs(carte.y - y_computer_hand) > 5) {
            carte.x -= (carte.x - x) * deltaTimeSeconds * 7;
            carte.y -= (carte.y - y_computer_hand) * deltaTimeSeconds * 7;

            modelMatrix *= transform2D::Translate(carte.x, carte.y);
        }
        else {
            modelMatrix *= transform2D::Translate(x, y_computer_hand);
            carte.x = x;
            carte.y = y_computer_hand;
        }

        RenderMesh2D(meshes["carte_intoarsa"], shaders["VertexColor"], modelMatrix);
        x += latime_carte * 1.4;
    }


    // desenez player table
    x = mijlocX - (backend.player_table.size() / 2.0) * (latime_carte * 1.4);
    x_first_card_player = x;
    x += latime_carte * 0.2;
    i = 0;
    for (Carte &carte : backend.player_table) {
        modelMatrix = glm::mat3(1);
        i++;
        //modelMatrix *= transform2D::Translate(x, y_min_player + 10);

        if (abs(carte.x - x) > 5 || abs(carte.y - (y_min_player + 10)) > 5) {
            carte.x -= (carte.x - x) * deltaTimeSeconds * 7;
            carte.y -= (carte.y - (y_min_player + 10)) * deltaTimeSeconds * 7;

            modelMatrix *= transform2D::Translate(carte.x, carte.y);
        }
        else {
            modelMatrix *= transform2D::Translate(x, (y_min_player + 10));
            carte.x = x;
            carte.y = (y_min_player + 10);
            if (carte.attack_shake > 0) {
                carte.x += 30 * (-1) * (carte.attack_shake % 2);
                carte.y += 30 * (-1) * (carte.attack_shake % 2);
                carte.attack_shake--;
            }
        }

        if (selected_table == i) {
            // fa-o putin mai mare
            modelMatrix *= transform2D::Translate(latime_carte / 2, lungime_carte / 2);
            modelMatrix *= transform2D::Scale(1.3, 1.3);
            modelMatrix *= transform2D::Translate(-latime_carte / 2, -lungime_carte / 2);
        }
        
        if (selected_table != i && logic_mouse_x > x && logic_mouse_x < x + latime_carte * 1.4 &&
            logic_mouse_y > y_min_player && logic_mouse_y < y_min_player + lungime_carte) {
            modelMatrix *= transform2D::Translate(-latime_carte / 2, -lungime_carte / 2);
            modelMatrix *= transform2D::Scale(1.05, 1.05);
            modelMatrix *= transform2D::Translate(latime_carte / 2, lungime_carte / 2);
        }

        // unitatile de viata si atac
        glm::mat3 modelMatrixUnits;
        int line = 0, column = 0;
        for (int unitate = 0; unitate < carte.attack; unitate++) {
            if (unitate % 6 == 0)
                line += lungime_carte * 0.1;
            column = unitate % 6;
            modelMatrixUnits = modelMatrix;
            modelMatrixUnits *= transform2D::Translate(
                latime_carte * 0.08 + column * latime_carte * 0.2,
                lungime_carte * 0.3 - line);
            RenderMesh2D(meshes["attack_unit"], shaders["VertexColor"], modelMatrixUnits);
        }
        line = 0, column = 0;
        for (int unitate = 0; unitate < carte.life; unitate++) {
            if (unitate % 4 == 0)
                line += lungime_carte * 0.18;
            column = unitate % 4;
            modelMatrixUnits = modelMatrix;
            modelMatrixUnits *= transform2D::Translate(
                latime_carte * 0.12 + column * latime_carte * 0.25,
                lungime_carte * 1.04 - line);
            RenderMesh2D(meshes["life_unit"], shaders["VertexColor"], modelMatrixUnits);
        }
        line = 0, column = 0;
        for (int unitate = 0; unitate < carte.mana; unitate++) {
            if (unitate % 6 == 0)
                line += lungime_carte * 0.1;
            column = unitate % 6;
            modelMatrixUnits = modelMatrix;
            modelMatrixUnits *= transform2D::Translate(
                latime_carte * 0.1 + column * latime_carte * 0.2,
                lungime_carte * 0.15 - line);
            RenderMesh2D(meshes["mana_unit_card"], shaders["VertexColor"], modelMatrixUnits);
        }

        // switch cu tipul cartii 
        switch (carte.tip) {
        case 1:
            RenderMesh2D(meshes["carte1"], shaders["VertexColor"], modelMatrix);
            break;
        case 2:
            RenderMesh2D(meshes["carte2"], shaders["VertexColor"], modelMatrix);
            break;
        case 3:
            RenderMesh2D(meshes["carte3"], shaders["VertexColor"], modelMatrix);
            break;
        case 4:
            RenderMesh2D(meshes["carte4"], shaders["VertexColor"], modelMatrix);
            break;
        case 5:
            RenderMesh2D(meshes["carte5"], shaders["VertexColor"], modelMatrix);
            break;
        case 6:
            RenderMesh2D(meshes["carte6"], shaders["VertexColor"], modelMatrix);
            break;
        case 7:
            RenderMesh2D(meshes["carte7"], shaders["VertexColor"], modelMatrix);
            break;
        case 8:
            RenderMesh2D(meshes["carte8"], shaders["VertexColor"], modelMatrix);
            break;
        case 9:
            RenderMesh2D(meshes["carte9"], shaders["VertexColor"], modelMatrix);
            break;
        }
        if (carte.attack_available) {
            modelMatrixUnits = modelMatrix;
            modelMatrixUnits *= transform2D::Translate(- latime_carte * 0.05, - lungime_carte * 0.05);
            RenderMesh2D(meshes["attack_charge"], shaders["VertexColor"], modelMatrixUnits);
        }
        x += latime_carte * 1.4;
    }


    // desenez computer table
    x = mijlocX - (backend.computer_table.size() / 2.0) * (latime_carte * 1.4);
    x_first_card_computer = x;
    x += latime_carte * 0.2;

    i = 0;
    for (Carte &carte : backend.computer_table) {
        modelMatrix = glm::mat3(1);
        i++;
        //modelMatrix *= transform2D::Translate(x, y_max_player  + 10);

        if (abs(carte.x - x) > 5 || abs(carte.y - (y_max_player + 10)) > 5) {
            carte.x -= (carte.x - x) * deltaTimeSeconds * 7;
            carte.y -= (carte.y - (y_max_player + 10)) * deltaTimeSeconds * 7;

            modelMatrix *= transform2D::Translate(carte.x, carte.y);
        }
        else {
            modelMatrix *= transform2D::Translate(x, (y_max_player + 10));
            carte.x = x;
            carte.y = (y_max_player + 10);
            if (carte.attack_shake > 0) {
                carte.x += 30 * (-1) * (carte.attack_shake % 2);
                carte.y += 30 * (-1) * (carte.attack_shake % 2);
                carte.attack_shake--;
            }
        }

        if (logic_mouse_x > x && logic_mouse_x < x + latime_carte * 1.4 &&
            logic_mouse_y > y_max_player && logic_mouse_y < y_max_player + lungime_carte) {
            modelMatrix *= transform2D::Translate(-latime_carte / 2, -lungime_carte / 2);
            modelMatrix *= transform2D::Scale(1.05, 1.05);
            modelMatrix *= transform2D::Translate(latime_carte / 2, lungime_carte / 2);
        }


        // unitatile de viata si atac
        glm::mat3 modelMatrixUnits;
        int line = 0, column = 0;
        for (int unitate = 0; unitate < carte.attack; unitate++) {
            if (unitate % 6 == 0)
                line += lungime_carte * 0.1;
            column = unitate % 6;
            modelMatrixUnits = modelMatrix;
            modelMatrixUnits *= transform2D::Translate(
                latime_carte * 0.08 + column * latime_carte * 0.2,
                lungime_carte * 0.3 - line);
            RenderMesh2D(meshes["attack_unit"], shaders["VertexColor"], modelMatrixUnits);
        }
        line = 0, column = 0;
        for (int unitate = 0; unitate < carte.life; unitate++) {
            if (unitate % 4 == 0)
                line += lungime_carte * 0.18;
            column = unitate % 4;
            modelMatrixUnits = modelMatrix;
            modelMatrixUnits *= transform2D::Translate(
                latime_carte * 0.12 + column * latime_carte * 0.25,
                lungime_carte * 1.04 - line);
            RenderMesh2D(meshes["life_unit"], shaders["VertexColor"], modelMatrixUnits);
        }
        line = 0, column = 0;
        for (int unitate = 0; unitate < carte.mana; unitate++) {
            if (unitate % 6 == 0)
                line += lungime_carte * 0.1;
            column = unitate % 6;
            modelMatrixUnits = modelMatrix;
            modelMatrixUnits *= transform2D::Translate(
                latime_carte * 0.1 + column * latime_carte * 0.2,
                lungime_carte * 0.15 - line);
            RenderMesh2D(meshes["mana_unit_card"], shaders["VertexColor"], modelMatrixUnits);
        }

        // switch cu tipul cartii 
        switch (carte.tip) {
        case 1:
            RenderMesh2D(meshes["carte1"], shaders["VertexColor"], modelMatrix);
            break;
        case 2:
            RenderMesh2D(meshes["carte2"], shaders["VertexColor"], modelMatrix);
            break;
        case 3:
            RenderMesh2D(meshes["carte3"], shaders["VertexColor"], modelMatrix);
            break;
        case 4:
            RenderMesh2D(meshes["carte4"], shaders["VertexColor"], modelMatrix);
            break;
        case 5:
            RenderMesh2D(meshes["carte5"], shaders["VertexColor"], modelMatrix);
            break;
        case 6:
            RenderMesh2D(meshes["carte6"], shaders["VertexColor"], modelMatrix);
            break;
        case 7:
            RenderMesh2D(meshes["carte7"], shaders["VertexColor"], modelMatrix);
            break;
        case 8:
            RenderMesh2D(meshes["carte8"], shaders["VertexColor"], modelMatrix);
            break;
        case 9:
            RenderMesh2D(meshes["carte9"], shaders["VertexColor"], modelMatrix);
            break;
        }
        x += latime_carte * 1.4;
    }

    // stack-urile intoarse cu fata in jos
    if (backend.player_stack.size() > 0) {
        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(x_player_stack, y_player_stack);
        RenderMesh2D(meshes["carte_intoarsa"], shaders["VertexColor"], modelMatrix);
    }
    if (backend.computer_stack.size() > 0) {
        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(x_player_stack, y_computer_stack);
        RenderMesh2D(meshes["carte_intoarsa"], shaders["VertexColor"], modelMatrix);
    }


    // desenez unitatile de mana
    for (int j = 1; j <= 10; j++) {
        modelMatrix = glm::mat3(1);

        modelMatrix *= transform2D::Translate(j * (latime_carte / 5 + 10), 50);
        modelMatrix *= transform2D::Scale(2, 3);
        modelMatrix *= transform2D::Rotate(45);

        if (j <= backend.player_mana) {
            RenderMesh2D(meshes["mana_unit"], shaders["VertexColor"], modelMatrix);
            continue;
        }
        if (j > backend.player_mana && j <= backend.max_mana) {
            RenderMesh2D(meshes["mana_unit_used"], shaders["VertexColor"], modelMatrix);
        }
        if (j > backend.max_mana) {
            RenderMesh2D(meshes["mana_unit_blocked"], shaders["VertexColor"], modelMatrix);
        }
    }
    

    // desenez eroii
    // desenez erou player
    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(640 - latime_carte / 2, 10);
    glm::mat3 modelMatrixUnits;
    float line = 0, column = 0;
    for (int unitate = 0; unitate < backend.player_hero.life; unitate++) {
        if (unitate % 5 == 0 && unitate < 30)
            line += lungime_carte * 0.16;
        if (unitate < 30)
            column = unitate % 5;
        else
            column = unitate - 30 + 5;
        modelMatrixUnits = modelMatrix;
        modelMatrixUnits *= transform2D::Translate(
            latime_carte * 0.02 + column * latime_carte * 0.23,
            lungime_carte * 1.02 - line);
        RenderMesh2D(meshes["life_unit"], shaders["VertexColor"], modelMatrixUnits);
    }
    modelMatrix *= transform2D::Translate(latime_carte / 2, lungime_carte / 2);
    modelMatrix *= transform2D::Scale(1.2, 1.1);
    modelMatrix *= transform2D::Translate(-latime_carte / 2, -lungime_carte / 2);
    RenderMesh2D(meshes["carte1"], shaders["VertexColor"], modelMatrix);

    // desenez erou computer
    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(640 - latime_carte / 2, 620);
    line = 0, column = 0;
    for (int unitate = 0; unitate < backend.computer_hero.life; unitate++) {
        if (unitate % 5 == 0)
            line += lungime_carte * 0.16;
        column = unitate % 5;
        modelMatrixUnits = modelMatrix;
        modelMatrixUnits *= transform2D::Translate(
            latime_carte * 0.02 + column * latime_carte * 0.23,
            lungime_carte * 1.02 - line);
        RenderMesh2D(meshes["life_unit"], shaders["VertexColor"], modelMatrixUnits);
    }
    modelMatrix *= transform2D::Translate(latime_carte / 2, lungime_carte / 2);
    modelMatrix *= transform2D::Scale(1.2, 1.1);
    modelMatrix *= transform2D::Translate(-latime_carte / 2, -lungime_carte / 2);
    RenderMesh2D(meshes["carte1"], shaders["VertexColor"], modelMatrix);


    // afisare buton terminare runda
    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(1170, 280);
    RenderMesh2D(meshes["end_round_button"], shaders["VertexColor"], modelMatrix);

    // afisez timerul

    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(1230, 150);
    modelMatrix *= transform2D::Scale(1, backend.timp_ramas / 30);
    backend.timp_ramas -= deltaTimeSeconds;
    RenderMesh2D(meshes["timer"], shaders["VertexColor"], modelMatrix);

    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(1230, 150);
    RenderMesh2D(meshes["timer_fundal"], shaders["VertexColor"], modelMatrix);

    // afisare tabla
    modelMatrix = glm::mat3(1);
    RenderMesh2D(meshes["player_table"], shaders["VertexColor"], modelMatrix);
    RenderMesh2D(meshes["computer_table"], shaders["VertexColor"], modelMatrix);
    
    // daca s-a terminat timerul trece automat la urmatoarea runda
    if (backend.timp_ramas <= 0)
        backend.next_round();

}


void Tema1::FrameEnd()
{
}


/*
 *  These are callback functions. To find more about callbacks and
 *  how they behave, see `input_controller.h`.
 */


void Tema1::OnInputUpdate(float deltaTime, int mods)
{

    // masina
    //if (window->KeyHold(GLFW_KEY_D)) {
    //    unghi_masina -= deltaTime * 2;
    //}
}


void Tema1::OnKeyPress(int key, int mods)
{
    // Add key press event
}


void Tema1::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event

    // cand modific marimea ecranului se modifica si marimea cartilor 
    // (se modifica doa vizual, nu si logic)
    // selectedX si selectetY ar trebui sa fie un fel de coordonate logice
    // care trebuie sa se incadreze in ecranul "logic" default (1280, 720)
    // iar redimensionarea aia automata a ecranului (pe care nu o fac eu)
    // se va ocupa sa deseneze bine cartea

    selectedX = mouseX * 1280 / window->GetResolution().x 
        - (latime_carte * window->GetResolution().x / 1280) / 2;
    selectedY = - mouseY * 720 / window->GetResolution().y + 720
        - (lungime_carte * window->GetResolution().y / 720) / 2;
    cout << mouseX << " " << mouseY << "\n";

    logic_mouse_x = selectedX = mouseX * 1280 / window->GetResolution().x;
    logic_mouse_y = -mouseY * 720 / window->GetResolution().y + 720;

}


void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event

	// daca apas pe butonul de terminare runda
    if (window->GetResolution().y - mouseY < 380 * window->GetResolution().y / 720 &&
        window->GetResolution().y - mouseY > 280 * window->GetResolution().y / 720 &&
        mouseX > 1170 * window->GetResolution().x / 1280 && 
        mouseX < 1270 * window->GetResolution().x / 1280) {

        backend.next_round();
    }


    // daca am selectat anterior o carte de pe player table
    // verific daca am atacat ceva
    int selected_computer_table = -1;
    if (selected_table != -1) {
        // verific daca am atacat ceva din computer table
        if (window->GetResolution().y - mouseY < (y_max_player + (y_max_player - y_min_player)) * window->GetResolution().y / 720 &&
            window->GetResolution().y - mouseY > y_max_player * window->GetResolution().y / 720 &&
            mouseX > x_min_player * window->GetResolution().x / 1280 &&
            mouseX < (x_first_card_computer + latime_carte * 1.4 * backend.computer_table.size()) *
            window->GetResolution().x / 1280) {

            selected_computer_table = (backend.computer_table.size() / 2.0) -
                (window->GetResolution().x / 2.0 - mouseX) /
                (latime_carte * 1.4 * window->GetResolution().x / 1280);
            selected_computer_table++;

            backend.attack(selected_table, selected_computer_table);
        }

        // verific daca am atacat eroul inamicului
        // 640 - latime_carte / 2, 620
        if (window->GetResolution().y - mouseY < (620 + lungime_carte) * window->GetResolution().y / 720 &&
            window->GetResolution().y - mouseY > 620 * window->GetResolution().y / 720 &&
            mouseX > (640 - latime_carte / 2) * window->GetResolution().x / 1280 &&
            mouseX < (640 + latime_carte / 2) * window->GetResolution().x / 1280) {

            cout << "erou atacat" << "\n";
            backend.attack_computer_hero(selected_table);
        }
    }

    // verific daca am selectat ceva din player hand
    if (window->GetResolution().y - mouseY < 
        lungime_carte * window->GetResolution().y / 720 + y_player_hand &&
        window->GetResolution().y - mouseY > y_player_hand * window->GetResolution().y / 720 &&
        mouseX > x_player_hand * window->GetResolution().x / 1280 &&
        mouseX < (x_player_hand + latime_carte * 1.4 * backend.player_hand.size()) * 
        window->GetResolution().x / 1280) {
        // asta e pozitia logica pe care o va avea cartea cu indexul i:
        // x_i = mijlocX - (backend.player_hand.size() / 2.0 - i) * (latime_carte * 1.4);
        // i = backend.player_hand.size() / 2.0 - (mijlocX - x_i) / (latime_carte * 1.4);
        // dar cand maresc ecranul dimensiunile cartii se modifica
        selected = (backend.player_hand.size() / 2.0) - 
            (window->GetResolution().x / 2.0 - mouseX) / 
            (latime_carte * 1.4 * window->GetResolution().x / 1280);
        selected++;
    }
    else
        selected = -1;


    // verific daca am selectat ceva de pe player table
    if (window->GetResolution().y - mouseY < y_max_player * window->GetResolution().y / 720 &&
        window->GetResolution().y - mouseY > y_min_player * window->GetResolution().y / 720 &&
        mouseX > x_first_card_player * window->GetResolution().x / 1280 &&
        mouseX < (x_first_card_player + latime_carte * 1.4 * backend.player_table.size()) *
        window->GetResolution().x / 1280) {
        
        selected_table = (backend.player_table.size() / 2.0) -
            (window->GetResolution().x / 2.0 - mouseX) /
            (latime_carte * 1.4 * window->GetResolution().x / 1280);
        selected_table++;
    }
    else
        selected_table = -1;


    cout << "selected_computer_table = " << selected_computer_table << "\n";
    cout << "selected_table = " << selected_table << "\n";
    cout << "selected = " << selected << "\n";
    //cout << window->GetResolution().x << " " << window->GetResolution().y << "\n";
    cout << mouseX << " " << mouseY << "\n";
}


void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
    
    // daca nu aveam nimic selectat
    if (selected <= 0)
        return;

    // pot sa pun maxim 12 carti pe tabla
    if (backend.player_table.size() > 11) {
        selected = -1;
        return;
    }

    // daca nu am destula mana ca sa pun cartea
    if (backend.player_hand.at(selected - 1).mana > backend.player_mana) {
        backend.player_hand.at(selected - 1).x = selectedX;
        backend.player_hand.at(selected - 1).y = selectedY;
        selected = -1;
        return;
    }

    // pun jos o carte selectata
    if (mouseX < x_min_player * window->GetResolution().x / 1280 
        || mouseX > x_max_player * window->GetResolution().x / 1280 ||
        window->GetResolution().y - mouseY < y_min_player * window->GetResolution().y / 720 ||
        window->GetResolution().y - mouseY > y_max_player * window->GetResolution().y / 720) {
        // i-am dat drumul in exterior
        backend.player_hand.at(selected - 1).x = selectedX;
        backend.player_hand.at(selected - 1).y = selectedY;
    }
    else {
        // i-am dat drumul in interior
        // imi scade mana
        backend.player_mana -= backend.player_hand.at(selected - 1).mana;

        backend.player_hand.at(selected - 1).x = selectedX;
        backend.player_hand.at(selected - 1).y = selectedY;
        // daca cartea e tank
        if (backend.player_hand.at(selected - 1).tip == 8)
            backend.player_tank = backend.player_table.size();
        // daca cartea e Silence
        if (backend.player_hand.at(selected - 1).tip == 9)
            for (Carte& carte : backend.computer_table) {
                if (carte.tip == 6)
                    carte.tip = 5;
            }
            
        backend.player_table.push_back(backend.player_hand.at(selected - 1));
        backend.player_hand.erase(backend.player_hand.begin() + selected - 1);
    }

    
    selected = -1;

}


void Tema1::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Tema1::OnWindowResize(int width, int height)
{

}
