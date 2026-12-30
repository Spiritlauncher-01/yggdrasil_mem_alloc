
#include <stdio.h>
#include <string.h>
#include "yggdrasil.h"

struct note {
    char *content;
    struct note *next;
};

struct note *create_note(const char *content)
{
    struct note *new_note = yggs_malloc(sizeof(struct note));

    if (new_note == NULL)
        return NULL;

    size_t length = strlen(content) + 1;

    new_note->content = yggs_malloc(length);

    if (new_note->content == NULL) {
        yggs_free(new_note);
        return NULL;
    }

    memcpy(new_note->content, content, length);

    new_note->next = NULL;

    return new_note;
}

void add_note(struct note **head, const char *content)
{
    struct note *new_note = create_note(content);

    if (new_note == NULL) {
        printf("Failed to create note.\n");
        return;
    }

    if (*head == NULL) {
        *head = new_note;
        return;
    }

    struct note *current = *head;

    while (current->next != NULL)
        current = current->next;

    current->next = new_note;
}

void display_notes(struct note *head)
{
    struct note *current = head;
    int count = 1;

    while (current != NULL) {
        printf("%d. %s\n", count++, current->content);
        current = current->next;
    }
}

void delete_notes(struct note *head)
{
    while (head != NULL) {
        struct note *next = head->next;

        yggs_free(head->content);
        yggs_free(head);

        head = next;
    }
}

int main(void)
{
    struct note *head = NULL;

    add_note(&head, "Learn C");
    add_note(&head, "Understand virtual memory");
    add_note(&head, "Build Yggdrasil");

    printf("\n=== Yggdrasil Notes ===\n\n");

    display_notes(head);

    delete_notes(head);

    printf("\nAll notes freed successfully.\n");

    return 0;
}
