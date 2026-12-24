# Öğrenci-Ders Takip Sistemi (C++ Doğrudan Erişimli Dosya Uygulaması)

Atatürk Üniversitesi Mühendislik Fakültesi — Yazılım Mühendisliği  
**Ders:** Nesneye Yönelik Programlama  
**Grup Üyeleri (Öğrenci No):** `230710077`, `230710019`, `230710021`, `230710041`  
**Teknoloji:** C++11 (Standart Kütüphane / STL, harici bağımlılık yok)

Bir lisans programındaki öğrencilerin, dönem derslerinin ve dönemlik notlarının **doğrudan erişimli ikili dosyalar** (`ogrenciler.dat`, `dersler.dat`) ve **sıradan erişimli metin dosyası** (`notlar.txt`) üzerinde takip edilmesini sağlayan konsol tabanlı C++ uygulamasıdır.

---

## Dosya Yapıları ve Doğrudan Erişim Formülleri

| Dosya | Erişim Türü | Kayıt Boyutu | Anahtar & Adresleme |
| :--- | :--- | :---: | :--- |
| `ogrenciler.dat` | Doğrudan Erişim (Binary) | 48 bayt | `numara` (100–999), `kayit_no = numara - 99`, ofset `(numara - 100) * 48` |
| `dersler.dat` | Doğrudan Erişim (Binary) | 88 bayt | `kod` (10–89), ofset `(kod - 1) * 88` |
| `notlar.txt` | Sıradan Erişim (Text) | Değişken | Satır biçimi: `dersKod ogrenciNumara notu` |

---

## Özellikler (12 Menü İşlemi)

1. **Bir öğrencinin bilgilerinin listelenmesi** — Doğrudan erişimle `O(1)` sürede okuma ve formatlı tablo çıktısı.
2. **Bir öğrencinin bilgileri ve bu dönem aldığı dersler** — `ogrenciler.dat`, `notlar.txt` ve `dersler.dat` ilişkilendirmesi.
3. **Bir sınıfta okuyan öğrencilerin listelenmesi** — Not ortalamasına göre azalan (eşitse krediye göre azalan) sıralama, sınıf ortalaması ve 60 altı istatistiği.
4. **Bölümün başarı istatistikleri** — `90-100`, `80-89`, ..., `0-9` not aralıklarına göre öğrenci sayısı ve yüzdesi.
5. **Bir dersin bilgilerinin listelenmesi** — Ders koduna göre doğrudan erişimle listeleme.
6. **Bir dersin bilgileri ve bu dönem alan öğrenciler** — Öğrenci listesi, ders ortalaması ve 60 altı oranı.
7. **Bir dönemde verilen derslerin listelenmesi** — Yalnızca ilgili dönemin 10 kaydını (`donem*10`..`donem*10+9`) tarayarak kredi toplamı hesaplama.
8. **Yeni bir öğrencinin eklenmesi** — Çakışma kontrolü ile ekleme (`krediSayisi = 0`, `notOrtalamasi = 0.00` otomatik).
9. **Yeni bir dersin eklenmesi** — Seçilen dönemdeki ilk boş ders kodunu otomatik belirleme ve kayıt.
10. **Ders öğretim üyesi ve derslik güncelleme** — Doğrudan erişimle yerinde güncelleme.
11. **Dersi alan öğrencilerin notlarının girilmesi** — `notlar.txt` sonuna ekleme ve öğrencinin dönemlik kredi + ağırlıklı not ortalamasını anlık güncelleme.
12. **Bir öğrencinin kaydının silinmesi** — `ogrenciler.dat` kaydını sıfırlama (`numara = 0`) ve `notlar.txt` içindeki tüm notlarını temizleme.

---

## Kurulum ve Çalıştırma

Program veri dosyalarını (`ogrenciler.dat`, `dersler.dat`, `notlar.txt`) çalışma dizininden okuduğu için derleme ve çalıştırma işlemlerini **proje kök klasöründe** yapınız.

### Windows (PowerShell + MinGW / g++)
```powershell
g++ -std=c++11 -Wall -Wextra src/main.cpp src/TakipSistemi.cpp -o takip.exe
.	akip.exe
```

### Linux / macOS
```bash
make
./takip
```

---

## Proje Klasör Yapısı

```text
ogrenci-ders-takip-sistemi/
├── README.md
├── Makefile
├── .gitignore
├── ogrenciler.dat                         # Doğrudan erişimli öğrenci kayıtları (900 slot × 48 bayt)
├── dersler.dat                            # Doğrudan erişimli ders kayıtları (89 slot × 88 bayt)
├── notlar.txt                             # Sıradan erişimli dönem not kayıtları
├── docs/
│   ├── Ogrenci_Ders_Takip_Raporu.pdf      # Analiz, Tasarım, Programcı ve Kullanıcı Kataloğu
│   ├── Ogrenci_Ders_Takip_Raporu.docx     # Düzenlenebilir Word sürümü
│   └── Proje_Yonergesi.docx               # Orijinal ders proje yönergesi
└── src/
    ├── main.cpp                           # Uygulama giriş noktası
    ├── Modeller.h                         # Ogrenci, Ders ve NotKaydi veri yapıları
    ├── TakipSistemi.h                     # OgrenciDersTakipSistemi sınıf deklarasyonu
    └── TakipSistemi.cpp                   # Tüm doğrudan erişim, sıralama, istatistik ve CRUD metotları
```

---

## Rapor ve Dokümantasyon

Projenin analiz, altprogram tasarımları, algoritmalar, programcı kataloğu ve örnek ekran çıktılarıyla kullanıcı kataloğunu içeren kapsamlı rapor [`docs/Ogrenci_Ders_Takip_Raporu.pdf`](docs/Ogrenci_Ders_Takip_Raporu.pdf) dosyasında yer almaktadır.
