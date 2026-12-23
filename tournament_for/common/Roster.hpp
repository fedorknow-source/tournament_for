#ifndef HPP_ROSTER
#define HPP_ROSTER

#include "wrestler.hpp"
#include <iostream>

class Roster
{
    Wrestler* wres_list_;
    size_t k_wres_;
    size_t mass_range_;

    void MemoryAdd();

    public:
   
    Roster();
    Roster(size_t k_wres, size_t mass_range);
    Roster(const Roster& other);
    Roster& operator=(const Roster& other);
    ~Roster();

    void PushBack(const Wrestler& wrest);
    size_t GetSize()const;
    const Wrestler& GetAt(size_t k_wres)const;
    void SortByWeight();
    void SortByAge();
    Roster Filter(int min_year, int max_year, double min_weight, double max_weight)const;
    void Remove(size_t index);
    void Remove(const char* name);
};

#endif
