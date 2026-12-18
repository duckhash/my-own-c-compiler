#include "../include/preprocessor.hpp"
#include <unistd.h>
#include <sys/wait.h>
#include <iostream>
#include <cstdlib>
#include <cstring>

std::string preprocess(std::string inp_file) {
  std::string output("preprocessed_file");
  pid_t proc = fork();
  if (proc == -1) {
    std::cerr << "An error occured in preprocess() when creating the fork\n";
    exit(1);
  }
  if (proc == 0) {
    char *args[7]; // yea so don't use strcpy if you haven't allocated memory first that's not how it works, christ
    args[0] = strdup("gcc");
    args[1] = strdup("-E");
    args[2] = strdup("-P");
    args[3] = strdup(inp_file.c_str());
    args[4] = strdup("-o");
    args[5] = strdup(output.c_str());
    args[6] = NULL;
    execvp(args[0], args);
    for (int i = 0; i < 6; ++i) free(args[i]);
  } else {
    int status;
    waitpid(proc, &status, 0);
  }
  return output;
}
