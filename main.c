/*
 * TERMINAL OF TRUTH - Case 001: Jumat Sore di Lab 3
 *
 * Game detektif berbasis terminal. Pemain memeriksa bukti, menginterogasi,
 * lalu menuduh satu orang. Setelah itu program MENGHITUNG pembuktiannya
 * memakai logika matematika:
 *   - pernyataan universal  (semua waktu t ...)   -> cari counterexample
 *   - pernyataan eksistensial (ada kejadian ...)  -> cari contoh
 *   - pembuktian dengan kasus (uji tiap tersangka)
 *
 * Compile : gcc main.c -o terminal-of-truth
 * Jalankan: ./terminal-of-truth   (Windows: .\terminal-of-truth.exe)
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* ---------- KONSTANTA ---------- */
#define RAKA 0
#define ANDI 1
#define BUDI 2
#define CITRA 3
#define SARI 4
#define PELAKU ANDI

#define JUMLAH_ORANG 5
#define JUMLAH_BUKTI 9
#define JUMLAH_KEJADIAN 12
#define JUMLAH_PENAMPAKAN 2

#define MASUK 1
#define KELUAR 0

/* waktu disimpan sebagai menit sejak tengah malam, mis. 16.48 = 16*60+48 */
#define JAM(h, m) ((h) * 60 + (m))
#define WAKTU_PUTUS JAM(16, 48)   /* Wi-Fi laptop putus + pintu darurat terbuka */

/* ---------- STRUKTUR DATA ---------- */
struct Pertanyaan {
    char tanya[70];
    char jawab[500];
};

struct Orang {
    char nama[20];
    char peran[45];
    struct Pertanyaan tanya[3];
};

struct Bukti {
    char judul[40];
    char isi[1300];
};

/* catatan masuk/keluar pintu depan lab (gabungan log kartu + CCTV lorong) */
struct Kejadian {
    int orang;
    int jenis;   /* MASUK atau KELUAR */
    int menit;
};

/* orang terlihat di tempat lain (CCTV lobby, CCTV gerbang) */
struct Penampakan {
    int orang;
    char tempat[25];
    int menit;
};

/* ---------- DATA KASUS ---------- */
struct Orang orang[JUMLAH_ORANG] = {
    {"Pak Raka", "Dosen Logmat, pemilik laptop", {
        {"Ceritain kejadiannya, Pak.",
         "Saya keluar lab sekitar jam tiga lewat sedikit buat rapat. Laptopnya saya tinggal di meja, masih nyala dan nyambung ke Wi-Fi lab. Waktu balik jam setengah enam, mejanya sudah kosong."},
        {"Isi laptopnya apa aja, Pak?",
         "Soal UAS Logmat sama nilai UTS. Ada kata sandinya dan cuma saya yang tahu. Orang lain bakal butuh waktu lama buat bukanya."},
        {"Bapak curiga sama siapa?",
         "Jujur, saya kepikiran Budi. Nilai UTS-nya 41, dia harus remedial, dan tadi bawa tas gede. Tapi saya nggak mau nuduh cuma karena itu."}
    }},
    {"Andi", "Asisten lab", {
        {"Sore tadi kamu ngapain, Ndi?",
         "Aku jaga lab dari siang. Sekitar jam setengah lima aku keluar, ke ruang laboran bantuin Bu Sari rekap nilai. Di sana terus sampai Pak Raka datang."},
        {"Terakhir kamu lihat laptopnya kapan?",
         "Pas aku keluar tadi, masih ada di meja. Budi sama Citra juga masih di dalam."},
        {"Ada yang pernah buka pintu darurat?",
         "Selama aku di dalam sih nggak ada. Itu pintu buat evakuasi doang, jarang dipakai."}
    }},
    {"Budi", "Mahasiswa", {
        {"Kamu ngapain di lab sore tadi?",
         "Aku masuk jam 15.45 buat ngerjain tugas. Di lab terus sampai sekitar jam lima, abis itu pulang."},
        {"Kamu lihat laptop Pak Raka?",
         "Ada di meja, tapi aku nggak nyentuh. Lewat situ aja nggak berani."},
        {"Tas kamu gede banget, isinya apa?",
         "Laptopku sendiri. Periksa aja kalau mau. Iya, aku remedial, tapi bukan berarti aku maling."}
    }},
    {"Citra", "Ketua kelas", {
        {"Kamu ngapain di lab sore tadi?",
         "Aku datang jam 16.10 buat nyerahin rekap presensi ke meja Pak Raka. Keluarnya jam 16.38, mampir fotokopi dulu terus ke kantin."},
        {"Terakhir lihat laptopnya kapan?",
         "Pas aku keluar, jam 16.38, masih di meja. Baterainya tinggal 8 persen, jadi aku colokin charger-nya."},
        {"Waktu itu siapa yang masih di dalam?",
         "Kayaknya ada orang di meja asisten, tapi aku buru-buru jadi nggak lihat jelas."}
    }},
    {"Bu Sari", "Laboran", {
        {"Ibu sore tadi ngapain?",
         "Saya cek presensi di lab dari jam tiga sampai 15.50, habis itu balik ke ruang laboran. Saya nggak pernah keluar dari ruangan itu."},
        {"Andi bersama Ibu?",
         "Iya, Andi bantu saya rekap nilai dari sekitar jam setengah lima sampai Pak Raka datang."},
        {"Ada yang aneh, Bu?",
         "Nggak ada. Sore itu tenang-tenang aja."}
    }}
};

