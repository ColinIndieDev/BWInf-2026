#define _GNU_SOURCE

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define FLAGS_COUNT sizeof(paths) / sizeof(*paths)

#define GRID 2  /* 2x2 Teilbereiche pro Flagge */
#define BINS 64 /* Genauigkeit */
#define SPATIAL_BINS GRID * GRID * BINS

#define MAX_PAIRS FLAGS_COUNT * (FLAGS_COUNT - 1) / 2

typedef struct {
    const char *names[2];
    float distance;
} pair_t;

typedef struct {
    const char *flag_name;
    float distance;
    uint8_t *pixels;
    uint32_t width, height;
} flag_t;

#pragma region Filenames
const char *paths[] = {
    "Albanien",
    "Algerien",
    "Andorra",
    "Angola",
    "Antigua und Barbuda",
    "Argentinien",
    "Armenien",
    "Aserbaidschan",
    "Australien",
    "Bahamas",
    "Bahrain",
    "Bangladesch",
    "Barbados",
    "Belgien",
    "Belize",
    "Benin",
    "Bhutan",
    "Bolivien",
    "Bosnien und Herzegowina",
    "Botswana",
    "Brasilien",
    "Brunei",
    "Bulgarien",
    "Burkina Faso",
    "Burundi",
    "Chile",
    "Cookinseln",
    "Costa Rica",
    "Demokratische Republik Kongo",
    "Deutschland",
    "Dominica",
    "Dominikanische Republik",
    "Dschibuti",
    "Dänemark",
    "Ecuador",
    "El Salvador",
    "Elfenbeinküste",
    "Eritrea",
    "Estland",
    "Eswatini",
    "Fidschi",
    "Finnland",
    "Frankreich",
    "Föderierte Staaten von Mikronesien",
    "Gabun",
    "Gambia",
    "Georgien",
    "Ghana",
    "Grenada",
    "Griechenland",
    "Guatemala",
    "Guinea-Bissau",
    "Guinea",
    "Guyana",
    "Haiti",
    "Honduras",
    "Indien",
    "Indonesien",
    "Irak",
    "Iran",
    "Irland",
    "Island",
    "Israel",
    "Italien",
    "Jamaika",
    "Japan",
    "Jemen",
    "Jordanien",
    "Kambodscha",
    "Kamerun",
    "Kanada",
    "Kap Verde",
    "Kasachstan",
    "Katar",
    "Kenia",
    "Kirgisistan",
    "Kiribati",
    "Kolumbien",
    "Komoren",
    "Kosovo",
    "Kroatien",
    "Kuba",
    "Kuwait",
    "Laos",
    "Lesotho",
    "Lettland",
    "Libanon",
    "Liberia",
    "Libyen",
    "Liechtenstein",
    "Litauen",
    "Luxemburg",
    "Madagaskar",
    "Malawi",
    "Malaysia",
    "Malediven",
    "Mali",
    "Malta",
    "Marokko",
    "Marshallinseln",
    "Mauretanien",
    "Mauritius",
    "Mexiko",
    "Moldau",
    "Monaco",
    "Mongolei",
    "Montenegro",
    "Mosambik",
    "Myanmar",
    "Namibia",
    "Nauru",
    "Nepal",
    "Neuseeland",
    "Nicaragua",
    "Niederlande",
    "Niger",
    "Nigeria",
    "Niue",
    "Nordkorea",
    "Nordmazedonien",
    "Norwegen",
    "Oman",
    "Osttimor",
    "Pakistan",
    "Palau",
    "Palästina",
    "Panama",
    "Papua-Neuguinea",
    "Paraguay",
    "Peru",
    "Philippinen",
    "Polen",
    "Portugal",
    "Republik Kongo",
    "Ruanda",
    "Rumänien",
    "Russland",
    "Salomonen",
    "Sambia",
    "Samoa",
    "San Marino",
    "Saudi-Arabien",
    "Schweden",
    "Schweiz",
    "Senegal",
    "Serbien",
    "Seychellen",
    "Sierra Leone",
    "Simbabwe",
    "Singapur",
    "Slowakei",
    "Slowenien",
    "Somalia",
    "Spanien",
    "Sri Lanka",
    "St. Kitts und Nevis",
    "St. Lucia",
    "St. Vincent und die Grenadinen",
    "Sudan",
    "Suriname",
    "Syrien",
    "São Tomé und Príncipe",
    "Südafrika",
    "Südkorea",
    "Südsudan",
    "Tadschikistan",
    "Taiwan",
    "Tansania",
    "Thailand",
    "Togo",
    "Tonga",
    "Trinidad und Tobago",
    "Tschad",
    "Tschechische Republik",
    "Tunesien",
    "Turkmenistan",
    "Tuvalu",
    "Türkei",
    "Uganda",
    "Ukraine",
    "Ungarn",
    "Uruguay",
    "Usbekistan",
    "Vanuatu",
    "Vatikanstadt",
    "Venezuela",
    "Vereinigte Arabische Ermirate",
    "Vereinigte Staaten von Amerika",
    "Vereinigtes Königreich",
    "Vereinte Nationen",
    "Vietnam",
    "Volksrepublik China",
    "Weißrussland",
    "Zentralafrikanische Republik",
    "Zypern",
    "Ägypten",
    "Äquatorialguinea",
    "Äthiopien",
};
#pragma endregion

