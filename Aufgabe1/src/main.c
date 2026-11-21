#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define TOTAL_WORDS 4
#define TEST_CASES_FOLDER "test/"

// Color escape sequences
#define COL_HOR "\033[31m" /* Red */
#define COL_VER "\033[34m" /* Blue */
#define COL_RST "\033[0m"  /* Reset (white) */

enum {
    NONE = 0, // Is an irrelevant square (corner)
    NORMAL,   // Normal square which only can have one letter
    HINT      // Hint square with a given letter which has to be used only once and must also have another letter for the other word
};

typedef struct {
    int x, y;
} pos_t;

typedef struct {
    int type; // NONE, NORMAL or HINT
    char vertical[8];
    char horizontal[8];
    char hint[8];
    bool middle;
    int hint_owner; // 0-3 (word_idx)
} field_t;

char dictionary[651][16];

const char *testcases[] = {
    "kreuz0a.txt",
    "kreuz0b.txt",
    "kreuz01.txt",
    "kreuz02.txt",
    "kreuz03.txt",
    "kreuz04.txt",
    "kreuz05.txt",
    "kreuz06.txt",
};

bool word_used[651];
field_t fields[4 * 4];

pos_t word_positions[4] = {
    {1, 0}, {2, 0}, // Vertical words
    {0, 1}, {0, 2}  // Horizontal words
};

#pragma region UTF8
// Convert char to utf8 (for äöü)
void utf8_get_char(const char *s, int n, char *dest, int dest_size) {
    int current = 0;
    while (*s) {
        const char *start = s;
        s++;
        while (*s && (*s & 0xC0) == 0x80) s++;
        if (current == n) {
            int len = s - start;
            if (len >= dest_size) len = dest_size - 1;
            memcpy(dest, start, len);
            dest[len] = '\0';
            return;
        }
        current++;
    }
    dest[0] = '\0';
}

// Compare utf8 with each other
bool utf8_char_equals(const char *a, const char *b) {
    return strcmp(a, b) == 0;
}
#pragma endregion

// Print the puzzle into the terminal
void print_field(){
    printf("------------------\n");
    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 4; ++x) {
            if (x == 0) {
                printf("|");
            }
            int idx = y * 4 + x;
            if (fields[idx].type == NONE) {
                printf("    ");
            } else if (fields[idx].type == HINT) {
                if (fields[idx].middle) {
                    printf(COL_VER "%s" COL_RST "/" COL_HOR "%s" COL_RST, fields[idx].vertical, fields[idx].horizontal);
                    printf(" ");
                } else {
                    if (x == 0 || x == 4 - 1) {
                        printf(COL_HOR "%-4s" COL_RST, fields[idx].horizontal);
                    } else if (y == 0 || y == 4 - 1) {
                        printf(COL_VER "%-4s" COL_RST, fields[idx].horizontal);
                    } else {
                        printf("%-4s", fields[idx].horizontal);
                    }
                }
            } else {
                char *display_char = fields[idx].vertical[0] == '\0' || fields[idx].vertical[0] == ' ' ? fields[idx].horizontal : fields[idx].vertical;
                if (x == 0 || x == 4 - 1) {
                    printf(COL_HOR "%-4s" COL_RST, display_char);
                } else if (y == 0 || y == 4 - 1) {
                    printf(COL_VER "%-4s" COL_RST, display_char);
                } else {
                    printf("%-4s", display_char);
                }
            }
        }
        printf("|\n");
    }
    printf("------------------\n");
}

bool is_vertical(int word_idx) {
    return word_idx < 2;
}

