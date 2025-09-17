#ifndef NOTE_H
#define NOTE_H

#include <string>

class Notes;

class Note {
public:
  Note();
  std::string getText();
  std::string getTitle();
  void setText(std::string newText);
  void setTitle(std::string newTitle);

private:
  std::string text = "";
  std::string title = "";
};

#endif
