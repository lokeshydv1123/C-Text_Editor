#ifndef TEXT_OPERATIONS_H
#define TEXT_OPERATIONS_H

#include "text_editor.h"

//Create a new linked list node
Node *create_node(char *text);

//Insert a new line at the end
int insert_line(Editor *editor, char *text);

//Delete characters before cursor
int delete_chars(Editor *editor, int num_chars);

//Copy a character range
int copy_range(Editor *editor, int startpos, int endpos);

//Cut a character range
int cut_range(Editor *editor, int startpos, int endpos);

//Paste clipboard contents
int paste_clipboard(Editor *editor);

//Replace occurrences of text
int replace_text(Editor *editor, char *old_text, char *new_text);

//Free the complete document
void clear_document(Document *doc);

#endif