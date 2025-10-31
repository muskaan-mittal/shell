#include <unistd.h>
#include <sys/wait.h>
#include <string>
#include <iostream>
#include <sstream>
#include <vector>

/* Your shell should repeatedly read input from the user, parse it,
run the specified program with the specified arguments, and wait for that process to finish. */

// g++ shell.cpp -o shell

int main(){

    std::string line;
    while(std::getline(std::cin, line)){
        // to test: if user just enters empty command, does getline return false?
        std::stringstream ss_in(line);
        std::string command;
        ss_in >> command;
        std::cout<< "received command "<< command<<std::endl;
        std::vector<char*> args;
        std::string arg;
        args.push_back(const_cast<char*>(command.c_str()));
        while(ss_in >> arg){
            args.push_back(const_cast<char*>(arg.c_str()));
            std::cout<< "received arg "<< arg<<std::endl;
        }

        pid_t child_pid = fork();
        if(child_pid == 0){
            // child
            execvp(command.c_str(), args.data());
        }
        else{
            // parent
            int child_return_code;
            waitpid(child_pid, &child_return_code, 0);
        }
    }
}