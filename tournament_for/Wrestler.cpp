#include <iostream>
#include <cstring>
#include "wrestler.hpp"

Wrestler::Wrestler(char* full_name, int year_of_born, int age, double weight, int club) : full_name_(nullptr), year_of_born_(year_of_born), age_(age), weight_(weight), club_(club)
{
    if (full_name != nullptr)
    {
        full_name_ = new char[std::strlen(full_name)+1];
        full_name_ = std::strcpy(full_name_,full_name);
    }
} 

Wrestler::Wrestler(const Wrestler& other) : full_name_(nullptr),year_of_born_(other.year_of_born_), age_(other.age_), weight_(other.weight_), club_(other.club_)
{
      if(full_name_ != nullptr)
      {
          full_name_ = new char [std::strlen(full_name_)];
          full_name_ = std::strcpy(full_name_,other.full_name_);
      }
}

Wrestler& Wrestler::operator=(const Wrestler& other)
{
    if(this == &other) {return *this;}
    char* new_name = nullptr;
    if(other.full_name_ != nullptr)
    {
        new_name = new char [std::strlen(other.full_name_)+1];
        std::strcpy(new_name,other.full_name_);
    } 
    delete[] full_name_;
    full_name_ = new_name;
    age_ = other.age_;
    year_of_born_ = other.year_of_born_;
    weight_ = other.weight_;
    club_ = other.club_;
    

    return *this;
}

Wrestler::Wrestler() : full_name_(nullptr), year_of_born_{}, age_{},weight_{},club_{}{}

Wrestler::~Wrestler()
{
    delete[] full_name_;
}

const char* Wrestler::GetName() const {return full_name_;}
int Wrestler::GetYearOfBorn() const {return year_of_born_;}
int Wrestler::GetAge() const {return age_;}
double Wrestler::GetWeight()const {return weight_;}
int Wrestler::GetClub()const {return club_;}
