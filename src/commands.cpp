#include "commands.hpp"
#include "avl.hpp"
#include "student.hpp"
#include <charconv>
#include <iterator>

/**
 * Returns the length of the read string (or -1 for failure)
 */
int readNum(const std::string &command, std::size_t start, int &output) {
  int l = 0;
  for (auto it = command.begin() + start; it < command.end(); it++) {
    if (*it >= '0' || *it <= '9') {
      l++;
    } else
      break;
  }

  auto result = std::from_chars(command.data() + start,
                                command.data() + start + l, output);

  return result.ec == std::errc() ? l : -1;
}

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
    } else if (command.compare(0, 7, "remove ") == 0) {
      int offset = 7;

      std::string search_string;

      int id_size = readID(command, offset, search_string);

      if (id_size != -1 &&
          (std::size_t)(offset + id_size) == command.length()) {

        auto found = tree.find([&](const Student &other) {
          return search_string > other.id   ? 1
                 : search_string < other.id ? -1
                                            : 0;
        });

        bool success = found != nullptr && tree.remove(*found);

        output << (success ? "" : "un") << "successful" << std::endl;
        continue;
      }

      output << "unsuccessful" << std::endl;
    } else if (command.compare(0, 7, "search ") == 0) {
      int offset = 7;

      std::string search_string;

      int id_size = readID(command, offset, search_string);

      if (id_size != -1 &&
          (std::size_t)(offset + id_size) == command.length()) {

        auto found = tree.find([&](const Student &other) {
          return search_string > other.id   ? 1
                 : search_string < other.id ? -1
                                            : 0;
        });

        if (found != nullptr) {
          output << found->name << std::endl;
        } else {
          output << "unsuccessful" << std::endl;
        }

        continue;
      }

      int name_size = readName(command, offset, search_string);

      if (name_size != -1 &&
          (std::size_t)(offset + name_size) == command.length()) {

        auto found = tree.find_linear(
            [&](const Student &other) { return search_string == other.name; });

        if (found != nullptr) {
          output << found->id << std::endl;
        } else {
          output << "unsuccessful" << std::endl;
        }

        continue;
      }

      output << "unsuccessful" << std::endl;

    } else if (command.compare(0, 12, "printInorder") == 0 &&
               command.size() == 12) {
      bool comma = false;
      for (auto &item : tree.inorder()) {
        if (comma)
          output << ", ";
        else
          comma = true;

        output << item.name;
      }
      output << std::endl;
    } else if (command.compare(0, 13, "printPreorder") == 0 &&
               command.size() == 13) {

      bool comma = false;
      for (auto &item : tree.preorder()) {
        if (comma)
          output << ", ";
        else
          comma = true;

        output << item.name;
      }
      output << std::endl;
    } else if (command.compare(0, 14, "printPostorder") == 0 &&
               command.size() == 14) {

      bool comma = false;
      for (auto &item : tree.postorder()) {
        if (comma)
          output << ", ";
        else
          comma = true;

        output << item.name;
      }
      output << std::endl;
    } else if (command.compare(0, 15, "printLevelCount") == 0 &&
               command.size() == 15) {
      output << tree.getHeight() << std::endl;

    } else if (command.compare(0, 14, "removeInorder ") == 0) {
      int offset = 14;

      int out = 0;
      int num_len = readNum(command, offset, out);

      if (num_len != -1 &&
          (std::size_t)(offset + num_len) == command.length()) {
        std::cerr << "Read " << num_len << std::endl;

        auto iterator = tree.inorder().begin();

        std::advance(iterator, out);

        auto &a = *iterator;

        bool success = tree.remove(a);
        output << (success ? "" : "un") << "successful" << std::endl;
        continue;
      }
      output << "unsuccessful" << std::endl;

    } else if (!command.empty()) {
      output << "unsuccessful" << std::endl;
    }
  }
}
