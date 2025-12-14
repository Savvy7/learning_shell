#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <sstream>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/wait.h>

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

    // Parse the line into arguments
    std::vector<std::string> args;
    std::stringstream ss(line);
    std::string token;
    while (ss >> token) {
      args.push_back(token);
    }
    if (args.empty()) continue;

    std::string command = args[0];
    
    
    if (command == "exit") break;
    // implementing echo command
    else if (command == "echo") {
      for (size_t i = 1; i < args.size(); ++i) {
        if (i > 1) std::cout << " ";
        std::cout << args[i];
      }
      std::cout << std::endl;
    }
    else if (command == "type") {
      if (args.size() < 2) {
        std::cout << "type: missing argument" << std::endl;
        continue;
      }
      std::string arg = args[1];
      bool found = false;
      // Check built-in commands
      for (const auto& cmd : inbuild_commands) {
        if (cmd == arg) {
          std::cout << arg << " is a shell builtin" << std::endl;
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
    else {
      // Handle external commands
      pid_t pid = fork();
      if (pid == 0) {
        // Child process
        std::vector<char*> c_args;
        for (auto& arg : args) {
          c_args.push_back(const_cast<char*>(arg.c_str()));
        }
        c_args.push_back(nullptr);
        execvp(c_args[0], c_args.data());
        // If execvp returns, it failed
        std::cerr << command << ": command not found" << std::endl;
        exit(1);
      } else if (pid > 0) {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
      } else {
        std::cerr << "fork failed" << std::endl;
      }
    }
  }
  return 0;
}

