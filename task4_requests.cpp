#include <iostream>
#include <sstream>
#include <vector>
#include <functional>
#include <string>

struct Request {
  int id;
  int course;
  int priority;
};

class IsCourse {
private:
  int neededCourse;

public:
  explicit IsCourse(int course) : neededCourse(course) {}

  bool operator()(const Request& request) const {
    return request.course == neededCourse;
  }
};

void applyFilter(
  std::vector<Request>& requests,
  const std::function<bool(const Request&)>& predicate
) {
  std::vector<Request> result;

  for (const Request& request : requests) {
    if (predicate(request)) {
      result.push_back(request);
    }
  }

  requests = result;
}

void printRequests(const std::vector<Request>& requests) {
  if (requests.empty()) {
    std::cout << "(empty)\n";
    return;
  }

  for (std::size_t i = 0; i < requests.size(); ++i) {
    if (i > 0) {
      std::cout << ' ';
    }
    std::cout << requests[i].id << ':'
              << requests[i].course << ':'
              << requests[i].priority;
  }
  std::cout << '\n';
}

bool hasExtraArgument(std::istringstream& input) {
  std::string extra;
  return static_cast<bool>(input >> extra);
}

int main() {
  std::vector<Request> requests;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;

    if (!(input >> command)) {
      continue;
    }

    if (command == "add") {
      Request request{};
      if (!(input >> request.id >> request.course >> request.priority) ||
          hasExtraArgument(input)) {
        std::cout << "error\n";
      } else {
        requests.push_back(request);
      }
    } else if (command == "print") {
      if (hasExtraArgument(input)) {
        std::cout << "error\n";
      } else {
        printRequests(requests);
      }
    } else if (command == "filter_course") {
      int course;
      if (!(input >> course) || hasExtraArgument(input)) {
        std::cout << "error\n";
      } else {
        applyFilter(requests, IsCourse(course));
      }
    } else if (command == "filter_priority") {
      int minimumPriority;
      if (!(input >> minimumPriority) || hasExtraArgument(input)) {
        std::cout << "error\n";
      } else {
        applyFilter(requests, [minimumPriority](const Request& request) {
          return request.priority >= minimumPriority;
        });
      }
    } else if (command == "sort_priority") {
      if (hasExtraArgument(input)) {
        std::cout << "error\n";
      } else {
        auto before = [](const Request& left, const Request& right) {
          return left.priority > right.priority;
        };

        for (std::size_t i = 0; i < requests.size(); ++i) {
          for (std::size_t j = 0; j + 1 < requests.size() - i; ++j) {
            if (before(requests[j + 1], requests[j])) {
              Request temp = requests[j];
              requests[j] = requests[j + 1];
              requests[j + 1] = temp;
            }
          }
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
