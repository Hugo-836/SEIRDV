#pragma once
#include <vector>

enum Compartiment{
    S,
    E,
    I,
    R,
    D,
    NB_COMPARTIMENTS
};

class Etat{
private:
    std::vector<double> valeurs;

public:
    void initialiser();
    double valeur(Compartiment c) const;
    void fixer(Compartiment c, double v);
    double total() const;
    void ajouterMultiple(const Etat& autre, double facteur);
};

