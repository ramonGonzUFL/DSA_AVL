#include "avl.hpp"
#include "commands.hpp"
#include "student.hpp"
#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators_random.hpp>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <unordered_set>

/**
 * Ramon Gonzalez Fernandez
 * 98781382
 */

using namespace std;

TEST_CASE("Example Incorrect Commands", "[flag]") {
  std::stringstream input;

  input << "5\n";
  input << "insert \"A11y\" 11111111\n"; // Check bad name
  input << "inser \"Ally\" 11111111\n";  // Check bad command
  input << "insert \"Ally\" abcdefgh\n"; // Check alpha in id
  input << "insert \"Ally\" 1111\n";     // Check too short id
  input << "insert 11111111\n";          // Check incorrect position

  std::stringstream output;

  command_parser(input, output);

  REQUIRE(
      output.str() ==
      "unsuccessful\nunsuccessful\nunsuccessful\nunsuccessful\nunsuccessful\n");
}

TEST_CASE("Check rotation cases and insert", "[flag]") {
  // This will insert 3 items into the tree in various orders, which forces the
  // tree to balance using RR, RL, LR, and LL algorithms. If the balance is
  // successful, then the inorder traversal should have all 3 names in order,
  // and the level count should be 2 (2^2 - 1 = 3).

  std::stringstream input;
  std::stringstream output;

  // Check that RR properly rotates (by inserting increasing only)
  input << "5\n";
  input << "insert \"TestFirst\" 00000000\n";
  input << "insert \"TestSecond\" 00000001\n";
  input << "insert \"TestThird\" 00000002\n";
  input << "printLevelCount\n";
  input << "printInorder\n";

  command_parser(input, output);

  REQUIRE(output.str() == "successful\nsuccessful\nsuccessful\n2\nTestFirst, "
                          "TestSecond, TestThird\n");

  input.str("");
  input.clear();
  output.str("");
  output.clear();

  // Check that RL properly rotates (by inserting increasing only)
  input << "5\n";
  input << "insert \"TestFirst\" 00000000\n";
  input << "insert \"TestThird\" 00000002\n";
  input << "insert \"TestSecond\" 00000001\n";
  input << "printLevelCount\n";
  input << "printInorder\n";

  command_parser(input, output);

  REQUIRE(output.str() == "successful\nsuccessful\nsuccessful\n2\nTestFirst, "
                          "TestSecond, TestThird\n");

  input.str("");
  input.clear();
  output.str("");
  output.clear();

  // Check that LR properly rotates (by inserting increasing only)
  input << "5\n";
  input << "insert \"TestThird\" 00000002\n";
  input << "insert \"TestFirst\" 00000000\n";
  input << "insert \"TestSecond\" 00000001\n";
  input << "printLevelCount\n";
  input << "printInorder\n";

  command_parser(input, output);

  REQUIRE(output.str() == "successful\nsuccessful\nsuccessful\n2\nTestFirst, "
                          "TestSecond, TestThird\n");

  input.str("");
  input.clear();
  output.str("");
  output.clear();

  // Check that LL properly rotates (by inserting increasing only)
  input << "5\n";
  input << "insert \"TestThird\" 00000002\n";
  input << "insert \"TestSecond\" 00000001\n";
  input << "insert \"TestFirst\" 00000000\n";
  input << "printLevelCount\n";
  input << "printInorder\n";

  command_parser(input, output);

  REQUIRE(output.str() == "successful\nsuccessful\nsuccessful\n2\nTestFirst, "
                          "TestSecond, TestThird\n");

  input.str("");
  input.clear();
  output.str("");
  output.clear();
}

