#include "TakipSistemi.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

static const int OGRENCI_MIN_NO   = 100;
static const int OGRENCI_MAX_NO   = 999;
static const int DERS_MIN_KOD     = 10;
static const int DERS_MAX_KOD     = 89;
static const int SINIF_MAX_OGR    = 150;

OgrenciDersTakipSistemi::OgrenciDersTakipSistemi(const string& ogrDosya,
                                                 const string& drsDosya,
                                                 const string& ntDosya)
    : ogrenciDosyaAdi(ogrDosya), dersDosyaAdi(drsDosya), notDosyaAdi(ntDosya) {}

// kayit_numarasi = anahtar_degeri - 99 (1 tabanli)
int OgrenciDersTakipSistemi::ogrenciKayitNo(int numara) {
    return numara - 99;
}

// Ders kodu dogrudan kayit numarasi olarak kullanilir (10-89)
int OgrenciDersTakipSistemi::dersKayitNo(int dersKodu) {
    return dersKodu;
}

bool OgrenciDersTakipSistemi::ogrenciOku(int numara, Ogrenci& ogr) const {
    if (numara < OGRENCI_MIN_NO || numara > OGRENCI_MAX_NO) return false;

    ifstream dosya(ogrenciDosyaAdi.c_str(), ios::binary);
    if (!dosya.is_open()) return false;

    streamoff offset = static_cast<streamoff>(ogrenciKayitNo(numara) - 1) * static_cast<streamoff>(sizeof(Ogrenci));
    dosya.seekg(offset, ios::beg);
    Ogrenci gecici;
    if (!dosya.read(reinterpret_cast<char*>(&gecici), sizeof(Ogrenci))) {
        return false;
    }
    if (gecici.numara != numara) return false;

    gecici.adSoyad[sizeof(gecici.adSoyad) - 1] = '\0';
    ogr = gecici;
    return true;
}

bool OgrenciDersTakipSistemi::ogrenciYaz(int numara, const Ogrenci& ogr) const {
    if (numara < OGRENCI_MIN_NO || numara > OGRENCI_MAX_NO) return false;

    fstream dosya(ogrenciDosyaAdi.c_str(), ios::binary | ios::in | ios::out);
    if (!dosya.is_open()) return false;

    streamoff offset = static_cast<streamoff>(ogrenciKayitNo(numara) - 1) * static_cast<streamoff>(sizeof(Ogrenci));
    dosya.seekp(offset, ios::beg);
    dosya.write(reinterpret_cast<const char*>(&ogr), sizeof(Ogrenci));
    return dosya.good();
}

bool OgrenciDersTakipSistemi::dersOku(int dersKodu, Ders& ders) const {
    if (dersKodu < DERS_MIN_KOD || dersKodu > DERS_MAX_KOD) return false;

    ifstream dosya(dersDosyaAdi.c_str(), ios::binary);
    if (!dosya.is_open()) return false;

    streamoff offset = static_cast<streamoff>(dersKayitNo(dersKodu) - 1) * static_cast<streamoff>(sizeof(Ders));
    dosya.seekg(offset, ios::beg);
    Ders gecici;
    if (!dosya.read(reinterpret_cast<char*>(&gecici), sizeof(Ders))) {
        return false;
    }
    if (gecici.kod != dersKodu) return false;

    gecici.ad[sizeof(gecici.ad) - 1] = '\0';
    gecici.ogretimUyesi[sizeof(gecici.ogretimUyesi) - 1] = '\0';
    gecici.derslik[sizeof(gecici.derslik) - 1] = '\0';
    ders = gecici;
    return true;
}

bool OgrenciDersTakipSistemi::dersYaz(int dersKodu, const Ders& ders) const {
    if (dersKodu < DERS_MIN_KOD || dersKodu > DERS_MAX_KOD) return false;

    fstream dosya(dersDosyaAdi.c_str(), ios::binary | ios::in | ios::out);
    if (!dosya.is_open()) return false;

    streamoff offset = static_cast<streamoff>(dersKayitNo(dersKodu) - 1) * static_cast<streamoff>(sizeof(Ders));
    dosya.seekp(offset, ios::beg);
    dosya.write(reinterpret_cast<const char*>(&ders), sizeof(Ders));
    return dosya.good();
}

