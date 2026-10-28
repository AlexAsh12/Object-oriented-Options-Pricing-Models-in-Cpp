#ifndef OPTION_H
#define OPTION_H



class Option {
public:
    Option(double expiry);
    virtual ~Option();
    double getExpiry() const;
    virtual double payoff(double)=0;
private:
    double _expiry;
};



#endif //OPTION_H
