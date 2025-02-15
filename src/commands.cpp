#include "commands.hpp"
#include "avl.hpp"
#include "student.hpp"

/**
 * Returns the length of the read string (or -1 for failure)
 */
int readID(const std::string &command, std::size_t start, std::string &output) {
  if (start > command.length() - 8)
    return -1;

  auto idEnd = command.begin() + start + 8;
  for (auto it = command.begin() + start; it < idEnd; it++) {
    if (*it < '0' || *it > '9')
      return -1;
  }

  output = command.substr(start, 8);

  return 8;
}

/**
 * Returns the length of the read string (or -1 for failure)
 */
int readName(const std::string &command, std::size_t start,
             std::string &output) {
  if (command[start] != '"' &&
      start > command.length() - 2) // Needs to at least consume the quotes
    return -1;

  for (auto i = start + 1; i < command.length(); i++) {
    if (command[i] == '"') {
      auto length = i - start - 1;
      output = command.substr(start + 1, length);
      return length + 2; // for quote chars
    } else if (!((command[i] >= 'a' && command[i] <= 'z') ||
                 (command[i] >= 'A' && command[i] <= 'Z') ||
                 (command[i] == ' '))) {
      return -1;
    }
  }

  return -1;
}

void command_parser(std::istream &input, std::ostream &output) {
  AVLTree<Student> tree;

  while (!input.eof()) {
    std::string command;
    std::getline(input, command);

    if (command.compare(0, 7, "insert ") == 0) {
      int offset = 7;

      std::string name;
      std::string id;

      int name_size = readName(command, offset, name);

      if (name_size == -1) {
        output << "unsuccessful" << std::endl;
        continue;
      }

      offset += name_size + 1;

      int id_size = readID(command, offset, id);

      if (id_size == -1 ||
          (std::size_t)(offset + id_size) != command.length()) {
        output << "unsuccessful" << std::endl;
        continue;
      }

      if (tree.insert(Student(id, name))) {
        output << "successful" << std::endl;
      } else {
        output << "unsuccessful" << std::endl;
      }
    } else if (!command.empty()) {
      output << "unsuccessful" << std::endl;
    }
  }
}
