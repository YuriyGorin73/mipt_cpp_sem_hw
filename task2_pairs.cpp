#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <concepts>
#include <utility>

template <typename T>
concept PairValue = requires(std::ostream& out, const T& a, const T& b) {
  { out << a } -> std::same_as<std::ostream&>;
  { a == b } -> std::convertible_to<bool>;
};

template <PairValue T, PairValue U>
class Pair {
public:
  T first;
  U second;

  Pair(const T& firstValue, const U& secondValue)
    : first(firstValue), second(secondValue) {}

  bool operator==(const Pair<T, U>& other) const {
    return first == other.first && second == other.second;
  }

  void swapParts() requires std::same_as<T, U> {
    std::swap(first, second);
  }

  friend std::ostream& operator<<(std::ostream& out, const Pair<T, U>& pair) {
    out << '(' << pair.first << ", " << pair.second << ')';
    return out;
  }
};

bool hasExtraArgument(std::istringstream& input) {
  std::string extra;
  return static_cast<bool>(input >> extra);
}

template <typename T>
void printPairs(const std::vector<T>& pairs) {
  if (pairs.empty()) {
    std::cout << "(empty)\n";
    return;
  }

  for (std::size_t i = 0; i < pairs.size(); ++i) {
    if (i > 0) {
      std::cout << ' ';
    }
    std::cout << pairs[i];
  }
  std::cout << '\n';
}

int main() {
  std::vector<Pair<std::string, int>> room;
  std::vector<Pair<int, std::string>> course;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;

    if (!(input >> command)) {
      continue;
    }

    if (command == "put") {
      std::string journal;
      if (!(input >> journal)) {
        std::cout << "error\n";
        continue;
      }

      if (journal == "room") {
        std::string name;
        int audience;
        if (!(input >> name >> audience) || hasExtraArgument(input)) {
          std::cout << "error\n";
          continue;
        }
        room.push_back(Pair<std::string, int>(name, audience));
      } else if (journal == "course") {
        int slot;
        std::string title;
        if (!(input >> slot >> title) || hasExtraArgument(input)) {
          std::cout << "error\n";
          continue;
        }
        course.push_back(Pair<int, std::string>(slot, title));
      } else {
        std::cout << "error\n";
      }
    } else if (command == "print") {
      std::string journal;
      if (!(input >> journal) || hasExtraArgument(input)) {
        std::cout << "error\n";
      } else if (journal == "room") {
        printPairs(room);
      } else if (journal == "course") {
        printPairs(course);
      } else {
        std::cout << "error\n";
      }
    } else if (command == "find") {
      std::string journal;
      std::string name;
      if (!(input >> journal >> name) || hasExtraArgument(input)) {
        std::cout << "error\n";
      } else if (journal != "room") {
        std::cout << "error\n";
      } else {
        bool found = false;
        for (const auto& pair : room) {
          if (pair.first == name) {
            std::cout << pair << '\n';
            found = true;
            break;
          }
        }
        if (!found) {
          std::cout << "error\n";
        }
      }
    } else if (command == "eq") {
      std::string journal;
      int firstIndex;
      int secondIndex;
      if (!(input >> journal >> firstIndex >> secondIndex) || hasExtraArgument(input)) {
        std::cout << "error\n";
        continue;
      }

      if (firstIndex < 0 || secondIndex < 0) {
        std::cout << "error\n";
      } else if (journal == "room") {
        if (firstIndex >= static_cast<int>(room.size()) ||
            secondIndex >= static_cast<int>(room.size())) {
          std::cout << "error\n";
        } else if (room[firstIndex] == room[secondIndex]) {
          std::cout << "equal\n";
        } else {
          std::cout << "not equal\n";
        }
      } else if (journal == "course") {
        if (firstIndex >= static_cast<int>(course.size()) ||
            secondIndex >= static_cast<int>(course.size())) {
          std::cout << "error\n";
        } else if (course[firstIndex] == course[secondIndex]) {
          std::cout << "equal\n";
        } else {
          std::cout << "not equal\n";
        }
      } else {
        std::cout << "error\n";
      }
    } else if (command == "quit") {
      if (hasExtraArgument(input)) {
        std::cout << "error\n";
      } else {
        break;
      }
    } else {
      std::cout << "error\n";
    }
  }

  return 0;
}
