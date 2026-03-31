#include "Set.h"
#include <bitset>
#include <iostream>
#include <stdexcept>
#include <string>

void Set::validateElement(int element) {
  if (element < 0 || element >= 64) {
    throw std::out_of_range("Елемент повинен бути в діапазоні [0, 63]");
  }
}

Set::Set() : BitString(0, 0) {}

Set::Set(int element) : BitString(0, 0) { include(element); }

Set::Set(unsigned long high, unsigned long low) : BitString(high, low) {}

Set::Set(const BitString &bits) : BitString(bits) {}

Set::Set(const Set &other) : BitString(other) {}

// Оператор присвоєння
Set &Set::operator=(const Set &other) {
  if (this != &other) {
    BitString::operator=(other);
  }
  return *this;
}

void Set::include(int element) {
  validateElement(element);
  if (element < 32) {
    setLow(getLow() | (1UL << element));
  } else {
    setHigh(getHigh() | (1UL << (element - 32)));
  }
}

void Set::exclude(int element) {
  validateElement(element);
  if (element < 32) {
    setLow(getLow() & ~(1UL << element));
  } else {
    setHigh(getHigh() & ~(1UL << (element - 32)));
  }
}

bool Set::contains(int element) const {
  validateElement(element);
  if (element < 32) {
    return getLow() & (1UL << element);
  }
  return getHigh() & (1UL << (element - 32));
}

int Set::count() const {
  return std::bitset<32>(getHigh()).count() + std::bitset<32>(getLow()).count();
}

void Set::Read() {
  int n, el;
  std::cout << "Введіть кількість елементів: ";
  std::cin >> n;
  Init(0, 0);
  for (int i = 0; i < n; ++i) {
    std::cout << "Елемент [" << i << "]: ";
    std::cin >> el;
    try {
      include(el);
    } catch (const std::out_of_range &e) {
      std::cout << e.what() << ". Спробуйте ще раз." << std::endl;
      --i;
    }
  }
}

std::string Set::toString() const {
  std::string result = "{ ";
  for (int i = 0; i < 64; ++i) {
    if (contains(i)) {
      result += std::to_string(i) + " ";
    }
  }
  result += "}";
  return result;
}

Set &operator+=(Set &lhs, const Set &rhs) {
  lhs.setHigh(lhs.getHigh() | rhs.getHigh());
  lhs.setLow(lhs.getLow() | rhs.getLow());
  return lhs;
}

Set &operator*=(Set &lhs, const Set &rhs) {
  lhs.setHigh(lhs.getHigh() & rhs.getHigh());
  lhs.setLow(lhs.getLow() & rhs.getLow());
  return lhs;
}

Set &operator-=(Set &lhs, const Set &rhs) {
  lhs.setHigh(lhs.getHigh() & ~rhs.getHigh());
  lhs.setLow(lhs.getLow() & ~rhs.getLow());
  return lhs;
}

Set &operator^=(Set &lhs, const Set &rhs) {
  lhs.setHigh(lhs.getHigh() ^ rhs.getHigh());
  lhs.setLow(lhs.getLow() ^ rhs.getLow());
  return lhs;
}

// Реалізація дружніх бінарних операторів
Set operator+(const Set &lhs, const Set &rhs) {
  Set res(lhs);
  res += rhs;
  return res;
}

Set operator*(const Set &lhs, const Set &rhs) {
  Set res(lhs);
  res *= rhs;
  return res;
}

Set operator-(const Set &lhs, const Set &rhs) {
  Set res(lhs);
  res -= rhs;
  return res;
}

// Порівняння
bool operator==(const Set &lhs, const Set &rhs) {
  return (lhs.getHigh() == rhs.getHigh()) && (lhs.getLow() == rhs.getLow());
}

bool operator!=(const Set &lhs, const Set &rhs) { return !(lhs == rhs); }

bool operator<(const Set &lhs, const Set &rhs) {
  return lhs.count() < rhs.count();
}

bool operator>(const Set &lhs, const Set &rhs) { return rhs < lhs; }
bool operator<=(const Set &lhs, const Set &rhs) { return !(rhs < lhs); }
bool operator>=(const Set &lhs, const Set &rhs) { return !(lhs < rhs); }

// Оператори потоків
std::istream &operator>>(std::istream &in, Set &value) {
  value.Read();
  return in;
}

std::ostream &operator<<(std::ostream &out, const Set &value) {
  out << value.toString();
  return out;
}