// GAME SUSUN KATA (ncurses) | Compile: g++ susun_kata.cpp -o susun_kata -lncurses
#include <ncurses.h>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int WAKTU = 25, NYAWA = 3, MAX = 50;
string clue[3] = {"Dia dikenal dengan julukan Starboy Ngawi", "Nama daerah pemanggil member", "Sosok yang dibenci member JMK"};
string kata[3] = {"siimut", "ngawi", "suki"};          // ARRAY soal
string namaSkor[MAX];                                  // ARRAY nama
int nilaiSkor[MAX];                                    // ARRAY nilai
int jml = 0, sisa = 0;

void animasi(int y, int x, string t, int ms) {         // ANIMASI TEKS
    for (int i = 0; i < (int)t.size(); i++) {
        mvaddch(y, x + i, t[i]);
        if (ms > 0) { refresh(); napms(ms); }          // ms = 0: tampil langsung, tanpa refresh di tengah (anti kedip)
    }
}

void garis(int y, int x, string judul, int ms) {
    mvprintw(y, x, "==============================");
    mvprintw(y + 2, x, "==============================");
    animasi(y + 1, x + (30 - (int)judul.size()) / 2, judul, ms);
}

void loading() {
    erase(); garis(3, 8, "GAME  SUSUN  KATA", 80);
    mvprintw(7, 8, "Loading...");
    for (int i = 0; i <= 100; i += 2) {
        move(9, 0); clrtoeol(); move(11, 0); clrtoeol();
        mvprintw(9, 8, "[");
        for (int j = 0; j < 30; j++) {
            if (j < i * 30 / 100) printw("#"); else printw("-");
        }
        printw("] %d%%", i);
        if (i < 40) mvprintw(11, 8, "Memuat kamus kata...");
        else if (i < 80) mvprintw(11, 8, "Menyiapkan permainan...");
        else mvprintw(11, 8, "Hampir selesai...");
        refresh(); napms(60);
    }
    napms(300);
}

void muat() {                                          // FILE TEXT (baca)
    ifstream f("highscore.txt"); jml = 0;
    while (jml < MAX && f >> namaSkor[jml] >> nilaiSkor[jml]) jml++;
}

void simpan() {                                        // FILE TEXT (tulis)
    ofstream f("highscore.txt");
    for (int i = 0; i < jml; i++) f << namaSkor[i] << " " << nilaiSkor[i] << "\n";
}

void bubbleSort() {                                    // SORTING (nilai tertinggi di atas)
    for (int i = 0; i < jml - 1; i++)
        for (int j = 0; j < jml - i - 1; j++)
            if (nilaiSkor[j] < nilaiSkor[j + 1]) {
                int tn = nilaiSkor[j]; nilaiSkor[j] = nilaiSkor[j + 1]; nilaiSkor[j + 1] = tn;
                string ts = namaSkor[j]; namaSkor[j] = namaSkor[j + 1]; namaSkor[j + 1] = ts;
            }
}

int cari(string nama) {                                // SEARCHING (linear search)
    for (int i = 0; i < jml; i++)
        if (namaSkor[i] == nama) return i;
    return -1;
}

void gambar(int no, int skor, int nyawa, string huruf, string clueTampil, string jawab) {
    erase(); garis(1, 2, "SUSUN KATA", 0);
    mvprintw(5, 2, "Soal %d/3    Skor: %d    Nyawa: ", no, skor);
    for (int i = 0; i < NYAWA; i++) {
        if (i < nyawa) printw("<3 "); else printw("x  ");
    }
    mvprintw(7, 2, "CLUE : %s", clueTampil.c_str());
    mvprintw(9, 2, "Susun huruf berikut menjadi kata yang benar:");
    mvprintw(11, 8, ">>  %s <<", huruf.c_str());
    mvprintw(13, 2, "(Ketik jawaban lalu ENTER, BACKSPACE untuk hapus)");
    mvprintw(15, 2, "Waktu: %2d detik | Jawaban: %s", sisa, jawab.c_str());
    refresh();
}

