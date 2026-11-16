#include "desene.h"
#include <cmath>

#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"



Mesh* desene::Carte1(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 card_color = glm::vec3(0.3, 0.3, 0);
    glm::vec3 drawing_color = glm::vec3(0, 0, 0.8);


    std::vector<VertexFormat> vertices =
    {
        // dreptunghi fundal
        VertexFormat(corner, card_color),
        VertexFormat(corner + glm::vec3(latime_carte, 0, 0), card_color),
        VertexFormat(corner + glm::vec3(latime_carte, lungime_carte, 0), card_color),
        VertexFormat(corner + glm::vec3(0, lungime_carte, 0), card_color),

        // triunghi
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
    glm::vec3 card_color = glm::vec3(0.3, 0, 0.3);
    glm::vec3 drawing_color = glm::vec3(0, 0, 0.8);


    std::vector<VertexFormat> vertices =
    {
        // dreptunghi fundal
        VertexFormat(corner, card_color),
        VertexFormat(corner + glm::vec3(latime_carte, 0, 0), card_color),
        VertexFormat(corner + glm::vec3(latime_carte, lungime_carte, 0), card_color),
        VertexFormat(corner + glm::vec3(0, lungime_carte, 0), card_color),

        // romb scobit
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
    glm::vec3 corner_shape = corner + glm::vec3(latime_carte * 0.5, lungime_carte * 0.3, 0);

    glm::vec3 card_color = glm::vec3(0, 0.3, 0.9);
    glm::vec3 drawing_color = glm::vec3(0, 0.1, 0);


    std::vector<VertexFormat> vertices =
    {
        // dreptunghi fundal
        VertexFormat(corner, card_color),
        VertexFormat(corner + glm::vec3(latime_carte, 0, 0), card_color),
        VertexFormat(corner + glm::vec3(latime_carte, lungime_carte, 0), card_color),
        VertexFormat(corner + glm::vec3(0, lungime_carte, 0), card_color),

        // patrat
        VertexFormat(corner_shape, drawing_color),
        VertexFormat(corner_shape + glm::vec3(40, 0, 0), drawing_color),
        VertexFormat(corner_shape + glm::vec3(0, 40, 0), drawing_color),
        VertexFormat(corner_shape + glm::vec3(40, 40, 0), drawing_color),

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
    glm::vec3 card_color = glm::vec3(0.6, 0, 0);
    glm::vec3 drawing_color = glm::vec3(0, 0, 0.5);


    std::vector<VertexFormat> vertices =
    {
        // dreptunghi fundal
        VertexFormat(corner, card_color),
        VertexFormat(corner + glm::vec3(latime_carte, 0, 0), card_color),
        VertexFormat(corner + glm::vec3(latime_carte, lungime_carte, 0), card_color),
        VertexFormat(corner + glm::vec3(0, lungime_carte, 0), card_color),

        // romb
        VertexFormat(corner + glm::vec3(60, 40, 0), drawing_color),
        VertexFormat(corner + glm::vec3(80, 65, 0), drawing_color),
        VertexFormat(corner + glm::vec3(60, 90, 0), drawing_color),
        VertexFormat(corner + glm::vec3(40, 65, 0), drawing_color),

    };

    Mesh* carte4 = new Mesh(name);
    std::vector<unsigned int> indices = { 7, 5, 4, 5, 6, 7, 0, 1, 2, 3, 0, 2 };

    carte4->InitFromData(vertices, indices);
    return carte4;
}



Mesh* desene::Carte5(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 corner_shape = corner + glm::vec3(latime_carte * 0.5, lungime_carte * 0.4, 0);
    glm::vec3 card_color = glm::vec3(0, 0.2, 0);
    glm::vec3 drawing_color = glm::vec3(0, 0.9, 0);


    std::vector<VertexFormat> vertices =
    {
        // dreptunghi fundal
        VertexFormat(corner, card_color),
        VertexFormat(corner + glm::vec3(latime_carte, 0, 0), card_color),
        VertexFormat(corner + glm::vec3(latime_carte, lungime_carte, 0), card_color),
        VertexFormat(corner + glm::vec3(0, lungime_carte, 0), card_color),

        // dreptunghi orizontal
        VertexFormat(corner_shape, drawing_color),
        VertexFormat(corner_shape + glm::vec3(40, 0, 0), drawing_color),
        VertexFormat(corner_shape + glm::vec3(0, 10, 0), drawing_color),
        VertexFormat(corner_shape + glm::vec3(40, 10, 0), drawing_color),

    };

    Mesh* carte5 = new Mesh(name);
    std::vector<unsigned int> indices = { 4, 5, 6, 5, 6, 7, 0, 1, 2, 3, 0, 2 };

    carte5->InitFromData(vertices, indices);
    return carte5;
}


Mesh* desene::Carte6(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 corner_shape = corner + glm::vec3(latime_carte * 0.8, lungime_carte * 0.35, 0);
    glm::vec3 card_color = glm::vec3(0, 0.2, 0);
    glm::vec3 drawing_color = glm::vec3(0, 0.9, 0);


    std::vector<VertexFormat> vertices =
    {
        // dreptunghi fundal
        VertexFormat(corner, card_color),
        VertexFormat(corner + glm::vec3(latime_carte, 0, 0), card_color),
        VertexFormat(corner + glm::vec3(latime_carte, lungime_carte, 0), card_color),
        VertexFormat(corner + glm::vec3(0, lungime_carte, 0), card_color),

        // dreptunghi vertical
        VertexFormat(corner_shape, drawing_color),
        VertexFormat(corner_shape + glm::vec3(10, 0, 0), drawing_color),
        VertexFormat(corner_shape + glm::vec3(0, 40, 0), drawing_color),
        VertexFormat(corner_shape + glm::vec3(10, 40, 0), drawing_color),

    };

    Mesh* carte6 = new Mesh(name);
    std::vector<unsigned int> indices = { 4, 5, 6, 5, 6, 7, 0, 1, 2, 3, 0, 2 };

    carte6->InitFromData(vertices, indices);
    return carte6;
}



// desenez cartea de charge cu o randunica pe ea
Mesh* desene::Carte7(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 card_color = glm::vec3(0, 0, 0.8);
    glm::vec3 drawing_color = glm::vec3(0.8, 0.1, 0.1);


    std::vector<VertexFormat> vertices =
    {
        // dreptunghi fundal
        VertexFormat(corner, card_color),
        VertexFormat(corner + glm::vec3(latime_carte, 0, 0), card_color),
        VertexFormat(corner + glm::vec3(latime_carte, lungime_carte, 0), card_color),
        VertexFormat(corner + glm::vec3(0, lungime_carte, 0), card_color),

        // triunghi in mijloc
        VertexFormat(corner + glm::vec3(60, 80, 0), drawing_color),
        VertexFormat(corner + glm::vec3(80, 65, 0), drawing_color),
        VertexFormat(corner + glm::vec3(60, 90, 0), drawing_color),
        VertexFormat(corner + glm::vec3(40, 65, 0), drawing_color),
    };

    Mesh* carte7 = new Mesh(name);
    std::vector<unsigned int> indices = { 7, 6, 4, 5, 6, 4, 0, 1, 2, 3, 0, 2 };


    carte7->InitFromData(vertices, indices);
    return carte7;
}

// desenez carte de tip tank cu trapez pe ea
Mesh* desene::Carte8(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 corner_shape = corner + glm::vec3(latime_carte * 0.5, lungime_carte * 0.4, 0);
    glm::vec3 card_color = glm::vec3(0.6, 0.6, 0.6);
    glm::vec3 drawing_color = glm::vec3(0, 0, 0.8);


    std::vector<VertexFormat> vertices =
    {
        // dreptunghi fundal
        VertexFormat(corner, card_color),
        VertexFormat(corner + glm::vec3(latime_carte, 0, 0), card_color),
        VertexFormat(corner + glm::vec3(latime_carte, lungime_carte, 0), card_color),
        VertexFormat(corner + glm::vec3(0, lungime_carte, 0), card_color),

        // trapez
        VertexFormat(corner_shape, drawing_color),
        VertexFormat(corner_shape + glm::vec3(40, 0, 0), drawing_color),
        VertexFormat(corner_shape + glm::vec3(10, 30, 0), drawing_color),
        VertexFormat(corner_shape + glm::vec3(30, 30, 0), drawing_color),

    };

    Mesh* carte8 = new Mesh(name);
    std::vector<unsigned int> indices = { 4, 5, 6, 5, 6, 7, 0, 1, 2, 3, 0, 2 };
    carte8->InitFromData(vertices, indices);
    return carte8;
}

// desenez cartea de tip silence cu hexagon pe ea
Mesh* desene::Carte9(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 corner_shape = corner + glm::vec3(latime_carte * 0.5, lungime_carte * 0.4, 0);
    glm::vec3 card_color = glm::vec3(0.4, 0.4, 0.4);
    glm::vec3 drawing_color = glm::vec3(0.8, 0.1, 0.1);


    std::vector<VertexFormat> vertices =
    {
        // dreptunghi fundal
        VertexFormat(corner, card_color),
        VertexFormat(corner + glm::vec3(latime_carte, 0, 0), card_color),
        VertexFormat(corner + glm::vec3(latime_carte, lungime_carte, 0), card_color),
        VertexFormat(corner + glm::vec3(0, lungime_carte, 0), card_color),

        // hexagon
        VertexFormat(corner_shape, drawing_color),//stanga jos
        VertexFormat(corner_shape + glm::vec3(20, 0, 0), drawing_color), // drapta jos 
        VertexFormat(corner_shape + glm::vec3(30, 15, 0), drawing_color), // dreapta mijloc
        VertexFormat(corner_shape + glm::vec3(20, 30, 0), drawing_color), // dreapta sus
        VertexFormat(corner_shape + glm::vec3(0, 30, 0), drawing_color), // stanga sus
        VertexFormat(corner_shape + glm::vec3(-10, 15, 0), drawing_color), // stanga mijloc
    };

    Mesh* carte9 = new Mesh(name);
    std::vector<unsigned int> indices = { 4, 5, 6, 4, 6, 7, 4, 7, 8, 4, 8, 9, 0, 1, 2, 3, 0, 2 };

    carte9->InitFromData(vertices, indices);
    return carte9;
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


// desenez sabie
Mesh* desene::Sword(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float parameter,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        // manerul sabiei
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(parameter * 0.01, 0, 0), color),
        VertexFormat(corner + glm::vec3(0, parameter * 0.03, 0), color),
        VertexFormat(corner + glm::vec3(parameter * 0.01, parameter * 0.03, 0), color),
    
        // aparatoare
        VertexFormat(corner + glm::vec3(- parameter * 0.01, parameter * 0.03, 0), color),
        VertexFormat(corner + glm::vec3( parameter * 0.02, parameter * 0.03, 0), color),
        VertexFormat(corner + glm::vec3(- parameter * 0.01, parameter * 0.04, 0), color),
        VertexFormat(corner + glm::vec3(parameter * 0.02, parameter * 0.04, 0), color),

        // varful sabiei
        VertexFormat(corner + glm::vec3(- parameter * 0.005, parameter * 0.04, 0), color),
        VertexFormat(corner + glm::vec3(parameter * 0.015, parameter * 0.04, 0), color),
        VertexFormat(corner + glm::vec3(parameter * 0.005, parameter * 0.1, 0), color),

    };

    Mesh* sword = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3, 1, 2, 4, 5, 6, 7, 5, 6, 8, 9, 10};

    if (!fill) {
        sword->SetDrawMode(GL_LINE_LOOP);
    }

    sword->InitFromData(vertices, indices);
    return sword;
}




// desenez o inima
//a(1−cosθ) - nu stiu cum sa folosesc asta

// ecuatie pentru inima pe care am gasit-o pe internet:
// (x^2 + y^2 - 1)^3 = x^2 * y^3
// y poate fi scris in functie de x ca rezultat al unei expresii de gradul 2
// deci obtinem 2 valori ale lui y pentru acelasi x
Mesh* desene::Heart(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float parameter,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;    
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices; int index = 0;
    // y1 = (x^(2/3) + sqrt(x^(4/3) - 4*x^2 + 4)) / 2
    // y2 = (x ^ (2 / 3) - sqrt(x ^ (4 / 3) - 4 * x ^ 2 + 4)) / 2
    float x, y;

    // adaug prima linie din stanga de tot
    x = -1.131;
    y = (cbrt(x * x) + sqrt(cbrt(x * x * x * x) - 4 * x * x + 4)) / 2;
    vertices.push_back(VertexFormat(glm::vec3(x * parameter, y * parameter, 0), color));
    indices.push_back(index);
    index++;
    y = (cbrt(x * x) - sqrt(cbrt(x * x * x * x) - 4 * x * x + 4)) / 2;
    vertices.push_back(VertexFormat(glm::vec3(x * parameter, y * parameter, 0), color));
    indices.push_back(index);
    index++;

    // de acum inainte fiecare punct care va fi adaugat, va duce la desenarea unui triunghi nou
    for (x = -1.13; x < 1.13; x += 0.05) {
        y = (cbrt(x * x) + sqrt(cbrt(x * x * x * x) - 4 * x * x + 4)) / 2;
        vertices.push_back(VertexFormat(glm::vec3(x * parameter, y * parameter, 0), color));
        indices.push_back(index);
        index++;

        indices.push_back(index - 1);
        indices.push_back(index - 2);
        y = (cbrt(x * x) - sqrt(cbrt(x * x * x * x) - 4 * x * x + 4)) / 2;
        vertices.push_back(VertexFormat(glm::vec3(x * parameter, y * parameter, 0), color));
        indices.push_back(index);
        index++;

        indices.push_back(index - 1);
        indices.push_back(index - 2);
    }

    Mesh* heart= new Mesh(name);

    if (!fill) {
        heart->SetDrawMode(GL_LINE_LOOP);
    }

    heart->InitFromData(vertices, indices);
    return heart;
}




// desenez Cerc
Mesh* desene::Circle(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float parameter,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices; int index = 0;
    float x, y;

    // adaug prima linie din stanga de tot
    x = -0.999;
    y = sqrt(1 - x * x);
    vertices.push_back(VertexFormat(glm::vec3(x * parameter, y * parameter, 0), color));
    indices.push_back(index);
    index++;
    y = -sqrt(1 - x * x);
    vertices.push_back(VertexFormat(glm::vec3(x * parameter, y * parameter, 0), color));
    indices.push_back(index);
    index++;

    // de acum inainte fiecare punct care va fi adaugat, va duce la desenarea unui triunghi nou
    for (x = -0.99; x < 0.99; x += 0.05) {
        y = sqrt(1 - x * x);
        vertices.push_back(VertexFormat(glm::vec3(x * parameter, y * parameter, 0), color));
        indices.push_back(index);
        index++;

        indices.push_back(index - 1);
        indices.push_back(index - 2);

        y = -sqrt(1 - x * x);
        vertices.push_back(VertexFormat(glm::vec3(x * parameter, y * parameter, 0), color));
        indices.push_back(index);
        index++;

        indices.push_back(index - 1);
        indices.push_back(index - 2);
    }

    Mesh* circle = new Mesh(name);

    if (!fill) {
        circle->SetDrawMode(GL_LINE_LOOP);
    }

    circle->InitFromData(vertices, indices);
    return circle;
}