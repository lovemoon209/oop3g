#pragma once
#include "Object.h"
#include <iostream>
#include <string>

class BitString : public Object {
private:
  unsigned long high;
  unsigned long low;
  static constexpr unsigned long kMask32 = 0xFFFFFFFFUL;

  static unsigned long normalizeWord(unsigned long value);
  unsigned long long toUnsignedLongLong() const;
  void fromUnsignedLongLong(unsigned long long value);

public:
  BitString();
  BitString(unsigned long high, unsigned long low);
  BitString(const BitString &other);
  virtual ~BitString() = default;

  BitString &operator=(const BitString &other);

  unsigned long getHigh() const { return high; }
  unsigned long getLow() const { return low; }
  void setHigh(unsigned long value);
  void setLow(unsigned long value);

  void Init(unsigned long high, unsigned long low);
  void Read();
  void Display() const;
  std::string toString() const;

  friend BitString shiftLeft(int shift);
  friend BitString shiftRight(int shift);

  friend BitString operator~(const BitString &b);
  friend BitString &operator++(BitString &b);
  friend BitString operator++(BitString &b, int);
  friend BitString &operator--(BitString &b);
  friend BitString operator--(BitString &b, int);
  friend BitString &operator<<=(BitString &b, int shift);
  friend BitString &operator>>=(BitString &b, int shift);

  operator std::string() const;

  friend BitString operator&(const BitString &lhs, const BitString &rhs);
  friend BitString operator|(const BitString &lhs, const BitString &rhs);
  friend BitString operator^(const BitString &lhs, const BitString &rhs);
  friend bool operator==(const BitString &lhs, const BitString &rhs);
  friend bool operator<(const BitString &lhs, const BitString &rhs);
  friend bool operator>(const BitString &lhs, const BitString &rhs);
  friend bool operator!=(const BitString &lhs, const BitString &rhs);
  friend bool operator<=(const BitString &lhs, const BitString &rhs);
  friend bool operator>=(const BitString &lhs, const BitString &rhs);

  friend std::istream &operator>>(std::istream &in, BitString &value);
  friend std::ostream &operator<<(std::ostream &out, const BitString &value);
};