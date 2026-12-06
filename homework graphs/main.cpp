// Lucas Roder - Homework 8: Graphs

#include <SFML/Graphics.hpp>
#include <GLUT/glut.h>
#include <iomanip>
#include <iostream>
#include <sstream>
#include "Graph.h"
#include "GraphView.h"
using std::cout;

Graph theGraph;
int show = SHOW_PLAIN;
City* startCity = nullptr;
vector<City*> path;
vector<string> messages;
bool quitting = false;

void addMessage(string s)
{
    const unsigned WIDTH = 70;
    while (s.length() > WIDTH)
    {
        int cut = s.rfind(' ', WIDTH);
        if (cut <= 0) { cut = WIDTH; }
        messages.push_back(s.substr(0, cut));
        s = "   " + s.substr(cut + 1);
    }
    messages.push_back(s);
}

void printMenu()
{
    cout << "\n----- MENU -----\n"
         << "0 FILE_NAME      read a graph file\n"
         << "1                display the graph data\n"
         << "2                connected components\n"
         << "3 CITY           2-hop trips from a city\n"
         << "4 CITY1 CITY2    find a path\n"
         << "5 CITY1 CITY2    find the shortest path\n"
         << "6                quit\n"
         << "(type in the graphics window)\n";
}

// runs one menu choice typed by the user
void doCommand(string com)
{
    cout << "> " << com << "\n";
    std::stringstream comss(com);
    string choice, word1, word2;
    comss >> choice >> word1 >> word2;
    messages.clear();

    if (choice == "6")
    {
        quitting = true;
        return;
    }
    if (choice == "0")
    {
        if (word1 == "") { addMessage("TYPE 0 AND THE FILE NAME, LIKE: 0 d400s.txt"); return; }
        if (theGraph.readFile(word1))
        {
            show = SHOW_PLAIN;
            addMessage("READ " + std::to_string(theGraph.cities.size()) + " CITIES AND "
                       + std::to_string(theGraph.roads.size()) + " ROADS FROM " + word1);
        }
        else
        {
            addMessage("COULD NOT OPEN " + word1);
        }
        return;
    }
    if (choice != "1" && choice != "2" && choice != "3" && choice != "4" && choice != "5")
    {
        addMessage("PLEASE CHOOSE 0 TO 6 FROM THE MENU");
        return;
    }
    if (theGraph.cities.empty())
    {
        addMessage("READ A GRAPH FILE FIRST (CHOICE 0)");
        return;
    }

    if (choice == "1")
    {
        theGraph.print();
        show = SHOW_PLAIN;
        addMessage(std::to_string(theGraph.cities.size()) + " CITIES AND "
                   + std::to_string(theGraph.roads.size()) + " ROADS. THE LIST IS PRINTED IN THE CONSOLE.");
    }
    else if (choice == "2")
    {
        theGraph.findComponents();
        show = SHOW_COMPONENTS;
        addMessage(std::to_string(theGraph.numComponents) + " CONNECTED COMPONENT(S)");
        for (int n = 1; n <= theGraph.numComponents; n++)
        {
            string line = std::to_string(n) + ":";
            for (unsigned i = 0; i < theGraph.cities.size(); i++)
            {
                if (theGraph.cities[i]->component == n) { line += " " + theGraph.cities[i]->name; }
            }
            addMessage(line);
        }
    }
    else if (choice == "3")
    {
        City* c = theGraph.findCity(word1);
        if (c == nullptr) { addMessage("NO CITY NAMED " + word1 + ". TYPE: 3 CITY"); return; }
        int count = theGraph.printTwoHopTrips(c);
        show = SHOW_TWO_HOP;
        startCity = c;
        addMessage(std::to_string(count) + " TWO-HOP TRIPS FROM " + c->name + ". THEY ARE LISTED IN THE CONSOLE.");
    }
    else
    {
        City* a = theGraph.findCity(word1);
        City* b = theGraph.findCity(word2);
        if (a == nullptr || b == nullptr)
        {
            addMessage("NEED 2 CITY NAMES, LIKE: " + choice + " LOS_ANGELES SEATTLE");
            return;
        }

        bool found;
        if (choice == "4") { found = theGraph.findPath(a, b, path); }
        else               { found = theGraph.shortestPath(a, b, path); }

        if (!found)
        {
            show = SHOW_PLAIN;
            cout << "No path from " << a->name << " to " << b->name << "\n";
            addMessage("NO PATH FROM " + a->name + " TO " + b->name + ". THEY ARE IN DIFFERENT COMPONENTS.");
            return;
        }

        if (choice == "4") { show = SHOW_PATH; cout << "Path:\n"; }
        else               { show = SHOW_SHORTEST; cout << "Shortest path:\n"; }
        theGraph.printPath(path);

        std::stringstream total;
        total << std::fixed << std::setprecision(4) << theGraph.pathLength(path);
        string route = path[0]->name;
        for (unsigned i = 1; i < path.size(); i++) { route += " -> " + path[i]->name; }

        if (choice == "4") { addMessage("A PATH, TOTAL DISTANCE " + total.str()); }
        else               { addMessage("SHORTEST PATH, TOTAL DISTANCE " + total.str()); }
        addMessage(route);
    }
}

