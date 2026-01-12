#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <time.h>
#include "utils.h"

double X1_1 = X1;
double X2_1 = X2;
double Y1_1 = Y1;
double Y2_1 = Y2;

int convergence(double x, double y) {
    complex float Z = x + I*y;
    complex float U = Z;

    for (int n = 0; n <= 85; n++)
    {
        if (cabsf(U) >= 2.0) {
            return n;
        }
        U = U * U + Z;
    }
    return 0;
}

void palette(Color *color, int c) {
    if (0 <= c && c <= 255) {
        color->r = c;
        color->g = 0;
        color->b = 0;
    } else if (255 < c && c <= 510) {
        color->r = 255;
        color->g = c-255;
        color->b = 0;
    } else if (510 < c && c <= 765) {
        color->r = 765-c;
        color->g = 255;
        color->b = 0;
    } else if (765 < c && c <= 1020) {
        color->r = 0;
        color->g = 255;
        color->b = c-765;
    } else if (1020 < c && c <= 1275) {
        color->r = 0;
        color->g = 1275-c;
        color->b = 255;
    } else if (1275 < c && c <= 1530) {
        color->r = c-1275;
        color->g = 0;
        color->b = 255;
    } else if (1530 < c && c <= 1785) {
        color->r = 255;
        color->g = 0;
        color->b = 1785 - c;
    } else {
        c = c - 1529;
        palette(color, c);
    }
}

void image_fractale(const char *nom_fichier, Pixmap *p) {
    FILE* fichier = NULL;
    Mandel_pic mandel = new_mandel(LARGEUR, HAUTEUR, X1, X2, SCALE);
    p->intensite = 255;
    fichier = fopen(nom_fichier, "w");
    if (fichier != NULL) {
        fprintf(fichier, "P6\n %d %d\n %d\n", mandel.width, mandel.height, p->intensite);
        for (int i = 0; i < mandel.width; i++)
        {
            for (int j = 0; j < mandel.height; j++)
            {
                double x = mandel.x_min + i*(X2_1 - mandel.x_min)/mandel.width;
                double y = mandel.y_min + j*(Y2_1 - mandel.y_min)/mandel.height;
                int c = convergence(x, y);
                int index = j * mandel.width + i;
                palette(&p->color[index], 1000*c);
            }
        }
        fwrite(p->color, sizeof(Color), mandel.width * mandel.height, fichier);
        fclose(fichier);
        
    } else {
        printf("error\n");
    }
}

Mandel_pic new_mandel(int width, int height, double x_min, double y_min, double scale) {
    Mandel_pic mandel;
    mandel.width = width;
    mandel.height = height;
    mandel.x_min = x_min;
    mandel.y_min = y_min;
    mandel.scale = SCALE;
    mandel.y_max = y_min + (scale*3.0* height/width);
    mandel.x_max = x_min + (scale*3.0);
    mandel.pixwidth = scale * 3.0/width;
    mandel.convrg = (int*)malloc(width * height * sizeof(int));
    return mandel;
}

void save_mandel(Mandel_pic mandel, const char *nom_fichier) {
    FILE* fichier = fopen(nom_fichier, "w"); 
    
    if (fichier != NULL) {
        fprintf(fichier, "P6\n%d %d\n255\n", mandel.width, mandel.height);
        
        Color *pixels = (Color*)malloc(mandel.width * mandel.height * sizeof(Color));
        
        for (int i = 0; i < mandel.width * mandel.height; i++) {
            palette(&pixels[i], 10*mandel.convrg[i]);
        }
        
        fwrite(pixels, sizeof(Color), mandel.width * mandel.height, fichier);
        
        fclose(fichier);
        free(pixels);
        printf("test\n");
    } else {
        printf("error\n");
    }
}

int interpolate(Mandel_pic mandel, double x, double y) {
    if (rand() < RAND_MAX / 100) {
        return -1;
    }

    if (x < mandel.x_min || x > mandel.x_max || y < mandel.y_min || y > mandel.y_max) {
        return -1;
    }

    int i = (int)((x - mandel.x_min) / mandel.pixwidth);
    int j = (int)((y - mandel.y_min) / mandel.pixwidth);

    if (i < 0 || i >= mandel.width - 1 || j < 0 || j >= mandel.height - 1) {
        return -1;
    }

    int p1 = mandel.convrg[j * mandel.width + i];
    int p2 = mandel.convrg[j * mandel.width + (i + 1)];
    int p3 = mandel.convrg[(j + 1) * mandel.width + i];
    int p4 = mandel.convrg[(j + 1) * mandel.width + (i + 1)];

    if (p1 == p2 && p1 == p3 && p1 == p4) {
        return p1;
    }

    return -1;
}

void create_sequence(int nb_images, double x_cible, double y_cible) {
    double current_scale = 1;
    double zoom_factor = 0.7;
    Mandel_pic m_actuelle;
    Mandel_pic m_ancienne;

    for (int i = 0; i < nb_images; i++) {
        char nom_fichier[50];
        sprintf(nom_fichier, "image_%d.ppm", i);

        double x_min = x_cible - (current_scale * 1.5);
        double y_min = y_cible - (current_scale * 1.0);
        
        m_actuelle = new_mandel(LARGEUR, HAUTEUR, x_min, y_min, current_scale);

        for (int j = 0; j < m_actuelle.width; j++) {
            for (int k = 0; k < m_actuelle.height; k++) {
                double x = m_actuelle.x_min + j * m_actuelle.pixwidth;
                double y = m_actuelle.y_min + k * m_actuelle.pixwidth;

                int c = -1;
                if (i > 0) {
                    c = interpolate(m_ancienne, x, y);
                }

                if (c == -1) {
                    c = convergence(x, y);
                }

                int pos = k * m_actuelle.width + j;
                m_actuelle.convrg[pos] = c;
            }
        }

        save_mandel(m_actuelle, nom_fichier);

        if (i > 0) {
            free(m_ancienne.convrg);
        }

        m_ancienne = m_actuelle;
        current_scale = current_scale * zoom_factor;
    }

    free(m_ancienne.convrg);
}
