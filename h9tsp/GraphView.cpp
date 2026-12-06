#include "GraphView.h"
#include "Nummy.h"
#include <GLUT/glut.h>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

struct Color
{
    float r, g, b;
};

const Color GREY   = {0.72f, 0.75f, 0.78f};
const Color DARK   = {0.23f, 0.26f, 0.31f};
const Color WHITE  = {1.0f, 1.0f, 1.0f};
const Color GREEN  = {0.18f, 0.62f, 0.31f};
const Color RED    = {0.75f, 0.22f, 0.17f};
const Color BLUE   = {0.16f, 0.44f, 0.86f};
const Color ORANGE = {0.88f, 0.48f, 0.06f};
const Color PURPLE = {0.56f, 0.27f, 0.68f};
const Color PINK   = {0.84f, 0.20f, 0.42f};
const Color TEAL   = {0.09f, 0.64f, 0.72f};
const Color GOLD   = {0.72f, 0.53f, 0.04f};

Color componentColor(int n)
{
    Color list[8] = {BLUE, ORANGE, GREEN, RED, PURPLE, TEAL, GOLD, PINK};
    return list[(n - 1) % 8];
}

void setColor(Color c)
{
    glColor3f(c.r, c.g, c.b);
}

void drawExtraChar(char c)
{
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
    if (c == '.')
    {
        glVertex3f(-0.1f, -0.7f, 0);  glVertex3f(0.1f, -0.7f, 0);
        glVertex3f(-0.1f, -0.55f, 0); glVertex3f(0.1f, -0.55f, 0);
        glVertex3f(-0.1f, -0.7f, 0);  glVertex3f(-0.1f, -0.55f, 0);
        glVertex3f(0.1f, -0.7f, 0);   glVertex3f(0.1f, -0.55f, 0);
    }
    else if (c == '-')
    {
        glVertex3f(-0.3f, 0.0f, 0);   glVertex3f(0.3f, 0.0f, 0);
    }
    else if (c == '>')
    {
        glVertex3f(-0.3f, 0.4f, 0);   glVertex3f(0.3f, 0.0f, 0);
        glVertex3f(0.3f, 0.0f, 0);    glVertex3f(-0.3f, -0.4f, 0);
    }
    else if (c == ':')
    {
        glVertex3f(0.0f, 0.35f, 0);   glVertex3f(0.0f, 0.2f, 0);
        glVertex3f(0.0f, -0.35f, 0);  glVertex3f(0.0f, -0.5f, 0);
    }
    else if (c == ',')
    {
        glVertex3f(0.05f, -0.6f, 0);  glVertex3f(-0.1f, -0.9f, 0);
    }
    else if (c == '(')
    {
        glVertex3f(0.15f, 0.7f, 0);   glVertex3f(-0.15f, 0.0f, 0);
        glVertex3f(-0.15f, 0.0f, 0);  glVertex3f(0.15f, -0.7f, 0);
    }
    else if (c == ')')
    {
        glVertex3f(-0.15f, 0.7f, 0);  glVertex3f(0.15f, 0.0f, 0);
        glVertex3f(0.15f, 0.0f, 0);   glVertex3f(-0.15f, -0.7f, 0);
    }
    glEnd();
}

void drawText(string s, float x, float y, float size)
{
    Nummy nummy;
    s = toUpper(s);
    for (unsigned i = 0; i < s.length(); i++)
    {
        glPushMatrix();
        glTranslatef(x + i * size, y, 0);
        glScalef(size, size, size);
        nummy.dr(s[i]);
        drawExtraChar(s[i]);
        glPopMatrix();
    }
}

string numberText(double d)
{
    std::stringstream ss;
    ss << std::fixed << std::setprecision(3) << d;
    return ss.str();
}

void drawLine(float x1, float y1, float x2, float y2, float width)
{
    glLineWidth(width);
    glBegin(GL_LINES);
    glVertex3f(x1, y1, 0);
    glVertex3f(x2, y2, 0);
    glEnd();
    glLineWidth(1.0f);
}