void display(string typing)
{
    glClearColor(0.97f, 0.97f, 0.95f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    drawGraph(theGraph, show, startCity, path);
    drawLegend(theGraph, show);

    drawText("MENU", 0.5f, 0.92f, 0.03f);
    drawText("0 READ FILE", 0.5f, 0.85f, 0.02f);
    drawText("1 SHOW DATA", 0.5f, 0.80f, 0.02f);
    drawText("2 COMPONENTS", 0.5f, 0.75f, 0.02f);
    drawText("3 2-HOP: CITY", 0.5f, 0.70f, 0.02f);
    drawText("4 PATH: CITY CITY", 0.5f, 0.65f, 0.02f);
    drawText("5 SHORTEST: CITY CITY", 0.5f, 0.60f, 0.02f);
    drawText("6 QUIT", 0.5f, 0.55f, 0.02f);

    glColor3f(0.6f, 0.6f, 0.6f);
    glBegin(GL_LINES);
    glVertex3f(-1.0f, -0.475f, 0);
    glVertex3f(1.0f, -0.475f, 0);
    glEnd();

    for (unsigned i = 0; i < messages.size() && i < 7; i++)
    {
        drawText(messages[i], -0.95f, -0.53f - i * 0.058f, 0.024f);
    }

    glColor3f(0.88f, 0.90f, 0.95f);
    drawBox(-1.0f, -1.0f, 1.0f, -0.91f);
    drawText("CHOICE: " + typing + "_", -0.95f, -0.955f, 0.026f);
}

int main()
{
    sf::RenderWindow window(sf::VideoMode({760, 760}), "Homework 8 - Graphs");
    printMenu();

    string said = "";
    while (window.isOpen() && !quitting)
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {    window.close(); }
            else if ( event->is<sf::Event::TextEntered>())
            {
                const auto* keyPressed = event->getIf<sf::Event::TextEntered>();
                char32_t c = keyPressed->unicode;
                char ch = static_cast<char>(c);
                if (ch == '\n' || ch == '\r')
                {
                    doCommand(said);
                    said = "";
                    if (!quitting) { printMenu(); }
                }
                else if (ch == 8 || ch == 127)
                {
                    if (said.length() > 0) { said.pop_back(); }
                }
                else if (c >= 32 && c < 127)
                {
                    said += ch;
                }
            }
        }

        int w = window.getSize().x;
        int h = window.getSize().y;
        int side = std::min(w, h);
        glViewport((w - side) / 2, (h - side) / 2, side, side);

        display(said);
        window.display();
    }
    return 0;
}
