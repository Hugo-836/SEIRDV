#include "Verif.h"
#include <iostream>
#include <cmath>

using namespace std;

static int nbReussites = 0;
static int nbEchecs = 0;

void verifier(bool condition, const string& message){
    if (condition) {
        ++nbReussites;
        cout << "[ OK    ] " << message << endl;
    } else {
        ++nbEchecs;
        cout << "[ ECHEC ] " << message << endl;
    }
}

void verifierProche(double a, double b, double tolerance, const string& message){
    bool ok = fabs(a - b) <= tolerance;
    if (not ok) {
        cout << "          obtenu " << a << ", attendu " << b
             << " (tolérance " << tolerance << ")" << endl;
    }
    verifier(ok, message);
}

int bilan(){
    cout << endl << "Bilan : " << nbReussites << " réussi(s), "
         << nbEchecs << " échec(s)" << endl;
    if (nbEchecs > 0) {
        return 1;
    }
    return 0;
}