void drawDot(float x, float y, float radius)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(x, y, 0);
    for (int i = 0; i <= 20; i++)
    {
        float angle = i * 2 * M_PI / 20;
        glVertex3f(x + radius * cos(angle), y + radius * sin(angle), 0);
    }
    glEnd();
}

void drawBox(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
    glVertex3f(x1, y1, 0);
    glVertex3f(x2, y1, 0);
    glVertex3f(x2, y2, 0);
    glVertex3f(x1, y2, 0);
    glEnd();
}

const float LEFT = -0.93f;
const float RIGHT = 0.30f;
const float BOTTOM = -0.40f;
const float TOP = 0.92f;

double minX, minY, scale, shiftX, shiftY;

// fit all the cities into the drawing area
void setupScale(Graph& g)
{
    minX = g.cities[0]->x;
    double maxX = minX;
    minY = g.cities[0]->y;
    double maxY = minY;
    for (unsigned i = 0; i < g.cities.size(); i++)
    {
        minX = std::min(minX, g.cities[i]->x);
        maxX = std::max(maxX, g.cities[i]->x);
        minY = std::min(minY, g.cities[i]->y);
        maxY = std::max(maxY, g.cities[i]->y);
    }
    double width = maxX - minX;
    double height = maxY - minY;
    if (width == 0) { width = 1; }
    if (height == 0) { height = 1; }

    scale = std::min((RIGHT - LEFT) / width, (TOP - BOTTOM) / height);
    shiftX = LEFT + ((RIGHT - LEFT) - width * scale) / 2;
    shiftY = BOTTOM + ((TOP - BOTTOM) - height * scale) / 2;
}

float screenX(City* c) { return shiftX + (c->x - minX) * scale; }
float screenY(City* c) { return shiftY + (c->y - minY) * scale; }

void drawRoad(City* a, City* b, Color color, float width)
{
    setColor(color);
    drawLine(screenX(a), screenY(a), screenX(b), screenY(b), width);
}

void drawBigCity(City* c, Color color)
{
    setColor(WHITE);
    drawDot(screenX(c), screenY(c), 0.016f);
    setColor(color);
    drawDot(screenX(c), screenY(c), 0.012f);
}

// draws a tour, closeLoop goes back to the start
void drawTour(vector<City*>& t, Color color, float width, bool closeLoop)
{
    for (unsigned i = 0; i + 1 < t.size(); i++)
    {
        drawRoad(t[i], t[i + 1], color, width);
    }
    if (closeLoop && t.size() > 1)
    {
        drawRoad(t[t.size() - 1], t[0], color, width);
    }
}

