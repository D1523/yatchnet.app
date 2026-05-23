#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void ekrani_temizle() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void baslik_goster() {
    printf("=============================\n");
    printf("      HESAP MAKİNESİ         \n");
    printf("=============================\n");
    printf("  Operatorler: + - * / %%  \n");
    printf("  Cikmak icin: q            \n");
    printf("=============================\n\n");
}

double hesapla(double a, char op, double b, int *hata) {
    *hata = 0;
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0) { *hata = 1; return 0; }
            return a / b;
        case '%':
            if (b == 0) { *hata = 1; return 0; }
            return (int)a % (int)b;
        default:
            *hata = 2;
            return 0;
    }
}

int main() {
    char girdi[256];
    double a, b, sonuc;
    char op;
    int hata;

    baslik_goster();

    while (1) {
        printf("Islem: ");
        if (!fgets(girdi, sizeof(girdi), stdin)) break;

        girdi[strcspn(girdi, "\n")] = '\0';

        if (strcmp(girdi, "q") == 0 || strcmp(girdi, "Q") == 0) {
            printf("Gorusuruz!\n");
            break;
        }

        if (sscanf(girdi, "%lf %c %lf", &a, &op, &b) != 3) {
            printf("Hata: Gecersiz format. Ornek: 5 + 3\n\n");
            continue;
        }

        sonuc = hesapla(a, op, b, &hata);

        if (hata == 1) {
            printf("Hata: Sifira bolme!\n\n");
        } else if (hata == 2) {
            printf("Hata: Bilinmeyen operator '%c'\n\n", op);
        } else {
            if (sonuc == (long long)sonuc)
                printf("= %.0f\n\n", sonuc);
            else
                printf("= %.6g\n\n", sonuc);
        }
    }

    return 0;
}