int OgrenciDersTakipSistemi::guvenliIntOku() {
    int deger;
    while (!(cin >> deger)) {
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Gecersiz giris. Lutfen bir tamsayi giriniz: ";
    }
    return deger;
}

int OgrenciDersTakipSistemi::araliktaIntOku(const string& istem, int alt, int ust) {
    int deger;
    while (true) {
        cout << istem;
        deger = guvenliIntOku();
        if (cin.eof()) return alt;
        if (deger >= alt && deger <= ust) return deger;
        cout << "Lutfen " << alt << " ile " << ust << " arasinda bir deger giriniz." << endl;
    }
}

string OgrenciDersTakipSistemi::satirOku(const string& istem) {
    cout << istem;
    string satir;
    getline(cin >> ws, satir);
    return satir;
}

void OgrenciDersTakipSistemi::ogrenciBaslikYazdir() {
    cout << left
         << setw(8)  << "Ogr No"
         << setw(32) << "Ad Soyad"
         << right
         << setw(5)  << "Sinif"
         << setw(11) << "Kredi Say"
         << setw(9)  << "Not Ort" << endl;
    cout << "------  ------------------------------  -----  ---------  -------" << endl;
}

void OgrenciDersTakipSistemi::ogrenciSatirYazdir(const Ogrenci& ogr) {
    cout << left
         << setw(8)  << ogr.numara
         << setw(32) << ogr.adSoyad
         << right
         << setw(5)  << ogr.sinif
         << setw(11) << ogr.krediSayisi
         << setw(9)  << fixed << setprecision(2) << ogr.notOrtalamasi << endl;
}

void OgrenciDersTakipSistemi::dersBaslikYazdir() {
    cout << left
         << setw(11) << "Ders Kodu"
         << setw(27) << "Ders Adi"
         << setw(7)  << "Kredi"
         << setw(32) << "Ogretim Uyesi"
         << setw(20) << "Derslik" << endl;
    cout << "---------  -------------------------  -----  ------------------------------  --------------------" << endl;
}

void OgrenciDersTakipSistemi::dersSatirYazdir(const Ders& ders) {
    cout << left
         << setw(11) << ders.kod
         << setw(27) << ders.ad
         << setw(7)  << ders.kredi
         << setw(32) << ders.ogretimUyesi
         << setw(20) << ders.derslik << endl;
}

// =========================================================================
// 1) Bir ogrencinin bilgilerinin listelenmesi
// =========================================================================
void OgrenciDersTakipSistemi::ogrenciBilgisiListele() const {
    int numara = araliktaIntOku("Ogrenci numarasi (100-999): ", OGRENCI_MIN_NO, OGRENCI_MAX_NO);
    Ogrenci ogr;
    if (!ogrenciOku(numara, ogr)) {
        cout << numara << " numarali ogrenci bulunamadi." << endl;
        return;
    }
    cout << endl;
    ogrenciBaslikYazdir();
    ogrenciSatirYazdir(ogr);
}

// =========================================================================
// 2) Bir ogrencinin bilgilerinin ve bu donem aldigi derslerin listelenmesi
// =========================================================================
void OgrenciDersTakipSistemi::ogrenciVeDersleriniListele() const {
    int numara = araliktaIntOku("Ogrenci numarasi (100-999): ", OGRENCI_MIN_NO, OGRENCI_MAX_NO);
    Ogrenci ogr;
    if (!ogrenciOku(numara, ogr)) {
        cout << numara << " numarali ogrenci bulunamadi." << endl;
        return;
    }

    cout << endl;
    ogrenciBaslikYazdir();
    ogrenciSatirYazdir(ogr);

    ifstream notDosya(notDosyaAdi.c_str());
    if (!notDosya.is_open()) {
        cout << "\nNot dosyasi acilamadi: " << notDosyaAdi << endl;
        return;
    }

    cout << "\nBu Donem Aldigi Dersler:" << endl;
    cout << left
         << setw(11) << "Ders Kodu"
         << setw(27) << "Ders Adi"
         << right
         << setw(6)  << "Kredi"
         << setw(7)  << "Notu" << endl;
    cout << "---------  -------------------------  -----  ----" << endl;

    int dKod, oNo, notu;
    int dersSay = 0;
    while (notDosya >> dKod >> oNo >> notu) {
        if (oNo == numara) {
            Ders ders;
            string dersAdi = "(Tanimsiz)";
            int kredi = 0;
            if (dersOku(dKod, ders)) {
                dersAdi = ders.ad;
                kredi = ders.kredi;
            }
            cout << left
                 << setw(11) << dKod
                 << setw(27) << dersAdi
                 << right
                 << setw(5)  << kredi
                 << setw(7)  << notu << endl;
            dersSay++;
        }
    }
    if (dersSay == 0) {
        cout << "Bu donem aldigi ders kaydi bulunmamaktadir." << endl;
    }
}

