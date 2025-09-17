#ifndef FILE_HELPER_H
#define FILE_HELPER_H

#include <filesystem>
#include <string>

class Notes;

namespace fs = std::filesystem;

class FileHelper {
public:
  static bool isDirValid(fs::path dirPath);
  static void initDirs();
  static fs::path getLocalAppDir();
  static fs::path getLogDir();
  static void printToLog(std::string text);
  static std::string getOS();

private:
  static const std::string appName;
  static const std::string logFileName;
  static const fs::path defaultLocalAppDir;
};

#endif
