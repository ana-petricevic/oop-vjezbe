#include <iostream>
#include <fstream>
#include <vector>
#include <iterator>
#include <algorithm>
#include <numeric>

int main() {
    std::ifstream ulaz("bodovi.txt");

    if (!ulaz) {
        std::cout << "Greska pri otvaranju datoteke!\n";
        return 1;
    }

    std::vector<int> bodovi{
    std::istream_iterator<int>(ulaz),
    std::istream_iterator<int>()
    };

    if (bodovi.empty()) {
        std::cout << "Datoteka je prazna!\n";
        return 1;
    }

    if (!std::all_of(bodovi.begin(), bodovi.end(),
        [](int x) {
            return x >= 0 && x <= 100;
        })) {

        std::cout << "Neispravni bodovi!\n";
        return 1;
    }

    double prosjek = std::accumulate(
        bodovi.begin(), bodovi.end(), 0.0
    ) / bodovi.size();

    int prolaz = std::count_if(
        bodovi.begin(), bodovi.end(),
        [](int x) {
            return x >= 50;
        }
    );

    int najbolji = *std::max_element(
        bodovi.begin(), bodovi.end()
    );

    std::cout << "studenata: " << bodovi.size() << '\n';
    std::cout << "prosjek: " << prosjek << '\n';
    std::cout << "prolaz: " << prolaz << '\n';
    std::cout << "najbolji: " << najbolji << '\n';


    std::ofstream izlaz("prolaz.txt");

    std::copy_if(
        bodovi.begin(), bodovi.end(),
        std::ostream_iterator<int>(izlaz, "\n"),
        [](int x) {
            return x >= 50;
        }
    );

    return 0;
}