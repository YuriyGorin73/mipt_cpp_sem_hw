#include <iostream>
#include <sstream>
#include <string>
#include <map>
#include <cstring>
#include <utility>

class Draft {
private:
  char* data;
  std::size_t size;
  std::size_t capacity;

public:
  Draft() : data(nullptr), size(0), capacity(0) {}

  ~Draft() {
    delete[] data;
  }

  Draft(const Draft& other) : data(nullptr), size(0), capacity(0) {
    if (other.size > 0) {
      size = other.size;
      capacity = other.size + 1;
      data = new char[capacity];
      std::memcpy(data, other.data, size + 1);
    }
  }

  Draft& operator=(const Draft& other) {
    Draft copy(other);
    swap(copy);
    return *this;
  }

  Draft(Draft&& other) noexcept
    : data(other.data), size(other.size), capacity(other.capacity) {
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
  }

  Draft& operator=(Draft&& other) noexcept {
    if (this != &other) {
      Draft temp(std::move(other));
      swap(temp);
    }
    return *this;
  }

  void swap(Draft& other) noexcept {
    std::swap(data, other.data);
    std::swap(size, other.size);
    std::swap(capacity, other.capacity);
  }

  void append(const char* text) {
    if (text == nullptr) {
      return;
    }

    std::size_t addedSize = std::strlen(text);
    if (addedSize == 0) {
      return;
    }

    std::size_t needed = size + addedSize + 1;
    if (needed > capacity) {
      std::size_t newCapacity = capacity == 0 ? 16 : capacity;
      while (newCapacity < needed) {
        newCapacity *= 2;
      }

      char* newData = new char[newCapacity];
      if (data != nullptr) {
        std::memcpy(newData, data, size);
      }
      std::memcpy(newData + size, text, addedSize + 1);

      delete[] data;
      data = newData;
      capacity = newCapacity;
    } else {
      std::memcpy(data + size, text, addedSize + 1);
    }

    size += addedSize;
  }

  void append(const std::string& text) {
    append(text.c_str());
  }

  void clear() {
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
  }

  friend std::ostream& operator<<(std::ostream& out, const Draft& draft) {
    if (draft.size == 0) {
      out << "(empty)";
    } else {
      out << draft.data;
    }
    return out;
  }
};

bool hasExtraArgument(std::istringstream& input) {
  std::string extra;
  return static_cast<bool>(input >> extra);
}

int main() {
  std::map<std::string, Draft> drafts;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;

    if (!(input >> command)) {
      continue;
    }

    if (command == "new") {
      std::string name;
      if (!(input >> name) || hasExtraArgument(input)) {
        std::cout << "error\n";
      } else {
        drafts[name].clear();
      }
    } else if (command == "append") {
      std::string name;
      std::string text;
      if (!(input >> name >> text) || hasExtraArgument(input)) {
        std::cout << "error\n";
      } else {
        auto it = drafts.find(name);
        if (it == drafts.end()) {
          std::cout << "error\n";
        } else {
          it->second.append(text);
        }
      }
    } else if (command == "copy") {
      std::string dst;
      std::string src;
      if (!(input >> dst >> src) || hasExtraArgument(input)) {
        std::cout << "error\n";
      } else {
        auto dstIt = drafts.find(dst);
        auto srcIt = drafts.find(src);
        if (dstIt == drafts.end() || srcIt == drafts.end()) {
          std::cout << "error\n";
        } else {
          dstIt->second = srcIt->second;
        }
      }
    } else if (command == "move") {
      std::string dst;
      std::string src;
      if (!(input >> dst >> src) || hasExtraArgument(input)) {
        std::cout << "error\n";
      } else {
        auto dstIt = drafts.find(dst);
        auto srcIt = drafts.find(src);
        if (dstIt == drafts.end() || srcIt == drafts.end()) {
          std::cout << "error\n";
        } else {
          dstIt->second = std::move(srcIt->second);
        }
      }
    } else if (command == "show") {
      std::string name;
      if (!(input >> name) || hasExtraArgument(input)) {
        std::cout << "error\n";
      } else {
        auto it = drafts.find(name);
        if (it == drafts.end()) {
          std::cout << "error\n";
        } else {
          std::cout << it->second << '\n';
        }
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
