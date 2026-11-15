#include "desene.h"

#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"



Mesh* desene::Carte1(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 card_color = glm::vec3(0.9, 0.5, 0.1);
    glm::vec3 drawing_color = glm::vec3(0, 0, 0.8);


    std::vector<VertexFormat> vertices =
    {
        // dreptunghi fundal
        VertexFormat(corner, card_color),
        VertexFormat(corner + glm::vec3(latime_carte, 0, 0), card_color),
        VertexFormat(corner + glm::vec3(latime_carte, lungime_carte, 0), card_color),
        VertexFormat(corner + glm::vec3(0, lungime_carte, 0), card_color),

        // triunghi in mijloc
        VertexFormat(corner + glm::vec3(30, 30, 0), drawing_color),
        VertexFormat(corner + glm::vec3(80, 30, 0), drawing_color),
        VertexFormat(corner + glm::vec3(55, 90, 0), drawing_color),
    };

    Mesh* carte1 = new Mesh(name);
    std::vector<unsigned int> indices = { 4, 5, 6, 0, 1, 2, 3, 0, 2 };

    if (!fill) {
        carte1->SetDrawMode(GL_LINE_LOOP);
    }
    //else {
    //    // Draw 2 triangles. Add the remaining 2 indices
    //    indices.push_back(0);
    //    indices.push_back(2);
    //}

    carte1->InitFromData(vertices, indices);
    return carte1;
}


Mesh* desene::Carte2(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 card_color = glm::vec3(0.9, 0.5, 0.1);
    glm::vec3 drawing_color = glm::vec3(0, 0, 0.8);


    std::vector<VertexFormat> vertices =
    {
        // dreptunghi fundal
        VertexFormat(corner, card_color),
        VertexFormat(corner + glm::vec3(latime_carte, 0, 0), card_color),
        VertexFormat(corner + glm::vec3(latime_carte, lungime_carte, 0), card_color),
        VertexFormat(corner + glm::vec3(0, lungime_carte, 0), card_color),

        // romb in mijloc
        VertexFormat(corner + glm::vec3(60, 40, 0), drawing_color),
        VertexFormat(corner + glm::vec3(80, 65, 0), drawing_color),
        VertexFormat(corner + glm::vec3(60, 90, 0), drawing_color),
        VertexFormat(corner + glm::vec3(40, 65, 0), drawing_color),

    };

    Mesh* carte2 = new Mesh(name);
    std::vector<unsigned int> indices = { 4, 5, 6, 5, 6, 7, 0, 1, 2, 3, 0, 2 };

    if (!fill) {
        carte2->SetDrawMode(GL_LINE_LOOP);
    }
    //else {
    //    // Draw 2 triangles. Add the remaining 2 indices
    //    indices.push_back(0);
    //    indices.push_back(2);
    //}

    carte2->InitFromData(vertices, indices);
    return carte2;
}





Mesh* desene::Carte3(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 card_color = glm::vec3(0.1, 0, 0);
    glm::vec3 drawing_color = glm::vec3(0, 0.1, 0);


    std::vector<VertexFormat> vertices =
    {
        // dreptunghi fundal
        VertexFormat(corner, card_color),
        VertexFormat(corner + glm::vec3(latime_carte, 0, 0), card_color),
        VertexFormat(corner + glm::vec3(latime_carte, lungime_carte, 0), card_color),
        VertexFormat(corner + glm::vec3(0, lungime_carte, 0), card_color),

        // romb in mijloc
        VertexFormat(corner + glm::vec3(60, 40, 0), drawing_color),
        VertexFormat(corner + glm::vec3(80, 65, 0), drawing_color),
        VertexFormat(corner + glm::vec3(60, 90, 0), drawing_color),
        VertexFormat(corner + glm::vec3(40, 65, 0), drawing_color),

    };

    Mesh* carte3 = new Mesh(name);
    std::vector<unsigned int> indices = { 4, 5, 6, 5, 6, 7, 0, 1, 2, 3, 0, 2 };

    if (!fill) {
        carte3->SetDrawMode(GL_LINE_LOOP);
    }
    //else {
    //    // Draw 2 triangles. Add the remaining 2 indices
    //    indices.push_back(0);
    //    indices.push_back(2);
    //}

    carte3->InitFromData(vertices, indices);
    return carte3;
}







