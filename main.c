#include <stdio.h>
#include <stdlib.h>

#define C_SU 4186.0

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    int i;
    *maxIndis = 0;
    *minIndis = 0;

    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

void tutanakBasligi(const char *muhendis, int sicil, const char *deneyAdi) {
    printf("\n============================================\n");
    printf("               DENEY TUTANAGI\n");
    printf("Muhendis : %s\n", muhendis);
    printf("Sicil No : %d\n", sicil);
    printf("Deney    : %s\n", deneyAdi);
    printf("--------------------------------------------\n");
}

int isiMiktariHesapla(const char **malzemeler, const double *c, const char *muhendis, int sicil) {
    double m, dT;
    int i, maxI, minI;

    printf("\nCismin kutlesini giriniz (kg): ");
    scanf("%lf", &m);
    m = (m < 0) ? -m : m;

    printf("Sicaklik degisimini giriniz (C): ");
    scanf("%lf", &dT);

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    for (i = 0; i < 8; i++) {
        *(sonuc + i) = m * (*(c + i)) * dT;
    }

    tutanakBasligi(muhendis, sicil, "1. Isi Miktari Deneyi");
    printf("Girilen Kutle: %.2f kg | Sicaklik Farki: %.2f C\n\n", m, dT);

    for (i = 0; i < 8; i++) {
        printf("%-11s : Q = %.2f J\n", *(malzemeler + i), *(sonuc + i));
    }

    enBuyukEnKucuk(sonuc, 8, &maxI, &minI);
    printf("\nEn yuksek: %s (%.2f J)\n", *(malzemeler + maxI), *(sonuc + maxI));
    printf("En dusuk : %s (%.2f J)\n", *(malzemeler + minI), *(sonuc + minI));

    if (dT < 0) {
        printf("Not: Sicaklik dustugu icin cisim isi verdi.\n");
    } else if (dT > 0) {
        printf("Not: Sicaklik arttigi icin cisim isi aldi.\n");
    } else {
        printf("Not: Sicaklik degismedi, isi alisverisi yok.\n");
    }
    printf("============================================\n");

    free(sonuc);
    return 1;
}

int sicaklikFarki(const char *muhendis, int sicil, const char **malzemeler, const double *c) {
    double Q, m;
    int i, maxI, minI;

    printf("\nCisme verilen isiyi giriniz (J): ");
    scanf("%lf", &Q);

    printf("Cismin kutlesini giriniz (kg): ");
    scanf("%lf", &m);
    m = (m < 0) ? -m : m;

    while (m == 0) {
        printf("Uyari: Kutle sifir olamaz! Tekrar girin: ");
        scanf("%lf", &m);
        m = (m < 0) ? -m : m;
    }

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBasligi(muhendis, sicil, "2. Sicaklik Degisimi Deneyi");
    printf("Girdiler -> Q = %.2f J, m = %.2f kg\n\n", Q, m);

    for (i = 0; i < 8; i++) {
        *(sonuc + i) = Q / (m * (*(c + i)));
        printf("%-11s : dT = %.2f C\n", *(malzemeler + i), *(sonuc + i));
    }

    enBuyukEnKucuk(sonuc, 8, &maxI, &minI);
    printf("\nEn yuksek: %s (%.2f C)\n", *(malzemeler + maxI), *(sonuc + maxI));
    printf("En dusuk : %s (%.2f C)\n", *(malzemeler + minI), *(sonuc + minI));
    printf("Fiziksel yorum: Ozgul isisi dusuk olan malzeme ayni isiyla daha cok isinir.\n");
    printf("============================================\n");

    free(sonuc);
    return 1;
}

int kutleBul(const char **malzemeler, const double *rho, const char *muhendis, int sicil) {
    double V;
    int i, maxI, minI;

    printf("\nNumunenin hacmini giriniz (m^3): ");
    scanf("%lf", &V);
    V = (V < 0) ? -V : V;

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBasligi(muhendis, sicil, "3. Kutle Olcum Deneyi");
    printf("Numune Hacmi: %.4f m^3\n\n", V);

    double *ptr = sonuc;
    for (i = 0; i < 8; i++) {
        *ptr = (*(rho + i)) * V;
        printf("%-11s : m = %.2f kg\n", *(malzemeler + i), *ptr);
        ptr++;
    }

    enBuyukEnKucuk(sonuc, 8, &maxI, &minI);
    printf("\nEn yuksek: %s (%.2f kg)\n", *(malzemeler + maxI), *(sonuc + maxI));
    printf("En dusuk : %s (%.2f kg)\n", *(malzemeler + minI), *(sonuc + minI));
    printf("Sonuc: Ozkutlesi buyuk olan altin en agir, cam ise en hafif cikti.\n");
    printf("============================================\n");

    free(sonuc);
    return 1;
}

