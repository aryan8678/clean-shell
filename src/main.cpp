#include <iostream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <unistd.h>
#include <vector>
#include <sys/wait.h>
#include <filesystem>

namespace fs = std::filesystem;

int main()
{
  std::string cmd;

  while (true)
  {
    // Flush after every std::cout / std::cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    std::cout << "$ ";
    std::getline(std::cin, cmd);

    // parsing command
    std::stringstream sk(cmd);
    std::string token;

    std::vector<std::string> tokenss;

    while (sk >> token)
    {
      tokenss.push_back(token);
    }

    // avoid crash on empty input
    if (tokenss.empty())
    {
      continue;
    }

    // convert to vector<char*>
    std::vector<char *> args;

    for (std::string &str : tokenss)
    {
      args.push_back(str.data());
    }

    args.push_back(nullptr);

    // BUILTINS FIRST

    if (tokenss[0] == "exit")
    {
      break;
    }

    else if (tokenss[0] == "echo")
    {
      for (int i = 1; i < tokenss.size(); i++)
      {
        std::cout << tokenss[i];

        if (i != tokenss.size() - 1)
        {
          std::cout << " ";
        }
      }

      std::cout << std::endl;
    }

    // type builtin
    else if (tokenss[0] == "type")
    {
      std::string cmd_to_find = tokenss[1];
      bool found = false;

      if (cmd_to_find == "type" ||
          cmd_to_find == "exit" ||
          cmd_to_find == "echo")
      {
        std::cout << cmd_to_find << " is a shell builtin" << std::endl;
      }
      else
      {
        std::string path_env = std::getenv("PATH");
        std::stringstream ss(path_env);

        std::string path;

        while (getline(ss, path, ':'))
        {
          std::string full_path = path + "/" + cmd_to_find;

          if (access(full_path.c_str(), X_OK) == 0)
          {
            found = true;

            std::cout << cmd_to_find << " is " << full_path << std::endl;

            break;
          }
        }

        if (!found)
        {
          std::cout << cmd_to_find << ": not found" << std::endl;
        }
      }
    }

    // EXTERNAL COMMANDS
    else
    {
      bool found = false;

      std::string path_env = std::getenv("PATH");
      std::string path;

      std::stringstream ss(path_env);

      while (getline(ss, path, ':'))
      {
        std::string complete_path =
            path + '/' + tokenss[0];

        if (access(complete_path.c_str(), X_OK) == 0)
        {
          found = true;
          break;
        }
      }

      if (found)
      {
        pid_t p = fork();

        if (p == 0)
        {
          execvp(args[0], args.data());

          perror(args[0]);

          exit(1);
        }
        else
        {
          waitpid(p, NULL, 0);
        }
      }
      else
      {
        std::cout << cmd << ": command not found" << std::endl;
      }
    }
  }
}