// Für qsort von Flaggenpaaren und welche von ihnen am ähnlichsten zueinander sind d.h. geringste Distanz vom Paar
int compare_pairs(const void *a, const void *b) {
    const pair_t *pa = a;
    const pair_t *pb = b;

    if (pa->distance < pb->distance) return -1;
    if (pa->distance > pb->distance) return 1;
    return 0;
}

// Benötigt für qsort von den Flaggen nach geringste Distanz zu einer Flagge
int compare_flags(const void *a, const void *b) {
    const flag_t *ca = a;
    const flag_t *cb = b;

    if (ca->distance < cb->distance) return -1;
    if (ca->distance > cb->distance) return 1;
    return 0;
}

// Flaggenname -> Index vom Flaggenarray
uint32_t string_to_idx(const char *name) {
    for (int i = 0; i < FLAGS_COUNT; ++i) {
        if (strcmp(paths[i], name) == 0) return i;
    }
    return -1;
}

// Lädt alle Flaggen in ein Array mit den Pixelwerten
void load_flags(flag_t *flags, uint32_t *width_in, uint32_t *height_in) {
    for (int i = 0; i < FLAGS_COUNT; ++i) {
        int width, height, comp;
        char flag_path[256] = {0};
        strcat(flag_path, "flags_new/");
        strcat(flag_path, paths[i]);
        strcat(flag_path, ".png");
        uint8_t *pixels = stbi_load(flag_path, &width, &height, &comp, 3);
        if (!pixels) {
            fprintf(stderr, "Cannot load image at \'%s\'\n", flag_path);
            continue;
        }
        if (i == 0) {
            *width_in = width;
            *height_in = height;
        }
        
        flags[string_to_idx((char *)paths[i])] = (flag_t){paths[i], -1.0f, pixels, width, height}; 
    }
}

// Inspiriert von KNN -> Flaggen als Histogramm darstellen und deren Unterschiede bzw. Distanz zueinander bestimmen über euklidische Distanz
float calculate_distance(flag_t ca, flag_t cb, uint32_t width, uint32_t height) {
    float histogram_a[SPATIAL_BINS] = {0};
    float histogram_b[SPATIAL_BINS] = {0};

    // Histogramm befüllen
    for (uint32_t i = 0; i < width * height; ++i) {
        uint32_t x = i % width;
        uint32_t y = i / width;

        uint32_t pixel = y * width + x;
        uint32_t gx = x * GRID / width;
        uint32_t gy = y * GRID / height;
        uint32_t region = gy * GRID + gx;
        uint8_t r = 0, g = 0, b = 0;
        uint32_t bin = 0;

        if (ca.pixels) {
            r = ca.pixels[pixel * 3]     / 85;
            g = ca.pixels[pixel * 3 + 1] / 85;
            b = ca.pixels[pixel * 3 + 2] / 85;
            bin = r * 16 + g * 4 + b;
            histogram_a[region * BINS + bin]++;
        }

        if (cb.pixels) {
            r = cb.pixels[pixel * 3]     / 85;
            g = cb.pixels[pixel * 3 + 1] / 85;
            b = cb.pixels[pixel * 3 + 2] / 85;
            bin = r * 16 + g * 4 + b;
            histogram_b[region * BINS + bin]++;
        }
    }

    float pixels_per_region = (float)width * height / (GRID * GRID);
    for (int i = 0; i < SPATIAL_BINS; ++i) {
        histogram_a[i] /= pixels_per_region;
        histogram_b[i] /= pixels_per_region;
    }

    // Euklidische Distanz
    float sum = 0.0f;
    for (int i = 0; i < SPATIAL_BINS; ++i) {
        float diff = histogram_a[i] - histogram_b[i];
        sum += diff * diff;
    }
    return sqrtf(sum);
}

