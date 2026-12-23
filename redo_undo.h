#ifndef REDO_UNDO_H
#define REDO_UNDO_H

#include "text_editor.h"

//Save current document snapshot
int push_undo_snapshot(Editor *editor);

//Undo last editing operation
int undo_operation(Editor *editor);

//Redo last undone operation
int redo_operation(Editor *editor);

//Clear undo and redo stacks
void clear_history(Editor *editor);

void clear_redo_stack(Editor *editor);

#endif