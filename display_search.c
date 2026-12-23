#include "display_search.h"

//Display document
void print_document(Editor *editor){
    //check whether document is empty
    if(editor->doc.head == NULL){
        printf("INFO : Document is empty\n");
        printf("Cursor : Line 1,Column 0\n");
        return;
    }
    Node *current = editor->doc.head;
    int line_num = 1;
    int cursor_line = 1;
    //Traverse Linked List
    while(current != NULL){
        printf("Line %d: %s\n",line_num,current->line);
        if(current == editor->cursor.current_line)
            cursor_line = line_num;
        
        current = current->next;
        line_num++;
    }
    printf("Cursor position: Line %d, Column %d\n",cursor_line, editor->cursor.column);
}

//Find text in document
int find_text(Editor *editor, char *search_text){
    if(editor == NULL || search_text == NULL || search_text[0] == '\0')
        return 0;
    
    Node *temp = editor->doc.head;
    int found = 0;
    int line_number = 1;
    
    while (temp != NULL){
        char *match = strstr(temp->line,search_text);
        while(match != NULL){
            int column = match - temp->line;
            printf("Found at Line %d, Column %d\n",line_number,column+1);
            found++;
            match = strstr(match + 1,search_text);
        }
        temp = temp->next;
        line_number++;
    }
    return found;
}