int isiSigasiDeneyi(const char **malzemeler, const double *rho, const double *c, const char *muhendis, int sicil) {
    double V, kutle;
    int i, maxI, minI;

    printf("\nNumunenin hacmini giriniz (m^3): ");
    scanf("%lf", &V);
    V = (V < 0) ? -V : V;

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBasligi(muhendis, sicil, "4. Isi Sigasi Deneyi");
    printf("Girdiler -> V = %.4f m^3\n\n", V);

    for (i = 0; i < 8; i++) {
        kutle = (*(rho + i)) * V;
        *(sonuc + i) = kutle * (*(c + i));
        printf("%-11s : C = %.2f J/K\n", *(malzemeler + i), *(sonuc + i));
    }

    printf("\nNot: Isi sigasi cismin sicakligini 1 K artirmak icin gereken isiyi gosterir.\n");
    enBuyukEnKucuk(sonuc, 8, &maxI, &minI);
    printf("En yuksek: %s (%.2f J/K)\n", *(malzemeler + maxI), *(sonuc + maxI));
    printf("En dusuk : %s (%.2f J/K)\n", *(malzemeler + minI), *(sonuc + minI));
    printf("============================================\n");

    free(sonuc);
    return 1;
}

int boyUzamasi(const char *muhendis, int sicil, const char **malzemeler, const double *alpha) {
    double L0, dT, uzamaMetre, sonBoy;
    int i, maxI, minI;

    printf("\nCubugun ilk boyunu giriniz (m): ");
    scanf("%lf", &L0);
    L0 = (L0 < 0) ? -L0 : L0;

    printf("Sicaklik degisimini giriniz (C): ");
    scanf("%lf", &dT);

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBasligi(muhendis, sicil, "5. Boyca Uzama Deneyi");
    printf("Ilk Boy: %.2f m | Sicaklik Degisimi: %.2f C\n\n", L0, dT);

    for (i = 0; i < 8; i++) {
        uzamaMetre = L0 * (*(alpha + i)) * dT;
        *(sonuc + i) = uzamaMetre * 1000.0;
        sonBoy = L0 + uzamaMetre;
        printf("%-11s : dL = %.2f mm | L = %.6f m\n", *(malzemeler + i), *(sonuc + i), sonBoy);
    }

    enBuyukEnKucuk(sonuc, 8, &maxI, &minI);
    printf("\nEn yuksek uzama: %s (%.2f mm)\n", *(malzemeler + maxI), *(sonuc + maxI));
    printf("En dusuk uzama : %s (%.2f mm)\n", *(malzemeler + minI), *(sonuc + minI));
    printf("Fiziksel yorum: Genlesme katsayisi buyuk olan metallerin boyu daha fazla degisir.\n");
    printf("============================================\n");

    free(sonuc);
    return 1;
}

int hacimGenlesme(const char **malzemeler, const double *alpha, const char *muhendis, int sicil) {
    double V0, dT;
    int i, maxI, minI;

    printf("\nCismin ilk hacmini giriniz (m^3): ");
    scanf("%lf", &V0);
    V0 = (V0 < 0) ? -V0 : V0;

    printf("Sicaklik degisimini giriniz (C): ");
    scanf("%lf", &dT);

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    for (i = 0; i < 8; i++) {
        *(sonuc + i) = V0 * (3.0 * (*(alpha + i))) * dT * 1000000.0;
    }

    tutanakBasligi(muhendis, sicil, "6. Hacimce Genlesme Deneyi");
    printf("Girdiler -> V0 = %.4f m^3, dT = %.2f C\n\n", V0, dT);

    for (i = 0; i < 8; i++) {
        printf("%-11s : dV = %.2f cm^3\n", *(malzemeler + i), *(sonuc + i));
    }

    enBuyukEnKucuk(sonuc, 8, &maxI, &minI);
    printf("\nEn yuksek: %s (%.2f cm^3)\n", *(malzemeler + maxI), *(sonuc + maxI));
    printf("En dusuk : %s (%.2f cm^3)\n", *(malzemeler + minI), *(sonuc + minI));
    printf("Sonuc: Katilarda hacim genlesmesi boyca uzama katsayisinin 3 kati oraninda hesaplandi.\n");
    printf("============================================\n");

    free(sonuc);
    return 1;
}

