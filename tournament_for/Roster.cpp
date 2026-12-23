#include "Roster.hpp"
#include <iostream>
#include <limits>
#include <cstring>

Roster::Roster() : wres_list_(nullptr), k_wres_{},mass_range_{}{}
Roster::Roster(size_t k_wres, size_t mass_range) : wres_list_(new Wrestler [mass_range]), k_wres_(k_wres), mass_range_(mass_range){}
Roster::Roster(const Roster& other) : wres_list_(nullptr),k_wres_(other.k_wres_),mass_range_(other.mass_range_)
{
    if(other.mass_range_>0)
    {
        Wrestler* new_list = new Wrestler[other.mass_range_];
        for(size_t i = 0; i<other.k_wres_; i++)
        {
            new_list[i] = other.wres_list_[i];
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
    delete[] wres_list_;
    mass_range_ = new_range;
    wres_list_ = new_mass;
}

Roster& Roster::operator=(const Roster& other)
{
    Wrestler* new_list = nullptr;
    if(this == &other){return *this;}
    if(other.wres_list_ != nullptr)
    {
      new_list = new Wrestler[other.mass_range_];
      for(size_t i = 0; i < other.k_wres_;i++)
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

Roster::~Roster(){delete[] wres_list_;}

size_t Roster::GetSize() const{return k_wres_;}

void Roster::SortByAge()
{
    if(k_wres_ < 2) {return;}
    for(size_t i = 0; i<k_wres_;i++)
    {
      size_t min_indx = i;
      for(size_t j = i+1; j<k_wres_;i++)
      {
          if(wres_list_[j].GetYearOfBorn() < wres_list_[min_indx].GetYearOfBorn())
          {
              min_indx = j;
          }
      }
      if(min_indx != i)
      {
          Wrestler wres_buff = wres_list_[i];
          wres_list_[i] = wres_list_[min_indx];
          wres_list_[min_indx] = wres_buff;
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
            wres_list_[i] = wres_list_[min_indx];
            wres_list_[min_indx] = buff;
        }
    }
}

const Wrestler& Roster::GetAt(size_t index)const
{
    if(index>=k_wres_)
    {
        throw std::out_of_range("k wres must be < POD\n");
    }
    return wres_list_[index];
}
void Roster::PushBack(const Wrestler& wrest)
{
    if(k_wres_ == mass_range_)
    {
       MemoryAdd();
    }
    wres_list_[k_wres_] = wrest;
    k_wres_++;
}
void Roster::Remove(size_t index)
{
  if(index>=k_wres_){ throw std::out_of_range("index must be less than k_wrestlers\n");}
  for(size_t i = index; i<k_wres_-1;i++)
  {
      wres_list_[i] = wres_list_[i+1];
  }
    k_wres_--;  
}
void Roster::Remove(const char* name)
{
    for(size_t i = 0; i<k_wres_;i++)
    {
        if(name == nullptr || wres_list_[i].GetName() == nullptr) {throw std::invalid_argument("unreal name");}
        if(std::strcmp(wres_list_[i].GetName(),name) == 0)
        {
          Remove(i);
          return;
        }
     }

    throw std::invalid_argument("Wrestler not found\n");
}

Roster Roster::Filter(int min_year, int max_year, double min_weight,double max_weight)const
{
    Roster result;

    for(size_t i = 0; i<k_wres_; i++)
    {
        if(wres_list_[i].GetYearOfBorn()>= min_year && wres_list_[i].GetYearOfBorn() <= max_year)
        {
            if(wres_list_[i].GetWeight() >= min_weight && wres_list_[i].GetWeight() <= max_weight)
            {
                result.PushBack(wres_list_[i]);
            }
        }
    }

    return result;
}
