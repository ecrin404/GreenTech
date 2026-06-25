#pragma once // Dosyanın birden fazla kez dahil edilmesini önler.
#include <string> // Metinsel (string) ifadeler için
#include <ctime> // Tarih ve saat işlemleri için
#include <iostream>
#include <iomanip> // << operatöründe ondalık hassasiyet için

using namespace std;

// WHO ve bilimsel kaynaklara göre referans değerler
const double WHO_GUVENLI_YILLIK_LIMIT_KG = 2000.0;  // 2 ton CO2/yıl (sürdürülebilir hedef)
const double AGAC_YILLIK_EMILIM_KG       = 21.77;   // Bir ağacın yılda emdiği CO2 (kg)
const double YESIL_PUAN_CARPANI          = 10.0;    // Her kg tasarruf = 10 puan

class Aktivite {
protected:
    string tur;          // Aktivite türü (Ulaşım, Beslenme, Enerji)
    string tarih;        // Otomatik atanan tarih (YYYY-AA-GG)
    double emisyonMiktari;    // Bu aktivitenin ürettiği CO2 (kg)

    // Tarih bilgisini sistem saatinden otomatik üretir
    static string bugunuAl() {
        time_t now = time(nullptr); // Şu anki zamanı al
        tm* t = localtime(&now); // Zamanı yerel zamana çevir
        char buf[11]; // YYYY-AA-GG formatında tarih için yeterli boyut
        strftime(buf, sizeof(buf), "%Y-%m-%d", t); // Tarihi istenen formatta string'e çevir
        return string(buf);
    }

public:
    Aktivite() : tur("Bilinmiyor"), tarih(bugunuAl()), emisyonMiktari(0.0) {} // Varsayılan constructor

    Aktivite(const string& tur, double emisyon) : tur(tur), tarih(bugunuAl()), emisyonMiktari(emisyon) {} // Parametreli constructor

    Aktivite(const Aktivite& diger) : tur(diger.tur), tarih(diger.tarih), emisyonMiktari(diger.emisyonMiktari) {} // Copy constructor

    // Virtual Destructor (polimorfizm için zorunlu) 
    // Alt sınıflar dinamik olarak oluşturulabilir. Bu nedenle, base sınıfın destructor'ı virtual olmalıdır. 
    // Memory leak'leri önlemek için önemlidir.
    virtual ~Aktivite() {}

    double operator+(const Aktivite& diger) const {
        return this->emisyonMiktari + diger.emisyonMiktari; // İki aktivitenin emisyon miktarlarını toplar.
    }

    // Getter'lar (Veri gizliliği için private/protected üyelere erişim sağlar)
    double getEmisyon()      const { return emisyonMiktari; }
    string getTur()     const { return tur; }
    string getTarih()   const { return tarih; }

    // Pure virtual: Her alt sınıf kendi raporunu yazar. 
    virtual void raporYaz() const = 0; // Bu sınıf soyut (abstract) bir sınıftır, nesne oluşturulamaz.

    // Ortak bilgi satırı
    void temelBilgi() const {
        cout << "  [" << tarih << "] " << tur
                  << " -> " << emisyonMiktari << " kg CO2\n";
    }

    // << operatörünün overload edilmesi: Aktivite nesnesini kolayca yazdırmak için.
    // friend: Sınıfın private/protected üyelerine erişim izni verir, ancak sınıfın bir üyesi değildir.
    friend ostream& operator<<(ostream& os, const Aktivite& akt) {
        os << "[" << akt.tarih << "] "
           << akt.tur << " | "
           << fixed << setprecision(2) // Ondalık hassasiyet 2 basamak
           << akt.emisyonMiktari << " kg CO2";
        return os;
    }
};
