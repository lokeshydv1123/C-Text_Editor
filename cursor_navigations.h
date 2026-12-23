#ifndef CURSOR_NAVIGATIONS_H
#define CURSOR_NAVIGATIONS_H

#include "text_editor.h"

//Move cursor one position left
void move_left(Editor *editor);

//Move cursor one position right
void move_right(Editor *editor);

// Move cursor to previous line
void move_up(Editor *editor);

//Move cursor to next line
void move_down(Editor *editor);

//Move cursor to start of current line
void move_sol(Editor *editor);

//Move cursor to end of current line
void move_eol(Editor *editor);

//Move cursor to start of file
void move_sof(Editor *editor);

//Move cursor to end of file
void move_eof(Editor *editor);

#endif