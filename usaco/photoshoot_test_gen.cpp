#include <iostream>
#include <random>

inline auto seeder = std::random_device{};
inline auto gen = std::mt19937(seeder());
inline auto dist = std::uniform_real_distribution<>{0.0, 1.0};

char gen_letter() { return dist(gen) > 0.5 ? 'G' : 'H'; }

int main(int argc, char **argv) {
    if (argc != 3) {
        std::cout << "usage: ./test_gen <num-gens> <num-elements>\n";
        return EXIT_FAILURE;
    }

    int numGen = std::stoi(argv[1]);
    const int numElements = std::stoi(argv[2]);
    if (numElements % 2 != 0) {
        std::cout << "<num-elements> must be even.\n";
        return EXIT_FAILURE;
    }
    while (numGen--) {
        int count{numElements};
        while (count--) {
            std::cout << gen_letter();
        }
        std::cout << '\n';
    }

    return EXIT_SUCCESS;
}