int isiIletim(const char **malzemeler, const double *k, const char *muhendis, int sicil) {
    double A, d, T1, T2;
    int i, maxI, minI;

    printf("\nLevhanin yuzey alanini giriniz (m^2): ");
    scanf("%lf", &A);
    A = (A < 0) ? -A : A;

    printf("Levhanin kalinligini giriniz (m): ");
    scanf("%lf", &d);
    d = (d < 0) ? -d : d;
    while (d == 0) {
        printf("Uyari: Kalinlik sifir olamaz! Tekrar girin: ");
        scanf("%lf", &d);
        d = (d < 0) ? -d : d;
    }

    printf("Sicak tarafin sicakligini giriniz (C): ");
    scanf("%lf", &T1);
    printf("Soguk tarafin sicakligini giriniz (C): ");
    scanf("%lf", &T2);

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBasligi(muhendis, sicil, "7. Isi Iletimi Deneyi");
    printf("Alan: %.2f m^2 | Kalinlik: %.3f m | T1: %.2f C | T2: %.2f C\n\n", A, d, T1, T2);

    for (i = 0; i < 8; i++) {
        *(sonuc + i) = ((*(k + i)) * A * (T1 - T2)) / d;
        printf("%-11s : P = %.2f W\n", *(malzemeler + i), *(sonuc + i));
    }

    printf("\nNot: Iletkenligi yuksek metaller isiyi hizli aktarir, cam ise isi yalitimi saglar.\n");
    enBuyukEnKucuk(sonuc, 8, &maxI, &minI);
    printf("En yuksek: %s (%.2f W)\n", *(malzemeler + maxI), *(sonuc + maxI));
    printf("En dusuk : %s (%.2f W)\n", *(malzemeler + minI), *(sonuc + minI));
    printf("============================================\n");

    free(sonuc);
    return 1;
}

int isiticiSuresi(const char *muhendis, int sicil, const char **malzemeler, const double *c) {
    double m, dT, P, kalanSn;
    int i, maxI, minI, dakika;

    printf("\nCismin kutlesini giriniz (kg): ");
    scanf("%lf", &m);
    m = (m < 0) ? -m : m;

    printf("Istenen sicaklik artisini giriniz (C): ");
    scanf("%lf", &dT);
    while (dT < 0) {
        printf("Uyari: Isitici sogutma yapamaz, negatif girmeyin! Tekrar girin: ");
        scanf("%lf", &dT);
    }

    printf("Isiticinin gucunu giriniz (W): ");
    scanf("%lf", &P);
    P = (P < 0) ? -P : P;
    while (P == 0) {
        printf("Uyari: Isitici gucu sifir olamaz! Tekrar girin: ");
        scanf("%lf", &P);
        P = (P < 0) ? -P : P;
    }

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBasligi(muhendis, sicil, "8. Isitici Suresi Deneyi");
    printf("Girdiler -> m = %.2f kg, dT = %.2f C, P = %.2f W\n\n", m, dT, P);

    for (i = 0; i < 8; i++) {
        *(sonuc + i) = (m * (*(c + i)) * dT) / P;
        dakika = (int)(*(sonuc + i)) / 60;
        kalanSn = *(sonuc + i) - (dakika * 60);
        printf("%-11s : t = %.2f s (%d dk : %.2f sn)\n", *(malzemeler + i), *(sonuc + i), dakika, kalanSn);
    }

    enBuyukEnKucuk(sonuc, 8, &maxI, &minI);
    printf("\nEn uzun sure : %s (%.2f s)\n", *(malzemeler + maxI), *(sonuc + maxI));
    printf("En kisa sure : %s (%.2f s)\n", *(malzemeler + minI), *(sonuc + minI));
    printf("Fiziksel yorum: Ozgul isisi yuksek olan maddeyi isitmak daha uzun surer.\n");
    printf("============================================\n");

    free(sonuc);
    return 1;
}

int isilDenge(const char **malzemeler, const double *c, const char *muhendis, int sicil) {
    double m1, T1, m2, T2, pay, payda;
    int i, maxI, minI;

    printf("\nMalzeme kutlesini giriniz m1 (kg): ");
    scanf("%lf", &m1);
    m1 = (m1 < 0) ? -m1 : m1;

    printf("Suyun kutlesini giriniz m2 (kg): ");
    scanf("%lf", &m2);
    m2 = (m2 < 0) ? -m2 : m2;

    while (m1 + m2 == 0) {
        printf("Uyari: Hem malzeme hem su kutlesi sifir olamaz! Tekrar girin.\n");
        printf("Malzeme kutlesini giriniz m1 (kg): ");
        scanf("%lf", &m1);
        m1 = (m1 < 0) ? -m1 : m1;
        printf("Suyun kutlesini giriniz m2 (kg): ");
        scanf("%lf", &m2);
        m2 = (m2 < 0) ? -m2 : m2;
    }

    printf("Malzemenin ilk sicakligini giriniz T1 (C): ");
    scanf("%lf", &T1);
    printf("Suyun ilk sicakligini giriniz T2 (C): ");
    scanf("%lf", &T2);

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    for (i = 0; i < 8; i++) {
        pay = (m1 * (*(c + i)) * T1) + (m2 * C_SU * T2);
        payda = (m1 * (*(c + i))) + (m2 * C_SU);
        *(sonuc + i) = pay / payda;
    }

    tutanakBasligi(muhendis, sicil, "9. Isil Denge (Kalorimetre) Deneyi");
    printf("Malzeme: %.2f kg (%.2f C) | Su: %.2f kg (%.2f C)\n\n", m1, T1, m2, T2);

    for (i = 0; i < 8; i++) {
        printf("%-11s : T_son = %.2f C\n", *(malzemeler + i), *(sonuc + i));
    }

    if (T1 > T2) {
        printf("\nDurum: malzeme isi verdi, su isi aldi.\n");
    } else if (T2 > T1) {
        printf("\nDurum: su isi verdi, malzeme isi aldi.\n");
    } else {
        printf("\nDurum: isi alisverisi olmadi.\n");
    }
    printf("Sonuc: Suyun ozgul isisi cok buyuk oldugu icin denge sicakligi suya yakin kalir.\n");

    enBuyukEnKucuk(sonuc, 8, &maxI, &minI);
    printf("\nEn yuksek denge sicakligi: %s (%.2f C)\n", *(malzemeler + maxI), *(sonuc + maxI));
    printf("En dusuk denge sicakligi : %s (%.2f C)\n", *(malzemeler + minI), *(sonuc + minI));
    printf("============================================\n");

    free(sonuc);
    return 1;
}

