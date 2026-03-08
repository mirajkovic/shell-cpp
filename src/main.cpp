#include <iostream>
#include <string>

int main() {
  
  while(true){
    // Flush after every std::cout / std:cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    // display user prompt (read)
    std::cout << "$ ";

    // read in user input (eval)
    std::string command; 
    std::getline(std::cin, command);

    // print output (print)
    if(command == "exit"){
      break;
    }
    if(command.length() >= 5 && command.substr(0, 5) == "echo "){
      std::cout << command.substr(5) << std::endl;
    }
    else{
      std::cerr << command << ": command not found" << std::endl;
    }
    
    
    
  }
  
}
