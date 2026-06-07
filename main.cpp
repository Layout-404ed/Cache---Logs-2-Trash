#include <cstdlib>
#include <iostream>
#include <string>
#include <filesystem>

namespace Color {
    constexpr const char* RESET = "\033[0m";
    constexpr const char* RED    = "\033[31m";
    constexpr const char* YELLOW = "\033[33m";
    constexpr const char* GREEN  = "\033[32m";
    constexpr const char* BLUE  = "\033[94m";
}

void clear(const std::string& selection);

int main(){
    std::string stars = "******************************************************************************************";
    std::cout << '\n' << stars << "Cache-&-Logs-2-Trash" << stars << '\n' <<
                        "\tWelcome to Cache-&-Logs-2-Trash!\n"; 
    short input = -1;
    while(input != 0)
    {
        std::cout << "\n\tPlease select what you would like to move to trash.\n" << 
                    "\t\t1: Caches\n" <<
                    "\t\t2: Logs\n" <<
                    "\t\t0: Done\n" <<
                    "\t\t: ";
        try{
            std::cin >> input;
            switch(input){
            case 0:
                std::cout << "\nOk, bye!";
                break;
            case 1:
                clear("Caches");
                break;
            case 2:
                clear("Logs");
                break;
            default:
                throw "Not an input...";
            };

        }catch(...){
            std::cerr << Color::RED << "\tSomething Went Wrong, please try again!\n" << Color::RESET;
        }
    }

    return 0;
}

struct tempPath{
    std::string path;
    bool loaded;
};
std::string out(std::string path, std::string previousColor){
    return previousColor + '\"' + Color::BLUE + path + previousColor + '\"';
}

void clear(const std::string& selection){
    tempPath home;
    std::filesystem::path homeDir;
    std::cout << "\n\tGetting Home Directory...\n";
    try{
        home = {
            std::getenv("HOME"),
            false
        };
        homeDir = home.path;
        if(std::filesystem::exists(homeDir) && std::filesystem::is_directory(homeDir)){
            std::cout << Color::GREEN << "\t\t" << out(homeDir, Color::GREEN) << " Loaded...\n" << Color::RESET;
            home.loaded = true;
        }else {
            throw "Failed to load...";
        }
    }catch(...){
        std::cerr << Color::RED << "\t\tFailed to load " << out(homeDir, Color::RED) << Color::RESET << '\n';
        home.loaded = false;
    }

    tempPath trash;
    std::filesystem::path trashDir;
    std::cout << "\tLoading Trash Directory...\n";
    try{
        trash = {
            homeDir / ".Trash",
            false
        };
        trashDir = trash.path;
        if(std::filesystem::exists(trashDir) && std::filesystem::is_directory(trashDir)){
            std::cout << Color::GREEN << "\t\t" << out(trashDir, Color::GREEN) << "Loaded...\n" << Color::RESET;
            trash.loaded = true;
        }else {
            throw "Failed to load...";
        }
    }catch(...){
        std::cerr << Color::RED << "\t\tFailed to load " << out(trashDir, Color::RED) << Color::RESET << '\n';
        trash.loaded = false;
    }
    
    if(home.loaded && trash.loaded){
        tempPath main;
        std::filesystem::path mainDir;

        std::cout << "\tMoving " << selection << " to " << out(trashDir, Color::RESET) << "...\n";
        try{
            main = {
                homeDir / "Library" / selection,
                false
            };
            std::cout << "\t\tLoading " << out(main.path, Color::RESET) << "...\n";

            mainDir = main.path;
            if(std::filesystem::exists(mainDir) && std::filesystem::is_directory(mainDir)){
                main.loaded = true;
                std::cout << Color::GREEN << "\t\t\t" << out(mainDir, Color::GREEN) << "Loaded...\n" << Color::RESET;
            }
            else
                throw "Failed to Load";
        }catch(...){
            std::cerr << Color::RED << "\t\t\tFailed to load " << out(main.path, Color::RED) << Color::RESET << '\n';
            main.loaded = false;
        }

        if(main.loaded){
            for(const auto& entry: std::filesystem::directory_iterator(mainDir))
            {
                std::cout << "\t\t\tClearing " << out(entry.path(), Color::RESET) << "\"...\n";
                try{
                    if(std::filesystem::is_directory(entry)){
                        for(const auto& sub_entry: std::filesystem::directory_iterator(entry))
                        {
                            try{
                                std::filesystem::rename(sub_entry, trashDir / sub_entry.path().filename());
                                std::cout << Color::GREEN << "\t\t\t\tMoved " << out(sub_entry.path(), Color::GREEN) << " to " << out(trashDir, Color::GREEN) << Color::RESET << '\n';
                            }catch(...){
                                std::cerr << Color::RED << "\t\t\t\tFailed to move " << out(sub_entry.path(), Color::RED) << " to " << out(trashDir, Color::RED) << Color::RESET << '\n';
                            }
                        }
                    }else {
                        std::filesystem::rename(entry, trashDir / entry.path().filename());
                        std::cout << Color::GREEN << "\t\t\tMoved " << out(entry.path(), Color::GREEN) << " to " << out(trashDir, Color::GREEN) << Color::RESET << '\n';
                    }
                }catch(...){
                    std::cerr << Color::RED << "\t\t\tFailed to move " << out(entry.path(), Color::RED) << " to " << out(trashDir, Color::RED) << Color::RESET << '\n';
                }
            }   
        }
    }
}