#pragma once

class Parametres{
private:
    double beta;
    double T_e;
    double T_i;
    double f;
    double N;
    double dt;
    double T_sim;

public:
    double get_beta() const;
    double get_T_e() const;
    double get_T_i() const;
    double get_f() const;
    double get_N() const;
    double get_dt() const;
    double get_T_sim() const;

    double sigma() const;
    double gamma() const;
    double mu() const;

    void set_beta(double beta_);
    void set_T_e(double T_e_);
    void set_T_i(double T_i_);
    void set_f(double f_);
    void set_N(double N_);
    void set_dt(double dt_);
    void set_T_sim(double T_sim_);

};