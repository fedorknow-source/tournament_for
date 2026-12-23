#include <iostream>
#include <cstdlib>
#include <fstream>
#include <cstring>
#include "Roster.hpp"
#include <stdexcept>

Roster LoadRosterFromFile(const char* file_name)
{
    std::ifstream file(file_name);

    Roster result;

  if(!file.is_open()) { throw std::runtime_error("reading file err\n");}
  const char* del = ",:;";

  char line[256] = {};

  while(file.getline(line,sizeof(line)))
  {
      size_t len = std::strlen(line);
      if(len>0 && line[len - 1] == '\r')
      {
          line[len - 1] = '\0';
      }

      char* name = std::strtok(line,del);
      char* years_of_born_ = std::strtok(nullptr,del);
      char* weight_ = std::strtok(nullptr,del);
      char* club_ = std::strtok(nullptr,del);
      if(name != nullptr && years_of_born_ != nullptr && weight_ != nullptr && club_ != nullptr)
      {
          int year_of_born = std::atoi(years_of_born_);
          double weight = std::atof(weight_);
          int club = std::atoi(club_);

          if(year_of_born > 0 && weight > 0) 
          {
              result.PushBack(Wrestler(name,year_of_born,weight,club));
          }
      }
  }

    return result;
}