TEST_CASE("Check adding 100, then removing 10", "[flag]") {

  static const std::vector<std::string> firstNames = {
      "Ramon",  "Amelia", "Charles", "Emma",      "Isabella",
      "Mia",    "Olivia", "Sophia",  "Charlotte", "Evelyn",
      "James",  "Luna",   "Thomas",  "George",    "Harper",
      "Joseph", "Paul",   "Anthony", "Donald",    "Edward",
  };
  static const std::vector<std::string> lastNames = {
      "Gonzalez Fernandez",
      "Smith",
      "Johnson",
      "Williams",
      "Brown",
      "Jones",
      "Garcia",
      "Miller",
      "Davis",
      "Rodriguez",
      "Martinez",
      "Hernandez",
      "Lopez",
      "Gonzalez",
      "Wilson",
      "Anderson",
      "Thomas",
      "Taylor",
      "Moore",
      "Jackson",
      "Martin",
  };

  static std::random_device rd;
  static std::mt19937 gen(rd());
  static std::uniform_int_distribution<> idDist(0, 100000000);
  static std::uniform_int_distribution<> fnameDist(0, firstNames.size() - 1);
  static std::uniform_int_distribution<> lnameDist(0, lastNames.size() - 1);
  static std::uniform_int_distribution<> listDist(
      0, 90); // We generate 0-90 instead of 0-100 to avoid trying to remove the
              // 100th student after removing another. Alternative is to make 10
              // distributions for each iteration.

  // Create 100 students (using unordered_set ONLY to ensure ids are unique as
  // this test isn't for duplicate ids)
  std::unordered_set<int> usedIds;

  std::vector<Student> students;
  students.reserve(100);
  for (int i = 0; i < 100; i++) {
    auto id = idDist(gen);
    while (usedIds.count(id) > 0)
      id = idDist(gen); // Keep generating until its unique.

    usedIds.insert(id);

    std::string idString = std::to_string(id);
    int missingLength = 8 - idString.length();

    idString = std::string(missingLength, '0') + idString;

    auto fname = firstNames[fnameDist(gen)];
    auto lname = lastNames[lnameDist(gen)];

    students.push_back(Student(idString, fname + " " + lname));
  }

  std::stringstream input;
  std::stringstream expected_output;

  input << "111\n";

  // Insert 100 random nodes
  for (auto &student : students) {
    input << "insert \"" << student.name << "\" " << student.id << std::endl;
    expected_output << "successful" << std::endl;
  }

  // Remove 10 random nodes
  for (int i = 0; i < 10; i++) {
    auto rand = listDist(gen);
    auto student = std::move(students[rand]);
    students.erase(students.begin() + rand);

    input << "remove " << student.id << std::endl;
    expected_output << "successful" << std::endl;
  }

  // Sort the vector by id
  std::sort(students.begin(), students.end(),
            [&](const Student &a, const Student &b) { return a.id < b.id; });

  input << "printInorder" << std::endl;

  bool comma = false;
  for (auto &student : students) {
    if (comma)
      expected_output << ", ";
    else
      comma = true;

    expected_output << student.name;
  }
  expected_output << std::endl;

  std::stringstream real_output;
  command_parser(input, real_output);

  REQUIRE(expected_output.str() == real_output.str());
}

TEST_CASE("Example removeInorder", "[flag]") {
  std::stringstream input;

  input << "8\n";
  input << "insert \"RaygunThree\" 11111121\n";
  input << "insert \"RaygunFour\" 11111122\n";
  input << "insert \"RaygunFive\" 11111123\n";
  input << "insert \"RaygunSix\" 11111124\n";
  input << "insert \"RaygunTwo\" 11111114\n";
  input << "insert \"RaygunOne\" 11111104\n";
  input << "removeInorder 3\n"; // Remove Raygun4
  input << "printInorder\n";

  std::stringstream output;

  command_parser(input, output);

  REQUIRE(output.str() ==
          "successful\nsuccessful\nsuccessful\nsuccessful\nsuccessful\n"
          "successful\nsuccessful\nRaygunOne, RaygunTwo, RaygunThree, "
          "RaygunFive, RaygunSix\n");
}

