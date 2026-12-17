#include "../include/preprocessor.hpp"
#include <unistd.h>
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
    std::cerr << "preprocess line 22\n";
    char *args[7];
    strcpy(args[0], "gcc");
    strcpy(args[1], "-E");
    strcpy(args[2], "-P");
    strcpy(args[3], inp_file.c_str());
    strcpy(args[4], "-o");
    strcpy(args[5], output.c_str());
    std::cerr << "post strcpy chain\n";
    args[6] = NULL;
    execvp(args[0], args);
  }
  return output;
}
