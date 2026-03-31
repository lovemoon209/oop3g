#pragma once
#include "BitString.h"

class Set : public BitString {
private:
  static void validateElement(int element);

public:
  Set();
  explicit Set(int element);
  Set(unsigned long high, unsigned long low);
  Set(const BitString &bits);
  Set(const Set &other);

  Set &operator=(const Set &other);

  void include(int element);
  void exclude(int element);
  bool contains(int element) const;
  int count() const;

  void Read();
  std::string toString() const;

  friend Set &operator+=(Set &lhs, const Set &rhs); // Union
  friend Set &operator*=(Set &lhs, const Set &rhs); // Intersection
  friend Set &operator-=(Set &lhs, const Set &rhs); // Difference
  friend Set &operator^=(Set &lhs, const Set &rhs); // Symmetric difference
  friend Set operator+(const Set &lhs, const Set &rhs);
  friend Set operator*(const Set &lhs, const Set &rhs);
  friend Set operator-(const Set &lhs, const Set &rhs);

  friend bool operator==(const Set &lhs, const Set &rhs);
  friend bool operator<(const Set &lhs, const Set &rhs);
  friend bool operator>(const Set &lhs, const Set &rhs);
  friend bool operator!=(const Set &lhs, const Set &rhs);
  friend bool operator<=(const Set &lhs, const Set &rhs);
  friend bool operator>=(const Set &lhs, const Set &rhs);

  friend std::istream &operator>>(std::istream &in, Set &value);
  friend std::ostream &operator<<(std::ostream &out, const Set &value);
};