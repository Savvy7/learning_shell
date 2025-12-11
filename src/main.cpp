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
    if (!std::getline(std::cin, command)) break;
    if (command == "exit") break;
    
    std::cout << command << ": command not found" << std::endl;
  }
}
