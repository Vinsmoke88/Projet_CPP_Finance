#include "MT.h"

MT::MT() : _gen(std::random_device{}()) {}

MT& MT::getInstance() {
    // Created only once, at the first call
    static MT instance;
    return instance;
}

double MT::rand_unif() {
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(getInstance()._gen);
}

double MT::rand_norm() {
    std::normal_distribution<double> dist(0.0, 1.0);
    return dist(getInstance()._gen);
}