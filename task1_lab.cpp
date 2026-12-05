#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <exception>

class LabError : public std::exception {
protected:
  std::string message;

public:
  explicit LabError(const std::string& text) : message(text) {}

  const char* what() const noexcept override {
    return message.c_str();
  }
};

class ParseError : public LabError {
public:
  explicit ParseError(const std::string& text) : LabError(text) {}
};

class RangeError : public LabError {
public:
  explicit RangeError(const std::string& text) : LabError(text) {}
};

class StateError : public LabError {
public:
  explicit StateError(const std::string& text) : LabError(text) {}
};

struct Record {
  int id;
  int score;
};

void addRecord(std::vector<Record>& records, int id, int score) {
  if (score < 0 || score > 10) {
    throw RangeError("score out of range");
  }

  records.push_back({id, score});
}

void undoRecord(std::vector<Record>& records) {
  if (records.empty()) {
    throw StateError("nothing to undo");
  }

  records.pop_back();
}

void printRecords(const std::vector<Record>& records) {
  if (records.empty()) {
    std::cout << "(empty)\n";
    return;
  }

  for (std::size_t i = 0; i < records.size(); ++i) {
    if (i > 0) {
      std::cout << ' ';
    }
    std::cout << records[i].id << ':' << records[i].score;
  }
  std::cout << '\n';
}

void printBest(const std::vector<Record>& records) {
  if (records.empty()) {
    throw StateError("journal is empty");
  }

  std::size_t bestIndex = 0;
  for (std::size_t i = 1; i < records.size(); ++i) {
    if (records[i].score > records[bestIndex].score) {
      bestIndex = i;
    }
  }

  std::cout << records[bestIndex].id << ':'
            << records[bestIndex].score << '\n';
}

bool hasExtraArgument(std::istringstream& input) {
  std::string extra;
  return static_cast<bool>(input >> extra);
}

int main() {
  std::vector<Record> records;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;

    if (!(input >> command)) {
      continue;
    }

    try {
      if (command == "add") {
        int id;
        int score;
        if (!(input >> id >> score) || hasExtraArgument(input)) {
          throw ParseError("not enough or too many arguments");
        }
        addRecord(records, id, score);
      } else if (command == "undo") {
        if (hasExtraArgument(input)) {
          throw ParseError("too many arguments");
        }
        undoRecord(records);
      } else if (command == "list") {
        if (hasExtraArgument(input)) {
          throw ParseError("too many arguments");
        }
        printRecords(records);
      } else if (command == "best") {
        if (hasExtraArgument(input)) {
          throw ParseError("too many arguments");
        }
        printBest(records);
      } else if (command == "stop") {
        if (hasExtraArgument(input)) {
          throw ParseError("too many arguments");
        }
        break;
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& error) {
      std::cout << "error: " << error.what() << '\n';
    }
  }

  return 0;
}