int main() {
    const char *malzemeler[8] = {
        "Aluminyum", "Bakir", "Demir", "Gumus",
        "Altin", "Kursun", "Titanyum", "Cam"
    };
    double ozgul_isi[8]  = {900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0};
    double ozkutle[8]    = {2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0};
    double genlesme[8]   = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    double iletkenlik[8] = {237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0};

    char muhendis[60];
    int sicilNo;
    int secim;
    int deneySayaci = 0;

    printf("=== MALZEME ISIL DENEY SIMULASYONU ===\n");
    printf("Muhendis Adi Soyadi: ");
    scanf(" %59[^\n]", muhendis);

    printf("Laboratuvar Sicil No: ");
    while (scanf("%d", &sicilNo) != 1) {
        printf("Gecersiz sicil no! Sayi giriniz: ");
        while (getchar() != '\n');
    }

    while (1) {
        printf("\n--- DENEY MENUSU ---\n");
        printf("1. Isi Miktari Deneyi\n");
        printf("2. Sicaklik Degisimi Deneyi\n");
        printf("3. Kutle Olcum Deneyi\n");
        printf("4. Isi Sigasi Deneyi\n");
        printf("5. Boyca Uzama Deneyi\n");
        printf("6. Hacimce Genlesme Deneyi\n");
        printf("7. Isi Iletimi Deneyi\n");
        printf("8. Isitici Suresi Deneyi\n");
        printf("9. Isil Denge (Kalorimetre) Deneyi\n");
        printf("0. Cikis\n");
        printf("Seciminiz: ");

        if (scanf("%d", &secim) != 1) {
            printf("Hatali giris! Lutfen 0 ile 9 arasinda bir rakam giriniz.\n");
            while (getchar() != '\n');
            continue;
        }

        if (secim == 0) {
            printf("\nOturum Sonlandiriliyor...\n");
            printf("Muhendis: %s (Sicil: %d)\n", muhendis, sicilNo);
            printf("Bu oturumda toplam %d adet deney gerceklestirildi.\n", deneySayaci);
            break;
        }

        switch (secim) {
            case 1:
                deneySayaci += isiMiktariHesapla(malzemeler, ozgul_isi, muhendis, sicilNo);
                break;
            case 2:
                deneySayaci += sicaklikFarki(muhendis, sicilNo, malzemeler, ozgul_isi);
                break;
            case 3:
                deneySayaci += kutleBul(malzemeler, ozkutle, muhendis, sicilNo);
                break;
            case 4:
                deneySayaci += isiSigasiDeneyi(malzemeler, ozkutle, ozgul_isi, muhendis, sicilNo);
                break;
            case 5:
                deneySayaci += boyUzamasi(muhendis, sicilNo, malzemeler, genlesme);
                break;
            case 6:
                deneySayaci += hacimGenlesme(malzemeler, genlesme, muhendis, sicilNo);
                break;
            case 7:
                deneySayaci += isiIletim(malzemeler, iletkenlik, muhendis, sicilNo);
                break;
            case 8:
                deneySayaci += isiticiSuresi(muhendis, sicilNo, malzemeler, ozgul_isi);
                break;
            case 9:
                deneySayaci += isilDenge(malzemeler, ozgul_isi, muhendis, sicilNo);
                break;
            default:
                printf("Hatali secim yaptiniz! Lutfen 0 ile 9 arasinda bir sayi giriniz.\n");
                break;
        }
    }

    return 0;
}