// =========================================================================
// 3) Bir sinifta okuyan ogrencilerin listelenmesi
// =========================================================================
void OgrenciDersTakipSistemi::sinifOgrencileriniListele() const {
    int hedefSinif = araliktaIntOku("Sinif (1-4): ", 1, 4);

    ifstream dosya(ogrenciDosyaAdi.c_str(), ios::binary);
    if (!dosya.is_open()) {
        cout << "Dosya acilamadi: " << ogrenciDosyaAdi << endl;
        return;
    }

    vector<Ogrenci> liste;
    liste.reserve(SINIF_MAX_OGR);

    for (int i = 0; i <= OGRENCI_MAX_NO - OGRENCI_MIN_NO; ++i) {
        Ogrenci ogr;
        if (!dosya.read(reinterpret_cast<char*>(&ogr), sizeof(Ogrenci))) break;
        if (ogr.numara == i + OGRENCI_MIN_NO && ogr.sinif == hedefSinif) {
            ogr.adSoyad[sizeof(ogr.adSoyad) - 1] = '\0';
            if (static_cast<int>(liste.size()) < SINIF_MAX_OGR) {
                liste.push_back(ogr);
            }
        }
    }

    if (liste.empty()) {
        cout << hedefSinif << ". sinifta kayitli ogrenci bulunamadi." << endl;
        return;
    }

    // Not ortalamasina gore buyukten kucuge, esitse kredi sayisina gore buyukten kucuge sirala
    sort(liste.begin(), liste.end(), [](const Ogrenci& a, const Ogrenci& b) {
        if (a.notOrtalamasi != b.notOrtalamasi)
            return a.notOrtalamasi > b.notOrtalamasi;
        if (a.krediSayisi != b.krediSayisi)
            return a.krediSayisi > b.krediSayisi;
        return a.numara < b.numara;
    });

    cout << endl;
    cout << left
         << setw(9)  << "Sira No"
         << setw(8)  << "Ogr No"
         << setw(32) << "Ad Soyad"
         << right
         << setw(6)  << "Sinif"
         << setw(11) << "Kredi Say"
         << setw(10) << "Not Ort" << endl;
    cout << "-------  ------  ------------------------------  -----  ---------  -------" << endl;

    double toplamOrt = 0.0;
    int altmisAlti = 0;

    for (size_t i = 0; i < liste.size(); ++i) {
        const Ogrenci& o = liste[i];
        cout << left
             << setw(9)  << (i + 1)
             << setw(8)  << o.numara
             << setw(32) << o.adSoyad
             << right
             << setw(5)  << o.sinif
             << setw(11) << o.krediSayisi
             << setw(10) << fixed << setprecision(2) << o.notOrtalamasi << endl;
        toplamOrt += o.notOrtalamasi;
        if (o.notOrtalamasi < 60.0f) altmisAlti++;
    }

    double genelOrt = toplamOrt / static_cast<double>(liste.size());
    double yuzde = (100.0 * altmisAlti) / static_cast<double>(liste.size());

    cout << "\nSinifin genel not ortalamasi: " << fixed << setprecision(2) << genelOrt << endl;
    cout << "Donemlik agirlikli not ortalamasi 60'in altinda olan ogr sayisi ve yuzdesi: "
         << altmisAlti << " (%" << fixed << setprecision(2) << yuzde << ")" << endl;
}

