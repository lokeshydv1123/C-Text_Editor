#ifndef FILE_OPERATIONS_H
#define FILE_OPERATIONS_H

#include "text_editor.h"

//Open an existing text file
int open_document(Editor *editor, char *filename);

//Save document to a file
int save_document(Editor *editor, char *filename);

//Close current document
int close_document(Editor *editor);

#endif