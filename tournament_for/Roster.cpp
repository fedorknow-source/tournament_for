#include "Roster.hpp"
#include <iostream>
#include <numeric_limits>

Roster::Roster() : wres_list_(nullptr), k_wres_{},mass_range_{};
Roster::Roster(size_t k_wres, size_t mass_range) : wres_list(new Wrestler [mass_range_]), k_wres_(k_wres), mass_range_(mass_range){}
Roster::Roster(const Roster& other) : wres_list_(nullptr),k_wres_(other.k_wres_),mass_range_(other.mass_range)
{
    if(other.mass_range>0)
    {
        Wrestler* new_list = new Wrestler[other.mass_range];
        for(size_t i = 0; i<other.k_wres; i++)
        {
            new_list[i] = other.wres_list[i];
        }
        wres_list_ = new_list;
    }
}

void Roster::MemoryAdd()
{
    size_t new_range{};
    if(mass_range_ == 0)
    {
        new_range = 4;
    }
    else
    {
        new_range = mass_range_*2;
    }

    Wrestler* new_mass = new Wrestler[new_range];
    for(size_t i = 0; i<k_wres_; i++)
    {
        new_mass[i] = wres_list_[i];
    }
    delete[] wres_list;
    mass_range_ = new_range;
    wres_list_ = new_mass;
}

Roster::Roster& operator=(const Roster& other)
{
    Wrestler* new_list = nullptr;
    if(this == &other){return *this;}
    if(other.wres_list != nullptr)
    {
      new_list = new Wrestler[other.mass_range_];
      for(size_t i = 0; i < other.k_wres_)
      {
          new_list[i] = other.wres_list_[i];
      }
    }
    delete[] wres_list_;
    wres_list_ = new_list;
    k_wres_ = other.k_wres_;
    mass_range_ = other.mass_range_;
    return *this;
}

Roster::~Roster(){delete[] wres_list_}

size_t Roster::GetSize() const{return k_wres;}

void Roster::SortByAge()
{
    if(k_wres_ < 2) {return;}
    for(size_t i = 0; i<k_wres_;i++)
    {
      size_t min_indx = i;
      for(size_t j = i+1; j<k_wres_;i++)
      {
          if(wres_list[j].GetYearsOfBorn() < wres_list_[min_indx].GetYearsOfBorn)
          {
              min_indx = j;
          }
      }
      if(min_indx != i)
      {
          Wrestler wres_buff = wres_list_[i];
          wres_list_[i] = wres_list_[min_indx];
          wres_list[min_indx] = wres_buff;
      }
    }
}

void Roster::SortByWeight()
{
    if (k_wres_<2) {return;}

    for(size_t i = 0; i<k_wres_;i++)
    {
        size_t min_indx = i;
        for(size_t j = 0; j<k_wres_; j++)
        {
            if(wres_list_[j].GetWeight() < wres_list_[i].GetWeight())
            {
                min_indx = j;
            }
        }

        if(min_indx != i)
        {
            Wrestler buff = wres_list_[i];
            wres_list[i] = wres_list_[min_indx];
            wres_list_[min_indx] = buff;
        }
    }
}

