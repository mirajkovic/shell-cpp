#include <iostream>
#include <string>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;


  std::cout << "$ ";

  // read in user input
  std::string command; 
  std::getline(std::cin, command);

  std::cerr << command << ": command not found" << std::endl;
}
