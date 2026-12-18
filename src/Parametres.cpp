#include "Parametres.h"
#include <iostream>

using namespace std;

double Parametres::get_beta() const{
    return beta;
}

double Parametres::get_T_e() const{
    return T_e;
}

double Parametres::get_T_i() const{
    return T_i;
}

double Parametres::get_f() const{
    return f;
}

double Parametres::get_N() const{
    return N;
}

double Parametres::get_dt() const{
    return dt;
}

double Parametres::get_T_sim() const{
    return T_sim;
}



double Parametres::sigma() const{
    return 1/T_e;
}

double Parametres::gamma() const{
    return (1-f)/T_i;
}

double Parametres::mu() const{
    return f/T_i;
}



void Parametres::set_beta(double beta_){
    if (beta_ < 0) {
        cerr << "valeur négative" << endl;
    } else {
        beta = beta_;
    }
}

void Parametres::set_T_e(double T_e_){
    if (T_e_ <= 0) {
        cerr << "valeur négative ou nulle" << endl;
    } else {
        T_e = T_e_;
    }
}

void Parametres::set_T_i(double T_i_){
    if (T_i_ <= 0) {
        cerr << "valeur négative ou nulle" << endl;
    } else {
        T_i = T_i_;
    }
}

void Parametres::set_f(double f_){
    if (f_ < 0 or f_ > 1) {
        cerr << "valeur en dehors de [0,1]" << endl;
    } else {
        f = f_;
    }
}

void Parametres::set_N(double N_){
    if (N_ <= 0) {
        cerr << "valeur négative ou nulle" << endl;
    } else {
        N = N_;
    }
}

void Parametres::set_dt(double dt_){
    if (dt_ <= 0) {
        cerr << "valeur négative ou nulle" << endl;
    } else {
        dt = dt_;
    }
}

void Parametres::set_T_sim(double T_sim_){
    if (T_sim_ <= 0) {
        cerr << "valeur négative ou nulle" << endl;
    } else {
        T_sim = T_sim_;
    }
}