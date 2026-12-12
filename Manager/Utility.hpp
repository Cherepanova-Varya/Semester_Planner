#pragma once
#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

template <typename T>
T safeInput(const std::string& request) {
  T value;
  while (true) {
    std::cout << request;
    if (std::cin >> value) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      return value;
    } else {
      std::cout << "Input error! Please try again!\n";
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
  }
}

template <typename T>
void printCollection(const std::vector<T>& collection, const std::string& header) {
  std::cout << "\n    " << header << "\n";
  if (collection.empty()) {
    std::cout << "     Nothing was found\n";
    return;
  }
  for (size_t i = 0; i < collection.size(); ++i) {
    std::cout << collection[i] << "\n";
  }
  std::cout << "\n---------------------------------------------\n\n";
}

inline std::string addDaysToDate(const std::string& dateStr, int daysToAdd) {
  std::tm tm = {};
  std::istringstream ss(dateStr);
  ss >> std::get_time(&tm, "%Y-%m-%d");
  if (ss.fail()) {
    throw std::invalid_argument("Wrong format of date!");
  }

  tm.tm_mday += daysToAdd;
  std::mktime(&tm);

  std::ostringstream os;
  os << std::put_time(&tm, "%Y-%m-%d");
  return os.str();
}

inline std::string getDayOfWeek(const std::string& dateStr) {
  std::tm tm = {};
  std::istringstream ss(dateStr);
  ss >> std::get_time(&tm, "%Y-%m-%d");
  if (ss.fail()) {
    throw std::invalid_argument("Wrong format of date!");
  }

  std::mktime(&tm);

  static const std::string days[]{
    "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"
  };
  return days[tm.tm_wday];
}