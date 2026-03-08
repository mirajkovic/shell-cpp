#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib> 
#include <filesystem>
#include <unistd.h>

#ifdef _WIN32
const std::string os_pathsep(";");
const std::string os_dirsep("\\");
#else
const std::string os_pathsep(":");
const std::string os_dirsep("/");
#endif

namespace fs = std::filesystem;

std::vector<std::string> splitString(const std::string s, const std::string& delim){
    std::vector<std::string> tokens;
    std::string token; 
    size_t start = 0; 
    size_t end = s.find(delim, start);
    size_t delimLeng = delim.length();

    while(end != std::string::npos){
        token = s.substr(start, end-start);
        tokens.push_back(token);
        start = end + delimLeng;
        end = s.find(delim, start);
    }

    return tokens; 
}

int main(int argc, char* argv[]) {

    // list for every builtin command 
    std::vector<std::string> builtins = {"exit", "echo", "type"};

    while(true){
        // Flush after every std::cout / std:cerr
        std::cout << std::unitbuf;
        std::cerr << std::unitbuf;

        // display user prompt (read)
        std::cout << "$ ";
     

        // Get the value of the environment variable
        const std::string envPathVal = std::getenv("PATH");
        std::vector<std::string> pathDirs; 
        // Check if the environment variable was found
        if(!envPathVal.empty()) {
            pathDirs = splitString(envPathVal, os_pathsep);
        }
        
        // read in user input (eval)
        std::string input; 
        std::getline(std::cin, input);

        // seperate command from its arguments 
        const size_t sep = input.find(" ");
        std::string command = input.substr(0, sep);
        std::string arguments = input.substr(sep+1);

        // print output (print)
        if(command == "exit"){
            break;
        }
        if(command == "echo"){
            std::cout << arguments << std::endl;

        }else if(command == "type"){
            if(std::find(builtins.begin(), builtins.end(), arguments) != builtins.end()){
                std::cout << arguments << " is a shell builtin" << std::endl;
            } 
            else{
                bool foundExec = false;
                for(const auto& dir : pathDirs){
                    const std::string execPath = dir + os_dirsep + arguments;
                    if(fs::exists(execPath)){
                        if(!access(execPath.c_str(), X_OK)){
                            std::cout << arguments << " is " << execPath << std::endl;
                            foundExec = true;
                            break;
                        }
                    }
                }
                if(!foundExec) std::cerr << arguments << ": not found" << std::endl;
            }
                
        }
        else{
            std::cerr << command << ": command not found" << std::endl;
        }



    }

}
