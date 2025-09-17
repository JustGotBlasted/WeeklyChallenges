#ifndef QTNOTES_MANAGER
#define QTNOTES_MANAGER

#include <vector>
#include <filesystem>

#include "note.h"

namespace fs = std::filesystem;

class NotesManager {
public:
  NotesManager();

  Note *addNote();
  void removeNote(Note *);
  std::vector<Note *> getNotes();
  void setWorkingDirectory(fs::path dir);
  void loadNotesFromDir();
  void saveNotesToDir();
  bool isDirValid();
  void clearNotes();

  Note *getNoteAtIndex(int i);
  unsigned long getNotesSize();

private:
  std::vector<Note *> notes;
  fs::path currentDir = "../data";
};

#endif