TEST_CASE("Test 8: Insert with rotations and verify all traversals", "[flag]") {
  std::stringstream input;
  input << "9\n"
           "insert \"A\" 10000000\n" // Root
           "insert \"B\" 10000001\n" // Right child
           "insert \"C\" 10000002\n" // Right-right grandchild (LL rotation)
           "insert \"D\" 10000003\n" // Right-right-right (LL rotation)
           "insert \"E\" 10000004\n" // Right-right-right-right (LL rotation)
           "printInorder\n"
           "printPreorder\n"
           "printPostorder\n"
           "printLevelCount\n";

  std::stringstream output;
  command_parser(input, output);

  REQUIRE(output.str() ==
          "successful\nsuccessful\nsuccessful\nsuccessful\nsuccessful\n"
          "A, B, C, D, E\n" // Inorder traversal
          "B, A, D, C, E\n" // Preorder after rotations
          "A, C, E, D, B\n" // Postorder after rotations
          "3\n");           // Level count (height 3)
}

TEST_CASE("Test 13: Mixed operations with validation", "[flag]") {
  std::stringstream input;
  input << "12\n"
           "insert \"Alice\" 12345678\n"
           "insert \"Bob\" 23456789\n"
           "insert \"Charlie\" 34567890\n"
           "insert \"Dave\" 45678901\n"
           "insert \"Eve\" 56789012\n"
           "printInorder\n"
           "remove 34567890\n" // Remove Charlie
           "removeInorder 2\n" // Remove Dave (inorder 2 after removal)
           "search 23456789\n" // Search existing Bob
           "search 34567890\n" // Search removed Charlie
           "printInorder\n"
           "printLevelCount\n";

  std::stringstream output;
  command_parser(input, output);

  REQUIRE(output.str() ==
          "successful\nsuccessful\nsuccessful\nsuccessful\nsuccessful\n"
          "Alice, Bob, Charlie, Dave, Eve\n" // Inorder
          "successful\nsuccessful\n"         // Remove operations
          "Bob\n"                            // Successful search
          "unsuccessful\n"                   // Failed search
          "Alice, Bob, Eve\n"                // Inorder after removals
          "2\n");                            // Level count after rebalancing
}

TEST_CASE("Test 14: Large insertion and full traversal check", "[flag]") {
  std::stringstream input;
  input << "14\n"; // 10 inserts + print commands

  // Insert 10 nodes in a way that requires balancing
  std::vector<std::string> names = {"A", "B", "C", "D", "E",
                                    "F", "G", "H", "I", "J"};
  for (int i = 0; i < 10; ++i) {
    input << "insert \"" << names[i] << "\" " << std::setw(8)
          << std::setfill('0') << i << "\n";
  }
  input << "printInorder\nprintPreorder\nprintPostorder\nprintLevelCount\n";

  std::stringstream output;
  command_parser(input, output);

  // Expected AVL tree after balancing (example values, adjust based on actual
  // rotation logic)
  REQUIRE(
      output.str() ==
      "successful\nsuccessful\nsuccessful\nsuccessful\nsuccessful\n"
      "successful\nsuccessful\nsuccessful\nsuccessful\nsuccessful\n"
      "A, B, C, D, E, F, G, H, I, J\n" // Inorder
      "D, B, A, C, H, F, E, G, I, J\n" // Preorder (example balanced structure)
      "A, C, B, E, G, F, J, I, H, D\n" // Postorder
      "4\n");                          // Level count for 10-node AVL tree
}

TEST_CASE("Test 12: Input validation edge cases", "[flag]") {
  std::stringstream input;
  input << "7\n"
           "insert \"Valid\" 12345678\n"        // Valid insert
           "insert \"ShortID\" 1234567\n"       // Too short
           "insert \"LongID\" 123456789\n"      // Too long
           "insert \"Duplicate\" 12345678\n"    // Duplicate ID
           "insert \"Invalid@Name\" 23456789\n" // Invalid name
           "insert \"NoID\"\n"                  // Missing ID
           "insert \"Extra\" 34567890 extra\n"; // Extra parameter

  std::stringstream output;
  command_parser(input, output);

  REQUIRE(output.str() ==
          "successful\nunsuccessful\nunsuccessful\nunsuccessful\n"
          "unsuccessful\nunsuccessful\nunsuccessful\n");
}
