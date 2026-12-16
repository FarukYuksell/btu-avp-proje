[github_proje_readme_dosyas.md](https://github.com/user-attachments/files/36431002/github_proje_readme_dosyas.md)
# Malzeme Isıl Deney Simülasyonu (C)

**Bursa Teknik Üniversitesi**  
Mühendislik ve Doğa Bilimleri Fakültesi – Bilgisayar Mühendisliği Bölümü  
**Ders:** Algoritmalar ve Programlama (2026–2027 Güz Dönemi)  
**Hazırlayan:** Faruk Nafız Yüksel  
**Öğrenci No / Şube:** 26360859042 – Şube 1  

---

## Proje Hakkında

Bu proje, bir malzeme mühendisinin laboratuvarda sekiz farklı malzeme (**Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum ve Cam**) üzerinde gerçekleştirdiği dokuz farklı ısıl deneyi konsol ortamında simüle eden bir C uygulamasıdır.

Program açılışta mühendis adı-soyadı ve laboratuvar sicil numarasını alır; kullanıcı çıkış (`0`) seçeneğini girene kadar seçilen deneyleri sekiz malzemenin tamamı için hesaplayıp deney tutanağı formatında raporlar.

## Simüle Edilen Deneyler

1. **Isı Miktarı Deneyi (`isiMiktariHesapla`):** $Q = m \cdot c \cdot \Delta T$
2. **Sıcaklık Değişimi Deneyi (`sicaklikFarki`):** $\Delta T = \frac{Q}{m \cdot c}$
3. **Kütle Ölçüm Deneyi (`kutleBul`):** $m = \rho \cdot V$
4. **Isı Sığası Deneyi (`isiSigasiDeneyi`):** $C = \rho \cdot V \cdot c$
5. **Boyca Uzama Deneyi (`boyUzamasi`):** $\Delta L = L_0 \cdot \alpha \cdot \Delta T$
6. **Hacimce Genleşme Deneyi (`hacimGenlesme`):** $\Delta V = V_0 \cdot 3\alpha \cdot \Delta T$
7. **Isı İletimi Deneyi (`isiIletim`):** $P = \frac{k \cdot A \cdot (T_1 - T_2)}{d}$
8. **Isıtıcı Süresi Deneyi (`isiticiSuresi`):** $t = \frac{m \cdot c \cdot \Delta T}{P}$
9. **Isıl Denge / Kalorimetre Deneyi (`isilDenge`):** $T_{\text{son}} = \frac{m_1 c T_1 + m_2 c_{\text{su}} T_2}{m_1 c + m_2 c_{\text{su}}}$

## Teknik Özellikler

* **Pointer Aritmetiği:** Fonksiyon içerisindeki tüm dizi erişimleri köşeli parantez (`[]`) kullanılmadan pointer aritmetiği (`*(ptr + i)` ve ilerleyen pointer) ile gerçekleştirilmiştir.
* **Dinamik Bellek Yönetimi:** Her deney fonksiyonunda sonuç dizisi için `malloc` ile bellek ayrılır, `NULL` kontrolü yapılır ve işlem sonunda `free()` ile bellek iade edilir.
* **Girdi Doğrulama ve Hata Kontrolü:** Negatif girilemeyecek büyüklükler ternary operatörü (`?:`) ile pozitife dönüştürülür; sıfıra bölme hataları ve geçersiz menü girişleri `while` döngüleriyle engellenir.
* **Modüler Yapı:** Ortak başlık yazdırma (`tutanakBasligi`) ve maksimum/minimum malzeme tespiti (`enBuyukEnKucuk`) ayrı yardımcı fonksiyonlarda toplanmıştır.

## Derleme ve Çalıştırma

Proje yalnızca standart C kütüphanelerini (`stdio.h`, `stdlib.h`) kullanır. Terminal veya komut istemcisinde aşağıdaki komutlarla derleyip çalıştırabilirsiniz:

```bash
gcc main.c -o simulasyon
./simulasyon
```

*(Windows PowerShell / CMD üzerinde çalıştırmak için `./simulasyon` yerine `simulasyon.exe` yazabilirsiniz.)*

## Dosya Yapısı

* `main.c` — Tüm deney fonksiyonlarını ve simülasyon döngüsünü içeren kaynak kod.
* `README.md` — Proje tanıtımı, formüller ve kullanım kılavuzu.
