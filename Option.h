#ifndef OPTION_H
#define OPTION_H

#include <vector>



class Option {
public:
    Option(double expiry);
    virtual ~Option();         //On utilise virtual devant le destructeur pour appeller le destructeur de la classe fille avant celui de Option
    double getExpiry() const;   //On met const pour confirmer qu'on ne modifiera pas expiry
    virtual double payoff(double)=0;  //On met payoff(double)=0 pour la methode virtuelle pure
    virtual double payoffPath(std::vector<double> path);  //Partie III : payoff sur le chemin (S_t1, ..., S_tm), par defaut h(S_tm)
    virtual bool isAsianOption();  //Partie III : false par defaut, redefini dans AsianOption
    virtual bool isAmericanOption(); //Partie IV : false par defaut, redefini dans AmericanOption
private:
    double _expiry;
};



#endif //OPTION_H
