# 🛡️ DevShield - PreBuild Safety Scanner & Cleaner

**DevShield**, geliştiriciler ve forum kullanıcıları için tasarlanmış; kaynak kod projelerindeki (`.vcxproj`, `.csproj` vb.) derleme öncesi zararlı kod enjeksiyonlarını (**LuckyWare** ve benzeri dosya bulaşan virüsler/solucanlar) derleme yapılmadan önce tespit eden, analiz eden ve temizleyen açık kaynaklı bir güvenlik aracıdır.

---

## 🔍 Genel Bakış (Overview)

Kaynak kod odaklı tehditler (LuckyWare gibi zararlılar), derleme sistemlerinin yapılandırma dosyalarını (örneğin MSBuild `PreBuildEvent` etiketlerini) hedef alarak derlenen çıktıların içine gizlice kod enjekte eder. Bu durum, uygulamanın arka planda zararlı komutlar çalıştırmasına veya işlem enjeksiyonu (process injection) yapmasına neden olur.

**DevShield**, proje yapısını statik olarak tarayarak şüpheli XML değişikliklerini, yetkisiz ağ çağrılarını ve onaylanmamış derleme adımlarını tespit eder. Böylece kod henüz derlenmeden kontrolü tamamen geliştiriciye verir.

---

## ✨ Öne Çıkan Özellikler

* **Statik Kod & XML Analizi:** `.vcxproj` ve proje yapılandırma dosyalarını tarayarak yetkisiz `PreBuildEvent` ve shell komutlarını tespit eder.
* **Çok Seviyeli Risk Değerlendirmesi:** Sezgisel (heuristic) tarama ile potansiyel tehditleri `Yüksek`, `Orta` ve `Düşük` risk seviyelerine ayırır.
* **Otomatik Temizleme:** Kurcalanmış proje dosyalarını güvenle orijinal haline getirmek için temizleme modülü sunar.
* **Yedekleme ve Kurtarma Sistemi:** Entegre **PADI Sub** modülü sayesinde dosyalarda herhangi bir değişiklik yapılmadan önce orijinallerini güvenli bir şekilde yedekler.
* **Sıfır Binary Dağıtımı:** %100 şeffaflık sağlamak amacıyla proje sadece açık kaynak kod olarak sunulmaktadır (İçinde derlenmiş `.exe` barındırmaz).

---

## 🚀 Kurulum ve Derleme (How to Build)

### Gereksinimler
* Visual Studio 2022 / C++ veya C# Derleme Araçları
* Windows 10 / 11

### Kaynak Koptan Derleme Adımları
1. Projeyi bilgisayarınıza klonlayın veya indirin:
   ```bash
   git clone [https://github.com/isotv42/DevShield.git](https://github.com/isotv42/DevShield.git)
   1. .sln veya .vcxproj dosyasını Visual Studio ile açın.
   2. Derleme modunu Release | x64 olarak seçin.
   3. Çözümü derleyin (Ctrl + Shift + B).
   
##   🛡️ VirusTotal ve Hatalı Uyarı (False Positive) Bildirimi
Not: Dinamik tarama yapan web tabanlı Sandbox sistemleri (VirusTotal vb.), klasör yüklemelerinde otomatik test konteynerleri (örn. CTS imajları) çalıştırdığı için hatalı veya şüpheli davranış raporlayabilir.

Projede hiçbir şekilde önceden derlenmiş çalıştırılabilir dosya (.exe) bulunmamaktadır. Kullanıcıların kodları doğrudan GitHub üzerinden incelemesi ve kendi güvenli ortamlarında derlemesi tavsiye edilir.
