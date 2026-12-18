#include <iostream>
#include <cmath>
#include "Etat.h"
#include "Parametres.h"
#include "Modele.h"
 
using namespace std;
 
int main()
{
    Parametres p;
    p.set_N(1000000);
    p.set_T_e(5.0);
    p.set_T_i(7.0);
    p.set_f(0.005);
    p.set_beta(2.5 / 7.0);
    p.set_dt(0.1);
    p.set_T_sim(200.0);
 
    Modele modele;
    modele.initialiser(p);
 
    double I0 = 10.0;
    Etat etat;
    etat.initialiser();
    etat.fixer(S, p.get_N() - I0);
    etat.fixer(I, I0);
 
    const double dt = p.get_dt();
    const int nbPas = static_cast<int>(round(p.get_T_sim() / dt));
    const int pasParJour = static_cast<int>(round(1.0 / dt));
 
    cout << "jour\tS\tE\tI\tR\tD\ttotal" << endl;
 
    for (int k = 0; k <= nbPas; ++k) {
        if (k % pasParJour == 0) {
            cout << k / pasParJour << '\t'
                 << etat.valeur(S) << '\t'
                 << etat.valeur(E) << '\t'
                 << etat.valeur(I) << '\t'
                 << etat.valeur(R) << '\t'
                 << etat.valeur(D) << '\t'
                 << etat.total() << endl;
        }
 
        Etat d = modele.derivee(etat);
        etat.ajouterMultiple(d, dt);
    }
 
    return 0;
}