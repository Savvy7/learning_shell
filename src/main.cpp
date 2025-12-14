#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;
  // Implementing REPL(Read-Eval-Print Loop) that reads a command from standard input

  while(true) {
    std::cout << "$ "; // TODO: Uncomment the code to pass the first stage
    
    std::string line;
    std::vector <std::string> inbuild_commands = {"echo", "exit", "type"};

    if (!std::getline(std::cin, line)) break;
    // strip command from leading and trailing spaces
    line.erase(0, line.find_first_not_of(' '));
    line.erase(line.find_last_not_of(' ') + 1);

    // refectoring to use switch case statement and use first word of the command as the switch expression
    std::string command;
    size_t space_pos = line.find(' ');
    if (space_pos != std::string::npos) {
      command = line.substr(0, space_pos);
    } else {
      command = line;
    }
    
    
    if (command == "exit") break;
    // impleming echo command
    else if (command == "echo") {
      // printf("%s\n", line.substr(5).c_str());
      std::cout << line.substr(5) << std::endl;
    }
    else if (command == "type") {
      std::string arg = line.substr(5);

      if (std::find(inbuild_commands.begin(), inbuild_commands.end(), arg) != inbuild_commands.end()) {
        std::cout << arg << " is a shell builtin" << std::endl;
      } else {
        std::cout << arg << ": not found" << std::endl;
      }
    }
    else
      std::cout << command << ": command not found" << std::endl;
  }
  return 0;
}
