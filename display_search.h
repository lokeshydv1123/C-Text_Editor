#ifndef DISPLAY_SEARCH_H
#define DISPLAY_SEARCH_H

#include "text_editor.h"

//Display entire document
void print_document(Editor *editor);

//Search for text in document
int find_text(Editor *editor, char *search_text);

#endif