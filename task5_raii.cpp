#include <iostream>
#include <string>
#include <stdexcept>

class LabLock {
private:
  std::string name;
  bool acquired;
  static int activeCount;

public:
  explicit LabLock(const std::string& resourceName)
    : name(resourceName), acquired(true) {
    ++activeCount;
    std::cout << "acquired " << name << '\n';
  }

  ~LabLock() {
    if (acquired) {
      acquired = false;
      --activeCount;
      std::cout << "released " << name << '\n';
    }
  }

  LabLock(const LabLock&) = delete;
  LabLock& operator=(const LabLock&) = delete;

  void use() const {
    if (acquired) {
      std::cout << "using " << name << '\n';
    }
  }

  void rename(const std::string& newName) {
    name = newName;
  }

  static bool isFree() {
    return activeCount == 0;
  }
};

int LabLock::activeCount = 0;

void printResourceState() {
  if (LabLock::isFree()) {
    std::cout << "free\n";
  } else {
    std::cout << "busy\n";
  }
}

int main() {
  // Нормальный сценарий: ресурс освобождается при выходе из блока.
  {
    LabLock printer("lab-printer");
    printer.use();
  }
  printResourceState();

  // Аварийный сценарий: деструктор срабатывает до входа в catch.
  try {
    {
      LabLock printer("lab-printer");
      throw std::runtime_error("simulated failure");
    }
  } catch (const std::exception& error) {
    std::cout << "error: " << error.what() << '\n';
  }

  printResourceState();
  return 0;
}