// =========================================================================
// 4) Bolumun bu doneme ait basari istatistiklerinin listelenmesi
// =========================================================================
void OgrenciDersTakipSistemi::bolumBasariIstatistikleri() const {
    ifstream dosya(ogrenciDosyaAdi.c_str(), ios::binary);
    if (!dosya.is_open()) {
        cout << "Dosya acilamadi: " << ogrenciDosyaAdi << endl;
        return;
    }

    // 0: 0-9, 1: 10-19, ..., 8: 80-89, 9: 90-100
    int aralikSayilari[10] = {0};
    int toplamOgr = 0;

    for (int i = 0; i <= OGRENCI_MAX_NO - OGRENCI_MIN_NO; ++i) {
        Ogrenci ogr;
        if (!dosya.read(reinterpret_cast<char*>(&ogr), sizeof(Ogrenci))) break;
        if (ogr.numara == i + OGRENCI_MIN_NO) {
            int idx = static_cast<int>(ogr.notOrtalamasi / 10.0f);
            if (idx < 0) idx = 0;
            if (idx > 9) idx = 9;
            aralikSayilari[idx]++;
            toplamOgr++;
        }
    }

    if (toplamOgr == 0) {
        cout << "Sistemde kayitli ogrenci bulunamadi." << endl;
        return;
    }

    const char* etiketler[10] = {
        "0-9", "10-19", "20-29", "30-39", "40-49",
        "50-59", "60-69", "70-79", "80-89", "90-100"
    };

    cout << endl;
    cout << left  << setw(14) << "Not Araligi"
         << right << setw(15) << "Ogrenci Sayisi"
         << setw(18) << "Ogrenci Yuzdesi" << endl;
    cout << "-----------  --------------  ---------------" << endl;

    for (int i = 9; i >= 0; --i) {
        double yuzde = (100.0 * aralikSayilari[i]) / static_cast<double>(toplamOgr);
        cout << left  << setw(14) << etiketler[i]
             << right << setw(14) << aralikSayilari[i]
             << setw(17) << fixed << setprecision(2) << yuzde << "%" << endl;
    }
}

// =========================================================================
// 5) Bir dersin bilgilerinin listelenmesi
// =========================================================================
void OgrenciDersTakipSistemi::dersBilgisiListele() const {
    int kod = araliktaIntOku("Ders kodu (10-89): ", DERS_MIN_KOD, DERS_MAX_KOD);
    Ders ders;
    if (!dersOku(kod, ders)) {
        cout << kod << " kodlu ders bulunamadi." << endl;
        return;
    }
    cout << endl;
    dersBaslikYazdir();
    dersSatirYazdir(ders);
}

// =========================================================================
// 6) Bir dersin bilgilerinin ve bu donem alan ogrencilerin listelenmesi
// =========================================================================
void OgrenciDersTakipSistemi::dersVeOgrencileriniListele() const {
    int kod = araliktaIntOku("Ders kodu (10-89): ", DERS_MIN_KOD, DERS_MAX_KOD);
    Ders ders;
    if (!dersOku(kod, ders)) {
        cout << kod << " kodlu ders bulunamadi." << endl;
        return;
    }

    cout << endl;
    dersBaslikYazdir();
    dersSatirYazdir(ders);

    ifstream notDosya(notDosyaAdi.c_str());
    if (!notDosya.is_open()) {
        cout << "\nNot dosyasi acilamadi: " << notDosyaAdi << endl;
        return;
    }

    cout << "\nBu Donem Alan Ogrenciler:" << endl;
    cout << left
         << setw(8)  << "Ogr No"
         << setw(32) << "Ad Soyad"
         << right
         << setw(6)  << "Sinif"
         << setw(7)  << "Notu" << endl;
    cout << "------  ------------------------------  -----  ----" << endl;

    int dKod, oNo, notu;
    int alanSayisi = 0;
    int toplamNot = 0;
    int altmisAlti = 0;

    while (notDosya >> dKod >> oNo >> notu) {
        if (dKod == kod) {
            Ogrenci ogr;
            string ad = "(Kayit Yok)";
            int sinif = 0;
            if (ogrenciOku(oNo, ogr)) {
                ad = ogr.adSoyad;
                sinif = ogr.sinif;
            }
            cout << left
                 << setw(8)  << oNo
                 << setw(32) << ad
                 << right
                 << setw(5)  << sinif
                 << setw(7)  << notu << endl;
            alanSayisi++;
            toplamNot += notu;
            if (notu < 60) altmisAlti++;
        }
    }

    if (alanSayisi == 0) {
        cout << "Bu dersi alan ogrenci bulunmamaktadir." << endl;
        return;
    }

    double ort = static_cast<double>(toplamNot) / static_cast<double>(alanSayisi);
    double yuzde = (100.0 * altmisAlti) / static_cast<double>(alanSayisi);

    cout << "\nDersi alan ogrenci sayisi: " << alanSayisi << endl;
    cout << "Dersin genel not ortalamasi: " << fixed << setprecision(2) << ort << endl;
    cout << "Notu 60'in altinda olan ogr sayisi ve yuzdesi: "
         << altmisAlti << " (%" << fixed << setprecision(2) << yuzde << ")" << endl;
}

