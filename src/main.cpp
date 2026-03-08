#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib> 

#ifdef _WIN32
const std::string os_pathsep(";");
#else
const std::string os_pathsep(":");
#endif

int main(int argc, char* argv[]) {

    // list for every builtin command 
    std::vector<std::string> builtins = {"exit", "echo", "type"};

    while(true){
        // Flush after every std::cout / std:cerr
        std::cout << std::unitbuf;
        std::cerr << std::unitbuf;

        // display user prompt (read)
        std::cout << "$ ";
         // Specify the name of the environment variable
        const char* env_var_name = "PATH";

        // Get the value of the environment variable
        const char* env_var_value = getenv(env_var_name);

        // Check if the environment variable was found
        if (env_var_value != nullptr) {
            std::cout << env_var_name << " = " << env_var_value<< std::endl;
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
            }else{
                std::cerr << arguments << ": not found" << std::endl;
            }
                
        }
        else{
            std::cerr << command << ": command not found" << std::endl;
        }



    }

}
