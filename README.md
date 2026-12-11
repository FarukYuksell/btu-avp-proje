# Malzeme Isıl Deney Simülasyonu

**Bursa Teknik Üniversitesi** - Bilgisayar Mühendisliği Bölümü  
**Ders:** Algoritmalar ve Programlama (2026-2027 Güz Dönemi)  
**Hazırlayan:** Faruk Nafiz Yüksel ([26360859042])

## Proje Hakkında
Bu proje, bir malzeme mühendisinin laboratuvar ortamında 8 farklı malzeme (Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum ve Cam) üzerinde gerçekleştirdiği 9 temel ısıl deneyi simüle eden konsol tabanlı bir C uygulamasıdır. 

Program açılışında mühendis adı ve laboratuvar sicil numarası alınır; her deney sonrasında tüm malzemeler için hesaplanan sonuçlar, en yüksek ve en düşük değerlere sahip malzemelerle birlikte "Deney Tutanağı" formatında ekrana yazdırılır.

## Simülasyonda Yer Alan Deneyler
1. **Isı Miktarı Deneyi** ($Q = m \cdot c \cdot \Delta T$)
2. **Sıcaklık Değişimi Deneyi** ($\Delta T = Q / (m \cdot c)$)
3. **Kütle Ölçüm Deneyi** ($m = \rho \cdot V$)
4. **Isı Sığası Deneyi** ($C = \rho \cdot V \cdot c$)
5. **Boyca Uzama Deneyi** ($\Delta L = L_0 \cdot \alpha \cdot \Delta T$)
6. **Hacimce Genleşme Deneyi** ($\Delta V = V_0 \cdot 3\alpha \cdot \Delta T$)
7. **Isı İletimi Deneyi** ($P = k \cdot A \cdot (T_1 - T_2) / d$)
8. **Isıtıcı Süresi Deneyi** ($t = (m \cdot c \cdot \Delta T) / P$)
9. **Isıl Denge (Kalorimetre) Deneyi** ($T_{son}$)

## Teknik Özellikler ve Kısıtlamalar
- **Dil:** Standart C (Grafik kütüphanesi içermez, yalnızca konsol çıktısı üretir).
- **Veri Yapısı:** `struct` kullanılmadan, aynı indisli paralel diziler (`const char*` ve `double`) ile malzeme verileri yönetilir.
- **Bellek ve Pointer Yönetimi:** Dizi erişimleri yalnızca pointer aritmetiği (`*(ptr + i)`) ile yapılır. Her deneyde sonuç dizisi `malloc` ile dinamik olarak ayrılır ve işlem sonunda `free` ile serbest bırakılır.
- **Girdi Doğrulama:** Negatif girilen fiziksel büyüklükler ternary operatör (`?:`) ile mutlak değere çevrilir; sıfıra bölme hataları ve menü dışı seçimler kontrol edilir.

## Derleme ve Çalıştırma
Projeyi yerel ortamınızda derlemek ve çalıştırmak için terminalde aşağıdaki komutları kullanabilirsiniz:

```bash
gcc main.c -o simulasyon
./simulasyon
