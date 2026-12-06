Homework 8 - Graphs          TAC 365 Fall 2026
Lucas Roder

Files
  main.cpp        the menu and the window
  Graph.h/.cpp    City, Road and Graph classes and the graph algorithms
  GraphView.h/.cpp  draws the graph in color with OpenGL
  Nummy.h/.cpp    letter drawing from class (only the #include line changed)
  d300s.txt d400s.txt d500s.txt   data files

Build and run (needs SFML 3: brew install sfml)
  cmake -S . -B build
  cmake --build build
  cd build
  ./h8graphs
  (or open the folder in CLion and run it)

Click on the window, type a choice, press Enter:
  0 d400s.txt               read a graph file
  1                         print the cities and roads (in the console)
  2                         connected components (each one a different color)
  3 spokane                 all 2-hop trips from a city
  4 los_angeles seattle     a path (breadth first search, fewest roads)
  5 los_angeles seattle     the shortest path (Dijkstra's algorithm)
  6                         quit

Notes
  - City names can be typed in small or capital letters.
  - A road with no weight gets the straight line distance between its cities.
  - The data files often have 2 roads between the same 2 cities
    (one from each end). The searches use the cheaper one.
  - The drawing is scaled to fit the window, so any coordinates work
    (the data files use -1 to 1, the assignment example uses 0 to 700).
