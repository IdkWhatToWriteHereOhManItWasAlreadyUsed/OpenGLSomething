#include <core/Game.hpp>
#include <clocale>
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

#ifdef _WIN32
    #include <windows.h>
#elif defined(__linux__)
    #include <unistd.h>
    #include <limits.h>
#elif defined(__APPLE__)
    #include <mach-o/dyld.h>
#endif

fs::path getExecutableDir() 
{
    #if defined(_WIN32)
        wchar_t path[MAX_PATH];
        if (GetModuleFileNameW(nullptr, path, MAX_PATH)) 
        {
            std::filesystem::path result = path;
            result = std::filesystem::weakly_canonical(result);
            result.remove_filename();
            return result;
        }
    #elif defined(__linux__)
        char path[PATH_MAX];
        ssize_t count = readlink("/proc/self/exe", path, sizeof(path) - 1);
        if (count != -1) 
        {
            path[count] = '\0';

            std::filesystem::path result = path;
            result = std::filesystem::weakly_canonical(result);
            result.remove_filename();
            return result;
        }
    #elif defined(__APPLE__)
        char path[PATH_MAX];
        uint32_t size = sizeof(path);
        if (_NSGetExecutablePath(path, &size) == 0) 
        {
            std::filesystem::path result = path;
            result = std::filesystem::weakly_canonical(result);
            result.remove_filename();
            return result;
        }
    #endif

    return fs::current_path();
}

int main()
{
    setlocale(LC_ALL, "rus");
    
    fs::path exeDir = getExecutableDir();
    fs::current_path(exeDir);
    
    std::cout << "Working from: " << fs::current_path() << std::endl;

    Game game;
    if (game.Initialise(1500, 1200))
        game.Run();
    game.Cleanup();

    return 0;
}