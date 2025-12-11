#include <iostream>
#include <string>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;
  // Implementing REPL(Read-Eval-Print Loop) that reads a command from standard input
while(true) {
    
    std::cout << "$ "; // TODO: Uncomment the code to pass the first stage

    std::string command;
    std::getline(std::cin, command);
    std::cout << command << ": command not found" << std::endl;
  }
}
