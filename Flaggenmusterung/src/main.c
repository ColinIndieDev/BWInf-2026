#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <stdbool.h>

#include <cpstd/vector.h>
#include <cpstd/hashmap.h>
#include <cpstd/hashset.h>

typedef struct {
    unsigned char r, g, b;
} color_t;
#define RGB(r, g, b) (color_t){r, g, b}

#define N 6 /* top N - 1 most colors appearing per flag are stored */
#define FLAG_CHECK_INSET_X 192 /* skip black left right border faking the results */
#define RESET "\e[0m" /* reset color of the text */

#pragma region Filenames
const char *paths[] = {
    "Ägypten.png",
    "Albanien.png",
    "Algerien.png",
    "Andorra.png",
    "Angola.png",
    "Antigua und Barbuda.png",
    "Äquatorialguinea.png",
    "Argentinien.png",
    "Armenien.png",
    "Aserbaidschan.png",
    "Äthiopien.png",
    "Australien.png",
    "Bahamas.png",
    "Bahrain.png",
    "Bangladesch.png",
    "Barbados.png",
    "Belgien.png",
    "Belize.png",
    "Benin.png",
    "Bhutan.png",
    "Bolivien.png",
    "Bosnien und Herzegowina.png",
    "Botswana.png",
    "Brasilien.png",
    "Brunei.png",
    "Bulgarien.png",
    "Burkina Faso.png",
    "Burundi.png",
    "Chile.png",
    "Cookinseln.png",
    "Costa Rica.png",
    "Dänemark.png",
    "Demokratische Republik Kongo.png",
    "Deutschland.png",
    "Dominica.png",
    "Dominikanische Republik.png",
    "Dschibuti.png",
    "Ecuador.png",
    "Elfenbeinküste.png",
    "El Salvador.png",
    "Eritrea.png",
    "Estland.png",
    "Eswatini.png",
    "Fidschi.png",
    "Finnland.png",
    "Föderierte Staaten von Mikronesien.png",
    "Frankreich.png",
    "Gabun.png",
    "Gambia.png",
    "Georgia.png",
    "Ghana.png",
    "Grenada.png",
    "Griechenland.png",
    "Guatemala.png",
    "Guinea-Bissau.png",
    "Guinea.png",
    "Guyana.png",
    "Haiti.png",
    "Honduras.png",
    "Indien.png",
    "Indonesien.png",
    "Irak.png",
    "Iran.png",
    "Irland.png",
    "Island.png",
    "Israel.png",
    "Italien.png",
    "Jamaika.png",
    "Japan.png",
    "Jemen.png",
    "Jordanien.png",
    "Kambodscha.png",
    "Kamerun.png",
    "Kanada.png",
    "Kap Verde.png",
    "Kasachstan.png",
    "Katar.png",
    "Kenia.png",
    "Kirgisistan.png",
    "Kiribati.png",
    "Kolumbien.png",
    "Komoren.png",
    "Kosovo.png",
    "Kroatien.png",
    "Kuba.png",
    "Kuwait.png",
    "Laos.png",
    "Lesotho.png",
    "Lettland.png",
    "Libanon.png",
    "Liberia.png",
    "Libyen.png",
    "Lichtenstein.png",
    "Litauen.png",
    "Luxemburg.png",
    "Madagaskar.png",
    "Malawi.png",
    "Malaysia.png",
    "Malediven.png",
    "Mali.png",
    "Malta.png",
    "Marokko.png",
    "Marshallinseln.png",
    "Mauretanien.png",
    "Mauritius.png",
    "Mexiko.png",
    "Moldau.png",
    "Monaco.png",
    "Mongolei.png",
    "Montenegro.png",
    "Mosambik.png",
    "Myanmar.png",
    "Namibia.png",
    "Nauru.png",
    "Nepal.png",
    "Neuseeland.png",
    "Nicaragua.png",
    "Niederlande.png",
    "Nigeria.png",
    "Niger.png",
    "Niue.png",
    "Nordkorea.png",
    "Nordmazedonien.png",
    "Norwegen.png",
    "Oman.png",
    "Österreich.png",
    "Osttimor.png",
    "Pakistan.png",
    "Palästina.png",
    "Palau.png",
    "Panama.png",
    "Papua-Neuguinea.png",
    "Paraguay.png",
    "Peru.png",
    "Philippinen.png",
    "Polen.png",
    "Portugal.png",
    "Republik Abchasien.png",
    "Republik Kongo.png",
    "Ruanda.png",
    "Rumänien.png",
    "Russland.png",
    "Salomonen.png",
    "Sambia.png",
    "Samoa.png",
    "San Marino.png",
    "São Tomé und Príncipe.png",
    "Saudi-Arabien.png",
    "Schweden.png",
    "Schweiz.png",
    "Senegal.png",
    "Serbien.png",
    "Seychellen.png",
    "Sierra Leone.png",
    "Simbabwe.png",
    "Singapur.png",
    "Slowakei.png",
    "Slowenien.png",
    "Somalia.png",
    "Spanien.png",
    "Sri Lanka.png",
    "St. Kitts und Nevis.png",
    "St. Lucia.png",
    "St. Vincent und die Grenadinen.png",
    "Südafrika.png",
    "Sudan.png",
    "Südkorea.png",
    "Südsudan.png",
    "Surinam.png",
    "Syrien.png",
    "Tadschikistan.png",
    "Taiwan.png",
    "Tansania.png",
    "Thailand.png",
    "Togo.png",
    "Tonga.png",
    "Trinidad und Tobago.png",
    "Tschad.png",
    "Tschechische Republik.png",
    "Tunesien.png",
    "Türkei.png",
    "Turkmenistan.png",
    "Tuvalu.png",
    "Uganda.png",
    "Ukraine.png",
    "Ungarn.png",
    "Uruguay.png",
    "Usbekistan.png",
    "Vanuatu.png",
    "Vatikanstadt.png",
    "Venezuela.png",
    "Vereinigte Arabische Emirate.png",
    "Vereinigten Staaten von Amerika.png",
    "Vereinigtes Königreich.png",
    "Vereinte Nationen.png",
    "Vietnam.png",
    "Volksrepublik China.png",
    "Weißrussland.png",
    "Zentralafrikanische Republik.png",
    "Zypern.png",
};
#pragma endregion

