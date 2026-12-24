#include "Lox.h"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sysexits.h>

Lox::Lox(int argc, char *argv[]) {
  this->argc = argc;

  for (int i = 0; i < argc; i++) {
    this->argv.push_back(argv[i]);
  }
}

void Lox::start() {
  if (this->argc > 2) {
    std::cout << "Usage: lox-interpreter [script]\n";
    std::exit(EX_USAGE);
  } else if (this->argc == 2) {
    std::cout << "running file " << argv.at(1) << '\n';
    runFile(this->argv.at(1));
  } else {
    std::cout << "running prompt\n";
    runPrompt();
  }
}

void Lox::runFile(std::string_view fileName) {
  std::ifstream file(fileName.data(), std::ios::binary);

  if (!file) {
    std::cerr << "could not open file \"" << fileName << "\"! \n";
    std::exit(EXIT_FAILURE);
  }

  std::error_code ec;
  const auto fileSize = std::filesystem::file_size(fileName, ec);

  if (ec) {
    std::cerr << "could not get file size of \"" << fileName << "\"! \n";
    std::exit(EXIT_FAILURE);
  }

  std::vector<std::byte> bytes(fileSize);

  if (fileSize > 0 &&
      !file.read(reinterpret_cast<char *>(bytes.data()), fileSize)) {
    std::cerr << "could not read file data of \"" << fileName
              << "\" into buffer! \n";
    std::exit(EXIT_FAILURE);
  }

  std::string bytesString;

  for (const auto &byte : bytes) {
    bytesString.push_back(std::to_integer<char>(byte));
  }

  run(bytesString);
}

void Lox::runPrompt() {
  while (true) {
    std::cout << "> ";

    std::string line;

    if (!std::getline(std::cin, line)) {
      break;
    }

    run(line);
  }
}

void Lox::run(std::string_view source) {}