#include <iostream>
#include <sysexits.h>

int main(int argc, char *argv[]) {
  if (argc > 2) {
    std::cout << "Usage: lox-interpreter [script]\n";
    std::exit(EX_USAGE);
  } else if (argc == 2) {
    // Lox::runFile(argv[0])
  } else {
    // Lox::runPrompt();
  }

  return 0;
}