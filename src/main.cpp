/******************************************************************
 * Ders      : Nesneye Yonelik Programlama
 * Proje Adi : Ogrenci-Ders Takip Sistemi
 * Grup No   : 230710077 - 230710019 - 230710021 - 230710041
 ******************************************************************/

#include "TakipSistemi.h"

int main() {
    OgrenciDersTakipSistemi sistem("ogrenciler.dat", "dersler.dat", "notlar.txt");
    sistem.menuCalistir();
    return 0;
}
