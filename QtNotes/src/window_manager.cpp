#include <iostream>

#include <algorithm>
#include <QCoreApplication>

#include "notes_manager.h"
#include "qboxlayout.h"
#include "qcoreapplication.h"
#include "qobject.h"
#include "qpushbutton.h"
#include "window_manager.h"


NoteButton::NoteButton(QWidget *parent, Note *n, WindowManager *wm)
    : note(n), windowManager(wm) {
  button = new QPushButton(parent);
  button->setText(QString::fromStdString(n->getTitle()));
}

NoteButton::~NoteButton() {
  delete button;
}

Note *NoteButton::getNote() { return note; }
QPushButton *NoteButton::getButton() { return button; }

void NoteButton::updateButtonText(bool isSelected) {
  std::string title = note->getTitle();
  if (isSelected) {
    button->setText(QString::fromStdString(">>>   " + title + "   <<<"));
  } else {
    button->setText(QString::fromStdString(title));
  }
}

void NoteButton::sendSelectionInfo() { windowManager->selectNoteButton(this); }

WindowManager::WindowManager(QWidget *window) {
  // STARTUP MANAGERS
  notesManager = NotesManager();
  notesManager.loadNotesFromDir();

  // WINDOW
  windowLayout =
      new QVBoxLayout(window); // Ensures switcher covers the whole window
  switcher = new QStackedWidget(window);
  viewerWidget = new QWidget(switcher);
  editorWidget = new QWidget(switcher);
  windowLayout->addWidget(switcher);

  // VIEWER PAGE
  viewerLayout = new QVBoxLayout(viewerWidget);
  viewerTopBarWidget = new QWidget(viewerWidget);
  viewerTopBarLayout = new QHBoxLayout(viewerTopBarWidget);
  viewerTopBarLayout->setContentsMargins(0, 0, 0, 0);
  viewerNotesWidget = new QWidget();
  viewerNotesLayout = new QVBoxLayout(viewerNotesWidget);
  viewerNotesLayout->addStretch();

  viewerAddButton = new QPushButton("Add", viewerTopBarWidget);
  viewerEditButton = new QPushButton("Edit", viewerTopBarWidget);
  viewerDeleteButton = new QPushButton("Delete", viewerTopBarWidget);

  viewerScroller = new QScrollArea(viewerWidget);
  viewerScroller->setWidgetResizable(true);
  viewerScroller->setWidget(viewerNotesWidget);

  viewerLayout->addWidget(viewerTopBarWidget);
  viewerLayout->addWidget(viewerScroller);
  viewerTopBarLayout->addStretch();

  viewerTopBarLayout->addWidget(viewerAddButton);
  viewerTopBarLayout->addWidget(viewerEditButton);
  viewerTopBarLayout->addWidget(viewerDeleteButton);
  viewerTopBarLayout->addStretch();

  switcher->addWidget(viewerWidget);

  QObject::connect(viewerAddButton, SIGNAL(clicked()), this, SLOT(addNote()));
  QObject::connect(viewerEditButton, SIGNAL(clicked()), this, SLOT(toEditor()));
  QObject::connect(viewerDeleteButton, SIGNAL(clicked()), this,
                   SLOT(deleteSelectedNote()));

  // EDITOR PAGE
  editorTopBarWidget = new QWidget(editorWidget);
  editorTopBarLayout = new QHBoxLayout(editorTopBarWidget);
  editorExitButton = new QPushButton("Exit", editorTopBarWidget);

  editorLayout = new QVBoxLayout(editorWidget);
  editorTitleBox = new QLineEdit(editorWidget);
  editorContentsBox = new QTextEdit(editorWidget);

  editorLayout->addWidget(editorTopBarWidget);
  editorLayout->addWidget(editorTitleBox);
  editorLayout->addWidget(editorContentsBox);

  editorTopBarLayout->addStretch();
  editorTopBarLayout->addWidget(editorExitButton);
  editorTopBarLayout->addStretch();

  editorTopBarLayout->setContentsMargins(0, 0, 0, 0);

  switcher->addWidget(editorWidget);

  QObject::connect(editorExitButton, SIGNAL(clicked()), this,
                   SLOT(saveNoteAndExit()));

  // FINAL FUNCTIONS
  QObject::connect(QCoreApplication::instance(), SIGNAL (aboutToQuit()), this, SLOT (onQuit()));
  updateNoteButtons();
  switcher->setCurrentIndex(NOTE_VIEWER);
}

void WindowManager::updateNoteButtons() {
  for (NoteButton* noteButton : noteButtons) {
    delete noteButton;
  }

  noteButtons.clear();

  for (Note* note : notesManager.getNotes()) {
    NoteButton *noteButton = new NoteButton(viewerNotesWidget, note, this);
    viewerNotesLayout->insertWidget(0, noteButton->getButton());
    noteButtons.push_back(noteButton);
    QObject::connect(noteButton->getButton(), SIGNAL(clicked()), noteButton,
                   SLOT(sendSelectionInfo()));
  }
};

void WindowManager::addNote() {
  Note *newNote = notesManager.addNote();
  newNote->setTitle("Empty Note");
  NoteButton *noteButton = new NoteButton(viewerNotesWidget, newNote, this);
  viewerNotesLayout->insertWidget(0, noteButton->getButton());
  noteButtons.push_back(noteButton);

  QObject::connect(noteButton->getButton(), SIGNAL(clicked()), noteButton,
                   SLOT(sendSelectionInfo()));
}

void WindowManager::deleteSelectedNote() {
  if (selected != nullptr) {
    auto noteButtonIndex = std::find(noteButtons.begin(), noteButtons.end(), selected);
    noteButtons.erase(noteButtonIndex);

    notesManager.removeNote(selected->getNote());
    delete selected;
    selected = nullptr;
  }
};

void WindowManager::selectNoteButton(NoteButton *noteButton) {
  if (selected != nullptr) {
    selected->updateButtonText(false);
  }

  selected = noteButton;
  selected->updateButtonText(true);
}

void WindowManager::toEditor() {
  if (selected == nullptr) {
    return;
  }
  editorTitleBox->setText(
      QString::fromStdString(selected->getNote()->getTitle()));
  editorContentsBox->setText(
      QString::fromStdString(selected->getNote()->getText()));

  switcher->setCurrentIndex(NOTE_EDITOR);
};

void WindowManager::toViewer() { switcher->setCurrentIndex(NOTE_VIEWER); }

void WindowManager::saveNoteAndExit() {
  Note *n = selected->getNote();
  n->setTitle(editorTitleBox->text().toStdString());
  n->setText(editorContentsBox->toPlainText().toStdString());
  selected->updateButtonText(true);
  switcher->setCurrentIndex(NOTE_VIEWER);
};

void WindowManager::onQuit() {
  notesManager.saveNotesToDir();
}
