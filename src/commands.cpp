#include "commands.hpp"
#include "avl.hpp"
#include "student.hpp"
#include <exception>
#include <iterator>

/**
 * Returns the length of the read number (or -1 for failure)
 * Stores the read value into output.
 * Takes in where the number should start.
 */
int read_num(const std::string &command, std::size_t start, int &output) {
  int l = 0;
  for (auto it = command.begin() + start; it < command.end(); it++) {
    if (*it >= '0' || *it <= '9') {
      l++;
    } else
      break;
  }

  if (l == 0)
    return -1;
  try {
    output = std::stoi(
        std::string(command.data() + start, command.data() + start + l));

    return l;
  } catch (const std::exception &e) {
    return -1;
  }
}

/**
 * Returns the length of the read id (or -1 for failure)
 * Stores the read id into output.
 * Takes in where the id should start.
 */
int read_id(const std::string &command, std::size_t start,
            std::string &output) {
  if (start > command.length() - 8)
    return -1;

  auto id_end = command.begin() + start + 8;
  for (auto it = command.begin() + start; it < id_end; it++) {
    if (*it < '0' || *it > '9')
      return -1;
  }

  output = command.substr(start, 8);

  return 8;
}

/**
 * Returns the length of the read string (or -1 for failure)
 * - (this includes quotes)
 * Stores the read string into output. (This does not include quotes)
 * Takes in where the string should start.
 */
int read_name(const std::string &command, std::size_t start,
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

/***
 * Does the processing of instructions with an internal tree.
 * Uses generic istream and ostreams (as references)
 * This allows the testing code to use sstreams to test the parser.
 */
void command_parser(std::istream &input, std::ostream &output) {
  AVLTree<Student> tree;

  std::string command_count;
  std::getline(input, command_count);

  int remaining_commands;

  remaining_commands = std::stoi(command_count);

  while (!input.eof() && remaining_commands > 0) {
    --remaining_commands;

    std::string command;
    std::getline(input, command);

    // A series of if statements check the start of the command for a given
    // keyword. This would be more efficient as a "tree", but that would be
    // harder to maintain. All commands will generally print "unsuccessful" if
    // they are given invalid arguments.
    if (command.compare(0, 7, "insert ") == 0) {
      // This command inserts a student record into the tree given a name and
      // id. If the student id is already there, it fails.
      int offset = 7;

      std::string name;
      std::string id;

      int name_size = read_name(command, offset, name);

      if (name_size == -1) {
        output << "unsuccessful" << std::endl;
        continue;
      }

      offset += name_size + 1;

      int id_size = read_id(command, offset, id);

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
      // This command removes a student given an id. If it fails to find the
      // student, it prints unsuccessful.
      int offset = 7;

      std::string search_string;

      int id_size = read_id(command, offset, search_string);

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
      // This command searches for a student given an id or name, printing the
      // one that wasn't provided when it succeeds. If it fails to find the
      // student, it prints unsuccessful.
      int offset = 7;

      std::string search_string;

      int id_size = read_id(command, offset, search_string);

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

      int name_size = read_name(command, offset, search_string);

      if (name_size != -1 &&
          (std::size_t)(offset + name_size) == command.length()) {

        bool fail = true;
        for (auto &item : tree.preorder()) {
          if (item.name == search_string) {
            fail = false;
            output << item.id << std::endl;
          }
        }

        if (fail) {
          output << "unsuccessful" << std::endl;
        }

        continue;
      }

      output << "unsuccessful" << std::endl;

    } else if (command.compare(0, 12, "printInorder") == 0 &&
               command.size() == 12) {
      // This command prints the contents of the tree using inorder traversal,
      // using the iterator subclass I made.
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
      // This command prints the contents of the tree using preorder traversal,
      // using the iterator subclass I made.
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
      // This command prints the contents of the tree using postorder traversal,
      // using the iterator subclass I made.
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
      // This simply prints the height of the tree.
      output << tree.get_height() << std::endl;

    } else if (command.compare(0, 14, "removeInorder ") == 0) {
      // This removes an element using the inorder iterator.
      // I realized my iterators weren't fully valid since I used std::advance
      // which needed some properties. Advance could be replaced with a loop
      // that calls iter++ that many times, but I wanted to use new methods.
      int offset = 14;

      int out = 0;
      int num_len = read_num(command, offset, out);

      if (num_len != -1 &&
          (std::size_t)(offset + num_len) == command.length()) {
        auto iterable = tree.inorder();
        auto iterator = iterable.begin();
        auto iterator_end = iterable.end();

        for (int i = 0; i < out && iterator != iterator_end; i++) {
          ++iterator;
        }
        if (iterator == iterator_end) {
          output << "unsuccessful" << std::endl;
          continue;
        }

        auto &a = *iterator;

        bool success = tree.remove(a);
        output << (success ? "" : "un") << "successful" << std::endl;
        continue;
      }
      output << "unsuccessful" << std::endl;

    } else if (!command.empty()) {
      // No command is a failure.
      output << "unsuccessful" << std::endl;
    }
  }
}
