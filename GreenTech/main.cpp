#include <iostream>
#include <string>
#include <limits> // numeric_limits için
#include "AktiviteTurleri.h"
#include "KarbonHesaplayici.h"

using namespace std;

void cinTemizle() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Giriş tamponunu temizler.
}

void ulasimEkle(KarbonHesaplayici& hesap) {
    cout << "\n  Arac turu (araba / otobus / ucak / bisiklet): ";
    string arac; cin >> arac;
    cout << "  Mesafe (km): ";
    double km; 
    if (!(cin >> km)) {
        cout << "  Hatali giris! Lutfen gecerli bir sayi girin.\n";
        cinTemizle();
        return;
    }
    Ulasim* u = new Ulasim(arac, km);
    cout << "  Eklendi: " << *u << "\n"; 
    hesap.ekle(u); // Ownership devredildi, dış tarafta delete YOK
}

void beslenmeEkle(KarbonHesaplayici& hesap) {
    cinTemizle(); // Önceki girdilerden kalan \n karakterini temizler
    cout << "\n  Besin turu (kirmizi et / tavuk / balik / sebze / sut urunleri): ";
    string besin; getline(cin, besin);
    cout << "  Porsiyon sayisi: ";
    int porsiyon; 
    if (!(cin >> porsiyon)) {
        cout << "  Hatali giris! Lutfen gecerli bir sayi girin.\n";
        cinTemizle();
        return;
    }
    Beslenme* b = new Beslenme(besin, porsiyon);
    cout << "  Eklendi: " << *b << "\n";
    hesap.ekle(b);
}

void enerjiEkle(KarbonHesaplayici& hesap) {
    cout << "\n  Kaynak turu (komur / dogalgaz / yenilenebilir / nukleer): ";
    string kaynak; cin >> kaynak;
    cout << "  Tuketim (kWh): ";
    double kwh; 
    if (!(cin >> kwh)) {
        cout << "  Hatali giris! Lutfen gecerli bir sayi girin.\n";
        cinTemizle();
        return;
    }
    Enerji* e = new Enerji(kaynak, kwh);
    cout << "  Eklendi: " << *e << "\n";
    hesap.ekle(e);
}

int main() {
    cout << "==================================================\n";
    cout << "   GREENTECH - KARBON AYAK IZI TAKIPCISI\n";
    cout << "==================================================\n\n";
    cout << "  WHO Guvenli Limit: " << WHO_GUVENLI_YILLIK_LIMIT_KG << " kg CO2/yil\n\n";

    KarbonHesaplayici hesap;
    int secim = -1;

    while (secim != 0) {
        cout << "  1 - Ulasim Aktivitesi Ekle\n";
        cout << "  2 - Beslenme Aktivitesi Ekle\n";
        cout << "  3 - Enerji Aktivitesi Ekle\n";
        cout << "  4 - Raporu Goruntule (onceki ay karsilastirmali)\n";
        cout << "  5 - Kisa Ozet\n";
        cout << "  0 - Cikis\n";
        cout << "  Secim: ";
        
        if (!(cin >> secim)) {
            cout << "  Lutfen gecerli bir rakam giriniz!\n\n";
            cinTemizle();
            continue;
        }

        switch (secim) {
            case 1: ulasimEkle(hesap);   break;
            case 2: beslenmeEkle(hesap); break;
            case 3: enerjiEkle(hesap);   break;
            case 4: {
                cout << "  Gecen ay emisyonunuz (kg, bilmiyorsaniz -1): ";
                double gecenAy; 
                if (!(cin >> gecenAy)) {
                    cout << "  Hatali giris! Varsayilan olarak -1 alindi.\n";
                    cinTemizle();
                    gecenAy = -1.0;
                }
                hesap.raporYaz(gecenAy);
                break;
            }
            case 5:
                cout << "\n  " << hesap << "\n\n";  // KarbonHesaplayici << operatorü
                break;
            case 0: cout << "\n  GreenTech kapatiliyor...\n"; break;
            default: cout << "  Gecersiz secim.\n"; cinTemizle();
        }
    }
    // Scope bitti > ~KarbonHesaplayici() otomatik çağrılıyor.
    return 0;
}