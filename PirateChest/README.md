# 🏴‍☠️ Procedural 3D Pirate Chest - DirectX 12 & C++20

Visual Studio 2026, C++20 ve DirectX 12 API kullanılarak tamamen **kod ile (prosedürel)** üretilmiş, harici hiçbir `.fbx` veya `.obj` 3D model gerektirmeyen gerçek zamanlı korsan sandığı projesi.

![DirectX 12](https://img.shields.io/badge/Graphics%20API-DirectX%2012-blue)
![C++20](https://img.shields.io/badge/Language-C%2B%2B20-blue)
![Zero Warnings](https://img.shields.io/badge/Policy-Zero%20Warnings-brightgreen)

## 🌟 Öne Çıkan Özellikler

* **%100 Prosedürel Geometri Engine (`MeshBuilder`)**: Matematiksel denklemlerle oluşturulan Kutu (Box), Yarım Silindir (Half-Cylinder) ve Yan Kapaklar.
* **Modern DirectX 12 Mimarisi**: Root Signature, Pipeline State Object (PSO), Depth Stencil (Z-Buffer), Command List ve Triple Buffering.
* **Animasyonlu Kapak**: Menteşe hattı etrafında zaman tabanlı yumuşak interpolasyonla (Smooth Step) açılıp kapanan kapak.
* **Yön Tuşlu Orbit Kamera**: Sandığın etrafında 360° dönebilen ve yaklaşabilen kilitli inceleme kamerası.
* **Sıfır Uyarı Politikası (Zero Warning Policy)**: `/W4 /WX` ve C++20 standartlarında temiz kod mimarisi.

## 🎮 Kontroller

| Tuş | İşlev |
| :--- | :--- |
| **`Space` (Boşluk)** | Sandığın Kapağını Aç / Kapat |
| **`←` / `→` (Sol / Sağ Ok)** | Sandığın Etrafında 360° Dön |
| **`↑` / `↓` (Yukarı / Aşağı Ok)** | Yukarıdan / Aşağıdan Bak |
| **`W` / `S`** | Yakınlaş (Zoom In) / Uzaklaş (Zoom Out) |

## 🛠️ Derleme ve Çalıştırma

1. Visual Studio 2022 / 2026 ile `PirateChest.sln` dosyasını açın.
2. Çözüm Yapılandırmasını **Debug - x64** veya **Release - x64** olarak ayarlayın.
3. **`F5`** tuşuna basarak projeyi derleyin ve çalıştırın.

> **Not:** `VertexShader.hlsl` ve `PixelShader.hlsl` dosyalarının `.vcxproj` ile aynı klasörde olduğundan emin olun.