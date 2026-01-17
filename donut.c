#include <stdio.h>
#include <string.h>
#include <math.h>
#include <unistd.h>

int main() {
    float A = 0, B = 0;
    float i, j;
    int k;
    float z[1760];
    char b[1760];
    int color[1760];  // Buffer de couleurs

    // Codes couleurs ANSI (gradient arc-en-ciel)
    const char* colors[] = {
        "\x1b[38;5;196m",  // Rouge
        "\x1b[38;5;202m",  // Orange
        "\x1b[38;5;208m",  // Orange clair
        "\x1b[38;5;214m",  // Jaune-orange
        "\x1b[38;5;220m",  // Jaune
        "\x1b[38;5;226m",  // Jaune vif
        "\x1b[38;5;190m",  // Jaune-vert
        "\x1b[38;5;154m",  // Vert clair
        "\x1b[38;5;118m",  // Vert
        "\x1b[38;5;82m",   // Vert vif
        "\x1b[38;5;46m",   // Vert néon
        "\x1b[38;5;47m",   // Cyan-vert
        "\x1b[38;5;48m",   // Turquoise
        "\x1b[38;5;51m",   // Cyan
        "\x1b[38;5;45m",   // Bleu clair
        "\x1b[38;5;39m",   // Bleu ciel
        "\x1b[38;5;33m",   // Bleu
        "\x1b[38;5;27m",   // Bleu foncé
        "\x1b[38;5;93m",   // Violet
        "\x1b[38;5;129m",  // Magenta
        "\x1b[38;5;165m",  // Rose
        "\x1b[38;5;201m",  // Rose vif
        "\x1b[38;5;199m",  // Rose-rouge
        "\x1b[38;5;197m",  // Rouge-rose
    };
    int num_colors = 24;

    printf("\x1b[2J");
    printf("\x1b[?25l");  // Cache le curseur

    for (;;) {
        memset(b, 32, 1760);
        memset(z, 0, 7040);
        memset(color, 0, 1760 * sizeof(int));

        for (j = 0; j < 6.28; j += 0.07) {
            for (i = 0; i < 6.28; i += 0.02) {
                float c = sin(i);
                float d = cos(j);
                float e = sin(A);
                float f = sin(j);
                float g = cos(A);
                float h = d + 2;
                float D = 1 / (c * h * e + f * g + 5);
                float l = cos(i);
                float m = cos(B);
                float n = sin(B);
                float t = c * h * g - f * e;

                int x = 40 + 30 * D * (l * h * m - t * n);
                int y = 12 + 15 * D * (l * h * n + t * m);
                int o = x + 80 * y;

                int N = 8 * ((f * e - c * d * g) * m - c * d * e - f * g - l * d * n);

                if (22 > y && y > 0 && x > 0 && 80 > x && D > z[o]) {
                    z[o] = D;
                    b[o] = ".,-~:;=!*#$@"[N > 0 ? N : 0];

                    // Couleur basée sur la position angulaire (effet arc-en-ciel tournant)
                    float angle = i + j * 0.5 + A * 2;
                    int col_idx = (int)((angle / 6.28) * num_colors + B * 5) % num_colors;
                    if (col_idx < 0) col_idx += num_colors;
                    color[o] = col_idx;
                }
            }
        }

        printf("\x1b[H");
        int last_color = -1;
        for (k = 0; k < 1761; k++) {
            if (k % 80) {
                if (b[k] != 32 && color[k] != last_color) {
                    printf("%s", colors[color[k]]);
                    last_color = color[k];
                } else if (b[k] == 32) {
                    // Reset pour les espaces
                }
                putchar(b[k]);
            } else {
                putchar(10);
            }
        }

        A += 0.04;
        B += 0.02;

        usleep(30000);
    }

    printf("\x1b[?25h");  // Réaffiche le curseur
    printf("\x1b[0m");    // Reset couleurs
    return 0;
}