// Hashmap for colors of each flags
HM_CREATE_ENTRY(HM_STRING_KEY, color_t *, flag_colors_entry)
flag_colors_entry *color_sets = NULL;

// Hashmap entry struct for later to store colors and how often they appear in a flag
HM_CREATE_ENTRY(color_t, size_t, color_pool)

bool color_similar(color_t a, color_t b, int threshold) {
    int dr = (int)a.r - (int)b.r;
    int dg = (int)a.g - (int)b.g;
    int db = (int)a.b - (int)b.b;
    return dr * dr + dg * dg + db * db <= threshold * threshold;
}

#pragma region "Sort" Function
// Compare function which sorts the array of colors by how often they appear (descending)
int compare(const void *a, const void *b) {
    const color_pool *pool_a = (const color_pool *)a;
    const color_pool *pool_b = (const color_pool *)b;
    return pool_b->value - pool_a->value;
}
#pragma endregion

#pragma region Initialization
// Adds top N - 1 most colors for each flag into the hashmap
void load_flag_colors() {
    // Set a start capacity for hashmap
    color_sets = hm_init(color_sets, sizeof(paths) / sizeof(*paths));
    // Go through every flag/file
    for (int i = 0; i < sizeof(paths) / sizeof(*paths); ++i) {
        int width, height, comp;
        char flag_path[256] = {0};
        strcat(flag_path, "flags/");
        strcat(flag_path, paths[i]);
        // Load pixel data with with and height of the .png image with stb_image
        unsigned char *flag_data = stbi_load(flag_path, &width, &height, &comp, 0);
        if (!flag_data) {
            fprintf(stderr, "Cannot load image at \'%s\'\n", flag_path);
            continue;
        }
        // Optional: print current progress of reading the images
        printf("Getting colors from \'%s\' (%dx%dpx)!\n", flag_path, width, height);
        // Hashset where the important colors will be stored for each flag
        color_t *color_set = hs_init(color_set, 10);
        // Pool for all colors that appear in a flag
        color_pool *pool = hm_init(pool, 10);
        // Go by every pixel of the image
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                // Ensure that not the empty black placeholder on the left and right side will be evaluated
                if (x > FLAG_CHECK_INSET_X && x < width - FLAG_CHECK_INSET_X) {
                    // Get color of the pixel
                    int offset = (y * width + x) * comp;
                    unsigned char r = flag_data[offset];
                    unsigned char g = flag_data[offset + 1];
                    unsigned char b = flag_data[offset + 2];
                    color_t color = RGB(r, g, b);
                    // Add color to the "list" or if already there increment the appearances of this color inside the flag
                    if (hm_get(pool, color)) { 
                        (*hm_get(pool, color))++;
                    } else {
                        hm_put(pool, color, 1);
                    }
                }
            }
        }
        // Add everything from the "list" into a vector which gets sorted since you cannot sort a hashmap
        color_pool *sort_vector = vec_init(sort_vector, hm_size(pool) > 0 ? hm_size(pool) : 10);
        foreach_hm(color_pool, it, pool) {
            if (hm_it_exist(pool, it)) {
                vec_push(sort_vector, ((color_pool){it->key, it->value}));
            }
        }
        // Sort algorithm
        qsort(sort_vector, vec_size(sort_vector), sizeof(color_pool), compare);
        // Choose top N - 1 of the colors or if there were not enough just how many even exist
        int n = N > vec_size(sort_vector) ? vec_size(sort_vector) : N;
        for (int i = 0; i < n; ++i) {
            hs_put(color_set, sort_vector[i].key);
        }
        // Pass hashset to the hashmap
        hm_put(color_sets, hm_string_to_key((char *)paths[i]), color_set);
        // Cleanup
        stbi_image_free(flag_data);
        vec_destroy(sort_vector);
        hm_destroy(pool);
    }
}
#pragma endregion

#pragma region Information
// Print the revelant colors of a flag
void print_flag_colors(const char *name) {
    char filename[256] = {0};
    strcat(filename, name);
    strcat(filename, ".png");
    color_t **ptr = hm_get(color_sets, hm_string_to_key(filename));
    color_t *flag_colors = ptr ? *ptr : NULL;
    if (flag_colors) {
        printf("Colors of the flag from \'%s\':\n", name);
        foreach_hs(color_t, color, flag_colors) {
            if (hs_it_exist(flag_colors, color)) {
                char c[256];
                // Escape sequence for colored text in RGB
                snprintf(c, 256, "\e[38;2;%d;%d;%dm", color->r, color->g, color->b);
                strcat(c, "▮▮▮▮▮▮▮▮▮▮▮▮▮▮▮▮▮▮▮▮");
                printf("%s" RESET " R: %3d, G: %3d, B: %3d\n", c, color->r, color->g, color->b);
            }
        }
    }
}
#pragma endregion

int main() {
    load_flag_colors();
    print_flag_colors("Südkorea");
    // Optional: Cleanup
    foreach_hm(flag_colors_entry, it, color_sets) {
        if (hm_it_exist(color_sets, it)) {
            hs_destroy(it->value);
        }
    }
    hm_destroy(color_sets);
}
