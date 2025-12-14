#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <sstream>
#include <sys/stat.h>
#include <unistd.h>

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
      // Trim leading spaces from arg
      arg.erase(0, arg.find_first_not_of(' '));
      bool found = false;
      // Check built-in commands
      for (const auto& cmd : inbuild_commands) {
        if (cmd == arg) {
          std::cout << arg << " is a shell built-in command" << std::endl;
          found = true;
          break;
        }
      }
      // If not built-in, search PATH
      if (!found) {
        const char* path_env = std::getenv("PATH");
        if (path_env) {
          std::stringstream ss(path_env);
          std::string dir;
          while (std::getline(ss, dir, ':')) {
            std::string full_path = dir + "/" + arg;
            if (access(full_path.c_str(), X_OK) == 0) {
              struct stat st;
              if (stat(full_path.c_str(), &st) == 0 && S_ISREG(st.st_mode)) {
                std::cout << arg << " is " << full_path << std::endl;
                found = true;
                break;
              }
            }
          }
        }
      }
      if (!found) {
        std::cout << arg << ": not found" << std::endl;
      }
    }
    else std::cout << command << ": command not found" << std::endl;
  }
  return 0;
}

