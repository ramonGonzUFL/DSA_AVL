#pragma once
/**
 * Ramon Gonzalez Fernandez
 * 98781382
 */

#include <string>
#include <vector>

// Class is in header entirely since it is all inline.
struct Student {
  std::string id;
  std::string name;

  // Don't allow making an "empty" student
  Student() = delete;
  inline Student(std::string id, std::string name) : id(id), name(name) {}
  // No implicit copies of students. Use proper move semantics.
  inline explicit Student(const Student &student)
      : id(student.id), name(student.name) {}
  // Move constructor
  inline Student(const Student &&student)
      : id(student.id), name(student.name) {}

  inline bool operator<(const Student &other) const { return id < other.id; }
  inline bool operator>(const Student &other) const { return id > other.id; }
  inline bool operator==(const Student &other) const { return id == other.id; }

  inline Student &operator=(Student &&other) {
    id = other.id;
    name = other.name;
    return *this;
  }
};
