#include "Grid.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
   
    if (argc < 2) {
        std::cout << "use it like: ./grid <map> <x> <y> [<x> <y> ...]\n";
        return 1;
    }

    Grid grid = Grid::load(argv[1]);

    for (const auto& row : grid.rows()) {
        std::cout << row << '\n';
    }

    Cell start = grid.start();
    Cell goal = grid.goal();
    std::cout << "start S = (" << start.x << ',' << start.y << ")\n";
    std::cout << "goal  G = (" << goal.x << ',' << goal.y << ")\n";

    // 2 by 2 one for x one for y
    for (int i = 2; i + 1 < argc; i += 2) {
        int x = std::stoi(argv[i]);
        int y = std::stoi(argv[i + 1]);
        Cell c{x, y};

        std::cout << "neighbours(" << c.x << ',' << c.y << "):";
        for (Cell neighbour: grid.neighbours(c)) {
            std::cout << " (" << neighbour.x << ',' << neighbour.y << ")";
        }
        std::cout << '\n';
    }
}