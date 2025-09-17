#ifndef WINDOW_MANAGER_H
#define WINDOW_MANAGER_H

#include <vector>

#include "notes_manager.h"
#include "qboxlayout.h"

#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QStackedWidget>
#include <QTextEdit>
#include <QWidget>

enum Pages { NOTE_VIEWER, NOTE_EDITOR };

class Note;

class WindowManager;

class NoteButton : public QWidget {
  Q_OBJECT

public:
  NoteButton(QWidget *parent, Note *note, WindowManager *windowManager);
  ~NoteButton();
  Note *getNote();
  QPushButton *getButton();
  void updateButtonText(bool isSelected);

private:
  Note *note;
  QPushButton *button;
  WindowManager *windowManager;

public slots:
  void sendSelectionInfo();
};

class WindowManager : public QWidget {
  Q_OBJECT

public:
  WindowManager(QWidget *window);

private:
  NotesManager notesManager;

  QVBoxLayout *windowLayout = nullptr;
  QStackedWidget *switcher = nullptr;
  QWidget *editorWidget = nullptr;
  QWidget *viewerWidget = nullptr;

  QVBoxLayout *viewerLayout = nullptr;
  QWidget *viewerNotesWidget = nullptr;
  QWidget *viewerTopBarWidget = nullptr;
  QHBoxLayout *viewerTopBarLayout = nullptr;
  QVBoxLayout *viewerNotesLayout = nullptr;
  QPushButton *viewerAddButton = nullptr;
  QPushButton *viewerEditButton = nullptr;
  QPushButton *viewerDeleteButton = nullptr;
  QScrollArea *viewerScroller = nullptr;

  QVBoxLayout *editorLayout = nullptr;
  QLineEdit *editorTitleBox = nullptr;
  QTextEdit *editorContentsBox = nullptr;
  QWidget *editorTopBarWidget = nullptr;
  QHBoxLayout *editorTopBarLayout = nullptr;
  QPushButton *editorExitButton = nullptr;

  std::vector<NoteButton*> noteButtons;
  NoteButton *selected = nullptr;

public slots:
  void updateNoteButtons();
  void addNote();
  void deleteSelectedNote();
  void selectNoteButton(NoteButton *noteButton);
  void toEditor();
  void toViewer();
  void saveNoteAndExit();
  void onQuit();
};

#endif
