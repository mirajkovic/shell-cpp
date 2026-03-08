#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

int main() {

    // list for every builtin command 
    std::vector<std::string> builtins = {"exit", "echo", "type"};

    while(true){
        // Flush after every std::cout / std:cerr
        std::cout << std::unitbuf;
        std::cerr << std::unitbuf;

        // display user prompt (read)
        std::cout << "$ ";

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
