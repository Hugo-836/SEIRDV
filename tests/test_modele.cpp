#include "Tests.h"
#include "Verif.h"
#include "Modele.h"
#include <cmath>

using namespace std;


static Parametres parametresTest(){
    Parametres p;
    p.set_N(1000000);
    p.set_T_e(5.0);
    p.set_T_i(7.0);
    p.set_f(0.01);
    p.set_beta(0.4);
    p.set_dt(0.1);
    p.set_T_sim(200.0);
    return p;
}

static Etat etatInitial(double N, double I0){
    Etat e;
    e.initialiser();
    e.fixer(S, N - I0);
    e.fixer(I, I0);
    return e;
}

static void testConservationDerivee(){
    Parametres p = parametresTest();
    Modele m;
    m.initialiser(p);

    Etat e = etatInitial(p.get_N(), 1.0);
    e.fixer(E, 500.0);
    e.fixer(R, 2000.0);

    Etat d = m.derivee(e);
    verifierProche(d.total(), 0.0, 1e-9, "somme des dérivées nulle");
}

static void testBetaNul(){
    Parametres p = parametresTest();
    p.set_beta(0.0);
    Modele m;
    m.initialiser(p);

    Etat e = etatInitial(p.get_N(), 100.0);
    Etat d = m.derivee(e);
    verifierProche(d.valeur(S), 0.0, 1e-12, "beta = 0 : dS/dt nul");
    verifier(d.valeur(I) < 0.0, "beta = 0 : I décroît");
}

static void testSimulation(){
    Parametres p = parametresTest();
    Modele m;
    m.initialiser(p);

    Etat e = etatInitial(p.get_N(), 10.0);
    const double dt = p.get_dt();
    const int nbPas = static_cast<int>(round(p.get_T_sim() / dt));

    bool positif = true;
    double ecartMax = 0.0;

    for (int k = 0; k < nbPas; ++k) {
        Etat d = m.derivee(e);
        e.ajouterMultiple(d, dt);

        for (int c = 0; c < NB_COMPARTIMENTS; ++c) {
            if (e.valeur(static_cast<Compartiment>(c)) < 0.0) {
                positif = false;
            }
        }
        ecartMax = max(ecartMax, fabs(e.total() - p.get_N()));
    }

    verifier(positif, "simulation : aucun compartiment négatif");
    verifierProche(ecartMax, 0.0, 1e-6, "simulation : total constant");
    verifier(e.valeur(R) > e.valeur(I), "simulation : l'épidémie a eu lieu");
}


void testsModele(){
    testConservationDerivee();
    testBetaNul();
    testSimulation();
}
