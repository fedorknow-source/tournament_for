#include<iostream>
#include <cstddef>
#include <exception>
#include "Roster.hpp"
#include "parser.hpp"

int main()
{
    try
    {
       Roster actual_roster = LoadRosterFromFile("data/wrestlerTest.cvs");
       size_t size = actual_roster.GetSize();
       for(size_t i = 0; i<size; i++)
       {
           std::cout<<actual_roster.GetAt(i);
       }

       Roster roster_cp;
       roster_cp = actual_roster;
       actual_roster.Remove(size_t(1));
       actual_roster.Remove("");


    }

    catch(std::exception& e)
    {
        std::cerr(e.what()"\n");
        return 1;
    }
}