void drawGraph(Graph& g, int show, City* start, vector<City*>& path)
{
    if (g.cities.empty())
    {
        drawText("TYPE 0 AND A FILE NAME, OR 7 AND A NUMBER", -0.9f, 0.3f, 0.025f);
        return;
    }
    setupScale(g);

    Color roadColor = GREY;
    if (show == SHOW_TOUR) { roadColor = {0.88f, 0.89f, 0.90f}; }
    for (unsigned i = 0; i < g.roads.size(); i++)
    {
        drawRoad(g.roads[i]->city1, g.roads[i]->city2, roadColor, 1);
    }
    setColor(DARK);
    for (unsigned i = 0; i < g.cities.size(); i++)
    {
        drawDot(screenX(g.cities[i]), screenY(g.cities[i]), 0.008f);
    }

    if (show == SHOW_COMPONENTS)
    {
        for (unsigned i = 0; i < g.roads.size(); i++)
        {
            Road* r = g.roads[i];
            drawRoad(r->city1, r->city2, componentColor(r->city1->component), 2.5f);
        }
        for (unsigned i = 0; i < g.cities.size(); i++)
        {
            drawBigCity(g.cities[i], componentColor(g.cities[i]->component));
        }
    }
    else if (show == SHOW_TWO_HOP)
    {
        vector<City*> firstHops = g.neighbors(start);
        for (unsigned i = 0; i < firstHops.size(); i++)
        {
            vector<City*> secondHops = g.neighbors(firstHops[i]);
            for (unsigned j = 0; j < secondHops.size(); j++)
            {
                if (secondHops[j] != start)
                {
                    drawRoad(firstHops[i], secondHops[j], ORANGE, 2);
                    drawBigCity(secondHops[j], ORANGE);
                }
            }
        }
        for (unsigned i = 0; i < firstHops.size(); i++)
        {
            drawRoad(start, firstHops[i], BLUE, 4);
        }
        for (unsigned i = 0; i < firstHops.size(); i++)
        {
            drawBigCity(firstHops[i], BLUE);
        }
        drawBigCity(start, GREEN);
    }
    else if (show == SHOW_PATH || show == SHOW_SHORTEST)
    {
        Color color = PURPLE;
        if (show == SHOW_SHORTEST) { color = PINK; }

        for (unsigned i = 0; i + 1 < path.size(); i++)
        {
            drawRoad(path[i], path[i + 1], color, 5);
        }
        for (unsigned i = 0; i < path.size(); i++)
        {
            drawBigCity(path[i], color);
        }
        drawBigCity(path[0], GREEN);
        drawBigCity(path[path.size() - 1], RED);

        for (unsigned i = 0; i + 1 < path.size(); i++)
        {
            Road* r = g.roadBetween(path[i], path[i + 1]);
            float midX = (screenX(path[i]) + screenX(path[i + 1])) / 2;
            float midY = (screenY(path[i]) + screenY(path[i + 1])) / 2;
            drawText(r->name + " " + numberText(r->weight), midX + 0.01f, midY - 0.03f, 0.015f);
        }
    }

    else if (show == SHOW_TOUR)
    {
        drawTour(g.bestTour, GREEN, 6, true);
        drawTour(g.tour, ORANGE, 2.5f, false);
        if (!g.tour.empty()) { drawBigCity(g.tour[g.tour.size() - 1], ORANGE); }
        drawBigCity(g.cities[0], BLUE);
    }

    for (unsigned i = 0; i < g.cities.size(); i++)
    {
        City* c = g.cities[i];
        string label = c->name;
        if (show == SHOW_COMPONENTS) { label += " (" + std::to_string(c->component) + ")"; }
        drawText(label, screenX(c) + 0.02f, screenY(c) + 0.022f, 0.017f);
    }
}

void legendLine(Color c, string text, float x, float& y)
{
    setColor(c);
    drawBox(x, y - 0.015f, x + 0.03f, y + 0.015f);
    drawText(text, x + 0.05f, y, 0.02f);
    y -= 0.05f;
}

void drawLegend(Graph& g, int show)
{
    float x = 0.50f;
    float y = 0.30f;
    if (show == SHOW_COMPONENTS)
    {
        for (int n = 1; n <= g.numComponents; n++)
        {
            legendLine(componentColor(n), "COMPONENT " + std::to_string(n), x, y);
        }
    }
    else if (show == SHOW_TWO_HOP)
    {
        legendLine(GREEN, "START", x, y);
        legendLine(BLUE, "1ST HOP", x, y);
        legendLine(ORANGE, "2ND HOP", x, y);
    }
    else if (show == SHOW_PATH)
    {
        legendLine(GREEN, "FROM", x, y);
        legendLine(RED, "TO", x, y);
        legendLine(PURPLE, "A PATH", x, y);
    }
    else if (show == SHOW_SHORTEST)
    {
        legendLine(GREEN, "FROM", x, y);
        legendLine(RED, "TO", x, y);
        legendLine(PINK, "SHORTEST PATH", x, y);
    }
    else if (show == SHOW_TOUR)
    {
        legendLine(BLUE, "START", x, y);
        legendLine(ORANGE, "TRYING NOW", x, y);
        legendLine(GREEN, "BEST SO FAR", x, y);
    }
}