Mesh* desene::Carte4(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 card_color = glm::vec3(0, 0, 0.1);
    glm::vec3 drawing_color = glm::vec3(0, 0, 0.5);


    std::vector<VertexFormat> vertices =
    {
        // dreptunghi fundal
        VertexFormat(corner, card_color),
        VertexFormat(corner + glm::vec3(latime_carte, 0, 0), card_color),
        VertexFormat(corner + glm::vec3(latime_carte, lungime_carte, 0), card_color),
        VertexFormat(corner + glm::vec3(0, lungime_carte, 0), card_color),

        // romb in mijloc
        VertexFormat(corner + glm::vec3(60, 40, 0), drawing_color),
        VertexFormat(corner + glm::vec3(80, 65, 0), drawing_color),
        VertexFormat(corner + glm::vec3(60, 90, 0), drawing_color),
        VertexFormat(corner + glm::vec3(40, 65, 0), drawing_color),

    };

    Mesh* carte4 = new Mesh(name);
    std::vector<unsigned int> indices = { 4, 5, 6, 5, 6, 7, 0, 1, 2, 3, 0, 2 };

    if (!fill) {
        carte4->SetDrawMode(GL_LINE_LOOP);
    }
    //else {
    //    // Draw 2 triangles. Add the remaining 2 indices
    //    indices.push_back(0);
    //    indices.push_back(2);
    //}

    carte4->InitFromData(vertices, indices);
    return carte4;
}



Mesh* desene::Carte5(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 card_color = glm::vec3(0.9, 0, 0);
    glm::vec3 drawing_color = glm::vec3(0, 0.9, 0);


    std::vector<VertexFormat> vertices =
    {
        // dreptunghi fundal
        VertexFormat(corner, card_color),
        VertexFormat(corner + glm::vec3(latime_carte, 0, 0), card_color),
        VertexFormat(corner + glm::vec3(latime_carte, lungime_carte, 0), card_color),
        VertexFormat(corner + glm::vec3(0, lungime_carte, 0), card_color),

        // romb in mijloc
        VertexFormat(corner + glm::vec3(60, 40, 0), drawing_color),
        VertexFormat(corner + glm::vec3(80, 65, 0), drawing_color),
        VertexFormat(corner + glm::vec3(60, 90, 0), drawing_color),
        VertexFormat(corner + glm::vec3(40, 65, 0), drawing_color),

    };

    Mesh* carte5 = new Mesh(name);
    std::vector<unsigned int> indices = { 4, 5, 6, 5, 6, 7, 0, 1, 2, 3, 0, 2 };

    if (!fill) {
        carte5->SetDrawMode(GL_LINE_LOOP);
    }
    //else {
    //    // Draw 2 triangles. Add the remaining 2 indices
    //    indices.push_back(0);
    //    indices.push_back(2);
    //}

    carte5->InitFromData(vertices, indices);
    return carte5;
}




Mesh* desene::CreateRectangle(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float length, float width,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, width, 0), color),
        VertexFormat(corner + glm::vec3(0, width, 0), color)
    };

    Mesh* rectangle = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        rectangle->SetDrawMode(GL_LINE_LOOP);
    }
    else {
        // Draw 2 triangles. Add the remaining 2 indices
        indices.push_back(0);
        indices.push_back(2);
    }

    rectangle->InitFromData(vertices, indices);
    return rectangle;
}



Mesh* desene::CreateTriangle(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length / 2, length / 2, 0), color),
    };

    Mesh* triangle = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2};

    if (!fill) {
        triangle->SetDrawMode(GL_LINE_LOOP);
    }
    //else {
    //    // Draw 2 triangles. Add the remaining 2 indices
    //    indices.push_back(0);
    //    indices.push_back(2);
    //}

    triangle->InitFromData(vertices, indices);
    return triangle;
}


Mesh* desene::CreateSquare(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, length, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    } else {
        // Draw 2 triangles. Add the remaining 2 indices
        indices.push_back(0);
        indices.push_back(2);
    }

    square->InitFromData(vertices, indices);
    return square;
}