struct Bukti bukti[JUMLAH_BUKTI] = {
    {"Meja dosen",
     "Meja dosen ada di sisi kanan lab. Charger laptop masih menancap di stop kontak, kabelnya melintang di atas meja dan ujung konektornya tergeletak begitu saja. Selain itu nggak ada yang rusak atau berantakan. Lab sudah dicek sampai kolong meja dan lemari, laptopnya nggak ada di ruangan."},
    {"Log kartu pintu depan",
     "Yang tercatat hanya orang yang MASUK:\n"
     "  13.00  Pak Raka\n"
     "  14.30  Andi\n"
     "  15.00  Bu Sari\n"
     "  15.45  Budi\n"
     "  16.10  Citra\n"
     "  17.30  Pak Raka"},
    {"CCTV lorong lantai 2",
     "Kamera mengarah ke pintu depan Lab 3:\n"
     "  13.00  Pak Raka masuk\n"
     "  14.30  Andi masuk\n"
     "  15.00  Bu Sari masuk\n"
     "  15.05  Pak Raka keluar\n"
     "  15.45  Budi masuk\n"
     "  15.50  Bu Sari keluar\n"
     "  16.10  Citra masuk\n"
     "  16.30  Budi keluar (ransel hitam di punggung)\n"
     "  16.38  Citra keluar (bawa tote bag)\n"
     "  16.55  Pak Joko (petugas kebersihan) lewat di lorong, tidak masuk lab\n"
     "  17.28  Bu Sari dan Andi jalan bareng dari arah ruang laboran ke pintu lab\n"
     "  17.30  Pak Raka datang, lalu mereka bertiga masuk bareng"},
    {"Log Wi-Fi lab",
     "Router ada di dalam Lab 3. Dindingnya beton, jadi sinyalnya nggak sampai ke lorong. Perangkat LAPTOP-RAKA tersambung terus sejak 13.05, lalu putus mendadak jam 16.48 (bukan shutdown biasa)."},
    {"Pintu darurat belakang",
     "Pintu besi dengan palang dorong di sisi dalam. Di sisi luar nggak ada gagang atau lubang kunci, jadi cuma bisa dibuka dari dalam. Sensor mencatat satu kali pembukaan hari ini: jam 16.48, terbuka sekitar 40 detik. Di baliknya ada tangga belakang yang tembus ke parkiran dan ke pintu samping ruang laboran."},
    {"Isi tas Budi",
     "Budi mengizinkan tasnya diperiksa. Isinya: laptop gaming milik sendiri (ada stiker pribadi, nomor serinya beda dari laptop Pak Raka), charger, dua buku catatan, dan satu amplop kosong."},
    {"CCTV lobby lantai 1",
     "  16.46  Bu Sari lewat sendirian menuju pos satpam\n"
     "  16.52  Bu Sari naik lagi lewat tangga utama\n"
     "Nggak ada Andi di rekaman lobby."},
    {"CCTV gerbang kampus",
     "  16.41  Budi keluar gerbang, ketemu seorang pria, kasih amplop dan menerima flashdisk\n"
     "  16.58  Budi balik ke area kampus"},
    {"Laci meja asisten",
     "Di laci ada surat peringatan beasiswa atas nama Andi: IPK harus dijaga minimal 3,50. Di bawahnya ada catatan nilai UTS Logika Matematika Andi: 58."}
};