// =========================================================================
// 7) Bir donemde verilen derslerin bilgilerinin listelenmesi
// =========================================================================
void OgrenciDersTakipSistemi::donemDersleriniListele() const {
    int donem = araliktaIntOku("Donem (1-8): ", 1, 8);
    int baslangic = donem * 10;
    int bitis = baslangic + 9;

    cout << endl;
    dersBaslikYazdir();

    int toplamKredi = 0;
    int dersAdedi = 0;
    for (int kod = baslangic; kod <= bitis; ++kod) {
        Ders ders;
        if (dersOku(kod, ders)) {
            dersSatirYazdir(ders);
            toplamKredi += ders.kredi;
            dersAdedi++;
        }
    }

    if (dersAdedi == 0) {
        cout << donem << ". donemde kayitli ders bulunmamaktadir." << endl;
    }
    cout << "\nDerslerin kredi toplami: " << toplamKredi << endl;
}

// =========================================================================
// 8) Yeni bir ogrencinin eklenmesi
// =========================================================================
void OgrenciDersTakipSistemi::yeniOgrenciEkle() {
    int numara = araliktaIntOku("Yeni ogrenci numarasi (100-999): ", OGRENCI_MIN_NO, OGRENCI_MAX_NO);

    Ogrenci mevcut;
    if (ogrenciOku(numara, mevcut)) {
        cout << numara << " numarali ogrenci zaten kayitli. Ekleme yapilmadi." << endl;
        return;
    }

    Ogrenci yeni;
    yeni.numara = numara;
    string ad = satirOku("Ad Soyad (en fazla 30 karakter): ");
    metinKopyala(yeni.adSoyad, sizeof(yeni.adSoyad), ad);
    yeni.sinif = araliktaIntOku("Sinif (1-4): ", 1, 4);
    yeni.krediSayisi = 0;
    yeni.notOrtalamasi = 0.0f;

    if (ogrenciYaz(numara, yeni)) {
        cout << "[+] " << numara << " numarali ogrenci eklendi." << endl;
    } else {
        cout << "Hata: ogrenciler.dat dosyasina yazilamadi." << endl;
    }
}

// =========================================================================
// 9) Yeni bir dersin eklenmesi
// =========================================================================
void OgrenciDersTakipSistemi::yeniDersEkle() {
    int donem = araliktaIntOku("Dersin donemi (1-8): ", 1, 8);
    int baslangic = donem * 10;
    int bitis = baslangic + 9;

    int bosKod = 0;
    for (int kod = baslangic; kod <= bitis; ++kod) {
        Ders mevcut;
        if (!dersOku(kod, mevcut)) {
            bosKod = kod;
            break;
        }
    }

    if (bosKod == 0) {
        cout << donem << ". donemde bos ders kodu kalmamistir (en fazla 10 ders)." << endl;
        return;
    }

    cout << "Belirlenen ders kodu: " << bosKod << endl;

    Ders yeni;
    yeni.kod = bosKod;
    string ad = satirOku("Ders Adi (en fazla 25 karakter): ");
    metinKopyala(yeni.ad, sizeof(yeni.ad), ad);
    yeni.kredi = araliktaIntOku("Kredisi (1-15): ", 1, 15);
    string hoca = satirOku("Ogretim Uyesi (en fazla 30 karakter): ");
    metinKopyala(yeni.ogretimUyesi, sizeof(yeni.ogretimUyesi), hoca);
    string derslik = satirOku("Derslik Adi (en fazla 20 karakter): ");
    metinKopyala(yeni.derslik, sizeof(yeni.derslik), derslik);

    if (dersYaz(bosKod, yeni)) {
        cout << "[+] " << bosKod << " kodlu ders eklendi." << endl;
    } else {
        cout << "Hata: dersler.dat dosyasina yazilamadi." << endl;
    }
}

