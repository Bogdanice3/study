#include <stdio.h> 
#include <string.h> 
#include <math.h>
#include <stdlib.h>
#include <stdbool.h>
#define AND &&
#define OR ||

bool isNotFour(double x){
	return x != 4;
}

int storm(long long num, int h) {
    if (num >= h) return 0;
    
    while (num != 1) {
        if (num % 2 == 0) {
            num /= 2;
        } 
        else {
            num = num * 3 + 1;
        }

        if (num >= h) return 0;
        
        if (num > 1000000000) return 0;
    }
    
    return 1; // Число успішно пройшло шлях до 1, не перевищивши h
}


void strom(int num, int h, bool *lst_vis, bool *lst_val) {
    if(lst_vis[num]) return;
    lst_vis[num] = true;
    bool child = false;

    // 1. Пробуємо парного батька (спочатку йдемо лівою гілкою/вгору)
    int p1 = num * 2;
    if(p1 < h AND lst_val[p1] AND !lst_vis[p1]){
        child = true;
        strom(p1, h, lst_vis, lst_val);

    } 

    // 2. Пробуємо непарного батька (права гілка)
    int p2 = -1;
    if (isNotFour((double)num)) {
        if ((num - 1) % 3 == 0) {
            p2 = (num - 1) / 3;
            if (p2 > 1 AND p2 % 2 != 0 AND p2 < h AND lst_val[p2] AND !lst_vis[p2]){
                child = true;
                strom(p2, h, lst_vis, lst_val);
            }
        }
    }

    // Якщо ми в кутку (немає куди йти далі) — це листок
    if (!child) {
        printf("%d ", num);
    }
}



int main(){

    int h;
    scanf("%d", &h);

    bool *visited = calloc(h, sizeof(bool));
    bool *isValid = calloc(h, sizeof(bool));
    for(int i = 1; i < h; i++){
        if(storm(i, h) == 1){
            isValid[i] = true;
        }
    }

    strom(1, h, visited, isValid);
    free(isValid);
    free(visited);

    return 0;
}