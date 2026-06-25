#pragma once
#include "Aktivite.h"

using namespace std;

class Ulasim : public Aktivite {
private:
    string aracTuru;
    double km;
    double katsayi; // kg CO2 / km

    static double katsayiSec(const string& arac) {
        if (arac == "araba")    return 0.210;
        if (arac == "otobus")   return 0.089;
        if (arac == "ucak")     return 0.255;
        if (arac == "bisiklet") return 0.000;
        return 0.150; // varsayılan
    }

public:
    Ulasim(const string& arac, double km) : Aktivite("Ulasim", km * katsayiSec(arac)), aracTuru(arac), km(km), katsayi(katsayiSec(arac)) {}
     
    void raporYaz() const override {
        cout << "ULAŞIM AKTİVİTESİ\n";
        temelBilgi();
        cout << "   Araç    : " << aracTuru << "\n"
                  << "   Mesafe  : " << km << " km\n"
                  << "   Katsayi : " << katsayi << " kg CO2/km\n";
    }
};

class Beslenme : public Aktivite {
private:
    string besinTuru;
    int porsiyon;
    double katsayi; // kg CO2 / porsiyon

    static double katsayiSec(const string& besin) {
        if (besin == "kirmizi et")    return 3.30;
        if (besin == "tavuk")         return 0.69;
        if (besin == "balik")         return 0.45;
        if (besin == "sebze")         return 0.15;
        if (besin == "sut urunleri")  return 0.94;
        return 0.50;
    }

public:
    Beslenme(const string& besin, int porsiyon) : Aktivite("Beslenme", porsiyon * katsayiSec(besin)), besinTuru(besin), porsiyon(porsiyon), katsayi(katsayiSec(besin)) {}

    void raporYaz() const override { 
        cout << "BESLENME AKTİVİTESİ\n";
        temelBilgi();
        cout << "   Besin    : " << besinTuru << "\n"
                  << "   Porsiyon : " << porsiyon << "\n"
                  << "   Katsayi  : " << katsayi << " kg CO2/porsiyon\n";
    }
};

class Enerji : public Aktivite {
private:
    string kaynakTuru;
    double kwh;
    double katsayi; // kg CO2 / kWh

    static double katsayiSec(const string& kaynak) {
        if (kaynak == "komur")         return 0.820;
        if (kaynak == "dogalgaz")      return 0.370;
        if (kaynak == "yenilenebilir") return 0.020;
        if (kaynak == "nukleer")       return 0.012;
        return 0.400;
    }

public:
    Enerji(const string& kaynak, double kwh) : Aktivite("Enerji", kwh * katsayiSec(kaynak)), kaynakTuru(kaynak), kwh(kwh), katsayi(katsayiSec(kaynak)) {}

    void raporYaz() const override {
        cout << "ENERJİ AKTİVİTESİ\n";
        temelBilgi();
        cout << "   Kaynak  : " << kaynakTuru << "\n"
                  << "   Tüketim : " << kwh << " kWh\n"
                  << "   Katsayi : " << katsayi << " kg CO2/kWh\n";
    }
};
