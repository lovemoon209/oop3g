#include "BitString.h"
#include <bitset>
#include <iostream>

unsigned long BitString::normalizeWord(unsigned long value) {
  return value & kMask32;
}

unsigned long long BitString::toUnsignedLongLong() const {
  return (static_cast<unsigned long long>(high) << 32) |
         static_cast<unsigned long long>(low);
}

void BitString::fromUnsignedLongLong(unsigned long long value) {
  setHigh(static_cast<unsigned long>(value >> 32));
  setLow(static_cast<unsigned long>(value & kMask32));
}

// Конструктори
BitString::BitString() : Object(), high(0), low(0) {}

BitString::BitString(unsigned long high, unsigned long low) : Object() {
  Init(high, low);
}

BitString::BitString(const BitString &other)
    : Object(other), high(other.high), low(other.low) {}

// Оператор присвоєння (метод класу)
BitString &BitString::operator=(const BitString &other) {
  if (this != &other) {
    Object::operator=(other);
    high = other.high;
    low = other.low;
  }
  return *this;
}

// Методи доступу та ініціалізації
void BitString::setHigh(unsigned long value) { high = normalizeWord(value); }
void BitString::setLow(unsigned long value) { low = normalizeWord(value); }

void BitString::Init(unsigned long h, unsigned long l) {
  setHigh(h);
  setLow(l);
}

void BitString::Read() {
  unsigned long h, l;
  std::cout << "high = ";
  std::cin >> h;
  std::cout << "low = ";
  std::cin >> l;
  Init(h, l);
}

void BitString::Display() const { std::cout << toString() << std::endl; }

std::string BitString::toString() const {
  return std::bitset<32>(high).to_string() + std::bitset<32>(low).to_string();
}

BitString::operator std::string() const { return toString(); }

// Реалізація дружніх функцій зсуву (згідно з варіантом 13)
BitString shiftLeft(const BitString &b, int shift) {
  BitString res(b);
  res <<= shift;
  return res;
}

BitString shiftRight(const BitString &b, int shift) {
  BitString res(b);
  res >>= shift;
  return res;
}

// Реалізація дружніх унарних операторів
BitString operator~(const BitString &b) { return BitString(~b.high, ~b.low); }

BitString &operator++(BitString &b) {
  b.fromUnsignedLongLong(b.toUnsignedLongLong() + 1);
  return b;
}

BitString operator++(BitString &b, int) {
  BitString temp(b);
  b.fromUnsignedLongLong(b.toUnsignedLongLong() + 1);
  return temp;
}

BitString &operator--(BitString &b) {
  b.fromUnsignedLongLong(b.toUnsignedLongLong() - 1);
  return b;
}

BitString operator--(BitString &b, int) {
  BitString temp(b);
  b.fromUnsignedLongLong(b.toUnsignedLongLong() - 1);
  return temp;
}

BitString &operator<<=(BitString &b, int shift) {
  if (shift < 0)
    return b;
  if (shift >= 64)
    b.fromUnsignedLongLong(0);
  else
    b.fromUnsignedLongLong(b.toUnsignedLongLong() << shift);
  return b;
}

BitString &operator>>=(BitString &b, int shift) {
  if (shift < 0)
    return b;
  if (shift >= 64)
    b.fromUnsignedLongLong(0);
  else
    b.fromUnsignedLongLong(b.toUnsignedLongLong() >> shift);
  return b;
}

BitString operator&(const BitString &lhs, const BitString &rhs) {
  return BitString(lhs.high & rhs.high, lhs.low & rhs.low);
}

BitString operator|(const BitString &lhs, const BitString &rhs) {
  return BitString(lhs.high | rhs.high, lhs.low | rhs.low);
}

BitString operator^(const BitString &lhs, const BitString &rhs) {
  return BitString(lhs.high ^ rhs.high, lhs.low ^ rhs.low);
}

bool operator==(const BitString &lhs, const BitString &rhs) {
  return lhs.high == rhs.high && lhs.low == rhs.low;
}

bool operator!=(const BitString &lhs, const BitString &rhs) {
  return !(lhs == rhs);
}

bool operator<(const BitString &lhs, const BitString &rhs) {
  return lhs.toUnsignedLongLong() < rhs.toUnsignedLongLong();
}

bool operator>(const BitString &lhs, const BitString &rhs) { return rhs < lhs; }
bool operator<=(const BitString &lhs, const BitString &rhs) {
  return !(rhs < lhs);
}
bool operator>=(const BitString &lhs, const BitString &rhs) {
  return !(lhs < rhs);
}

std::istream &operator>>(std::istream &in, BitString &value) {
  unsigned long h, l;
  in >> h >> l;
  value.Init(h, l);
  return in;
}

std::ostream &operator<<(std::ostream &out, const BitString &value) {
  out << value.toString();
  return out;
}