/* urutan harus dari waktu paling awal ke paling akhir */
struct Kejadian kejadian[JUMLAH_KEJADIAN] = {
    {RAKA,  MASUK,  JAM(13, 0)},
    {ANDI,  MASUK,  JAM(14, 30)},
    {SARI,  MASUK,  JAM(15, 0)},
    {RAKA,  KELUAR, JAM(15, 5)},
    {BUDI,  MASUK,  JAM(15, 45)},
    {SARI,  KELUAR, JAM(15, 50)},
    {CITRA, MASUK,  JAM(16, 10)},
    {BUDI,  KELUAR, JAM(16, 30)},
    {CITRA, KELUAR, JAM(16, 38)},
    {RAKA,  MASUK,  JAM(17, 30)},
    {ANDI,  MASUK,  JAM(17, 30)},
    {SARI,  MASUK,  JAM(17, 30)}
};

struct Penampakan penampakan[JUMLAH_PENAMPAKAN] = {
    {SARI, "lobby lantai 1",  JAM(16, 46)},
    {BUDI, "gerbang kampus",  JAM(16, 41)}
};

/* ---------- INPUT ---------- */

/* baca satu baris; return 0 kalau input sudah habis (EOF) */
int ambil_baris(char buf[], int ukuran) {
    int panjang, c;

    if (fgets(buf, ukuran, stdin) == NULL) {
        return 0;
    }
    panjang = (int)strlen(buf);
    if (panjang > 0 && buf[panjang - 1] == '\n') {
        buf[panjang - 1] = '\0';
    } else {
        /* baris lebih panjang dari buffer: buang sisanya */
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    return 1;
}

/*
 * Minta angka antara batas_min dan batas_max.
 * Input apa pun di luar itu (huruf, kosong, angka di luar menu)
 * diabaikan begitu saja, lalu program menunggu input lagi.
 */
int baca_pilihan(int batas_min, int batas_max) {
    char buf[50];
    int i, n, valid;

    while (1) {
        printf("> ");
        if (!ambil_baris(buf, sizeof(buf))) {
            return 0;
        }
        valid = (buf[0] != '\0');
        n = 0;
        for (i = 0; buf[i] != '\0'; i++) {
            if (!isdigit((unsigned char)buf[i]) || n > 1000) {
                valid = 0;
                break;
            }
            n = n * 10 + (buf[i] - '0');
        }
        if (valid && n >= batas_min && n <= batas_max) {
            return n;
        }
    }
}

void lanjut(void) {
    char buf[200];
    printf("\n(tekan Enter untuk lanjut)");
    ambil_baris(buf, sizeof(buf));
    printf("\n");
}

/* ---------- FUNGSI LOGIKA ---------- */

void cetak_jam(int menit) {
    printf("%02d.%02d", menit / 60, menit % 60);
}

/* apakah 'siapa' tercatat berada di dalam lab pada menit tertentu? */
int di_dalam(int siapa, int menit) {
    int i, status = KELUAR;

    for (i = 0; i < JUMLAH_KEJADIAN; i++) {
        if (kejadian[i].orang == siapa && kejadian[i].menit <= menit) {
            status = kejadian[i].jenis;
        }
    }
    return status;
}

/* waktu keluar terakhir sebelum/pada menit tertentu, -1 kalau tidak ada */
int keluar_terakhir(int siapa, int menit) {
    int i, hasil = -1;

    for (i = 0; i < JUMLAH_KEJADIAN; i++) {
        if (kejadian[i].orang == siapa && kejadian[i].jenis == KELUAR
            && kejadian[i].menit <= menit) {
            hasil = kejadian[i].menit;
        }
    }
    return hasil;
}

/* eksistensial: adakah SATU rekaman 'siapa keluar'? */
int pernah_keluar(int siapa) {
    int i;

    for (i = 0; i < JUMLAH_KEJADIAN; i++) {
        if (kejadian[i].orang == siapa && kejadian[i].jenis == KELUAR) {
            return 1;
        }
    }
    return 0;
}

/* masuk dua kali tanpa pernah tercatat keluar = ada jalan keluar yang tak terekam */
int keluar_tak_tercatat(int siapa) {
    int i, status = KELUAR;

    for (i = 0; i < JUMLAH_KEJADIAN; i++) {
        if (kejadian[i].orang == siapa) {
            if (kejadian[i].jenis == MASUK && status == MASUK) {
                return 1;
            }
            status = kejadian[i].jenis;
        }
    }
    return 0;
}

/* ---------- TAMPILAN CERITA ---------- */

void tampil_prolog(void) {
    printf("=========================================\n");
    printf("   TERMINAL OF TRUTH\n");
    printf("   Case 001: Jumat Sore di Lab 3\n");
    printf("=========================================\n\n");

    printf("Jumat sore, hampir setengah enam. Kamu baru mau pulang waktu Pak Raka\n");
    printf("manggil dari ujung lorong lantai dua Gedung C. Beliau dosen Logika\n");
    printf("Matematika. Mukanya kelihatan lagi pusing.\n\n");
    printf("\"Kebetulan ketemu kamu. Laptop saya hilang dari Lab 3.\"\n");
    printf("\"Hilang gimana, Pak?\"\n");
    printf("\"Tadi saya tinggal rapat, laptopnya saya taruh di meja dosen. Pas balik,\n");
    printf("mejanya kosong. Isinya soal UAS, jadi nggak bisa saya diamkan.\"\n");
    lanjut();

    printf("Kamu memang sering bantu-bantu di administrasi jurusan, dan Pak Raka\n");
    printf("tahu kamu orangnya teliti. Beliau nggak mau urusan ini jadi besar dulu,\n");
    printf("makanya kamu yang diminta cari tahu pelan-pelan.\n\n");
    printf("\"Sore ini yang ada di sekitar lab cuma empat orang: Andi, Budi, Citra,\n");
    printf("sama Bu Sari. Saya nggak mau asal nuduh. Orang kadang bohong bukan karena\n");
    printf("mencuri, bisa aja karena malu. Jadi lihat baik-baik ya.\"\n\n");
    printf("Kamu ambil buku catatan. Semua yang kamu butuhkan ada di depan mata,\n");
    printf("tinggal diperhatikan.\n");
    lanjut();
}

void tampil_info(void) {
    printf("\n--- INFO LAB (dari Pak Raka) ---\n");
    printf("- Lab 3 ada di lantai 2. Laptopnya sudah dicari sampai kolong meja dan\n");
    printf("  lemari, nggak ada di dalam lab.\n");
    printf("- Pintu depan pakai kartu. Yang dicatat cuma yang MASUK. Dari dalam,\n");
    printf("  pintu bisa dibuka tanpa kartu, jadi yang KELUAR nggak tercatat.\n");
    printf("- Pintu darurat di belakang membuka ke tangga belakang (ke parkiran dan\n");
    printf("  ke pintu samping ruang laboran). Setiap dibuka, sensor mencatat.\n");
    printf("- CCTV lorong lantai 2 mengarah ke pintu depan lab dan merekam terus\n");
    printf("  jam 13.00-18.00. Teknisi sudah cek, rekamannya utuh, nggak ada yang\n");
    printf("  terpotong.\n");
    printf("- Ruang laboran (ruangan Bu Sari) terpisah dari lab dan nggak ada CCTV.\n");
    printf("- Hari ini cuma lima kartu yang dipakai: Pak Raka, Andi, Bu Sari, Budi,\n");
    printf("  dan Citra.\n");
    printf("\nYang ada di sekitar lab sore itu:\n");
    printf("- Andi   : asisten lab\n");
    printf("- Budi   : mahasiswa, nilai UTS Logmat 41, harus remedial\n");
    printf("- Citra  : ketua kelas\n");
    printf("- Bu Sari: laboran\n");
}

/* ---------- MENU ---------- */

void menu_bukti(void) {
    int pilih, i;

    do {
        printf("\n--- PERIKSA BUKTI ---\n");
        for (i = 0; i < JUMLAH_BUKTI; i++) {
            printf("%d. %s\n", i + 1, bukti[i].judul);
        }
        printf("0. Kembali\n");
        pilih = baca_pilihan(0, JUMLAH_BUKTI);
        if (pilih != 0) {
            printf("\n[%s]\n%s\n", bukti[pilih - 1].judul, bukti[pilih - 1].isi);
        }
    } while (pilih != 0);
}

void menu_pertanyaan(int siapa) {
    int pilih, i;

    do {
        printf("\n--- %s (%s) ---\n", orang[siapa].nama, orang[siapa].peran);
        for (i = 0; i < 3; i++) {
            printf("%d. %s\n", i + 1, orang[siapa].tanya[i].tanya);
        }
        printf("0. Kembali\n");
        pilih = baca_pilihan(0, 3);
        if (pilih != 0) {
            printf("\n%s: \"%s\"\n", orang[siapa].nama,
                   orang[siapa].tanya[pilih - 1].jawab);
        }
    } while (pilih != 0);
}

void menu_interogasi(void) {
    int pilih, i;

    do {
        printf("\n--- INTEROGASI ---\n");
        for (i = 0; i < JUMLAH_ORANG; i++) {
            printf("%d. %s\n", i + 1, orang[i].nama);
        }
        printf("0. Kembali\n");
        pilih = baca_pilihan(0, JUMLAH_ORANG);
        if (pilih != 0) {
            menu_pertanyaan(pilih - 1);
        }
    } while (pilih != 0);
}

/* ---------- PENGUNGKAPAN (logmat dihitung di sini) ---------- */

void ungkap(int tuduhan) {
    int i, t, ketemu;

    printf("\n=========================================\n");
    if (tuduhan == PELAKU) {
        printf("  Tuduhanmu benar. Pelakunya %s.\n", orang[PELAKU].nama);
    } else {
        printf("  Belum tepat. %s bukan pelakunya.\n", orang[tuduhan].nama);
    }
    printf("=========================================\n");
    printf("Ini kenapa, langkah demi langkah.\n");
    lanjut();

    /* --- bagian 1: syarat pelaku --- */
    printf("[1] SYARAT PELAKU\n");
    printf("Laptop masih tersambung Wi-Fi di dalam lab sampai ");
    cetak_jam(WAKTU_PUTUS);
    printf(".\nJam segitu juga pintu darurat terbuka, dan pintu itu cuma bisa dibuka\n");
    printf("dari dalam. Setelah 16.38 nggak ada yang keluar lewat pintu depan.\n");
    printf("Jadi yang membawa laptop pasti orang yang masih ada di dalam lab\n");
    printf("pada pukul ");
    cetak_jam(WAKTU_PUTUS);
    printf(".\n");
    lanjut();

    /* --- bagian 2: pembuktian dengan kasus --- */
    printf("[2] PEMBUKTIAN DENGAN KASUS (uji tiap tersangka)\n");
    for (i = ANDI; i <= SARI; i++) {
        printf("Kalau pelakunya %s", orang[i].nama);
        if (i == tuduhan) {
            printf(" (tuduhanmu)");
        }
        printf(": ");
        if (di_dalam(i, WAKTU_PUTUS) == KELUAR) {
            printf("TIDAK MUNGKIN. Tercatat keluar jam ");
            cetak_jam(keluar_terakhir(i, WAKTU_PUTUS));
            printf(" dan tidak masuk lagi sebelum ");
            cetak_jam(WAKTU_PUTUS);
            printf(".\n");
        } else {
            printf("MASIH COCOK. Nggak ada catatan keluar sebelum ");
            cetak_jam(WAKTU_PUTUS);
            printf(".\n");
            if (keluar_tak_tercatat(i)) {
                printf("   Bahkan %s tercatat masuk lagi jam 17.30 tanpa pernah tercatat\n",
                       orang[i].nama);
                printf("   keluar. Berarti dia keluar lewat jalan yang tidak terekam:\n");
                printf("   pintu darurat.\n");
            }
        }
    }
    printf("Hanya satu yang tidak bisa disingkirkan.\n");
    lanjut();

    /* --- bagian 3: menguji kesaksian --- */
    printf("[3] MENGUJI KESAKSIAN\n\n");

    /* eksistensial: ADA rekaman Andi keluar? */
    printf("Andi: \"Aku keluar lab sekitar jam setengah lima.\"\n");
    printf("  Jenis : eksistensial (ada rekaman Andi keluar)\n");
    if (pernah_keluar(ANDI)) {
        printf("  Hasil : TERBUKTI BENAR (ada rekamannya)\n");
    } else {
        printf("  Hasil : TERBUKTI SALAH. Rekaman CCTV lengkap, dan nggak ada satu\n");
        printf("          pun rekaman Andi keluar.\n");
    }

    /* universal: SEMUA waktu 15.45-17.00 Budi di lab? cari counterexample */
    printf("\nBudi: \"Aku di lab terus sampai jam lima.\"\n");
    printf("  Jenis : universal (di setiap menit dari 15.45 sampai 17.00)\n");
    ketemu = -1;
    for (t = JAM(15, 45); t <= JAM(17, 0); t++) {
        if (!di_dalam(BUDI, t)) {
            ketemu = t;
            break;
        }
    }
    if (ketemu != -1) {
        printf("  Hasil : TERBUKTI SALAH. Counterexample: jam ");
        cetak_jam(ketemu);
        printf(", Budi sudah nggak di dalam lab.\n");
    } else {
        printf("  Hasil : TIDAK TERBANTAHKAN\n");
    }

    /* universal: SEMUA waktu Bu Sari di ruang laboran? cari counterexample */
    printf("\nBu Sari: \"Aku nggak pernah keluar dari ruang laboran.\"\n");
    printf("  Jenis : universal (di setiap waktu setelah 15.50)\n");
    ketemu = -1;
    for (i = 0; i < JUMLAH_PENAMPAKAN; i++) {
        if (penampakan[i].orang == SARI) {
            ketemu = i;
            break;
        }
    }
    if (ketemu != -1) {
        printf("  Hasil : TERBUKTI SALAH. Counterexample: jam ");
        cetak_jam(penampakan[ketemu].menit);
        printf(", Bu Sari terekam di %s.\n", penampakan[ketemu].tempat);
        printf("  Akibatnya, \"Andi bersamaku terus\" juga nggak bisa dijadikan alibi.\n");
    } else {
        printf("  Hasil : TIDAK TERBANTAHKAN\n");
    }

    /* konsistensi: Citra keluar 16.38, laptop masih tersambung sampai 16.48 */
    printf("\nCitra: \"Laptopnya masih di meja waktu aku keluar jam 16.38.\"\n");
    printf("  Jenis : eksistensial (ada bukti laptop masih di lab saat itu)\n");
    if (WAKTU_PUTUS > keluar_terakhir(CITRA, WAKTU_PUTUS)) {
        printf("  Hasil : TIDAK TERBANTAHKAN. Cocok dengan log Wi-Fi (laptop masih\n");
        printf("          tersambung sampai ");
        cetak_jam(WAKTU_PUTUS);
        printf(").\n");
    }
    printf("\nCatatan: berbohong belum tentu mencuri. Budi dan Bu Sari sama-sama\n");
    printf("bohong, tapi keduanya sudah gugur di bagian [2].\n");
    lanjut();

    /* --- epilog --- */
    printf("[4] SETELAHNYA\n");
    printf("Malam itu Andi akhirnya mengaku. Beasiswanya terancam karena nilai UTS-nya\n");
    printf("jelek, dan dia butuh soal UAS. Laptopnya dibawa seluruhnya karena kata\n");
    printf("sandinya nggak bisa dibuka di tempat. Laptop itu ketemu di parkiran.\n\n");
    printf("Budi ternyata sempat keluar ke gerbang buat bayar orang yang mengerjakan\n");
    printf("tugasnya. Bu Sari meninggalkan pos untuk ngobrol sama satpam, dan takut\n");
    printf("ditegur. Keduanya bohong karena malu, bukan karena mencuri.\n\n");
    printf("Pak Raka cuma geleng-geleng, lalu bilang mau bikin soal UAS yang baru.\n");
    printf("Urusan Andi, Budi, dan Bu Sari diserahkan ke jurusan.\n\n");
    printf("Terima kasih sudah memeriksa. Kasus ditutup.\n");
}

/* return 1 kalau tuduhan jadi diajukan, 0 kalau dibatalkan */
int tuduh(void) {
    int pilih, yakin, i;

    printf("\n--- TUDUH PELAKU ---\n");
    printf("Siapa yang mengambil laptop Pak Raka?\n");
    for (i = ANDI; i <= SARI; i++) {
        printf("%d. %s\n", i, orang[i].nama);
    }
    printf("0. Batal\n");
    pilih = baca_pilihan(0, 4);
    if (pilih == 0) {
        return 0;
    }
    printf("Yakin menuduh %s? (1 = ya, 0 = batal)\n", orang[pilih].nama);
    yakin = baca_pilihan(0, 1);
    if (yakin == 0) {
        return 0;
    }
    ungkap(pilih);
    return 1;
}

/* ---------- PROGRAM UTAMA ---------- */

int main(void) {
    int pilih, selesai = 0;

    tampil_prolog();

    do {
        printf("\n=== MENU UTAMA ===\n");
        printf("1. Info lab\n");
        printf("2. Periksa bukti\n");
        printf("3. Interogasi\n");
        printf("4. Tuduh pelaku\n");
        printf("0. Keluar\n");
        pilih = baca_pilihan(0, 4);

        switch (pilih) {
            case 1: tampil_info(); break;
            case 2: menu_bukti(); break;
            case 3: menu_interogasi(); break;
            case 4: selesai = tuduh(); break;
            default: break;
        }
    } while (pilih != 0 && !selesai);

    if (pilih == 0) {
        printf("\nSampai jumpa.\n");
    }
    return 0;
}