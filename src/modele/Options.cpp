#include "modele/Options.hpp"

#include <cstring>
#include <cstdlib>
#include <iostream>

namespace modele {

Options Options::analyser(int argc, char* argv[]) {
    Options o;
    for (int i = 1; i + 1 < argc; i += 2) {
        const std::string cle = argv[i];
        if (cle == "dt") {
            o.dt = std::atof(argv[i + 1]);
        } else if (cle == "nombre") {
            o.nombre = std::atoi(argv[i + 1]);
        } else if (cle == "soliton") {
            o.solitons = std::atoi(argv[i + 1]);
        } else if (cle == "modePause") {
            o.pause = std::atoi(argv[i + 1]) < 0;
        }
    }
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "aide") == 0) {
            o.aide = true;
        }
    }
    return o;
}

} // namespace modele