// =========================================================================
// 10) Bir dersin ogretim uyesinin ve dersliginin degistirilmesi
// =========================================================================
void OgrenciDersTakipSistemi::dersOgretimUyesiVeDerslikDegistir() {
    int kod = araliktaIntOku("Guncellenecek dersin kodu (10-89): ", DERS_MIN_KOD, DERS_MAX_KOD);
    Ders ders;
    if (!dersOku(kod, ders)) {
        cout << kod << " kodlu ders bulunamadi." << endl;
        return;
    }

    cout << "Mevcut Ogretim Uyesi: " << ders.ogretimUyesi
         << " | Mevcut Derslik: " << ders.derslik << endl;

    string yeniHoca = satirOku("Yeni Ogretim Uyesi: ");
    string yeniDerslik = satirOku("Yeni Derslik: ");
    metinKopyala(ders.ogretimUyesi, sizeof(ders.ogretimUyesi), yeniHoca);
    metinKopyala(ders.derslik, sizeof(ders.derslik), yeniDerslik);

    if (dersYaz(kod, ders)) {
        cout << "[+] " << kod << " kodlu ders guncellendi." << endl;
    } else {
        cout << "Hata: dersler.dat guncellenemedi." << endl;
    }
}

// =========================================================================
// 11) Bir dersi alan ogrencilerin notlarinin girilmesi
// =========================================================================
void OgrenciDersTakipSistemi::dersNotlariniGir() {
    int kod = araliktaIntOku("Not girilecek dersin kodu (10-89): ", DERS_MIN_KOD, DERS_MAX_KOD);
    Ders ders;
    if (!dersOku(kod, ders)) {
        cout << kod << " kodlu ders bulunamadi." << endl;
        return;
    }

    cout << "Secilen Ders: " << ders.kod << " - " << ders.ad
         << " (Kredi: " << ders.kredi << ")" << endl;

    char devam = 'E';
    while (devam == 'E' || devam == 'e') {
        int numara = araliktaIntOku("Ogrenci numarasi (100-999): ", OGRENCI_MIN_NO, OGRENCI_MAX_NO);
        Ogrenci ogr;
        if (!ogrenciOku(numara, ogr)) {
            cout << numara << " numarali ogrenci bulunamadi." << endl;
        } else {
            int notu = araliktaIntOku("Ogrencinin notu (0-100): ", 0, 100);

            // notlar.txt sonuna ekle
            ofstream notDosya(notDosyaAdi.c_str(), ios::app);
            if (!notDosya.is_open()) {
                cout << "Hata: " << notDosyaAdi << " dosyasina yazilamadi." << endl;
                return;
            }
            notDosya << kod << " " << numara << " " << notu << "\n";
            notDosya.close();

            // Donemlik kredi sayisi ve agirlikli not ortalamasini guncelle
            double eskiToplam = static_cast<double>(ogr.notOrtalamasi) * ogr.krediSayisi;
            int yeniKredi = ogr.krediSayisi + ders.kredi;
            double yeniOrt = (yeniKredi > 0)
                ? (eskiToplam + static_cast<double>(notu) * ders.kredi) / yeniKredi
                : 0.0;

            ogr.krediSayisi = yeniKredi;
            ogr.notOrtalamasi = static_cast<float>(yeniOrt);

            if (ogrenciYaz(numara, ogr)) {
                cout << "[+] Not kaydedildi. Guncel Kredi: " << ogr.krediSayisi
                     << ", Guncel Ort: " << fixed << setprecision(2) << ogr.notOrtalamasi << endl;
            } else {
                cout << "Hata: ogrenciler.dat guncellenemedi." << endl;
            }
        }

        cout << "Baska ogrenci var mi? (E/H): ";
        if (!(cin >> devam)) break;
    }
}

