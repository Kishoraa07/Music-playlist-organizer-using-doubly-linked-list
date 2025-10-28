
/*
Music Playlist Organizer (C)
Using a Doubly Linked List.

Dataset source: Spotify Tracks (Kaggle) - trimmed columns (song, artist, genre)

Features:
 - Load playlist from CSV
 - Display playlist
 - Add, Delete, Search songs
 - Save playlist to CSV
 - Console-based program

Author: ChatGPT
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FIELD 256
#define CSV_FILE "spotify_sample.csv"

typedef struct Song {
    char title[MAX_FIELD];
    char artist[MAX_FIELD];
    char genre[MAX_FIELD];
    struct Song *prev;
    struct Song *next;
} Song;

Song *head = NULL;
Song *tail = NULL;

Song* create_song(const char *title, const char *artist, const char *genre) {
    Song *s = (Song*) malloc(sizeof(Song));
    if (!s) { perror("malloc"); exit(EXIT_FAILURE); }
    strncpy(s->title, title, MAX_FIELD-1);
    strncpy(s->artist, artist, MAX_FIELD-1);
    strncpy(s->genre, genre, MAX_FIELD-1);
    s->title[MAX_FIELD-1]='\0';
    s->artist[MAX_FIELD-1]='\0';
    s->genre[MAX_FIELD-1]='\0';
    s->prev = s->next = NULL;
    return s;
}

void append_song(Song *s) {
    if (!head) head = tail = s;
    else { tail->next = s; s->prev = tail; tail = s; }
}

void load_from_csv(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) { printf("No dataset found (%s).\n", filename); return; }
    char line[1024];
    fgets(line, sizeof(line), f); // skip header
    while (fgets(line, sizeof(line), f)) {
        char *t = strtok(line, ",\n");
        if (!t) continue;
        char title[MAX_FIELD]="", artist[MAX_FIELD]="", genre[MAX_FIELD]="";
        strncpy(title, t, MAX_FIELD-1);
        t = strtok(NULL, ",\n");
        if (t) strncpy(artist, t, MAX_FIELD-1);
        t = strtok(NULL, ",\n");
        if (t) strncpy(genre, t, MAX_FIELD-1);
        Song *s = create_song(title, artist, genre);
        append_song(s);
    }
    fclose(f);
}

void save_to_csv(const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) { perror("fopen"); return; }
    fprintf(f, "song,artist,genre\n");
    Song *cur = head;
    while (cur) {
        fprintf(f, "\"%s\",\"%s\",\"%s\"\n", cur->title, cur->artist, cur->genre);
        cur = cur->next;
    }
    fclose(f);
}

void display_playlist() {
    if (!head) { printf("Playlist empty.\n"); return; }
    printf("\n%-3s | %-30s | %-25s | %-15s\n", "#", "Song", "Artist", "Genre");
    printf("-------------------------------------------------------------------------------\n");
    Song *cur = head; int i=1;
    while (cur) {
        printf("%-3d | %-30s | %-25s | %-15s\n", i++, cur->title, cur->artist, cur->genre);
        cur = cur->next;
    }
}

void delete_by_title(const char *title) {
    Song *cur = head;
    while (cur) {
        if (strcmp(cur->title, title) == 0) {
            if (cur->prev) cur->prev->next = cur->next;
            else head = cur->next;
            if (cur->next) cur->next->prev = cur->prev;
            else tail = cur->prev;
            free(cur);
            printf("Deleted '%s'.\n", title);
            return;
        }
        cur = cur->next;
    }
    printf("Song not found.\n");
}

void search(const char *q) {
    Song *cur = head; int found = 0;
    while (cur) {
        if (strstr(cur->title, q) || strstr(cur->artist, q)) {
            if (!found) {
                printf("\nResults for '%s':\n", q);
                printf("-------------------------------------------------------------------------------\n");
            }
            found = 1;
            printf("%s — %s [%s]\n", cur->title, cur->artist, cur->genre);
        }
        cur = cur->next;
    }
    if (!found) printf("No matches found.\n");
}

void free_all() {
    Song *cur = head;
    while (cur) { Song *n = cur->next; free(cur); cur = n; }
    head = tail = NULL;
}

void trim_newline(char *s) {
    char *p = strchr(s, '\n');
    if (p) *p = '\0';
}

void menu() {
    load_from_csv(CSV_FILE);
    int ch; char buf[256];
    while (1) {
        printf("\n--- Music Playlist Organizer ---\n");
        printf("1. Display Playlist\n2. Add Song\n3. Delete Song\n4. Search Song\n5. Save\n6. Exit\n");
        printf("Enter choice: ");
        fgets(buf, sizeof(buf), stdin); ch = atoi(buf);
        if (ch==1) display_playlist();
        else if (ch==2) {
            char title[MAX_FIELD], artist[MAX_FIELD], genre[MAX_FIELD];
            printf("Enter Song Title: "); fgets(title, sizeof(title), stdin); trim_newline(title);
            printf("Enter Artist: "); fgets(artist, sizeof(artist), stdin); trim_newline(artist);
            printf("Enter Genre: "); fgets(genre, sizeof(genre), stdin); trim_newline(genre);
            append_song(create_song(title, artist, genre));
        }
        else if (ch==3) {
            char title[MAX_FIELD];
            printf("Enter Title to Delete: "); fgets(title, sizeof(title), stdin); trim_newline(title);
            delete_by_title(title);
        }
        else if (ch==4) {
            char q[128]; printf("Enter search query: "); fgets(q, sizeof(q), stdin); trim_newline(q);
            search(q);
        }
        else if (ch==5) { save_to_csv(CSV_FILE); printf("Saved.\n"); }
        else if (ch==6) { save_to_csv(CSV_FILE); break; }
        else printf("Invalid choice.\n");
    }
    free_all();
}

int main() { menu(); return 0; }
