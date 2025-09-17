#include <algorithm>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <sstream>

#include <notes_manager.h>
#include <file_helper.h>

NotesManager::NotesManager() {
  FileHelper::initDirs();
  setWorkingDirectory(FileHelper::getLocalAppDir());
};

Note *NotesManager::addNote() {
  Note *note = new Note();
  notes.push_back(note);
  return note;
}

void NotesManager::removeNote(Note *note) {
  auto index = std::find(notes.begin(), notes.end(), note);
  notes.erase(index);
}

void NotesManager::setWorkingDirectory(fs::path dir) {
  if (!fs::exists(dir)) {
    std::cerr << "Directory doesn't exist";
    return;
  }

  if (!fs::is_directory(dir)) {
    std::cerr << "Path isn't a directory";
    return;
  }

  currentDir = dir;
}

void NotesManager::saveNotesToDir() {
  std::ofstream outputFile(currentDir / "data.txt");

  if (!outputFile.is_open()) {
    std::cerr << "Failed to open file to save notes" << std::endl;
    return;
  }

  for (Note* note : notes) {
    outputFile << "#" << note->getTitle() << std::endl;

    std::istringstream text(note->getText());
    std::string line;
    while (std::getline(text, line)) {
      outputFile << "." << line << std::endl;
    }
  }

  outputFile.close();
}

void NotesManager::loadNotesFromDir() {
  std::cout << std::endl << "LOCAL DIR:" << FileHelper::getLocalAppDir() << std::endl;
  std::cout << "LOG DIR:" << FileHelper::getLogDir() << std::endl;

  if (!isDirValid()) {
    std::cerr << "Unable to load from directory" << std::endl;
    return;
  }

  notes.clear();
  std::ifstream inputFile(currentDir / "data.txt");

  if (!inputFile.is_open()) {
    std::cerr << "Failed to open file to load notes" << std::endl;
    return;
  }

  bool hasTitle = false;
  std::string title = "";
  std::string text = "";
  std::string line;
  while (std::getline(inputFile, line)) {
    bool isEmpty = line.size() == 0;
    if (isEmpty) { continue; }

    char firstChar = line[0];
    bool hasValidIdentifier = firstChar == '.' || firstChar == '#';
    if (!hasValidIdentifier) { continue; }

    if (firstChar == '#') {
      if (hasTitle) {
        Note* note = new Note();
        note->setTitle(title);
        note->setText(text);
        notes.push_back(note);
        title = "";
        text = "";
      }

      hasTitle = true;
      title = line.erase(0, 1);
    }
    else {
      text += line.erase(0, 1) + "\n";
    }
  }

  if (hasTitle) {
      Note* note = new Note();
      note->setTitle(title);
      note->setText(text);
      notes.push_back(note);
  }
}

bool NotesManager::isDirValid() {
  if (!fs::exists(currentDir)) {
    std::cerr << "Directory doesn't exist";
    return false;
  }

  if (!fs::is_directory(currentDir)) {
    std::cerr << "Path isn't a directory";
    return false;
  }

  return true;
}

std::vector<Note *> NotesManager::getNotes() { return notes; }

Note *NotesManager::getNoteAtIndex(int i) { return notes[i]; }

unsigned long NotesManager::getNotesSize() { return notes.size(); }

void NotesManager::clearNotes() {
  for (Note* note : notes) {
    delete note;
  }

  notes.clear();
}
