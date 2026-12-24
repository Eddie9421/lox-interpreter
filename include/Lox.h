#include <string_view>
#include <vector>

class Lox {
private:
  int argc;
  std::vector<std::string_view> argv;

  void runFile(std::string_view fileName);

  void runPrompt();

  void run(std::string_view source);

public:
  Lox(int, char *[]);
  void start();
};