// =========================================================================
// 12) Bir ogrencinin kaydinin silinmesi
// =========================================================================
void OgrenciDersTakipSistemi::ogrenciKaydiSil() {
    int numara = araliktaIntOku("Silinecek ogrencinin numarasi (100-999): ", OGRENCI_MIN_NO, OGRENCI_MAX_NO);
    Ogrenci ogr;
    if (!ogrenciOku(numara, ogr)) {
        cout << numara << " numarali ogrenci bulunamadi." << endl;
        return;
    }

    // ogrenciler.dat icindeki kaydi bos kayitla (numara = 0) sifirla
    Ogrenci bosKayit;
    if (!ogrenciYaz(numara, bosKayit)) {
        cout << "Hata: ogrenciler.dat guncellenemedi." << endl;
        return;
    }

    // notlar.txt dosyasindan ogrencinin tum ders kayitlarini cikar
    ifstream giris(notDosyaAdi.c_str());
    vector<NotKaydi> kalanlar;
    int silinenNot = 0;

    if (giris.is_open()) {
        NotKaydi nk;
        while (giris >> nk.dersKod >> nk.ogrenciNumara >> nk.notu) {
            if (nk.ogrenciNumara == numara) {
                silinenNot++;
            } else {
                kalanlar.push_back(nk);
            }
        }
        giris.close();

        ofstream cikis(notDosyaAdi.c_str(), ios::trunc);
        for (size_t i = 0; i < kalanlar.size(); ++i) {
            cikis << kalanlar[i].dersKod << " "
                  << kalanlar[i].ogrenciNumara << " "
                  << kalanlar[i].notu << "\n";
        }
    }

    cout << "[+] " << numara << " numarali ogrenci kaydi ve "
         << silinenNot << " adet ders notu silindi." << endl;
}

// =========================================================================
// Ana Menu
// =========================================================================
void OgrenciDersTakipSistemi::menuCalistir() {
    int secim = 0;
    do {
        cout << "\n================ OGRENCI - DERS TAKIP SISTEMI ================" << endl;
        cout << " 1. Bir ogrencinin bilgilerinin listelenmesi" << endl;
        cout << " 2. Bir ogrencinin bilgileri ve bu donem aldigi dersler" << endl;
        cout << " 3. Bir sinifta okuyan ogrencilerin listelenmesi" << endl;
        cout << " 4. Bolumun bu doneme ait basari istatistikleri" << endl;
        cout << " 5. Bir dersin bilgilerinin listelenmesi" << endl;
        cout << " 6. Bir dersin bilgileri ve bu donem alan ogrenciler" << endl;
        cout << " 7. Bir donemde verilen derslerin listelenmesi" << endl;
        cout << " 8. Yeni bir ogrencinin eklenmesi" << endl;
        cout << " 9. Yeni bir dersin eklenmesi" << endl;
        cout << "10. Bir dersin ogretim uyesi ve dersliginin degistirilmesi" << endl;
        cout << "11. Bir dersi alan ogrencilerin notlarinin girilmesi" << endl;
        cout << "12. Bir ogrencinin kaydinin silinmesi" << endl;
        cout << " 0. Cikis" << endl;
        cout << "==============================================================" << endl;
        cout << "Seciminiz: ";

        secim = guvenliIntOku();
        if (cin.eof()) break;

        switch (secim) {
            case 1:  ogrenciBilgisiListele(); break;
            case 2:  ogrenciVeDersleriniListele(); break;
            case 3:  sinifOgrencileriniListele(); break;
            case 4:  bolumBasariIstatistikleri(); break;
            case 5:  dersBilgisiListele(); break;
            case 6:  dersVeOgrencileriniListele(); break;
            case 7:  donemDersleriniListele(); break;
            case 8:  yeniOgrenciEkle(); break;
            case 9:  yeniDersEkle(); break;
            case 10: dersOgretimUyesiVeDerslikDegistir(); break;
            case 11: dersNotlariniGir(); break;
            case 12: ogrenciKaydiSil(); break;
            case 0:  cout << "Programdan cikiliyor..." << endl; break;
            default: cout << "Gecersiz secim! Lutfen 0-12 arasinda bir deger giriniz." << endl; break;
        }
    } while (secim != 0);
}
