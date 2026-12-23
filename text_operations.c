#include "text_operations.h"
#include "redo_undo.h"

//Create a new linked list node
//Allocate memory for node and line
Node *create_node(char *text){
    Node *newNode = malloc(sizeof(Node));
    if(newNode == NULL)
        return NULL;
    
    newNode->line = malloc(strlen(text) + 1);
    if(newNode->line == NULL){
        free(newNode);
        return NULL;
    }
    strcpy(newNode->line,text);
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// Insert a new line at the end
// Insert node into doubly linked list
int insert_line(Editor *editor, char *text){
    Node *newNode = create_node(text);
    if(newNode == NULL)
        return 0;

    if(!push_undo_snapshot(editor)){
        free(newNode->line);
        free(newNode);
        return 0;
    }

    if(editor->doc.head == NULL){
        editor->doc.head = newNode;
        editor->doc.tail = newNode;
    }
    else{
        newNode->prev = editor->doc.tail;
        editor->doc.tail->next = newNode;
        //update tail
        editor->doc.tail = newNode;
    }
    editor->doc.total_lines++;

    //move cursor to the end of newly inserted line
    editor->cursor.current_line = newNode;
    editor->cursor.column = strlen(text);
    editor->modified = 1;

    clear_redo_stack(editor);
    return 1;
}


//Delete characters before the cursor
int delete_chars(Editor *editor, int num_chars){
    //Validate delete count
    if(num_chars <= 0)
        return 0;
    
    //Check whether a current line exists
    if(editor->cursor.current_line == NULL)
        return 0;
    

    //Validate available characters
    if(num_chars > editor->cursor.column)
        return 0;
    

    if(!push_undo_snapshot(editor))
        return 0;
    
    char *line = editor->cursor.current_line->line;
    //Shift remaining characters to the left
    memmove(
        //destination index
        line + editor->cursor.column - num_chars,
        //source
        line + editor->cursor.column,
        //no of characters
        strlen(line) - editor->cursor.column + 1
    );

    //Update cursor position
    editor->cursor.column -= num_chars;

    //Mark document as modified
    editor->modified = 1;
    clear_redo_stack(editor);
    return 1;
}


//Copy a character range
int copy_range(Editor *editor, int startpos, int endpos){
    if(editor->cursor.current_line == NULL)
        return 0;
    
    int length = strlen(editor->cursor.current_line->line);
    if(startpos < 0 || endpos <= startpos || endpos > length)
        return 0;
    
    int copy_length = endpos - startpos;
    char *temp = malloc(copy_length + 1);
    if(temp == NULL)
        return 0;
    
    strncpy(temp,editor->cursor.current_line->line + startpos,copy_length);
    temp[copy_length] = '\0';
    free(editor->clipboard.data);
    editor->clipboard.data = temp;
    editor->clipboard.length = copy_length;
    return 1;
}

//Cut a character range
int cut_range(Editor *editor, int startpos, int endpos){
    if(editor->cursor.current_line == NULL)
        return 0;
    
    int length = strlen(editor->cursor.current_line->line);
    if(startpos < 0 || endpos <= startpos || endpos > length)
        return 0;
    
    int cut_length = endpos - startpos;
    char *temp = malloc(cut_length + 1);
    if(temp == NULL)
        return 0;
    

    if(!push_undo_snapshot(editor)){
        free(temp);
        return 0;
    }
    
    char *line = editor->cursor.current_line->line;
    strncpy(temp,line+startpos,cut_length);
    temp[cut_length] = '\0';
    //Remove selected characters from original line
    memmove(line+startpos,line+endpos,length - endpos + 1);
    
    //update clipboard
    free(editor->clipboard.data);
    editor->clipboard.data = temp;
    editor->clipboard.length = cut_length;

    //Adjust cursor
    if(editor->cursor.column >= endpos)
        editor->cursor.column -= cut_length;
    
    else if(editor->cursor.column > startpos)
        editor->cursor.column = startpos;
    
    editor->modified = 1;

    clear_redo_stack(editor);
    return 1;
}


//Paste clipboard contents
int paste_clipboard(Editor *editor){
    if(editor->cursor.current_line == NULL)
        return 0;
    
    if(editor->clipboard.data == NULL || editor->clipboard.length <= 0)
        return 0;
    
    char *line = editor->cursor.current_line->line;
    int old_length = strlen(line);
    int paste_length = editor->clipboard.length;
    int column = editor->cursor.column;

    //Allocate memory for expanded string
    char *temp = realloc(line,old_length+paste_length + 1);
    if(temp == NULL)
        return 0;
    
    editor->cursor.current_line->line = temp;
    line = temp;

    if(!push_undo_snapshot(editor))
        return 0;
    

    // Make space for clipboard contents
    memmove(line + column + paste_length,line + column, old_length - column + 1);

    // Insert clipboard contents
    memcpy(line + column, editor->clipboard.data, paste_length);

    //update cursor
    editor->cursor.column += paste_length;
    editor->modified = 1;

    clear_redo_stack(editor);
    return 1;
}

//Replace all occurrences of text
int replace_text(Editor *editor, char *old_text, char *new_text){
    if (editor == NULL || old_text == NULL || new_text == NULL || old_text[0] == '\0')
        return 0;
    
    int old_length = strlen(old_text);
    int new_length = strlen(new_text);
    int replaced = 0;

    Node *current = editor->doc.head;
    while (current != NULL){
        char *match = strstr(current->line, old_text);
        while (match != NULL){
            int position = match - current->line;
            int line_length = strlen(current->line);

            // Allocate more memory if replacement text is longer
            if (new_length > old_length){
                char *temp = realloc(current->line,line_length + (new_length - old_length) + 1);
                if (temp == NULL){
                    editor->modified = replaced;
                    if(replaced)
                        clear_redo_stack(editor);
                    
                    return 0;
                }
                current->line = temp;
                match = current->line + position;
            }

            if(!replaced && !push_undo_snapshot(editor))
                return 0;
            
            // Shift remaining characters
            //Here shifing null character to last
            memmove(match + new_length,match + old_length,strlen(match + old_length) + 1);

            // Insert replacement text
            memcpy(match, new_text, new_length);
            replaced = 1;

            // Search after the newly inserted text
            //check whether another word is present in the same line
            match = strstr(match + new_length, old_text);
        }
        current = current->next;
    }
    if(replaced){
        editor->modified = 1;
        clear_redo_stack(editor);
    }
    return replaced;
}


//Free the complete document
void clear_document(Document *doc){
    if(doc == NULL)
        return;
    
    Node *temp = doc->head;
    while(temp != NULL){
        Node *next = temp->next;
        free(temp->line);
        free(temp);
        temp = next;
    }
    doc->head = NULL;
    doc->tail = NULL;
    doc->total_lines = 0;
}