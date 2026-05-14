#include <stdio.h>
#include <string.h>


// Initialisasi Fungsi Umum
void Replace(char text[], char before, char after);

// Initialisasi Fungsi
void ngecekFileDatabase(char DATABASE_DIR[]);
void readFiles(char DATABASE_DIR[]);
void appendFiles(char DATABASE_DIR[], char text[]);
void deleteFiles(char DATABASE_DIR[], int index);
void updateFiles(char DATABASE_DIR[], int index, char text[]);


// Main
int main(){
    char DATABASE_DIR[10] = "data.txt";
    int run = 1;
    ngecekFileDatabase(DATABASE_DIR);


    while(run){
        int userInput = 0;

        printf("[1] Read Files\n");
        printf("[2] ADD Files\n");
        printf("[3] Update Files\n");
        printf("[4] Delete Files\n");
        printf("[5] Quit\n");
        printf("Choose one index: ");
        scanf("%d",&userInput);

        switch (userInput)
        {
        case 1:
            readFiles(DATABASE_DIR);
            break;
        case 2:
            getchar();
            char nama[25] = "";
            int tgl_lahir = 0;
            int thn_lahir = 0;
            printf("===============ADD===========\n");
            printf("Masukkan Nama: ");
            fgets(nama,sizeof(nama),stdin);
            nama[strlen(nama)-1] = '\0';
            printf("Masukkan Tgl Lahir: ");
            scanf("%d",&tgl_lahir);
            printf("Masukkan Tahun Lahir: ");
            scanf("%d", &thn_lahir);

            char text[1024] = "";
            snprintf(text,sizeof(text),"%s,%d,%d",nama,tgl_lahir,thn_lahir);
            printf("%s\n",text);
            appendFiles(DATABASE_DIR,text);
            printf("\n===============ADD===========\n\n");
            break;
        case 3:
            readFiles(DATABASE_DIR);
            char nama2[25] = "";
            int tgl_lahir2 = 0;
            int thn_lahir2 = 0;
            int index = 0;
            printf("===============UPDATE===========\n");
            printf("Masukkan Index: ");
            scanf("%d",&index);
            getchar();
            printf("Masukkan Nama: ");
            fgets(nama2,sizeof(nama2),stdin);
            nama2[strlen(nama2)-1] = '\0';
            printf("Masukkan Tgl Lahir: ");
            scanf("%d",&tgl_lahir2);
            printf("Masukkan Tahun Lahir: ");
            scanf("%d", &thn_lahir2);

            char text2[1024] = "";
            snprintf(text2,sizeof(text2),"%s,%d,%d",nama2,tgl_lahir2,thn_lahir2);
            printf("%s\n",text2);
            updateFiles(DATABASE_DIR,index,text2);
            printf("\n===============UPDATE===========\n\n");
            break;
        case 4:
            readFiles(DATABASE_DIR);
            int idx = 0;
            printf("===============DELETE===========\n");
            printf("Masukkan Index : ");
            scanf("%d", &idx);
            deleteFiles(DATABASE_DIR,idx);
            printf("\n===============DELETE===========\n\n");
            break;
        case 5:
            printf("Aplikasi selesai.");
            run = 0;
            break;
        
        default:
            printf("Please insert a valid input.");
            break;
        }

    }

    return 0;
}

// Definisi Fungsi Umum

void Replace(char text[], char before, char after){
    if (text == NULL) return;

    int length = strlen(text);

    for (int i = 0; i < length; i++){
        if (text[i] == before){
            text[i] = after;
        }
    }
}

// Definisi Fungsi



void ngecekFileDatabase(char DATABASE_DIR[]){
    FILE *open = fopen(DATABASE_DIR,"r");

    if (open != NULL){
        printf("Database ditemukan.\n");
        fclose(open);
    }else{
        printf("Database tidak ditemukan.\n");
        printf("Membuat database baru dengan nama %s.\n",DATABASE_DIR);

        FILE *write = fopen(DATABASE_DIR,"w");
        fclose(write);
    }
}

void readFiles(char DATABASE_DIR[]){
    char buffer[25]="";
    int increment = 0;
    printf("=============READ==============\n");
    
    FILE *open = fopen(DATABASE_DIR,"r");
    while (fgets(buffer,sizeof(buffer),open) != NULL){
        Replace(buffer,',','|');
        printf("[%d] : ",increment);
        printf("%s",buffer);
        increment++;
    } 
    fclose(open);
    printf("\n=============READ==============\n\n");
}

void appendFiles(char DATABASE_DIR[], char text[]){
    FILE *write = fopen(DATABASE_DIR,"a");
    fprintf(write,"%s\n",text);
    fclose(write);
}

void deleteFiles(char DATABASE_DIR[], int index){
    char BACKUP_DIR[14] = "data-bkp.txt";
    char BUFFER[1024] = "";
    char TRASH[1024] = "";
    int increment = 0;
    
    FILE *openBACKUP = fopen(BACKUP_DIR,"w");
    fprintf(openBACKUP,"%s","");
    fclose(openBACKUP);

    FILE *open1 = fopen(DATABASE_DIR,"r");
    FILE *write1 = fopen(BACKUP_DIR,"a");
    while(fgets(BUFFER,sizeof(BUFFER),open1)){
        if (increment == index){
            fprintf(write1,"%s",TRASH);
        }else{
            fprintf(write1,"%s",BUFFER);
        }
        increment++;
    }
    fclose(open1);
    fclose(write1);

    FILE *write2 = fopen(DATABASE_DIR,"w");
    fprintf(write2,"%s","");
    fclose(write2);

    FILE *open3 = fopen(BACKUP_DIR,"r");
    FILE *write3 = fopen(DATABASE_DIR,"a");
    while(fgets(BUFFER,sizeof(BUFFER),open3) != NULL){
        fprintf(write3,"%s",BUFFER);
    }
    fclose(open3);
    fclose(write3);
}
void updateFiles(char DATABASE_DIR[], int index, char text[]){
    char BACKUP_DIR[14] = "data-bkp.txt";
    char BUFFER[1024] = "";
    char TRASH[1024] = "";
    int increment = 0;
    
    FILE *openBACKUP = fopen(BACKUP_DIR,"w");
    fprintf(openBACKUP,"%s","");
    fclose(openBACKUP);

    FILE *open1 = fopen(DATABASE_DIR,"r");
    FILE *write1 = fopen(BACKUP_DIR,"a");
    while(fgets(BUFFER,sizeof(BUFFER),open1)){
        if (increment == index){
            fprintf(write1,"%s\n",text);
            fprintf(write1,"%s",TRASH);
        }else{
            fprintf(write1,"%s",BUFFER);
        }
        increment++;
    }
    fclose(open1);
    fclose(write1);

    FILE *write2 = fopen(DATABASE_DIR,"w");
    fprintf(write2,"%s","");
    fclose(write2);

    FILE *open3 = fopen(BACKUP_DIR,"r");
    FILE *write3 = fopen(DATABASE_DIR,"a");
    while(fgets(BUFFER,sizeof(BUFFER),open3) != NULL){
        fprintf(write3,"%s",BUFFER);
    }
    fclose(open3);
    fclose(write3);
}