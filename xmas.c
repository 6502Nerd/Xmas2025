#include "lib.h"
#include "xmas.h"
#include "pt3_lib.h"
#include "dflat_lib.h"

int x[20], y[20],dx[20], dy[20];

const unsigned char flake[] = {
/*
    0b00000000,
    0b00001100,
    0b00101101,
    0b00011110,
    0b00011110,
    0b00101101,
    0b00001100,
    0b00000000
*/
    0x00,
    0x0C,
    0x2D,
    0x1E,
    0x1E,
    0x2D,
    0x0C,
    0x00
};

char msgTmp[MSG_WINDOW + 1];
unsigned int msgTimer, msgMaxLen;
unsigned char msgIdx;

const char message[] =
    "                                    "
    "HAPPY CHRISTMAS 2025.... A SIMPLE DE"
    "MO IN C SHOWING PT3 PLAYING AND FAST"
    " HIGH RESOLUTION XOR CHAR PLOTTING.."
    ". BY @6502NERD.... BEST WISHES TO AL"
    "L ORIC AND RETRO COMPUTER NERDS!    "
    "                                    ";

void scrollMsg()
{
    if (gr_elapsed(msgTimer) > MSG_DELAY) {
        gr_resetTimer(&msgTimer);
        memcpy(msgTmp, &message[msgIdx++], MSG_WINDOW);
        msgTmp[MSG_WINDOW] = '\0';
        if (msgIdx >= msgMaxLen)
            msgIdx = 0;
        gr_tplot(2, 1, msgTmp);
        gr_tplot(2, 2, msgTmp);
    }
}
void init_flakes() {
    int i;
    for (i = 0; i < 20; i++) {
        x[i] = rand()%220 + 18;
        y[i] = rand()%190;
        dx[i] = (rand() % 3) + 1;
        if (rand()%2) dx[i] = -dx[i];
        dy[i] = (rand() % 3) + 1;
        gr_hplot(x[i],y[i], (unsigned char*)'*');
    }
}

void move_flakes() {
    int i;
    for (i = 0; i < 20; i++) {
        gr_hplot(x[i], y[i], (unsigned char*)'*');
        x[i] += dx[i];
        y[i] += dy[i];
        if ((x[i] < 18)||(x[i] > 230)) dx[i] = -dx[i];
        if (y[i] > 190) {
            y[i] = 0;
            x[i] = rand()%200 + 20;
            dx[i] = (rand() % 3) + 1;
            if (rand()%2) dx[i] = -dx[i];
        }
        gr_hplot(x[i], y[i], (unsigned char*)'*');
    }
}

void load_pic() {
    int i,j;
    unsigned char* src = xmaspic;
    unsigned char* dest = (unsigned char*)0xa000;
    for (j = 0; j < 200; j++) {
        src=src+2;
        dest=dest+2;
        for (i = 2; i < 40; i++) {
            *dest++ = *src++;
        }
    }
    dest=(unsigned char*)(0x9800+8*'*');
    src=(unsigned char*)flake;
    for (i = 0; i < 8; i++) {
        *dest++ = *src++;
    }
}

void main() {
    unsigned int t;

    paper(0);
    ink(7);
    hires();
    paper(0);
    ink(7);
    poke(0x26A, 10);        // No cursor or key clicks
    gr_init();
    pt3_init_irq();
    load_pic();
    pt3_init(xmassongpt3, 0);
    gr_pixmode(-1);
    init_flakes();
    gr_tplot(0,1,(char *)10);
    gr_tplot(0,2,(char *)10);
    gr_tplot(1,1,(char *)3);
    gr_tplot(1,2,(char *)1);
    msgIdx = 0;
    msgMaxLen = strlen(message) - MSG_WINDOW;
    gr_resetTimer(&msgTimer);
    gr_resetTimer(&t);
    do {
//        move_flakes();
        scrollMsg();
        if (gr_elapsed(t)>5) {
            gr_resetTimer(&t);
            move_flakes();
        }
    } while(kb_stick()==0);
}
