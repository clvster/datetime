#include "datetime.h"
#include <sstream>
#include <iomanip>

namespace DateTime {

std::string to_string(const time& X) {
  std::ostringstream out;
  out << std::setw(2) << std::setfill('0') << X.hour() << ':'
    << std::setw(2) << std::setfill('0') << X.minute() << ':'
    << std::setw(2) << std::setfill('0') << X.second();
  return out.str();
}


std::string to_string(const date& X) {
  std::ostringstream out;
  out << std::setw(4) << std::setfill('0') << X.year() << '.'
      << std::setw(2) << std::setfill('0') << X.month() << '.'
      << std::setw(2) << std::setfill('0') << X.day();
  return out.str();
}


std::string to_string(const datetime& X) {
  std::ostringstream out;
  out << std::setw(4) << std::setfill('0') << X.year() << '.'   // yyyy
      << std::setw(2) << std::setfill('0') << X.month() << '.'  // MM
      << std::setw(2) << std::setfill('0') << X.day() << ' '   // dd
      << std::setw(2) << std::setfill('0') << X.hour() << ':'  // HH
      << std::setw(2) << std::setfill('0') << X.minute() << ':'// mm
      << std::setw(2) << std::setfill('0') << X.second();      // ss
  return out.str();
}


std::string to_string(const timediff& X) {
  std::ostringstream out;
  out << X.days() << "d "
      << std::setw(2) << std::setfill('0') << X.hours() << ":"
      << std::setw(2) << std::setfill('0') << X.minutes() << ":"
      << std::setw(2) << std::setfill('0') << X.seconds();
  return out.str();
}

}

