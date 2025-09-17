#include "note.h"

Note::Note() {};

std::string Note::getText() { return text; }

std::string Note::getTitle() { return title; }

void Note::setText(std::string newText) { text = newText; }

void Note::setTitle(std::string newTitle) { title = newTitle; }
