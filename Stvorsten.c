#include <stdio.h> 
#include <string.h> 
#include <math.h>
#include <stdlib.h>
#define AND &&
#define OR ||

typedef struct {
    float x;
    float y;
    float z;
} Bod;

char Volume(Bod A, Bod B, Bod C, Bod D){
    // Vztvorime maticu z vektorov AB, AC, AD
    float matrix[3][3] = {
            {B.x - A.x, B.y - A.y, B.z - A.z}, 
            {C.x - A.x, C.y - A.y, C.z - A.z},
            {D.x - A.x, D.y - A.y, D.z - A.z}
        };

    // determinant 3×3 matice
    float det = matrix[0][0] * (matrix[1][1] * matrix[2][2] - matrix[1][2] * matrix[2][1]) 
                - matrix[0][1] * (matrix[1][0] * matrix[2][2] - matrix[1][2] * matrix[2][0]) 
                + matrix[0][2] * (matrix[1][0] * matrix[2][1] - matrix[1][1] * matrix[2][0]);

    float signed_V = (1.0f / 6.0f) * det;
    

    if(signed_V > 0){
        return '+';
    }
    else{
        return '-';
    }

}

int inside(Bod Q1, Bod Q2, Bod Q3, Bod G, Bod P){
    // Vektor smeru z bodu P do bodu G
    Bod d = {G.x - P.x, G.y - P.y, G.z - P.z};

    Bod Q2_Q1 = {Q2.x - Q1.x, Q2.y - Q1.y, Q2.z - Q1.z};
    Bod Q3_Q1 = {Q3.x - Q1.x, Q3.y - Q1.y, Q3.z - Q1.z};
    Bod Q3_Q2 = {Q3.x - Q2.x, Q3.y - Q2.y, Q3.z - Q2.z};
    Bod Q1_Q3 = {Q1.x - Q3.x, Q1.y - Q3.y, Q1.z - Q3.z};
        
    // Normalový vektor roviny trojuholnika
    Bod nr = {
        Q2_Q1.y * Q3_Q1.z - Q2_Q1.z * Q3_Q1.y,
        Q2_Q1.z * Q3_Q1.x - Q2_Q1.x * Q3_Q1.z,
        Q2_Q1.x * Q3_Q1.y - Q2_Q1.y * Q3_Q1.x
    };

    // Vypočitajte t: parameter bodu priesecnika na priamke L(t) = P + t*(G-P)
    float t = (nr.x * (Q1.x - P.x) + nr.y * (Q1.y - P.y) + nr.z * (Q1.z - P.z)) / (nr.x * d.x + nr.y * d.y + nr.z * d.z);
    if(t <= 0 OR t >= 1) return 0;


    Bod X = {P.x + (t * d.x), P.y + (t * d.y), P.z + (t * d.z)};

    Bod X_Q1 = {X.x - Q1.x, X.y - Q1.y, X.z - Q1.z};
    Bod X_Q2 = {X.x - Q2.x, X.y - Q2.y, X.z - Q2.z};
    Bod X_Q3 = {X.x - Q3.x, X.y - Q3.y, X.z - Q3.z};


    // c1 = (Q2−Q1) × (X−Q1)
    // c2 = (Q3−Q2) × (X−Q2)
    // c3 = (Q1−Q3) × (X−Q3)
    Bod c1 = {
        Q2_Q1.y * X_Q1.z - Q2_Q1.z * X_Q1.y,
        Q2_Q1.z * X_Q1.x - Q2_Q1.x * X_Q1.z,
        Q2_Q1.x * X_Q1.y - Q2_Q1.y * X_Q1.x

    };
    Bod c2 = {
        Q3_Q2.y * X_Q2.z - Q3_Q2.z * X_Q2.y,
        Q3_Q2.z * X_Q2.x - Q3_Q2.x * X_Q2.z,
        Q3_Q2.x * X_Q2.y - Q3_Q2.y * X_Q2.x
    };
    Bod c3 = {
        Q1_Q3.y * X_Q3.z - Q1_Q3.z * X_Q3.y,
        Q1_Q3.z * X_Q3.x - Q1_Q3.x * X_Q3.z,
        Q1_Q3.x * X_Q3.y - Q1_Q3.y * X_Q3.x
    };

    // Bod X leži v trojuholniku, ak majú všetky skalarne súčiny rovnake znamienko
    // (všetky kladné ALEBO všetky záporné, v závislosti od smeru normaly)
    if(
        ((nr.x * c1.x + nr.y * c1.y + nr.z * c1.z) > 0 AND 
        (nr.x * c2.x + nr.y * c2.y + nr.z * c2.z) > 0 AND 
        (nr.x * c3.x + nr.y * c3.y + nr.z * c3.z) > 0) OR
        ((nr.x * c1.x + nr.y * c1.y + nr.z * c1.z) < 0 AND 
        (nr.x * c2.x + nr.y * c2.y + nr.z * c2.z) < 0 AND 
        (nr.x * c3.x + nr.y * c3.y + nr.z * c3.z) < 0)){
            return 1;
    }
    return 0;
}

int main() {
    Bod A, B, C, D;
    int n;
    
    scanf("%f %f %f", &A.x, &A.y, &A.z);
    scanf("%f %f %f", &B.x, &B.y, &B.z);
    scanf("%f %f %f", &C.x, &C.y, &C.z);
    scanf("%f %f %f", &D.x, &D.y, &D.z);
    scanf("%d", &n);

    Bod G = {
        (A.x + B.x + C.x + D.x) / 4.0f,
        (A.y + B.y + C.y + D.y) / 4.0f,
        (A.z + B.z + C.z + D.z) / 4.0f
    };

    char sign = Volume(A, B, C, D);
    int found_outside = 0;

    Bod *points = malloc(n * sizeof(Bod));
    for(int i=0;i<n;i++){
        scanf("%f %f %f", &points[i].x, &points[i].y, &points[i].z);
    }

    for(int i = 0; i < n; i++){
        
        char sign1 = Volume(points[i], B, C, D);
        char sign2 = Volume(A, points[i], C, D);
        char sign3 = Volume(A, B, points[i], D);
        char sign4 = Volume(A, B, C, points[i]);

        if(sign1 == sign && sign2 == sign && sign3 == sign && sign4 == sign){
            continue;
        }

        found_outside = 1;
        char side[4] = "";

        if(inside(A, B, C, G, points[i]) == 1){
            strcpy(side, "ABC");
        } else if(inside(A, B, D, G, points[i]) == 1){
            strcpy(side, "ABD");
        } else if(inside(A, C, D, G, points[i]) == 1){
            strcpy(side, "ACD");
        } else if(inside(B, C, D, G, points[i]) == 1){
            strcpy(side, "BCD");
        }

        printf("%g %g %g %s\n", points[i].x, points[i].y, points[i].z, side);
    }

    if(found_outside == 0){
        printf("X\n");
    }
    free(points);

    return 0;
}
