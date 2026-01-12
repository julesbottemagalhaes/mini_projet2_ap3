#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <time.h>
#include "utils.h"

int main () {
    Pixmap p;
    //p.largeur = 10; // Pour exo 1.1 (carré)
    //p.hauteur = 10; // Pour exo 1.1 (carré)
    //p.largeur = 600; // Pour exo 1.2 (cercle)
    //p.hauteur = 400; // Pour exo 1.2 (cercle)
    //p.color = (Color*)malloc(LARGEUR * HAUTEUR * sizeof(Color));

    //ouvrir_fichier_write_1_1("carre_image.ppm", &p); // pour exo 1.1
    //ouvrir_fichier_write_1_2("cercle_image.ppm", &p); // pour exo 1.2
    //int resultat; // pour exo 1.3 (convergence fonction)
    //resultat = convergence(-1.0, 1.0); // pour exo 1.3 (convergence fonction)
    //printf("resultat: %d\n", resultat); // pour exo 1.3 (convergence fonction)
    //image_fractale("fractale_image.ppm", &p); // pour exo 1.3 (image fractale)
    //images_independantes(&p); // pour exo 1.4 (images indépendantes avec effet zoom)
    //free(p.color);
    
    /*srand(time(NULL));

    Mandel_pic m1 = new_mandel(LARGEUR, HAUTEUR, -0.755232, 0.121387, 0.01);

    for (int i = 0; i < m1.width; i++) {
        for (int j = 0; j < m1.height; j++) {
            double x = m1.x_min + i * m1.pixwidth;
            double y = m1.y_min + j * m1.pixwidth;
            
            int index = j * m1.width + i;
            m1.convrg[index] = convergence(x, y);
        }
    }
    save_mandel(m1, "interpolate_1.ppm");
    Mandel_pic m2 = new_mandel(LARGEUR, HAUTEUR, -0.752914, 0.123475, 0.00738);

    for (int i = 0; i < m2.width; i++) {
        for (int j = 0; j < m2.height; j++) {
            double x = m2.x_min + i * m2.pixwidth;
            double y = m2.y_min + j * m2.pixwidth;

            int c = interpolate(m1, x, y);

            if (c == -1) {
                c = convergence(x, y);
            }

            int index = j * m2.width + i;
            m2.convrg[index] = c;
        }
    }
    save_mandel(m2, "interpolate_2.ppm");
    free(m1.convrg);
    free(m2.convrg);*/
    double target_x = -0.743643887037151;
    double target_y = 0.13182590420533;
    create_sequence(20, target_x, target_y);
    return 0;

    
}