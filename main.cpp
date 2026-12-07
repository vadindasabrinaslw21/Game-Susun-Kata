// GAME SUSUN KATA (ncurses) - PROGRES 2 | Compile: g++ susun_kata_progres2.cpp -o susun_kata -lncurses
#include <ncurses/ncurses.h>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;
const int WAKTU = 25, NYAWA = 3;
string clue[3] = {"Dia dikenal dengan julukan Starboy Ngawi", "Nama daerah pemanggil member", "Sosok yang dibenci member JMK"};
string kata[3] = {"siimut", "ngawi", "suki"};          // ARRAY soal
int sisa = 0;
void animasi(int y, int x, string t, int ms) {         // ANIMASI TEKS
    for (int i = 0; i < (int)t.size(); i++) {
        mvaddch(y, x + i, t[i]);
        if (ms > 0) { refresh(); napms(ms); }          // ms = 0: tampil langsung, tanpa jeda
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
