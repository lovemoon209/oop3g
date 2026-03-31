#pragma once

class Object {
private:
  static int count;

public:
  Object();
  Object(const Object &other);
  ~Object();

  static int getCount();
};
