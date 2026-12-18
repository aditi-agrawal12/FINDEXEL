#include<iostream>
#include<filesystem>

namespace fs = std::filesystem;

int main() {

    fs::path currentPath = fs::current_path();
    std::cout<< "FINDEXEL is running!\n";
    std::cout << "Current Path: " << currentPath << std::endl;
    
    return 0;
}