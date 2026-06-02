#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define R1 1
#define R2 2

#define K1 50
#define K2 6

#define PI 3.14159265358979

#define PHI_SPACING 0.02
#define THETA_SPACING 0.02

#define screen_width 70
#define screen_height 70

char output[screen_height][screen_width];
double zbuffer[screen_height][screen_width];

void plot(double x, double y, double zbv, char c) {
    x += screen_width/2.0;
    y += screen_height/2.0;

    int xi = (int)x;
    int yi = screen_height - 1 - (int)y; 

    if (xi < screen_width && yi < screen_height && zbuffer[yi][xi] < zbv) {
        output[yi][xi] = c;
        zbuffer[yi][xi] = zbv;
    }
}

void render_frame(double X, double Z) {
    
    const double cosX = cos(X);
    const double cosZ = cos(Z);
    const double sinX = sin(X);
    const double sinZ = sin(Z);

    for (double phi = 0; phi < 2 * PI; phi += PHI_SPACING) {
        const double sinp = sin(phi);
        const double cosp = cos(phi);

        for (double theta = 0; theta < 2 * PI; theta += THETA_SPACING) {
            const double sint = sin(theta);
            const double cost = cos(theta);

            double lx = 0;
            double ly = 1;
            double lz = -1;
            double l = lx*(cosZ*cosp*cost-sinZ*cosX*sint-sinZ*sinX*sinp*cost) \
                     + ly*(sinZ*cosp*cost+cosZ*sint*cosX+cosZ*sinX*sinp*cost) \
                     + lz*(sint*sinX-cosX*sinp*cost);
            l = l / sqrt(lx*lx+ly*ly+lz*lz);

            double x = (R1 * cost + R2) * (cosZ * cosp - sinZ * sinX * sinp) - sinZ * cosX * R1 * sint;
            double y = (R1 * cost + R2) * (sinZ * cosp + cosZ * sinX * sinp) + cosZ * cosX * R1 * sint;
            double z = sinX * R1 * sint - cosX * sinp * (R1 * cost + R2);

            double zbv = 1 / (z + K2);

            double xp = K1 * x * zbv;
            double yp = K1 * y * zbv;

            char gradient[] = " .'`^\",:;Il!i><~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";

            int li = (int) (sizeof(gradient) * l);
            if (li < 0) li = 0;
            plot(xp, yp, zbv, gradient[li]);
        }
    }
}

void display() {
    for (int i = 0; i < screen_height; i++) {
        for (int j = 0; j < screen_width; j++) {
            printf("%c", output[i][j]);
        }
        printf("\n");
    }
}


void init_out() {
    for (int i = 0; i < screen_height; i++) {
        for (int j = 0; j < screen_width; j++) {
            output[i][j] = ' ';
        }
    }
}

int main(int argc, char** argv) {
    double xr = PI/2;
    double zr = 0;
    if (argc == 3) {
        xr = PI / 180 * atof(argv[1]);
        zr = PI / 180 * atof(argv[2]);
    }

    init_out();
    render_frame(xr, zr);
    display();

    return 0;
}
