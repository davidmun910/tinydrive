#include "tml/build_info.hpp"

#include <iostream>

int main() {
    std::cout << tml::to_string(tml::build_info());
}
