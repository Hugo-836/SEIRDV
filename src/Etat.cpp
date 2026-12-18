#include "Etat.h"

using namespace std;

void Etat::initialiser(){
    vector<double> val(NB_COMPARTIMENTS);
    valeurs = val;
}

double Etat::valeur(Compartiment c) const{
    return valeurs[c];
}

void Etat::fixer(Compartiment c, double v){
    valeurs[c] = v;
}

double Etat::total() const{
    double t=0;
    for (auto& val : valeurs) {
        t += val;
    }
    return t;
}

void Etat::ajouterMultiple(const Etat& autre, double facteur){
    for (size_t k = 0; k < valeurs.size(); ++k) {
        valeurs[k] += facteur * autre.valeurs[k];
    }
}