#pragma region Backtracking Helper
bool can_place_word(pos_t pos, int i, int word_idx) {
    if (word_used[i]) {
        return false;
    }
    char *word = dictionary[i];
    if (is_vertical(word_idx)) {
        for (int y = 0; y < 4; ++y) {
            int idx = y * 4 + pos.x;
            char c_word[8];
            utf8_get_char(word, y, c_word, sizeof(c_word));
            // Word uses a hint which is occupied
            if (fields[idx].type == HINT && fields[idx].hint[0] != '\0' && fields[idx].hint_owner != -1 && utf8_char_equals(fields[idx].hint, c_word)) {
                return false;
            }
            // If this is a normal field, check if both horizontal and vertical words have the same letter at this square
            if (fields[idx].hint[0] == '\0' || fields[idx].hint[0] == ' ') {
                if (fields[idx].horizontal[0] != '\0' && fields[idx].horizontal[0] != ' ' && !utf8_char_equals(fields[idx].horizontal, c_word)) {
                    return false;
                }
                if (fields[idx].vertical[0] != '\0' && fields[idx].vertical[0] != ' ' && !utf8_char_equals(fields[idx].vertical, c_word)) {
                    return false;
                }
            }
            // If square cannot have a horizontal and vertical word at the same time and square is a hint, the hint must match with the word
            if (fields[idx].type == HINT && !fields[idx].middle) {
                if (!utf8_char_equals(c_word, fields[idx].hint)) {
                    return false;
                }
            }
            // Does one of the words have only 1 hint used for the square
            if (fields[idx].type == HINT && fields[idx].horizontal[0] != '\0' && fields[idx].horizontal[0] != ' ') {
                bool horizontal_match = utf8_char_equals(fields[idx].horizontal, fields[idx].hint);
                bool vertical_match = utf8_char_equals(c_word, fields[idx].hint);
                if (horizontal_match == vertical_match) {
                    return false;
                }
            }
        }
    } else { 
        for (int x = 0; x < 4; ++x) {
            int idx = pos.y * 4 + x;
            char c_word[8];
            utf8_get_char(word, x, c_word, sizeof(c_word));
            // Word uses a hint which is occupied
            if (fields[idx].type == HINT && fields[idx].hint[0] != '\0' && fields[idx].hint_owner != -1 && utf8_char_equals(fields[idx].hint, c_word)) {
                return false;
            }
            // If this is a normal field, check if both horizontal and vertical words have the same letter at this square
            if (fields[idx].hint[0] == '\0' || fields[idx].hint[0] == ' ') {
                if (fields[idx].horizontal[0] != '\0' && fields[idx].horizontal[0] != ' ' && !utf8_char_equals(fields[idx].horizontal, c_word)) {
                    return false;
                }
                if (fields[idx].vertical[0] != '\0' && fields[idx].vertical[0] != ' ' && !utf8_char_equals(fields[idx].vertical, c_word)) {
                    return false;
                }
            }
            // If square cannot have a horizontal and vertical word at the same time and square is a hint, the hint must match with the word
            if (fields[idx].type == HINT && !fields[idx].middle) {
                if (!utf8_char_equals(c_word, fields[idx].hint)) {
                    return false;
                }
            }
            // Does one of the words have only 1 hint used for the square
            if (fields[idx].type == HINT && fields[idx].vertical[0] != '\0' && fields[idx].vertical[0] != ' ') {
                bool vertical_match = utf8_char_equals(fields[idx].vertical, fields[idx].hint);
                bool horizontal_match = utf8_char_equals(c_word, fields[idx].hint);
                if (horizontal_match == vertical_match) {
                    return false;
                }
            }
        }
    }
    return true;
}

void insert_word(pos_t pos, int i, int word_idx) {
    char *word = dictionary[i];
    word_used[i] = true;
    if (is_vertical(word_idx)) {
        for (int y = 0; y < 4; ++y) {
            int idx = y * 4 + pos.x;
            // Insert letter into the square
            char c_word[8];
            utf8_get_char(word, y, c_word, sizeof(c_word)); 
            strcpy(fields[idx].vertical, c_word);
            if (!fields[idx].middle) {
                strcpy(fields[idx].horizontal, c_word);
            }
            // Set the owner of the hint
            if (fields[idx].type == HINT && utf8_char_equals(fields[idx].hint, c_word) && fields[idx].hint_owner == -1) {
                fields[idx].hint_owner = word_idx;
            }
        }
    } else {
        for (int x = 0; x < 4; ++x) {
            int idx = pos.y * 4 + x;
            // Insert letter into the square
            char c_word[8];
            utf8_get_char(word, x, c_word, sizeof(c_word));
            strcpy(fields[idx].horizontal, c_word);
            if (!fields[idx].middle) {
                strcpy(fields[idx].vertical, c_word);
            }
            // Set the owner of the hint
            if (fields[idx].type == HINT && utf8_char_equals(fields[idx].hint, c_word) && fields[idx].hint_owner == -1) {
                fields[idx].hint_owner = word_idx;
            }
        }
    }
}