// Gibt die 5 ähnlichsten Flaggen zu einer gegebenen
void top5_similar_flags(const char *target, flag_t *flags, uint32_t width, uint32_t height) {
    clock_t start = clock();

    if (string_to_idx(target) == -1) {
        fprintf(stderr, "Cannot find the flag of \'%s\'\n", target);
        exit(-1);
    }

    flag_t *canditates = calloc(FLAGS_COUNT, sizeof(flag_t));
    int idx = 0;

    for (int i = 0; i < FLAGS_COUNT; ++i) {
        if (strcmp(flags[i].flag_name, target) != 0) {
            canditates[idx++] = flags[i]; 
        }
    }

    for (int i = 0; i < idx; ++i) {
        canditates[i].distance = calculate_distance(flags[string_to_idx(target)], canditates[i], width, height);
    }

    qsort(canditates, idx, sizeof(flag_t), compare_flags);

    double ms_elapsed = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    printf("Top 5 ähnlichsten Flaggen zu \'%s\' (%fms):\n", target, ms_elapsed);
    for (int i = 0; i < 5; ++i) {
        printf("%d: %s\n", i + 1, canditates[i].flag_name);
    }

    free(canditates);
}

// Gibt die Top 10 Flaggenpaare die am ähnlichsten zueinander aussehen
void top10_similar_pairs(flag_t *flags, uint32_t width, uint32_t height) {
    clock_t start = clock();

    pair_t pairs[MAX_PAIRS] = {0};

    int pair_count = 0;
    for (int i = 0; i < FLAGS_COUNT; ++i) {
        flag_t a = flags[i];

        if (!a.pixels) continue;

        for (int j = i + 1; j <FLAGS_COUNT; ++j) {
            flag_t b = flags[j];

            if (!b.pixels) continue;

            float distance = calculate_distance(a, b, width, height);

            pairs[pair_count++] = (pair_t) {
                .names = { a.flag_name, b.flag_name },
                .distance = distance
            };
        }
    }

    qsort(pairs, pair_count, sizeof(pair_t), compare_pairs);

    double ms_elapsed = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    printf("Top 10 ähnlichsten Flaggenpaare (%fms):\n", ms_elapsed);
    for (int i = 0; i < 10; ++i) {
        printf("%d: %s und %s\n", i + 1, pairs[i].names[0], pairs[i].names[1]);
    }
}

int main(void) {
    uint32_t width = 0, height = 0;
    flag_t flags[FLAGS_COUNT];
    load_flags(flags, &width, &height);

    // "Interface" um die Funktionen im Terminal nutzen zu können
    while (1) {
        printf("Flaggenmusterer 3000\n====================\n\t1) 5 ähnlichsten Flaggen\n\t2) 10 ähnlichsten Flaggenpaare\n\t3) Beenden\n");

        char buffer[1024] = {0};
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\r\n")] = '\0';

        int decision = atoi(buffer);
        if (decision == 1) {
            printf("Land eingeben: ");

            char buffer[1024] = {0};
            fgets(buffer, sizeof(buffer), stdin);
            buffer[strcspn(buffer, "\r\n")] = '\0';

            int check = string_to_idx(buffer);
            if (check == -1) {
                printf("Flagge \'%s\' unbekannt!\n", buffer);
            } else {
                top5_similar_flags(buffer, flags, width, height);
            }
        } else if (decision == 2) {
            top10_similar_pairs(flags, width, height);
        } else if (decision == 3) {
            break;
        } else {
            printf("Option nicht erkannt!\n");
        }

        printf("\n");
    }
}
