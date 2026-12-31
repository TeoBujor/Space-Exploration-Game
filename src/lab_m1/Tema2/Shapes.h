#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"


namespace forme
{
    // mesh creation
    //Mesh* Circle(const std::string& name, glm::vec3 leftBottomCorner, float parameter, glm::vec3 color, bool fill = false);
    Mesh* Con(const std::string& name, glm::vec3 leftBottomCorner, float parameter, glm::vec3 color, bool fill = false);
    Mesh* prisma_triunghiulara_dreptunghica(const std::string& name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill = false);

    Mesh* Inel(const std::string& name, glm::vec3 leftBottomCorner, float parameter, glm::vec3 color, bool fill = false);


    //Mesh* CreateSquare(const std::string& name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill = false);
    //Mesh* CreateRectangle(const std::string& name, glm::vec3 leftBottomCorner, float length, float width, glm::vec3 color, bool fill = false);
    //Mesh* Carte1(const std::string& name, glm::vec3 leftBottomCorner, bool fill = false);
    //
}
