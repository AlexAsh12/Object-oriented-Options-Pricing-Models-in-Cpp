#ifndef OPTION_H
#define OPTION_H



class Option {
public:
    Option(double expiry);
    virtual ~Option();         //On utilise virtual devant le destructeur pour appeller le destructeur de la classe fille avant celui de Option
    double getExpiry() const;   //On met const pour confirmer qu'on ne modifiera pas expiry
    virtual double payoff(double)=0;  //On met payoff(double)=0 pour la methode virtuelle pure
private:
    double _expiry;
};



#endif //OPTION_H
