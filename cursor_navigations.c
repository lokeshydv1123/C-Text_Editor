#include "cursor_navigations.h"
#include"display_search.h"
//move cursor to the left
void move_left(Editor *editor){
    if (editor->cursor.current_line == NULL)
        return;
    if (editor->cursor.column > 0)
        editor->cursor.column--;
    
    print_document(editor);
}

//move cursor to the right
void move_right(Editor *editor){
    if (editor->cursor.current_line == NULL)
        return;
    
    int length = strlen(editor->cursor.current_line->line);
    if (editor->cursor.column < length)
        editor->cursor.column++;
    
    print_document(editor);
}

//move cursor to the start of the line
void move_sol(Editor *editor){
    if (editor->cursor.current_line == NULL)
        return;

    editor->cursor.column = 0;
    print_document(editor);
}

//move cursor to the end of the line
void move_eol(Editor *editor){
    if (editor->cursor.current_line == NULL)
        return;

    editor->cursor.column = strlen(editor->cursor.current_line->line);
    print_document(editor);
}

//move to start of the file
void move_sof(Editor *editor){
    if(editor->doc.head == NULL)
        return;
    
    editor->cursor.current_line = editor->doc.head;
    editor->cursor.column = 0;
    print_document(editor);
}

//move to end of the file
void move_eof(Editor *editor){
    if(editor->doc.tail == NULL)
        return;
    
    editor->cursor.current_line = editor->doc.tail;
    editor->cursor.column = strlen(editor->doc.tail->line);
    print_document(editor);
}

//move cursor up
void move_up(Editor *editor){
    if (editor->cursor.current_line == NULL)
        return;

    if (editor->cursor.current_line->prev == NULL)
        return;
    
    editor->cursor.current_line = editor->cursor.current_line->prev;
    int length = strlen(editor->cursor.current_line->line);
    if (editor->cursor.column > length)
        editor->cursor.column = length;
    
    print_document(editor);
}

//move cursor down
void move_down(Editor *editor){
    if(editor->cursor.current_line == NULL)
        return;
    
    if(editor->cursor.current_line->next == NULL)
        return;
    
    editor->cursor.current_line = editor->cursor.current_line->next;
    int length = strlen(editor->cursor.current_line->line);
    if(editor->cursor.column > length)
        editor->cursor.column = length;
    
    print_document(editor);
}