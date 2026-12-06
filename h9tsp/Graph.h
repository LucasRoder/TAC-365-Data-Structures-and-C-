#pragma once

#include <string>
#include <vector>
using std::string;
using std::vector;

class Road;

class City
{
public:
    string name;
    double x;
    double y;
    vector<Road*> roads;
    int component;

    bool visited;
    City* previous;
    double distance;

    City(string n, double xx, double yy);
};

class Road
{
public:
    string name;
    City* city1;
    City* city2;
    double weight;

    Road(string n, City* c1, City* c2, double w);

    City* otherEnd(City* c);
};

class Graph
{
public:
    vector<City*> cities;
    vector<Road*> roads;
    int numComponents;

    // for the traveling sales being
    vector<City*> tour;
    vector<City*> bestTour;
    double bestLength;
    long long steps;
    bool stopped;

    Graph();
    ~Graph();
    void clear();

    bool readFile(string fileName);
    void print();
    void findComponents();
    int printTwoHopTrips(City* start);
    bool findPath(City* start, City* end, vector<City*>& path);
    bool shortestPath(City* start, City* end, vector<City*>& path);

    City* findCity(string name);
    vector<City*> neighbors(City* c);
    Road* roadBetween(City* a, City* b);
    double pathLength(vector<City*>& path);
    void printPath(vector<City*>& path);

    void addAllRoads();
    void makeRandomCities(int n);
    bool solveTSP();

private:
    void markComponent(City* c, int number);
    void buildPath(City* end, vector<City*>& path);
    void tryTours(City* here, double lengthSoFar);
};

double distance(City* a, City* b);

// in main.cpp
bool showProgress();

string toUpper(string s);
