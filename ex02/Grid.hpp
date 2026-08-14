#pragma once
#include <string>
#include <vector>

struct Cell { int x, y; };

class Grid {
public:
    static Grid load(const std::string& path);
    bool inBounds(Cell c) const;
    bool isOpen(Cell c) const;                   // in bounds and not '#'
    std::vector<Cell> neighbours(Cell c) const;  // walkable 4-neighbours
    Cell start() const;   // the 'S'
    Cell goal()  const;   // the 'G'

    const std::vector<std::string>& rows() const;   // for printing the map

private:
    char at(Cell c) const;   // the flip (x,y) -> [y][x]

    std::vector<std::string> m_rows;
    Cell m_start;
    Cell m_goal;
};