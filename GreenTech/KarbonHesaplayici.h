#pragma once
#include "Aktivite.h"
#include <vector> // Dinamik dizi (vector) kullanarak aktiviteleri saklamak için
#include <map> // Kategori bazlı emisyon toplamları için
#include <iomanip>
#include <algorithm> // sort için

using namespace std;

class KarbonHesaplayici {
private:
    vector<Aktivite*> aktiviteler; // Ownership devralır, destructor'da delete yapılır.
    double toplamEmisyon;
    string ay;
    map<string, double> kategoriEmisyon;

    static string yuzdeBari(double oran, int genislik = 20) {
        int dolu = static_cast<int>(oran / 100.0 * genislik);
        dolu = max(0, min(dolu, genislik));
        return string(dolu, '#') + string(genislik - dolu, '-');
    }

    static string buAyi() {
        time_t now = time(nullptr); // Şu anki zamanı al
        tm* t = localtime(&now); // Zamanı yerel zamana çevir
        char buf[8]; // YYYY-AA formatında tarih için yeterli boyut
        strftime(buf, sizeof(buf), "%Y-%m", t); // Tarihi istenen formatta string'e çevir
        return string(buf);
    }

public:
    KarbonHesaplayici() : toplamEmisyon(0.0), ay(buAyi()) {}

    // Kopyalamayi engelle (Double-free hatasini onler):
    // Sinif ham pointer (Aktivite*) sahipligi tasidigi ve destructor'da delete yaptigi icin,
    // varsayilan (compiler-generated) copy constructor/operator= shallow copy yapardi.
    // Bu durumda iki nesne ayni pointer'lari gosterir ve ikisi de yok edildiginde
    // ayni bellek iki kez silinmeye calisilir (heap-use-after-free / double-free).
    KarbonHesaplayici(const KarbonHesaplayici&) = delete;
    KarbonHesaplayici& operator=(const KarbonHesaplayici&) = delete;

    // DESTRUCTOR: new ile alınan tüm bellek serbest bırakılır.
    ~KarbonHesaplayici() {
        for (Aktivite* ptr : aktiviteler) {
            delete ptr; // Dinamik olarak oluşturulmuş her Aktivite nesnesini serbest bırakır.
        }
        cout << "\n  [~KarbonHesaplayici] "
                  << aktiviteler.size() << " nesne bellekten temizlendi.\n";
    }

    // Ownership devralır — dış tarafta delete YAPILMAZ
    void ekle(Aktivite* akt) {
        toplamEmisyon += akt->getEmisyon();
        kategoriEmisyon[akt->getTur()] += akt->getEmisyon();
        aktiviteler.push_back(akt); // Sadece pointer eklenir, nesne oluşturulmaz.
    }

    double getToplamEmisyon() const { return toplamEmisyon; }
    size_t getAktiviteSayisi() const { return aktiviteler.size(); }

    // Karbon ofsetleme için gereken ağaç sayısını hesaplar.
    int ofsetAgacSayisi() const { 
        return static_cast<int>(toplamEmisyon / AGAC_YILLIK_EMILIM_KG) + 1;
    }

    // Yeşil puan hesaplama: WHO güvenli yıllık limitin altında kalındıkça puan artar.
    double yesilPuanHesapla() const {
        return (WHO_GUVENLI_YILLIK_LIMIT_KG - toplamEmisyon) * YESIL_PUAN_CARPANI;
    }

    string rozetBelirle() const {
        double p = yesilPuanHesapla();
        if (p >= 15000) return "KARBON SAVASCISI";
        if (p >= 5000)  return "YESIL KAHRAMAN";
        if (p >= 0)     return "EKO DOST";
        if (p >= -5000) return "KARBON YUKU";
        return                 "ACIL EYLEM GEREKIYOR";
    }

    // Kategori bazli dagitim
    void kategoriRaporuYaz() const {
        if (toplamEmisyon <= 0) return;
        cout << "KATEGORI DAGILIMI\n";
        cout << "--------------------------------------------------\n";

        // Map'i vektöre çevir ve emisyona göre sırala
        vector<pair<string, double>> sirali(kategoriEmisyon.begin(), kategoriEmisyon.end());
        sort(sirali.begin(), sirali.end(), [](const auto& a, const auto& b){ return a.second > b.second; });

        for (const auto& kv : sirali) {
            double oran = (kv.second / toplamEmisyon) * 100.0;
            cout << setw(12) << left << kv.first << " | "
                      << yuzdeBari(oran) << " | "
                      << fixed << setprecision(1) << setw(5)
                      << right << oran << "% | "
                      << setprecision(2) << kv.second << " kg\n";
        }
        cout << "\n";
    }

    // Aylik karsilastirma
    void aylikKarsilastirmaYaz(double gecenAy) const {
        cout << "AYLIK KARSILASTIRMA\n";
        cout << "--------------------------------------------------\n";
        cout << fixed << setprecision(2);
        cout << "  Bu ay    : " << toplamEmisyon << " kg CO2\n";
        cout << "  Gecen ay : " << gecenAy << " kg CO2\n";
        double fark = toplamEmisyon - gecenAy;
        double yuzde = (gecenAy > 0) ? (fark / gecenAy) * 100.0 : 0.0;
        if (fark < 0)
            cout << "  Degisim  : AZALDI " << -fark << " kg (%" << -yuzde << " iyilesme)\n";
        else if (fark > 0)
            cout << "  Degisim  : ARTTTI " << fark << " kg (%" << yuzde << " kotulestme)\n";
        else
            cout << "  Degisim  : Degisim yok\n";
        cout << "\n";
    }

    friend ostream& operator<<(ostream& os, const KarbonHesaplayici& h) {
        os << fixed << setprecision(2);
        os << "[KarbonHesaplayici | " << h.aktiviteler.size() << " aktivite | "
           << h.toplamEmisyon << " kg CO2 | " << h.rozetBelirle() << "]";
        return os;
    }

    void raporYaz(double gecenAy = -1.0) const {
        cout << "\n==================================================\n";
        cout << "         GREENTECH KARBON RAPORU\n";
        cout << "==================================================\n\n";

        cout << "Ozet: " << *this << "\n\n";

        cout << "AKTIVITE LISTESI (" << aktiviteler.size() << " kayit)\n";
        cout << "--------------------------------------------------\n";
        for (const Aktivite* akt : aktiviteler) {
            cout << "  " << *akt << "\n"; 
        }
        cout << "\n";

        kategoriRaporuYaz();

        if (gecenAy >= 0)
            aylikKarsilastirmaYaz(gecenAy);

        cout << "--------------------------------------------------\n";
        cout << fixed << setprecision(2);
        double oran = (toplamEmisyon / WHO_GUVENLI_YILLIK_LIMIT_KG) * 100.0;
        cout << "Toplam Emisyon  : " << toplamEmisyon << " kg CO2\n";
        cout << "WHO Limit       : " << WHO_GUVENLI_YILLIK_LIMIT_KG << " kg CO2\n";
        cout << "Limit Kullanimi : %" << setprecision(1) << oran
                  << "  [" << yuzdeBari(oran) << "]\n\n";

        cout << "KARBON OFSETLEME\n";
        cout << "  " << ofsetAgacSayisi() << " agac dikilmesi gerekiyor.\n\n";

        cout << "YESIL PUAN SISTEMI\n";
        cout << "  Puan  : " << yesilPuanHesapla() << "\n";
        cout << "  Rozet : " << rozetBelirle() << "\n";
        cout << "==================================================\n\n";
    }
};
