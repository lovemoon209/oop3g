#include "BitString.h"
#include "Object.h"
#include "Set.h"
#include <iostream>
#include <sstream>
#include <string>

// Допоміжна функція для симуляції введення даних користувачем
template <typename Action>
void withInput(const std::string &data, Action action) {
  std::istringstream input(data);
  std::streambuf *oldBuffer = std::cin.rdbuf(input.rdbuf());
  action();
  std::cin.rdbuf(oldBuffer);
}

int main() {
  using std::cout;
  using std::endl;

  cout << " Тестування лічильника об'єктів " << endl;
  cout << "Початкова кількість об'єктів: " << Object::getCount() << endl;

  cout << "\n Тестування BitString " << endl;
  BitString bits1(0, 15); // low = 15 (1111 у двійковій)
  BitString bits2;

  withInput("0 7", [&bits2]() { std::cin >> bits2; });

  cout << "bits1: " << bits1 << endl;
  cout << "bits2: " << bits2 << endl;
  cout << "NOT bits1 (~): " << (~bits1) << endl;
  cout << "bits1 AND bits2 (&): " << (bits1 & bits2) << endl;
  cout << "bits1 OR bits2 (|):  " << (bits1 | bits2) << endl;
  cout << "bits1 XOR bits2 (^): " << (bits1 ^ bits2) << endl;

  cout << "\n Тестування Set " << endl;
  Set setA;
  setA.include(1);
  setA.include(5);
  setA.include(10);

  Set setB;
  withInput("2 5 20", [&setB]() { setB.Read(); });

  cout << "Множина A: " << setA << endl;
  cout << "Множина B: " << setB << endl;

  cout << "Об'єднання (A + B): " << (setA + setB) << endl;
  cout << "Перетин (A * B):    " << (setA * setB) << endl;
  cout << "Різниця (A - B):    " << (setA - setB) << endl;

  cout << "Кількість елементів в A: " << setA.count() << endl;

  setA.exclude(5);
  cout << "A після exclude(5): " << setA << endl;

  cout << "\n Тестування масиву множин " << endl;
  Set arrayOfSets[2] = {Set(2), Set(4)};
  for (int i = 0; i < 2; ++i) {
    cout << "Елемент масиву [" << i << "]: ";
    arrayOfSets[i].Display();
  }

  cout << "\nКількість об'єктів наприкінці: " << Object::getCount() << endl;

  return 0;
}