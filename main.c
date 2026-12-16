#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define MAX_CERCEVE 8
#define MAX_ISTEK 60

int sayilariOku(int sayilar[]) {
    int c, sayi = -1, adet = 0;
    int hatali = 0;

    while ((c = getchar()) != EOF) {
        if (hatali && c != '\n')
            continue;
        if (c >= '0' && c <= '9') {
            if (sayi == -1)
                sayi = 0;
            sayi = sayi * 10 + (c - '0');
            if (sayi > 99)
                hatali = 1;
        } else if (c == ' ' || c == '\t' || c == '\n') {
            if (sayi != -1) {
                if (adet == MAX_ISTEK)
                    hatali = 1;
                else
                    sayilar[adet++] = sayi;
                sayi = -1;
            }
        } else {
            hatali = 1;
        }

        if (c == '\n')
            return hatali ? -1 : adet;
    }
    return -1;
}

int bul(int bellek[], int n, int sayfa) {
    for (int i = 0; i < n; i++) {
        if (bellek[i] == sayfa)
            return i;
    }
    return -1;
}

int optimal(int bellek[], int n, int sayfalar[], int adet, int adim) {
    int secilen = 0, enGec = -1;
    for (int i = 0; i < n; i++) {
        int j = adim + 1;
        while (j < adet && sayfalar[j] != bellek[i])
            j++;
        if (j > enGec) {
            enGec = j;
            secilen = i;
        }
    }
    return secilen;
}

void yazdir(int bellek[], int n, int hata) {
    for (int i = 0; i < n; i++) {
        if (bellek[i] == -1)
            printf("  -");
        else
            printf("%3d", bellek[i]);
    }
    printf(" %c    ", hata ? '*' : ' ');
}

void simulasyon(int sayfalar[], int adet, int n) {
    int fifo[MAX_CERCEVE], lru[MAX_CERCEVE], opt[MAX_CERCEVE];
    int sonKullanim[MAX_CERCEVE];
    int sira = 0, fifoHata = 0, lruHata = 0, optHata = 0;
    int genislik = 3 * n + 6;

    for (int i = 0; i < n; i++) {
        fifo[i] = lru[i] = opt[i] = -1;
        sonKullanim[i] = -1;
    }

    printf("\nAdım  Sayfa    %-*s%-*sOptimal\n", genislik, "FIFO", genislik, "LRU");
    for (int i = 0; i < 10 + 3 * genislik; i++)
        printf("-");
    printf("\n");

    for (int i = 0; i < adet; i++) {
        int sayfa = sayfalar[i];
        printf("%3d%7d   ", i + 1, sayfa);

        int hata = bul(fifo, n, sayfa) == -1;
        if (hata) {
            fifo[sira] = sayfa;
            sira = (sira + 1) % n;
            fifoHata++;
        }
        yazdir(fifo, n, hata);

        int yer = bul(lru, n, sayfa);
        hata = yer == -1;
        if (hata) {
            yer = 0;
            for (int j = 1; j < n; j++) {
                if (sonKullanim[j] < sonKullanim[yer])
                    yer = j;
            }
            lru[yer] = sayfa;
            lruHata++;
        }
        sonKullanim[yer] = i;
        yazdir(lru, n, hata);

        hata = bul(opt, n, sayfa) == -1;
        if (hata) {
            yer = bul(opt, n, -1);
            if (yer == -1)
                yer = optimal(opt, n, sayfalar, adet, i);
            opt[yer] = sayfa;
            optHata++;
        }
        yazdir(opt, n, hata);
        printf("\n");
    }

    printf("\n* Sayfa hatası     - Boş çerçeve\n");
    printf("Hata sayıları: FIFO = %d, LRU = %d, Optimal = %d\n", fifoHata, lruHata, optHata);
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    int ornek[] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2};
    int sayfalar[MAX_ISTEK];
    int adet, n;

    printf("Çerçeve sayısı (hazır örnek için Enter): ");
    adet = sayilariOku(sayfalar);
    if (adet == 0) {
        adet = sizeof(ornek) / sizeof(ornek[0]);
        printf("Hazır örnek: 3 çerçeve, %d istek\n", adet);
        simulasyon(ornek, adet, 3);
    } else {
        while (adet != 1 || sayfalar[0] < 1 || sayfalar[0] > MAX_CERCEVE) {
            if (feof(stdin) || ferror(stdin))
                return 1;
            printf("1 ile 8 arasında bir sayı girin: ");
            adet = sayilariOku(sayfalar);
        }
        n = sayfalar[0];

        printf("Sayfa numaralarını boşlukla ayırarak girin: ");
        adet = sayilariOku(sayfalar);
        while (adet < 1) {
            if (feof(stdin) || ferror(stdin))
                return 1;
            printf("0 ile 99 arasında en fazla 60 sayı girin: ");
            adet = sayilariOku(sayfalar);
        }
        simulasyon(sayfalar, adet, n);
    }

    printf("\nÇıkmak için Enter'a basın.");
    getchar();
    return 0;
}
