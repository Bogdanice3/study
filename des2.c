#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define AND &&
typedef struct {
    char key;
    char value;
} dict;

typedef struct {
    int key;
    int value;
} dict_len;

typedef struct Node {
    char word[50];
    struct Node* next; 
} Word;

int main() {
    int n;
    int count = 0;
    int count_words = 0;
    char str[200];
    scanf("%d", &n);

    Word *head = NULL;
    Word *tail = NULL;

    for (int i = 0; i < n; i++) {
        Word* newNode = (Word*)malloc(sizeof(Word));
        if (newNode == NULL) return 1;
        scanf("%49s", newNode->word);
        newNode->next = NULL;
        if (head == NULL){ 
            head = newNode;
            tail = newNode; 
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    scanf(" ");
    fgets(str, 200, stdin);
    str[strcspn(str, "\n")] = '\0';

    char* token = strtok(str, " ");
    Word *head1 = NULL;
    Word *tail1 = NULL;

    while (token != NULL) {
        Word* newNode1 = (Word*)malloc(sizeof(Word));
        if (newNode1 == NULL) return 1;
        strncpy(newNode1->word, token, 49);
        newNode1->word[49] = '\0';
        newNode1->next = NULL;
        if (head1 == NULL){ 
            head1 = newNode1; tail1 = newNode1;
        }
        else {   
            tail1->next = newNode1;
            tail1 = newNode1; }
        token = strtok(NULL, " ");
    }

    Word* temp = head;
    while (temp != NULL) {
        count += strlen(temp->word);
        count_words++;

        printf("[%s] -> ", temp->word);
        temp = temp->next;
    }

    printf("NULL\n");
    printf("%d\n", count);
    printf("%d\n", count_words);


    dict roman_dict[count];
    int unique_count = 0;
    temp = head;

    while (temp != NULL) {
        int word_len = strlen(temp->word);
        for(int j=0; j<word_len; j++){
            char leter_word = temp->word[j];
            int already_exist = 0;
            for(int k=0; k<unique_count; k++){
                if(leter_word == roman_dict[k].key){ already_exist = 1; break; }
            }
            if(!already_exist){
                roman_dict[unique_count].key = leter_word;
                roman_dict[unique_count].value = ' ';
                unique_count++;
            }
        }
        temp = temp->next;
    }

    temp = head;
    dict_len lens_words[count_words];
    int unique_count2 = 0;

    while (temp != NULL){
        int word_lens = strlen(temp->word);
        int already_exist2 = 0;
        for(int k=0; k<unique_count2; k++){
            if(word_lens == lens_words[k].key){
                lens_words[k].value++;
                already_exist2 = 1;
                break;
            }
        }
        if(!already_exist2){
            lens_words[unique_count2].key = word_lens;
            lens_words[unique_count2].value = 1;
            unique_count2++;
        }
        temp = temp->next;
    }

    // Крок 1 — унікальні довжини
    Word* temp1 = head1;
    for(int i=0; i<unique_count2; i++){
        if(lens_words[i].value == 1){
            int temp_len = lens_words[i].key;
            temp = head;
            while (temp != NULL){
                temp1 = head1;
                if(strlen(temp->word) == temp_len){
                    while (temp1 != NULL){
                        if(strlen(temp1->word) == temp_len){
                            for(int j=0; j<temp_len; j++){
                                for(int k=0; k<unique_count; k++){
                                    if(roman_dict[k].key == temp->word[j]){
                                        roman_dict[k].value = temp1->word[j];
                                    }
                                }
                            }
                        }
                        temp1 = temp1->next;
                    }
                }
                temp = temp->next;
            }
        }
    }

    // Крок 2 — повторюємо поки є зміни
    int changed = 1;
    while(changed){
        changed = 0;
        for(int i=0; i<unique_count; i++){
            if(roman_dict[i].value != ' '){
                temp = head;
                int letter_exist = 0;
                while(temp != NULL){
                    int len_word = strlen(temp->word);

                    // перевіряємо тільки слова де кількість > 1
                    int is_multi = 0;
                    for(int j=0; j<unique_count2; j++){
                        if(lens_words[j].key == len_word AND lens_words[j].value != 1){
                            is_multi = 1;
                            break;
                        }
                    }

                    if(is_multi){
                        for(int k=0; k<len_word; k++){
                            if(temp->word[k] == roman_dict[i].key){
                                // шукаємо тільки серед НЕрозшифрованих слів тієї ж довжини
                                Word* temp2 = temp->next;
                                while(temp2 != NULL){
                                    int len2 = strlen(temp2->word);
                                    if(len2 == len_word){ // ← тільки слова такої ж довжини
                                        int is_multi2 = 0;
                                        for(int p=0; p<unique_count2; p++){
                                            if(lens_words[p].key == len2 AND lens_words[p].value != 1){
                                                is_multi2 = 1;
                                                break;
                                            }
                                        }
                                        if(is_multi2 AND temp2->word[k] == temp->word[k]){
                                            letter_exist = 1;
                                            break;
                                        }
                                    }
                                    temp2 = temp2->next;
                                }
                                if(!letter_exist){
                                    temp1 = head1;
                                    while(temp1 != NULL){
                                        int len3 = strlen(temp1->word);
                                        if(len3 == len_word){ // ← тільки слова такої ж довжини
                                            int is_multi3 = 0;
                                            for(int u=0; u<unique_count2; u++){
                                                if(lens_words[u].key == len3 AND lens_words[u].value != 1){
                                                    is_multi3 = 1;
                                                    break;
                                                }
                                            }
                                            if(is_multi3 AND temp1->word[k] == roman_dict[i].value){
                                                for(int h=0; h<len_word; h++){
                                                    for(int g=0; g<unique_count; g++){
                                                        if(roman_dict[g].key == temp->word[h] AND roman_dict[g].value == ' '){
                                                            roman_dict[g].value = temp1->word[h];
                                                            changed = 1;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        temp1 = temp1->next;
                                    }
                                }
                                if(letter_exist) break;
                            }
                        }
                    }
                    if(letter_exist) break;
                    temp = temp->next;
                }
            }
        }
    }

    // Вивід розшифрованого тексту
    printf("\nDecrypted: ");
    temp1 = head1;
    while(temp1 != NULL){
        int len = strlen(temp1->word);
        for(int j=0; j<len; j++){
            int found = 0;
            for(int k=0; k<unique_count; k++){
                if(roman_dict[k].value == temp1->word[j]){
                    printf("%c", roman_dict[k].key);
                    found = 1;
                    break;
                }
            }
            if(!found) printf("*");
        }
        printf(" ");
        temp1 = temp1->next;
    }
    printf("\n");

    printf("%d\n", unique_count2);

    for(int i=0; i<unique_count; i++){
        printf("%c %c\n", roman_dict[i].key, roman_dict[i].value);
    }
    printf("lens words\n");
    for(int i=0; i<unique_count2; i++){
        printf("%d %d\n", lens_words[i].key, lens_words[i].value);
        
    }

    // Очищення пам'яті
    temp = head;
    while (temp != NULL) {
        Word* toDelete = temp;
        temp = temp->next;
        free(toDelete);
    }
    temp1 = head1;
    while (temp1 != NULL) {
        Word* toDelete = temp1;
        temp1 = temp1->next;
        free(toDelete);
    }
    return 0;
}