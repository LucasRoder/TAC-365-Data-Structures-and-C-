#include "Graph.h"
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
using std::cout;

string toUpper(string s)
{
    for (unsigned i = 0; i < s.length(); i++)
    {
        s[i] = toupper(s[i]);
    }
    return s;
}

City::City(string n, double xx, double yy)
{
    name = n;
    x = xx;
    y = yy;
    component = 0;
    visited = false;
    previous = nullptr;
    distance = 0;
}

Road::Road(string n, City* c1, City* c2, double w)
{
    name = n;
    city1 = c1;
    city2 = c2;
    weight = w;
}

City* Road::otherEnd(City* c)
{
    if (c == city1) { return city2; }
    return city1;
}

Graph::Graph()
{
    numComponents = 0;
}

Graph::~Graph()
{
    clear();
}

void Graph::clear()
{
    for (unsigned i = 0; i < cities.size(); i++) { delete cities[i]; }
    for (unsigned i = 0; i < roads.size(); i++) { delete roads[i]; }
    cities.clear();
    roads.clear();
    numComponents = 0;
}

City* Graph::findCity(string name)
{
    for (unsigned i = 0; i < cities.size(); i++)
    {
        if (toUpper(cities[i]->name) == toUpper(name)) { return cities[i]; }
    }
    return nullptr;
}

Road* Graph::roadBetween(City* a, City* b)
{
    Road* best = nullptr;
    for (unsigned i = 0; i < a->roads.size(); i++)
    {
        Road* r = a->roads[i];
        if (r->otherEnd(a) == b)
        {
            if (best == nullptr || r->weight < best->weight) { best = r; }
        }
    }
    return best;
}

vector<City*> Graph::neighbors(City* c)
{
    vector<City*> result;
    for (unsigned i = 0; i < c->roads.size(); i++)
    {
        City* other = c->roads[i]->otherEnd(c);

        bool alreadyHave = false;
        for (unsigned j = 0; j < result.size(); j++)
        {
            if (result[j] == other) { alreadyHave = true; }
        }
        if (!alreadyHave && other != c) { result.push_back(other); }
    }
    return result;
}

// 0. read the cities and roads from a file
bool Graph::readFile(string fileName)
{
    std::ifstream file(fileName);
    if (!file)
    {
        cout << "Could not open " << fileName << "\n";
        return false;
    }
    clear();

    string line;
    while (getline(file, line))
    {
        std::stringstream ss(line);
        string kind;
        ss >> kind;

        if (kind == "city")
        {
            string name;
            double x, y;
            ss >> name >> x >> y;
            cities.push_back(new City(name, x, y));
        }
        else if (kind == "road")
        {
            string roadName, name1, name2;
            ss >> roadName >> name1 >> name2;
            City* c1 = findCity(name1);
            City* c2 = findCity(name2);
            if (c1 == nullptr || c2 == nullptr)
            {
                cout << "Skipping road " << roadName << ": unknown city\n";
                continue;
            }

            double weight;
            // no weight given, so use the distance between the cities
            if (!(ss >> weight))
            {
                double dx = c1->x - c2->x;
                double dy = c1->y - c2->y;
                weight = sqrt(dx * dx + dy * dy);
            }

            Road* r = new Road(roadName, c1, c2, weight);
            roads.push_back(r);
            c1->roads.push_back(r);
            c2->roads.push_back(r);
        }
    }
    cout << "Read " << cities.size() << " cities and " << roads.size() << " roads\n";
    return true;
}

void Graph::print()
{
    cout << std::fixed << std::setprecision(4);
    cout << "CITIES (" << cities.size() << ")\n";
    for (unsigned i = 0; i < cities.size(); i++)
    {
        City* c = cities[i];
        cout << "  " << std::left << std::setw(16) << c->name
             << " x=" << c->x << "  y=" << c->y
             << "  roads=" << c->roads.size();
        if (c->component > 0) { cout << "  component=" << c->component; }
        cout << "\n";
    }
    cout << "ROADS (" << roads.size() << ")\n";
    for (unsigned i = 0; i < roads.size(); i++)
    {
        Road* r = roads[i];
        cout << "  " << std::setw(7) << r->name << " " << std::setw(16) << r->city1->name
             << std::setw(16) << r->city2->name << r->weight << "\n";
    }
}

