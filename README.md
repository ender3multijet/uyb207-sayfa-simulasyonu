# Sayfa değiştirme simülasyonu

Bu C programı, aynı sayfa isteklerini FIFO, LRU ve Optimal yöntemleriyle işler. Her isteğin ardından bellekte hangi sayfaların kaldığını yan yana gösterir.

## Çalıştırma

Programın tamamı `main.c` dosyasındadır. Aşağıdaki komutlardan kullandığınız derleyiciye uygun olanı seçin.

Visual Studio geliştirici komut isteminde (Windows)

```bat
cl /std:c11 /utf-8 main.c
main.exe
```

GCC ile (Linux veya macOS)

```sh
gcc -std=c11 -Wall -Wextra main.c -o simulasyon
./simulasyon
```

## Kullanım

Çerçeve sayısı sorulduğunda Enter tuşuna basarsanız hazır örnek çalışır. Kendi örneğiniz için 1 ile 8 arasında bir çerçeve sayısı girin. Ardından sayfa numaralarını aralarında boşluk bırakarak yazın. Örneğin `5 6 5 7 5`. Program istek sayısını kendisi hesaplar. En fazla 60 istek girebilirsiniz. Sayfa numaraları 0 ile 99 arasında olmalıdır.

Her satır bir isteği gösterir. Her yöntemin altında o adımdan sonra bellekte kalan sayfalar yer alır. Çizgi (`-`) boş çerçeveyi, yıldız (`*`) sayfa hatasını gösterir. İstenen sayfa bellekte yoksa sayfa hatası oluşur.

Sonuçları inceledikten sonra Enter tuşuyla programı kapatabilirsiniz.

Bellek dolduğunda yöntemler farklı seçimler yapar.

- FIFO belleğe ilk giren sayfayı çıkarır.
- LRU en uzun süredir kullanılmayan sayfayı çıkarır.
- Optimal bir daha kullanılmayacak veya en geç kullanılacak sayfayı çıkarır. Bu karar için sonraki isteklere bakar.

## Örnek

Üç boş çerçeveyle `7 0 1 2 0 3 0 4 2 3 0 3 2` sırasını denediğimizde FIFO ile 10, LRU ile 9, Optimal ile 7 sayfa hatası oluşur.

Yedinci satırda 0 numaralı sayfa istenir. Bu sayfa LRU ve Optimal yöntemlerinde hâlâ bellektedir. FIFO ise 0 numaralı sayfayı önceki adımda çıkardığı için yeniden yükler. Bu yüzden o satırda yalnızca FIFO sütununda yıldız vardır.