void remove_word(pos_t pos, int i, int word_idx) {
    char *word = dictionary[i];
    word_used[i] = false;
    if (is_vertical(word_idx)) {
        for (int y = 0; y < 4; ++y) {
            int idx = y * 4 + pos.x;
            char c_word[8];
            utf8_get_char(word, y, c_word, sizeof(c_word));
            // Delete letter
            fields[idx].vertical[0] = '\0';
            if (!fields[idx].middle) {
                fields[idx].horizontal[0] = '\0';
            }
            // The word does not own the hint anymore
            if (fields[idx].type == HINT && utf8_char_equals(fields[idx].hint, c_word) && fields[idx].hint_owner == word_idx) {
                fields[idx].hint_owner = -1;
            }
        }
    } else {
        for (int x = 0; x < 4; ++x) {
            int idx = pos.y * 4 + x;
            char c_word[8];
            utf8_get_char(word, x, c_word, sizeof(c_word));
            // Delete letter
            fields[idx].horizontal[0] = '\0';
            if (!fields[idx].middle) {
                fields[idx].vertical[0] = '\0';
            }
            // The word does not own the hint anymore
            if (fields[idx].type == HINT && utf8_char_equals(fields[idx].hint, c_word) && fields[idx].hint_owner == word_idx) {
                fields[idx].hint_owner = -1;
            }
        }
    }
}
#pragma endregion

// Backtracking (recursive)
bool solve(int step) {
    if (step == TOTAL_WORDS) {
        return true;
    }
    pos_t cur_pos = word_positions[step];
    for (int i = 0; i < 651; ++i) {
        if (can_place_word(cur_pos, i, step)) {
            insert_word(cur_pos, i, step);
            if (solve(step + 1)) {
                return true;
            }
            remove_word(cur_pos, i, step);
        }
    }
    return false;
}

#pragma region Load external resources
void init_dictionary() {
    FILE *f = fopen("dictionary/wortliste.txt", "r");
    if (f) {
        // Load in words in the dictionary and prepare them (removing newline character from file etc.)
        char buffer[256];
        for (int i = 0; i < 651 && fgets(buffer, sizeof(buffer), f); ++i) {
            buffer[strcspn(buffer, "\r\n")] = '\0';
            strncpy(dictionary[i], buffer, sizeof(dictionary[i]) - 1);
            dictionary[i][sizeof(dictionary[i]) - 1] = '\0';
        }
        fclose(f);
    }
}

void init_puzzle(const char *testcase) {
    char path[128] = {0};
    strcat(path, TEST_CASES_FOLDER);
    strcat(path, testcase);
    FILE *f = fopen(path, "r");
    if (f) {
        // Reset squares
        for (int i = 0; i < 4 * 4; ++i) {
            fields[i].vertical[0] = '\0';
            fields[i].horizontal[0] = '\0';
            fields[i].hint[0] = '\0';
            fields[i].hint_owner = -1;
            fields[i].middle = true;
        }
        // Create squares
        char line[256] = {0};
        int i = 0;
        while (fgets(line, sizeof(line), f) && i < 16) {
            int len = strlen(line);
            for (int j = 0; j < len && i < 16; ++j) {
                unsigned char c = line[j];
                if (isspace(c)) continue;

                if (c == '#') {
                    fields[i].type = NONE;
                    i++;
                } else if (c == '.') {
                    fields[i].type = NORMAL;
                    i++;
                } else {
                    fields[i].type = HINT;
                    // UTF-8 character extraction for hints (especially for öäü)
                    int start_j = j;
                    if ((c & 0xE0) == 0xC0) {
                        j += 1;
                    } else if ((c & 0xF0) == 0xE0) {
                        j += 2;
                    } else if ((c & 0xF8) == 0xF0) {
                        j += 3;
                    }
                    int char_len = (j - start_j) + 1;
                    memcpy(fields[i].hint, &line[start_j], char_len);
                    fields[i].hint[char_len] = '\0';
                    // Check if hint square is in the middle (vertical != horizontal)
                    int x = i % 4;
                    int y = i / 4;
                    if (x == 0 || x == 4 - 1 || y == 0 || y == 4 - 1) {
                        fields[i].middle = false;
                    }
                    i++;
                }
            }
        }
        fclose(f);
    }
}
#pragma endregion

int main(void) {
    init_dictionary();

    // Solve all testcases if possible
    for (int i = 0; i < sizeof(testcases) / sizeof(*testcases); ++i) {
        init_puzzle(testcases[i]);
        clock_t start = clock();
        if (solve(0)) {
            double ms_elapsed = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
            printf("Solved crossword puzzle %s (%fms)!\n", testcases[i], ms_elapsed);
            print_field();
        } else {
            double ms_elapsed = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
            printf("No solution found at %s (%fms)!\n", testcases[i], ms_elapsed);
        }
    }
}
