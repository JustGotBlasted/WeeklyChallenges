#include <iostream>
#include <cstdlib>

#include "file_helper.h"

std::string const FileHelper::appName = "qtnotes";
std::string const FileHelper::logFileName = "log.txt";
fs::path const FileHelper::defaultLocalAppDir = "../data/";

std::string FileHelper::getOS() {
#ifdef _WIN32
    return "Windows";
#elif __APPLE__
    return "macOS";
#elif __linux__
    return "Linux";
#elif __unix__
    return "Unix";
#else
    return "Unknown OS";
#endif
}

bool FileHelper::isDirValid(fs::path dirPath) {
  return fs::exists(dirPath) && fs::is_directory(dirPath);
}

void FileHelper::initDirs() {
  if (!isDirValid(getLocalAppDir())) { fs::create_directories(getLocalAppDir()); }
  if (!isDirValid(getLogDir())) { fs::create_directories(getLogDir()); }
}

fs::path FileHelper::getLocalAppDir() {
#if defined(_WIN32) || defined(_WIN64)
  const char* appdata = std::getenv("APPDATA");
  return appdata ? fs::path(appdata) / FileHelper::appName
  : FileHelper::defaultLocalAppDir;
#elif defined(__APPLE__)
  const char* home = std::getenv("HOME");
  return home ? fs::path(home) / "Library/Application Support" / FileHelper::appName
  : FileHelper::defaultLocalAppDir;
#elif defined(__linux__) || defined(__unix__)
  const char* home = std::getenv("HOME");
  return home ? fs::path(home) / ".local/share" / FileHelper::appName
  : FileHelper::defaultLocalAppDir;
#else
  return FileHelper::defaultLocalAppDir;
#endif
}


fs::path FileHelper::getLogDir() {
#if defined(_WIN32) || defined(_WIN64)
  const char* local = std::getenv("LOCALAPPDATA");
  return local ? fs::path(local) / FileHelper::appName / "Logs"
  : FileHelper::defaultLocalAppDir;
#elif defined(__APPLE__)
  const char* home = std::getenv("HOME");
  return home ? fs::path(home) / "Library/Logs" / FileHelper::appName
  : FileHelper::defaultLocalAppDir;
#elif defined(__linux__) || defined(__unix__)
  const char* home = std::getenv("HOME");
  return home ? fs::path(home) / ".local/state" / FileHelper::appName / "logs"
  : FileHelper::defaultLocalAppDir;
#else
  return FileHelper::defaultLocalAppDir;
#endif
}

void FileHelper::printToLog(std::string text) {std::cout << text << std::endl; }
