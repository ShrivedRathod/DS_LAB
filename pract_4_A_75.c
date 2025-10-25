#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONG_NAME 100

typedef struct Song {
    char name[MAX_SONG_NAME];
    struct Song* next;
} Song;

typedef struct {
    Song* tail;
} Playlist;

void init_playlist(Playlist* playlist) {
    playlist->tail = NULL;
}

void insert_song(Playlist* playlist, const char* song_name) {
    Song* new_song = (Song*)malloc(sizeof(Song));
    if (!new_song) {
        printf("Memory allocation failed\n");
        return;
    }
    strncpy(new_song->name, song_name, MAX_SONG_NAME - 1);
    new_song->name[MAX_SONG_NAME - 1] = '\0';
    new_song->next = NULL;

    if (playlist->tail == NULL) {
        new_song->next = new_song;
        playlist->tail = new_song;
    } else {
        new_song->next = playlist->tail->next;
        playlist->tail->next = new_song;
        playlist->tail = new_song;
    }
    printf("Inserted song: %s\n", song_name);
}

void delete_song(Playlist* playlist, const char* song_name) {
    if (playlist->tail == NULL) {
        printf("Playlist is empty. Cannot delete '%s'\n", song_name);
        return;
    }

    Song* current = playlist->tail->next;
    Song* prev = playlist->tail;
    do {
        if (strcmp(current->name, song_name) == 0) {
            if (current == prev) {
                playlist->tail = NULL;
            } else {
                prev->next = current->next;
                if (current == playlist->tail) {
                    playlist->tail = prev;
                }
            }
            free(current);
            printf("Deleted song: %s\n", song_name);
            return;
        }
        prev = current;
        current = current->next;
    } while (current != playlist->tail->next);

    printf("Song '%s' not found in the playlist.\n", song_name);
}

void play_songs(Playlist* playlist) {
    if (playlist->tail == NULL) {
        printf("Playlist is empty. No songs to play.\n");
        return;
    }

    Song* current = playlist->tail->next;
    printf("Playing songs:\n");
    do {
        printf("Playing: %s\n", current->name);
        current = current->next;
    } while (current != playlist->tail->next);
}

void search_song(Playlist* playlist, const char* song_name) {
    if (playlist->tail == NULL) {
        printf("Playlist is empty.\n");
        return;
    }

    Song* current = playlist->tail->next;
    do {
        if (strcmp(current->name, song_name) == 0) {
            printf("Song '%s' found in the playlist.\n", song_name);
            return;
        }
        current = current->next;
    } while (current != playlist->tail->next);

    printf("Song '%s' not found in the playlist.\n", song_name);
}

void display_playlist(Playlist* playlist) {
    if (playlist->tail == NULL) {
        printf("Playlist is empty.\n");
        return;
    }

    Song* current = playlist->tail->next;
    printf("Playlist:\n");
    do {
        printf("- %s\n", current->name);
        current = current->next;
    } while (current != playlist->tail->next);
}

int count_songs(Playlist* playlist) {
    if (playlist->tail == NULL) {
        return 0;
    }

    int count = 0;
    Song* current = playlist->tail->next;
    do {
        count++;
        current = current->next;
    } while (current != playlist->tail->next);
    return count;
}

void destroy_playlist(Playlist* playlist) {
    if (playlist->tail == NULL) return;

    Song* current = playlist->tail->next;
    Song* next;
    do {
        next = current->next;
        free(current);
        current = next;
    } while (current != playlist->tail->next);

    playlist->tail = NULL;
}

int main() {
    Playlist myPlaylist;
    init_playlist(&myPlaylist);

    int choice;
    char song_name[MAX_SONG_NAME];

    do {
        printf("\n==== Playlist Menu ====\n");
        printf("1. Insert a song\n");
        printf("2. Delete a song\n");
        printf("3. Display playlist\n");
        printf("4. Play all songs\n");
        printf("5. Search for a song\n");
        printf("6. Count songs\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                printf("Enter song name to insert: ");
                fgets(song_name, MAX_SONG_NAME, stdin);
                song_name[strcspn(song_name, "\n")] = '\0';
                insert_song(&myPlaylist, song_name);
                break;

            case 2:
                printf("Enter song name to delete: ");
                fgets(song_name, MAX_SONG_NAME, stdin);
                song_name[strcspn(song_name, "\n")] = '\0';
                delete_song(&myPlaylist, song_name);
                break;

            case 3:
                display_playlist(&myPlaylist);
                break;

            case 4:
                play_songs(&myPlaylist);
                break;

            case 5:
                printf("Enter song name to search: ");
                fgets(song_name, MAX_SONG_NAME, stdin);
                song_name[strcspn(song_name, "\n")] = '\0';
                search_song(&myPlaylist, song_name);
                break;

            case 6:
                printf("Total number of songs: %d\n", count_songs(&myPlaylist));
                break;

            case 0:
                printf("Exiting playlist. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }

    } while (choice != 0);

    destroy_playlist(&myPlaylist);
    return 0;
}