// 2. number the connected components starting at 1
void Graph::findComponents()
{
    for (unsigned i = 0; i < cities.size(); i++) { cities[i]->component = 0; }

    numComponents = 0;
    for (unsigned i = 0; i < cities.size(); i++)
    {
        if (cities[i]->component == 0)
        {
            numComponents++;
            markComponent(cities[i], numComponents);
        }
    }

    cout << numComponents << " connected component(s)\n";
    for (int n = 1; n <= numComponents; n++)
    {
        cout << "  " << n << ":";
        for (unsigned i = 0; i < cities.size(); i++)
        {
            if (cities[i]->component == n) { cout << " " << cities[i]->name; }
        }
        cout << "\n";
    }
}

void Graph::markComponent(City* c, int number)
{
    if (c->component != 0) { return; }
    c->component = number;
    vector<City*> next = neighbors(c);
    for (unsigned i = 0; i < next.size(); i++)
    {
        markComponent(next[i], number);
    }
}

// 3. print every trip start -> middle -> end
int Graph::printTwoHopTrips(City* start)
{
    int count = 0;
    vector<City*> firstHops = neighbors(start);
    for (unsigned i = 0; i < firstHops.size(); i++)
    {
        City* middle = firstHops[i];
        vector<City*> secondHops = neighbors(middle);
        for (unsigned j = 0; j < secondHops.size(); j++)
        {
            City* end = secondHops[j];
            if (end != start)
            {
                cout << "  " << start->name << " -> " << middle->name << " -> " << end->name << "\n";
                count++;
            }
        }
    }
    cout << count << " two-hop trips from " << start->name << "\n";
    return count;
}

// 4. breadth first search
bool Graph::findPath(City* start, City* end, vector<City*>& path)
{
    for (unsigned i = 0; i < cities.size(); i++)
    {
        cities[i]->visited = false;
        cities[i]->previous = nullptr;
    }

    vector<City*> toVisit;
    unsigned front = 0;
    toVisit.push_back(start);
    start->visited = true;

    while (front < toVisit.size())
    {
        City* c = toVisit[front];
        front++;
        if (c == end)
        {
            buildPath(end, path);
            return true;
        }

        vector<City*> next = neighbors(c);
        for (unsigned i = 0; i < next.size(); i++)
        {
            if (!next[i]->visited)
            {
                next[i]->visited = true;
                next[i]->previous = c;
                toVisit.push_back(next[i]);
            }
        }
    }
    return false;
}

// 5. Dijkstra's algorithm
bool Graph::shortestPath(City* start, City* end, vector<City*>& path)
{
    const double INFINITE = 1e100;
    for (unsigned i = 0; i < cities.size(); i++)
    {
        cities[i]->visited = false;
        cities[i]->previous = nullptr;
        cities[i]->distance = INFINITE;
    }
    start->distance = 0;

    while (true)
    {
        City* closest = nullptr;
        for (unsigned i = 0; i < cities.size(); i++)
        {
            City* c = cities[i];
            if (!c->visited && c->distance < INFINITE)
            {
                if (closest == nullptr || c->distance < closest->distance) { closest = c; }
            }
        }

        if (closest == nullptr) { return false; }
        if (closest == end) { break; }
        closest->visited = true;

        vector<City*> next = neighbors(closest);
        for (unsigned i = 0; i < next.size(); i++)
        {
            double newDistance = closest->distance + roadBetween(closest, next[i])->weight;
            if (newDistance < next[i]->distance)
            {
                next[i]->distance = newDistance;
                next[i]->previous = closest;
            }
        }
    }

    buildPath(end, path);
    return true;
}

void Graph::buildPath(City* end, vector<City*>& path)
{
    vector<City*> backwards;
    for (City* c = end; c != nullptr; c = c->previous)
    {
        backwards.push_back(c);
    }

    path.clear();
    for (int i = backwards.size() - 1; i >= 0; i--)
    {
        path.push_back(backwards[i]);
    }
}

double Graph::pathLength(vector<City*>& path)
{
    double total = 0;
    for (unsigned i = 0; i + 1 < path.size(); i++)
    {
        total += roadBetween(path[i], path[i + 1])->weight;
    }
    return total;
}

void Graph::printPath(vector<City*>& path)
{
    cout << std::fixed << std::setprecision(4);
    for (unsigned i = 0; i + 1 < path.size(); i++)
    {
        Road* r = roadBetween(path[i], path[i + 1]);
        cout << "  " << path[i]->name << " -> " << path[i + 1]->name
             << " on " << r->name << " (" << r->weight << ")\n";
    }
    cout << "  total distance: " << pathLength(path) << "\n";
}
