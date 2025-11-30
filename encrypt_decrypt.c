#include <stdio.h>
#include <stdlib.h>

void encode();   
void decode();   
void viewFile(const char *filename);
void checkChoice();

int main() {
    int option;

    printf("1. Encode File\n");
    printf("2. Decode File\n");
    printf("Choose option: ");
    scanf("%d", &option);

    if(option == 1){
        printf("Starting Encoding...\n");
        encode();
        printf("Encoding Complete.\n");
    }
    else if(option == 2){
        printf("Starting Decoding...\n");
        decode();
        printf("Decoding Complete.\n");
    }
    else{
        printf("Invalid Choice!\n");
        exit(0);
    }

    checkChoice();  // ask user for viewing encrypted or decrypted file
    printf("Process Complete.\n");
    return 0;
}

/* ---------------- ENCODE FUNCTION ---------------- */
void encode() {
    FILE *fin, *fenc;
    int ch;

    fin = fopen("demo.txt", "r");
    if (fin == NULL) {
        perror("Error opening demo.txt");
        exit(1);
    }

    fenc = fopen("edemo.txt", "w");
    if (fenc == NULL) {
        perror("Error opening edemo.txt");
        fclose(fin);
        exit(1);
    }

    while ((ch = fgetc(fin)) != EOF) {
        fprintf(fenc, "%d ", ch);
    }

    fclose(fin);
    fclose(fenc);
}

/* ---------------- DECODE FUNCTION ---------------- */
void decode() {
    FILE *fenc, *fdec;
    int code;

    fenc = fopen("edemo.txt", "r");
    if (fenc == NULL) {
        perror("Error opening edemo.txt");
        exit(1);
    }

    fdec = fopen("decoded.txt", "w");
    if (fdec == NULL) {
        perror("Error opening decoded.txt");
        fclose(fenc);
        exit(1);
    }

    while (fscanf(fenc, "%d", &code) == 1) {
        fputc((char)code, fdec);
    }

    fclose(fenc);
    fclose(fdec);
}

/* ---------------- VIEW FILE FUNCTION ---------------- */
void viewFile(const char *filename){
    FILE *file = fopen(filename, "r");
    int ch;

    if(file == NULL){
        printf("Cannot open %s\n", filename);
        return;
    }

    printf("\n----- %s CONTENT -----\n", filename);
    while((ch = fgetc(file)) != EOF){
        putchar(ch);  // print file characters in terminal
    }
    printf("\n---------------------\n\n");

    fclose(file);
}

/* ---------------- USER CHOICE FOR VIEWING ---------------- */
void checkChoice(){
    int choice;

    printf("Do you want to view the file?\n");
    printf("1. Encrypted File (edemo.txt)\n");
    printf("2. Decrypted File (decoded.txt)\n");
    printf("3. Exit\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if(choice == 1)
        viewFile("edemo.txt");
    else if(choice == 2)
        viewFile("decoded.txt");
    else if(choice == 3)
        return;
    else
        printf("Invalid choice! Skipping view.\n");
}
