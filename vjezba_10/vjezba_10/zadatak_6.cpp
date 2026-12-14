#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>

template <typename T>
class Grid {
private:
    std::vector<std::vector<T>> cells;
public:

    Grid(int r, int c, const T& value) {
        if (r <= 0 || c <= 0) {
            throw std::invalid_argument(
                "mreza mora imati barem jedno polje"
            );
        }
        cells = std::vector<std::vector<T>>(
            r, std::vector<T>(c, value)
        );
    }

    int rows() const {
        return cells.size();
    }

    int cols() const {
        return cells[0].size();
    }

    bool contains(int r, int c) const {
        return r >= 0 && r < rows() &&
            c >= 0 && c < cols();
    }

    T& at(int r, int c) {
        if (!contains(r, c)) {
            throw std::out_of_range("polje izvan mreze");
        }

        return cells[r][c];
    }

    const T& at(int r, int c) const {
        if (!contains(r, c)) {
            throw std::out_of_range("polje izvan mreze");
        }

        return cells[r][c];
    }

    void fill(const T& value) {
        std::for_each(
            cells.begin(), cells.end(),
            [&value](std::vector<T>& row) {
                std::fill(row.begin(), row.end(), value);
            }
        );
    }

    int count_cells(const T& value) const {
        int count = 0;

        std::for_each(
            cells.begin(), cells.end(),
            [&value, &count](const std::vector<T>& row) {
                count += std::count(
                    row.begin(), row.end(), value
                );
            }
        );
        return count;
    }
};

template <typename T>
void print(const Grid<T>& grid) {
    for (int r = 0; r < grid.rows(); ++r) {
        for (int c = 0; c < grid.cols(); ++c) {
            std::cout << grid.at(r, c) << ' ';
        }
        std::cout << '\n';
    }
}
int main() {
    Grid<char> map(3, 5, '.');

    std::cout << map.rows() << 'x' << map.cols() << '\n';

    for (int c = 0; c < map.cols(); ++c)
        map.at(0, c) = '#';

    map.at(2, 4) = 'D';

    print(map);

    std::cout << "zidova: "
        << map.count_cells('#') << '\n';

    Grid<int> visits(2, 3, 0);

    ++visits.at(1, 2);
    ++visits.at(1, 2);
    ++visits.at(0, 0);

    print(visits);

    std::cout << "neposjecenih: "
        << visits.count_cells(0) << '\n';

    visits.fill(7);

    print(visits);

    const Grid<int>& view = visits;

    std::cout << view.at(1, 1) << ' '
        << std::boolalpha
        << view.contains(2, 0) << '\n';

    try {
        map.at(3, 0) = '#';
    }
    catch (const std::out_of_range& e) {
        std::cout << "greska: " << e.what() << '\n';
    }

    try {
        Grid<char> none(0, 4, '.');
    }
    catch (const std::invalid_argument& e) {
        std::cout << "greska: " << e.what() << '\n';
    }

    return 0;
}