#include "Shapes.h"
#include <cmath>

#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"



// desenez Con
Mesh* forme::Con(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float parameter,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices; int index = 0;
    float x, y, varf = parameter;

    // adaug varful conului
    vertices.push_back(VertexFormat(glm::vec3(0, 0, parameter), color));
    indices.push_back(index);
    index++;

    // adaug primul triunghi vertical
    x = -0.999;
    y = sqrt(1 - x * x);
    vertices.push_back(VertexFormat(glm::vec3(x * parameter, y * parameter, 0), color));
    indices.push_back(index);
    index++;
    y = -sqrt(1 - x * x);
    vertices.push_back(VertexFormat(glm::vec3(x * parameter, y * parameter, 0), color));
    indices.push_back(index);
    index++;

    // pun din nou prima linie
    indices.push_back(index - 1);
    indices.push_back(index - 2);

    // de acum inainte fiecare punct care va fi adaugat, va duce la desenarea unui triunghi nou
    for (x = -0.99; x < 0.99; x += 0.05) {
        y = sqrt(1 - x * x);
        vertices.push_back(VertexFormat(glm::vec3(x * parameter, y * parameter, 0), color));
        indices.push_back(index);
        index++;


        // formez un triunghi vertical
        indices.push_back(0);
        indices.push_back(index - 1);
        indices.push_back(index - 3);

        // pregatesc formarea urmatorului triunghi orizontal
        indices.push_back(index - 1);
        indices.push_back(index - 2);

        y = -sqrt(1 - x * x);
        vertices.push_back(VertexFormat(glm::vec3(x * parameter, y * parameter, 0), color));
        indices.push_back(index);
        index++;


        // formez un triunghi vertical
        indices.push_back(0);
        indices.push_back(index - 1);
        indices.push_back(index - 3);

        // pregatesc formarea urmatorului triunghi orizontal
        indices.push_back(index - 1);
        indices.push_back(index - 2);
    }

    indices.push_back(0);


    Mesh* con = new Mesh(name);

    if (!fill) {
        con->SetDrawMode(GL_LINE_LOOP);
    }

    con->InitFromData(vertices, indices);
    return con;
}



Mesh* forme::prisma_triunghiulara_dreptunghica(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        // triunghiul de jos
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color),
        
        // triunghiul de sus
        VertexFormat(corner + glm::vec3(0, 0, 1), color),
        VertexFormat(corner + glm::vec3(length, 0, 1), color),
        VertexFormat(corner + glm::vec3(0, length, 1), color),
    };

    Mesh* triangle = new Mesh(name);
    std::vector<unsigned int> indices = { 
        // triunghiul de jos
        0, 1, 2, 
        // triunghiul de sus
        3, 4, 5,
        // triunghiurile din laterale
        // prima fateta
        0, 1, 3,
        1, 3, 4,
        // a doua fateta
        0, 2, 3,
        2, 3, 5,
        // a triea fateta
        1, 2, 4,
        2, 4, 5
    };

    if (!fill) {
        triangle->SetDrawMode(GL_LINE_LOOP);
    }

    triangle->InitFromData(vertices, indices);
    return triangle;
}




// desenez Con
Mesh* forme::Inel(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float parameter,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices; int index = 0;
    float x, y, grosime = parameter, raza_mica = 1;

    float unghi;

    for (unghi = 0; unghi < 360; unghi += 5) {
        x = sin(RADIANS(unghi)) * raza_mica;
        y = cos(RADIANS(unghi)) * raza_mica;
        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color));
        indices.push_back(index);
        index++;

        vertices.push_back(VertexFormat(glm::vec3(x * grosime, y * grosime, 0), color));
        indices.push_back(index);
        index++;
    
    }

    //repet prima pereche pentru inchiderea benzii
    indices.push_back(0);
    indices.push_back(1);

    Mesh* inel = new Mesh(name);
    inel->SetDrawMode(GL_TRIANGLE_STRIP);
    inel->InitFromData(vertices, indices);
    return inel;
}






//
//
//
//
//
//
//
//Mesh* desene::Carte1(
//    const std::string& name,
//    glm::vec3 leftBottomCorner,
//    bool fill)
//{
//    glm::vec3 corner = leftBottomCorner;
//    glm::vec3 card_color = glm::vec3(0.3, 0.3, 0);
//    glm::vec3 drawing_color = glm::vec3(0, 0, 0.8);
//
//
//    std::vector<VertexFormat> vertices =
//    {
//        // dreptunghi fundal
//        VertexFormat(corner, card_color),
//        VertexFormat(corner + glm::vec3(latime_carte, 0, 0), card_color),
//        VertexFormat(corner + glm::vec3(latime_carte, lungime_carte, 0), card_color),
//        VertexFormat(corner + glm::vec3(0, lungime_carte, 0), card_color),
//
//        // triunghi
//        VertexFormat(corner + glm::vec3(30, 30, 0), drawing_color),
//        VertexFormat(corner + glm::vec3(80, 30, 0), drawing_color),
//        VertexFormat(corner + glm::vec3(55, 90, 0), drawing_color),
//    };
//
//    Mesh* carte1 = new Mesh(name);
//    std::vector<unsigned int> indices = { 4, 5, 6, 0, 1, 2, 3, 0, 2 };
//
//    if (!fill) {
//        carte1->SetDrawMode(GL_LINE_LOOP);
//    }
//    //else {
//    //    // Draw 2 triangles. Add the remaining 2 indices
//    //    indices.push_back(0);
//    //    indices.push_back(2);
//    //}
//
//    carte1->InitFromData(vertices, indices);
//    return carte1;
//}
//
//
//
//Mesh* desene::CreateSquare(
//    const std::string& name,
//    glm::vec3 leftBottomCorner,
//    float length,
//    glm::vec3 color,
//    bool fill)
//{
//    glm::vec3 corner = leftBottomCorner;
//
//    std::vector<VertexFormat> vertices =
//    {
//        VertexFormat(corner, color),
//        VertexFormat(corner + glm::vec3(length, 0, 0), color),
//        VertexFormat(corner + glm::vec3(length, length, 0), color),
//        VertexFormat(corner + glm::vec3(0, length, 0), color)
//    };
//
//    Mesh* square = new Mesh(name);
//    std::vector<unsigned int> indices = { 0, 1, 2, 3 };
//
//    if (!fill) {
//        square->SetDrawMode(GL_LINE_LOOP);
//    }
//    else {
//        // Draw 2 triangles. Add the remaining 2 indices
//        indices.push_back(0);
//        indices.push_back(2);
//    }
//
//    square->InitFromData(vertices, indices);
//    return square;
//}