// return: 1 = benar, 0 = salah, -1 = waktu habis
int ronde(int idx, string acak, int nyawa, int skor) {
    string huruf = "", jawab = "";
    int hasil = -1;
    for (int i = 0; i < (int)acak.size(); i++) { huruf += (char)(acak[i] - 32); huruf += ' '; }
    sisa = WAKTU;
    gambar(idx + 1, skor, nyawa, huruf, "", jawab);
    animasi(7, 9, clue[idx], 25);
    time_t mulai = time(0);
    timeout(100);                                      // getch() tidak menunggu lebih dari 0,1 detik
    while (sisa > 0) {
        gambar(idx + 1, skor, nyawa, huruf, clue[idx], jawab);
        int k = getch();
        sisa = WAKTU - (int)(time(0) - mulai);
        if (sisa < 0) sisa = 0;
        if (k == '\n') {
            if (jawab == kata[idx]) hasil = 1; else hasil = 0;
            break;
        }
        if (k == 127 || k == 8 || k == KEY_BACKSPACE) {
            if (jawab.size() > 0) jawab.pop_back();
        } else if (k >= 'A' && k <= 'Z') jawab += (char)(k + 32);
        else if (k >= 'a' && k <= 'z') jawab += (char)k;
    }
    timeout(-1);
    return hasil;
}

void mainGame() {
    int nyawa = NYAWA, skor = 0, i = 0;
    while (i < 3 && nyawa > 0) {
        string acak = kata[i];
        while (acak == kata[i]) {                      // acak huruf sampai berbeda dari kata asli
            for (int j = 0; j < 20; j++) {
                int a = rand() % acak.size(), b = rand() % acak.size();
                char t = acak[a]; acak[a] = acak[b]; acak[b] = t;
            }
        }
        int h = ronde(i, acak, nyawa, skor);
        if (h == 1) {
            skor += 10 + sisa; i++;
            mvprintw(17, 2, "BENAR! +%d poin (bonus waktu %d)", 10 + sisa, sisa);
        } else {
            nyawa--;
            if (h == 0) mvprintw(17, 2, "SALAH! Nyawa tersisa: %d", nyawa);
            else mvprintw(17, 2, "WAKTU HABIS! Nyawa tersisa: %d", nyawa);
            if (nyawa > 0) mvprintw(18, 2, "Coba lagi soal yang sama...");
            else mvprintw(18, 2, "Jawaban yang benar: %s", kata[i].c_str());
        }
        refresh(); napms(1800);
    }
    erase();
    if (nyawa > 0) garis(1, 2, "SELAMAT! KAMU MENANG!", 0); else garis(1, 2, "GAME OVER", 0);
    mvprintw(5, 2, "Skor akhir : %d", skor);
    mvprintw(6, 2, "Soal benar : %d/3", i);
    mvprintw(8, 2, "Masukkan nama (tanpa spasi): ");
    char b[16];
    echo(); curs_set(1); mvgetnstr(8, 31, b, 15); noecho(); curs_set(0);
    string nama = b;
    if (nama.size() == 0) nama = "Pemain";
    for (int j = 0; j < (int)nama.size(); j++)
        if (nama[j] == ' ') nama[j] = '_';
    if (jml < MAX) jml++;
    namaSkor[jml - 1] = nama; nilaiSkor[jml - 1] = skor;
    bubbleSort(); simpan();
    mvprintw(10, 2, "Peringkat kamu : %d dari %d", cari(nama) + 1, jml);
    mvprintw(12, 2, "=== HIGH SCORE ===");
    for (int j = 0; j < jml && j < 5; j++)
        mvprintw(13 + j, 2, "%d. %s  -  %d", j + 1, namaSkor[j].c_str(), nilaiSkor[j]);
    mvprintw(19, 2, "Tekan ENTER untuk kembali ke menu..."); refresh();
    while (getch() != '\n');
}

int menu() {
    int k = 0;
    while (k != '1' && k != '2') {
        erase(); garis(2, 5, "GAME  SUSUN  KATA", 0);
        mvprintw(6, 8, "[1]  Play");
        mvprintw(7, 8, "[2]  Exit Game");
        mvprintw(9, 5, "Waktu per kata : %d detik", WAKTU);
        mvprintw(10, 5, "Nyawa          : %d", NYAWA);
        mvprintw(12, 5, "Pilih menu (1/2): "); refresh();
        k = getch();
    }
    return k - '0';
}

int main() {
    srand(time(0));
    initscr(); cbreak(); noecho(); keypad(stdscr, TRUE); curs_set(0);
    muat(); bubbleSort(); loading();
    while (menu() == 1) mainGame();
    erase(); mvprintw(2, 2, "Terima kasih sudah bermain! Sampai jumpa."); refresh(); napms(1200);
    endwin();
    return 0;
}
