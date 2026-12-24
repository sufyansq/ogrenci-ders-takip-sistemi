#ifndef MODELLER_H
#define MODELLER_H

#include <cstring>
#include <string>

// ogrenciler.dat dogrudan erisimli ikili dosya kayit yapisi (tam 48 bayt)
// Anahtar: ogrenci numarasi (100-999), kayit_numarasi = numara - 99
// numara == 0 -> bos kayit
struct Ogrenci {
    int   numara;
    char  adSoyad[31];    // en fazla 30 karakter + '\0'
    int   sinif;          // 1-4
    int   krediSayisi;    // donemlik aldigi toplam kredi
    float notOrtalamasi;  // donemlik agirlikli not ortalamasi

    Ogrenci() : numara(0), sinif(0), krediSayisi(0), notOrtalamasi(0.0f) {
        std::memset(adSoyad, 0, sizeof(adSoyad));
    }
};

// dersler.dat dogrudan erisimli ikili dosya kayit yapisi (tam 88 bayt)
// Anahtar: ders kodu (10-89), dogrudan adresleme: (kod - 1) * sizeof(Ders)
// kod == 0 -> bos kayit
struct Ders {
    int  kod;
    char ad[26];            // en fazla 25 karakter + '\0'
    int  kredi;
    char ogretimUyesi[31];  // en fazla 30 karakter + '\0'
    char derslik[21];       // orijinal dersler.dat ikili duzeniyle tam uyumlu (20 karakter + '\0')

    Ders() : kod(0), kredi(0) {
        std::memset(ad, 0, sizeof(ad));
        std::memset(ogretimUyesi, 0, sizeof(ogretimUyesi));
        std::memset(derslik, 0, sizeof(derslik));
    }
};

// notlar.txt siradan erisimli metin dosyasi kayit yapisi
struct NotKaydi {
    int dersKod;
    int ogrenciNumara;
    int notu;
};

static_assert(sizeof(Ogrenci) == 48, "Ogrenci kayit boyutu 48 bayt olmalidir.");
static_assert(sizeof(Ders) == 88, "Ders kayit boyutu 88 bayt olmalidir.");

// Sabit uzunluklu char dizisine guvenli kopyalama (kalan baytlari sifirlar)
inline void metinKopyala(char* hedef, size_t boyut, const std::string& kaynak) {
    std::memset(hedef, 0, boyut);
    if (boyut > 1) {
        std::strncpy(hedef, kaynak.c_str(), boyut - 1);
    }
}

#endif
