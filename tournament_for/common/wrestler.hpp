#ifndef WRESTLER_HPP
#define WRESTLER_HPP

class Wrestler
{
    char* full_name_;
    int year_of_born_;
    int age_;
    double weight_;
    int club_;

    public:

    Wrestler();
    Wrestler(char* full_name, int year_of_born, int age, double weight, int club);
    Wrestler(const Wrestler& other);
    Wrestler& operator=(const Wrestler& other);   

    const char* GetName()const;
    int GetYearOfBorn()const;
    int GetAge()const ;
    double GetWeight()const;
    int GetClub() const;

    ~Wrestler();
};

#endif
