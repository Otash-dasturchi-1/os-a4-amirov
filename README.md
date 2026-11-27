# Fayl Deskriptorlari Asosida Log Analizatori (`fd_analyzer`)

- **Talaba:** Amirov Otabek
- **Guruh:** SMR001-3
- **Mavzu:** Fayl deskriptorlari (`open`, `read`, `write`, `close`) yordamida log fayllarni tahlil qilish va hisobot yozish

## Qisqa tavsif
Dastur POSIX fayl deskriptorlari (`int fd`) orqali log faylni buferlab o'qiydi (`read()`), undagi qatorlar, baytlar hamda `ERROR`, `WARN`, `INFO` yozuvlari sonini hisoblaydi va natijani alohida faylga `write()` tizim chaqiruvi yordamida yozadi.

## Kompilyatsiya va ishga tushirish
make
./fd_analyzer sample.log report.txt

Tozalash uchun:
make clean
