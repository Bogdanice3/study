#define _USE_MATH_DEFINES
#include <stdio.h> 
#include <string.h> 
#include <math.h>
#include <stdlib.h>
#include <stdbool.h>
#define AND &&
#define OR ||


typedef struct {
    int x, y, r;
} Point_t;

typedef struct {
    float x, y;
} Point_t2;



int main(){
    Point_t2 P;
    Point_t2 start;
    Point_t2 d, f;
    start.x = 0;
    start.y = 0;
    int n, fi;
    float dx, dy;
    int count = 0;
    float t, d_per;
    scanf("%d", &n);

    Point_t list[n];
    for(int i=0; i<n; i++){
        scanf("%d %d %d", &list[i].x, &list[i].y, &list[i].r);
    }

    scanf("%d", &fi);

    bool lst_cross[n];
    for(int i = 0; i<n; i++){
        lst_cross[i] = false;
    }


    dx = cos(fi * M_PI / 180.0);
    dy = sin(fi * M_PI / 180.0);
    for(int i = 0; i<50; i++){
        float tx = 1e9, ty = 1e9;

        if(dx > 0){
            tx = (50 - start.x) / dx;
        }
        else if(dx < 0){
            tx  = (-50 - start.x) / dx;
        }


        if(dy > 0){
            ty = (50 - start.y) / dy;
        }
        else if(dy < 0){
            ty = (-50 - start.y) / dy;
        }

        if(tx > ty){
            t = ty;
        }
        else if(tx < ty){
            t = tx;
        }
        else{
            t = tx;
        }

        if(t < 0.01){
            continue;
        }

        P.x = start.x + t * dx;
        P.y = start.y + t * dy;

        d.x = P.x - start.x;
        d.y = P.y - start.y;

        float len;
        len = sqrt(pow(d.x, 2) + pow(d.y, 2));

        for(int j=0; j<n; j++){
            f.x = start.x - list[j].x;
            f.y = start.y - list[j].y;

            d_per = fabs(f.x * d.y - f.y * d.x) / len;

            float t_closest;
            t_closest = ((list[j].x - start.x) * d.x) + ((list[j].y - start.y) * d.y);

            float len_sq = d.x * d.x + d.y * d.y;

            if(d_per > list[j].r) continue;

             
            if(t_closest >= 0 AND t_closest <= len_sq){
                lst_cross[j] = true;

            }
        }

        bool all_hit = true;
        for(int j = 0; j < n; j++){
            if(!lst_cross[j]){
                all_hit = false;
                break;
            }
        }
        if(all_hit){
            printf("%d\n", count);
            return 0;
        }

        if((fabs(P.x - 50) < 0.01 OR fabs(P.x + 50) < 0.01) AND 
        (fabs(P.y - 50) < 0.01 OR fabs(P.y + 50) < 0.01)){
            dx = -dx;
            dy = -dy;
            count += 2;                
        }
        else if(fabs(P.x - 50) < 0.01 OR fabs(P.x + 50) < 0.01){
            dx = -dx;
            count++;
        }
        else if(fabs(P.y - 50) < 0.01 OR fabs(P.y + 50) < 0.01){
            dy = -dy;
            count++;
        }
        start.x = P.x;
        start.y = P.y;
       
    }
    printf("X\n");

    return 0;

}