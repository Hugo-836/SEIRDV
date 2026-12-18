#include "Modele.h"

void Modele::initialiser(const Parametres& p_){
    p = p_;
}

Etat Modele::derivee(const Etat& e) const{
    double s = e.valeur(S);
    double ex = e.valeur(E);
    double i = e.valeur(I);

    double infection = p.get_beta() * s * i / p.get_N();

    double incubation = p.sigma() * ex;
    double guerison   = p.gamma() * i;
    double deces      = p.mu() * i;

    Etat d;
    d.initialiser();
    d.fixer(S, -infection);
    d.fixer(E, infection - incubation);
    d.fixer(I, incubation - guerison - deces);
    d.fixer(R, guerison);
    d.fixer(D, deces);

    return d;
}