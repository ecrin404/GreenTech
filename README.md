# GreenTech - Kişisel Karbon Ayak İzi Takipçisi 🌍

GreenTech; ulaşım, beslenme ve enerji tüketimi verilerini analiz ederek bireysel karbon salınımını hesaplayan C++ tabanlı bir CLI uygulamasıdır. Proje, Nesne Yönelimli Programlama (OOP) prensiplerini kullanarak çevresel farkındalık yaratmayı amaçlar.

## 🚀 Öne Çıkan Özellikler

- **Kapsamlı Aktivite Takibi:** Üç ana kategoride detaylı veri girişi:
  - 🚗 **Ulaşım:** Araç türüne (Araba, Otobüs, Uçak, Bisiklet) ve katedilen mesafeye göre hassas CO2 hesaplaması.
  - 🍽️ **Beslenme:** Gıda tüketiminin çevresel etkisi (Kırmızı et, Tavuk, Balık, Sebze, Süt ürünleri).
  - ⚡ **Enerji:** Evsel enerji kaynaklarının takibi (Kömür, Doğalgaz, Yenilenebilir, Nükleer).
- **Karşılaştırmalı Raporlama:** Mevcut emisyon verilerini önceki dönemlerle kıyaslayarak gelişim takibi sağlama.
- **Görsel Veri Analizi:** Konsol üzerinde dinamik yüzde çubukları ve kategori bazlı emisyon dağılım grafikleri.
- **Oyunlaştırma (Gamification):** Sürdürülebilirlik performansına göre "Yeşil Puan" toplama ve "Eko-Dost", "Karbon Savaşçısı" gibi başarı rozetleri kazanma.
- **Ekolojik Ofset Hesaplama:** Toplam karbon salınımını nötrlemek için dikilmesi gereken ağaç sayısını hesaplayan bilimsel metrikler.

## 🛠️ Teknik Uygulama (OOP Prensipleri)

- **Kalıtım ve Polimorfizm (Inheritance & Polymorphism):** Farklı aktivite türlerini tek bir yapı altında yönetmek için soyut (abstract) `Aktivite` temel sınıfı ve saf sanal (pure virtual) fonksiyonlar kullanılmıştır.
- **Dinamik Bellek Yönetimi:** Bellek sızıntılarını (memory leak) önlemek adına `KarbonHesaplayici` yıkıcı fonksiyonunda (destructor) akıllı temizleme mekanizması uygulanmıştır.
- **Operatör Aşırı Yükleme (Operator Overloading):** - Emisyonların matematiksel toplamı için `+` operatörü.
  - Nesne bilgilerinin standart çıktıya formatlı aktarımı için `<<` operatörü (friend fonksiyonlar ile) aşırı yüklenmiştir.
- **STL (Standard Template Library) Kullanımı:** Veri depolama için `std::vector` ve kategorik eşleşmeler için `std::map` konteynırlarından yararlanılmıştır.
- **Veri Kapsülleme (Encapsulation):** Veri güvenliğini sağlamak amacıyla `protected` ve `private` erişim belirleyicileri ile `getter/setter` mimarisi kurulmuştur.

## 📊 Bilimsel Referanslar ve Sabitler

Uygulama, hesaplamalarında küresel otoritelerin kabul ettiği standartları kullanır:
- **WHO (Dünya Sağlık Örgütü) Limiti:** Yıllık 2.000 kg CO2 (Sürdürülebilir dünya hedefi).
- **Ağaç Karbon Emilimi:** Bir yetişkin ağacın yılda ortalama 21,77 kg CO2 emdiği varsayılmıştır.
