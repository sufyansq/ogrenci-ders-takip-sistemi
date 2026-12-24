#ifndef TAKIPSISTEMI_H
#define TAKIPSISTEMI_H

#include <string>
#include "Modeller.h"

class OgrenciDersTakipSistemi {
private:
    std::string ogrenciDosyaAdi;
    std::string dersDosyaAdi;
    std::string notDosyaAdi;

    // Dogrudan erisim adresleme yardimcilari
    static int ogrenciKayitNo(int numara);
    static int dersKayitNo(int dersKodu);

    // Dogrudan dosya okuma / yazma altprogramlari (global degisken yok)
    bool ogrenciOku(int numara, Ogrenci& ogr) const;
    bool ogrenciYaz(int numara, const Ogrenci& ogr) const;
    bool dersOku(int dersKodu, Ders& ders) const;
    bool dersYaz(int dersKodu, const Ders& ders) const;

    // Girdi okuma ve tablo yazdirma yardimcilari
    static int         guvenliIntOku();
    static int         araliktaIntOku(const std::string& istem, int alt, int ust);
    static std::string satirOku(const std::string& istem);
    static void        ogrenciBaslikYazdir();
    static void        ogrenciSatirYazdir(const Ogrenci& ogr);
    static void        dersBaslikYazdir();
    static void        dersSatirYazdir(const Ders& ders);

public:
    OgrenciDersTakipSistemi(const std::string& ogrDosya = "ogrenciler.dat",
                            const std::string& drsDosya = "dersler.dat",
                            const std::string& ntDosya  = "notlar.txt");

    // Proje yonergesindeki 12 menü islemi
    void ogrenciBilgisiListele() const;             // 1
    void ogrenciVeDersleriniListele() const;        // 2
    void sinifOgrencileriniListele() const;         // 3
    void bolumBasariIstatistikleri() const;         // 4
    void dersBilgisiListele() const;                // 5
    void dersVeOgrencileriniListele() const;        // 6
    void donemDersleriniListele() const;            // 7
    void yeniOgrenciEkle();                         // 8
    void yeniDersEkle();                            // 9
    void dersOgretimUyesiVeDerslikDegistir();       // 10
    void dersNotlariniGir();                        // 11
    void ogrenciKaydiSil();                         // 12

    void menuCalistir();
};

#endif
