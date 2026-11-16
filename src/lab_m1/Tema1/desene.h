#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"


namespace desene
{

    

    static float latime_carte = 60;
    static float lungime_carte = 90;

    static int x_player_stack = 1280 - latime_carte - 10;
    static int y_player_stack = 10;
    static int y_computer_stack = 550;

    // mesh creation
    Mesh* Sword(const std::string& name, glm::vec3 leftBottomCorner, float parameter, glm::vec3 color, bool fill = false);
    Mesh* Heart(const std::string& name, glm::vec3 leftBottomCorner, float parameter, glm::vec3 color, bool fill = false);
    Mesh* Circle(const std::string& name, glm::vec3 leftBottomCorner, float parameter, glm::vec3 color, bool fill = false);
    
    Mesh* CreateSquare(const std::string& name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill = false);
    Mesh* CreateRectangle(const std::string& name, glm::vec3 leftBottomCorner, float length, float width, glm::vec3 color, bool fill = false);
    Mesh* CreateTriangle(const std::string& name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill = false);
    Mesh* Carte1(const std::string& name, glm::vec3 leftBottomCorner, bool fill = false);
    Mesh* Carte2(const std::string& name, glm::vec3 leftBottomCorner, bool fill = false);
    Mesh* Carte3(const std::string& name, glm::vec3 leftBottomCorner, bool fill = false);
    Mesh* Carte4(const std::string& name, glm::vec3 leftBottomCorner, bool fill = false);
    Mesh* Carte5(const std::string& name, glm::vec3 leftBottomCorner, bool fill = false);
    Mesh* Carte6(const std::string& name, glm::vec3 leftBottomCorner, bool fill = false);
    Mesh* Carte7(const std::string& name, glm::vec3 leftBottomCorner, bool fill = false);
    Mesh* Carte8(const std::string& name, glm::vec3 leftBottomCorner, bool fill = false);
    Mesh* Carte9(const std::string& name, glm::vec3 leftBottomCorner, bool fill = false);

}
