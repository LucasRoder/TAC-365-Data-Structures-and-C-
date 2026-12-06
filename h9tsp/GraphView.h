#pragma once

#include "Graph.h"

const int SHOW_PLAIN = 0;
const int SHOW_COMPONENTS = 2;
const int SHOW_TWO_HOP = 3;
const int SHOW_PATH = 4;
const int SHOW_SHORTEST = 5;
const int SHOW_TOUR = 8;

void drawGraph(Graph& g, int show, City* start, vector<City*>& path);
void drawLegend(Graph& g, int show);
void drawText(string s, float x, float y, float size);
void drawBox(float x1, float y1, float x2, float y2);
string numberText(double d);
