#include "Grid.hpp"
#include <fstream>

Grid Grid::load(const std::string& path) {
    std::ifstream file(path);

    Grid grid;
    std::string line;
    int y = 0;
    while (std::getline(file, line)) {

        grid.m_rows.push_back(line);  // one line = one row

        // need cast because line.size() return the type size_t not int
        for (int x = 0; x < static_cast<int>(line.size()); ++x) {

            char current = line[x];

            // search for S and as start and G as goal
            if (current == 'S') {
                grid.m_start = Cell{x, y};
            }
            
            if (current == 'G') {
                grid.m_goal  = Cell{x, y};
            }
        }
        ++y;
    }
    return grid;
}

// the flip helper cell (x,y) -> m_rows[y][x] 
char Grid::at(Cell c) const {
    return m_rows[c.y][c.x];  
}

bool Grid::inBounds(Cell c) const {
    if (c.y < 0 || c.y >= static_cast<int>(m_rows.size())) return false;
    if (c.x < 0 || c.x >= static_cast<int>(m_rows[c.y].size())) return false;
    return true;
}

bool Grid::isOpen(Cell c) const {
    return inBounds(c) && at(c) != '#';
}

std::vector<Cell> Grid::neighbours(Cell c) const {

    std::vector<Cell> output;

    // check the four directions which are right, left, down, up
    const int dx[] = {1, -1, 0, 0};
    const int dy[] = {0, 0, 1, -1};

    for (int i = 0; i < 4; ++i) {

        Cell neighbour{c.x + dx[i], c.y + dy[i]};

        if (isOpen(neighbour)) {
            output.push_back(neighbour);
        }
    }

    return output;
}

Cell Grid::start() const { return m_start; }
Cell Grid::goal() const  { return m_goal; }

// for printing
const std::vector<std::string>& Grid::rows() const { return m_rows; }