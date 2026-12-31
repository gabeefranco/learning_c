#include <cstdio>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unistd.h>
#include <vector>

class FileHandle {
private:
  std::FILE *file_ = nullptr;

public:
  FileHandle(const char *path, const char *mode) {
    file_ = std::fopen(path, mode);
    if (!file_) {
      throw std::runtime_error("couldnt open file");
    }
  }

  ~FileHandle() {
    if (file_) {
      std::fclose(file_);
    }
  }

  std::FILE *get() { return file_; }
};

class ProcStat {
private:
  std::optional<FileHandle> f;
  std::vector<int> indexes{};
  long pid{};

public:
  ProcStat(long pid, const std::vector<int> &idxs) : indexes{idxs}, pid{pid} {}

  std::optional<std::vector<std::string>> read() {
    std::string path = "/proc/" + std::to_string(pid) + "/stat";
    f.emplace(path.c_str(), "r");
    std::FILE *file;
    if (f) {
      file = f->get();
    } else {
      return std::nullopt;
    }

    std::string content;
    char buffer[256];

    while (std::fgets(buffer, sizeof buffer, file)) {
      content += buffer;
    }

    const auto start = content.find('(');
    const auto end = content.rfind(')');
    if (start == std::string::npos || end == std::string::npos || start == 0 ||
        end < start) {
      return std::nullopt;
    }

    std::vector<std::string> out;
    std::string rest = content.substr(end + 2, content.length());
    std::istringstream in(rest);
    std::vector<std::string> parts;

    for (std::string part; in >> part;) {
      parts.push_back(part);
    }
    for (int index : indexes) {
      if (index == 1) {
        out.push_back(content.substr(0, start - 1));
        continue;
      }
      if (index == 2) {
        out.push_back(content.substr(start + 1, end - start - 1));
        continue;
      }

      out.push_back(parts[index - 3]);
    }
    return out;
  }
};

int main(int argc, char **argv) {
  if (argc != 2) {
    std::cout << "usage: " << argv[0] << "<pid>\n";
    return 1;
  }
  ProcStat p{std::atol(argv[1]), {2, 3, 20, 24}};
  auto result = p.read();
  if (!result) {
    std::cout << "error reading proc stat\n";
    return 1;
  }

  double rss_mb{std::stod(result->at(3)) * sysconf(_SC_PAGE_SIZE) / 1024 /
                1024};

  std::cout << "Name: " << result->at(0) << '\n';
  std::cout << "State: " << result->at(1) << '\n';
  std::cout << "Threads: " << result->at(2) << '\n';
  std::cout << "Memory: " << std::fixed << std::setprecision(2) << rss_mb
            << '\n';
}
