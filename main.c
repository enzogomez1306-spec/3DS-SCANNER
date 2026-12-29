#include <3ds.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "database.h"

#define WIDTH 400
#define HEIGHT 240
#define SCREEN_SIZE (WIDTH * HEIGHT * 2)
#define BUF_SIZE (SCREEN_SIZE * 2)
#define WAIT_TIMEOUT 1000000000ULL

static int selected = 0;
static bool showInfo = false;

static void cleanup(void) {
    camExit();
    gfxExit();
}

static void blitRGB565(void *fb, const void *img) {
    u8 *out = (u8*)fb;
    const u16 *in = (const u16*)img;
    for (int y=0; y<HEIGHT; y++) {
        for (int x=0; x<WIDTH; x++) {
            int dy = HEIGHT - 1 - y;
            u32 pos = (dy + x * HEIGHT) * 3;
            u16 px = in[y * WIDTH + x];
            out[pos]   = ((px >> 11) & 31) << 3;
            out[pos+1] = ((px >> 5) & 63) << 2;
            out[pos+2] = (px & 31) << 3;
        }
    }
}

int main(void) {
    gfxInitDefault();
    consoleInit(GFX_BOTTOM, NULL);
    gfxSetDoubleBuffering(GFX_TOP, true);
    gfxSetDoubleBuffering(GFX_BOTTOM, false);

    Result rc = camInit();
    if (R_FAILED(rc)) {
        printf("No se pudo iniciar la camara.\n");
        printf("START para salir.");
        while (aptMainLoop()) { hidScanInput(); if (hidKeysDown() & KEY_START) break; }
        gfxExit(); return 1;
    }

    CAMU_SetSize(SELECT_OUT1_OUT2, SIZE_CTR_TOP_LCD, CONTEXT_A);
    CAMU_SetOutputFormat(SELECT_OUT1_OUT2, OUTPUT_RGB_565, CONTEXT_A);
    CAMU_SetFrameRate(SELECT_OUT1_OUT2, FRAME_RATE_30);
    CAMU_SetNoiseFilter(SELECT_OUT1_OUT2, true);
    CAMU_SetAutoExposure(SELECT_OUT1_OUT2, true);
    CAMU_SetAutoWhiteBalance(SELECT_OUT1_OUT2, true);
    CAMU_SetTrimming(PORT_CAM1, false);
    CAMU_SetTrimming(PORT_CAM2, false);

    u8 *buf = (u8*)malloc(BUF_SIZE);
    if (!buf) { camExit(); gfxExit(); return 1; }

    u32 transferSize = 0;
    CAMU_GetMaxBytes(&transferSize, WIDTH, HEIGHT);
    CAMU_SetTransferBytes(PORT_BOTH, transferSize, WIDTH, HEIGHT);
    CAMU_Activate(SELECT_OUT1_OUT2);

    Handle events[4] = {0};
    CAMU_GetBufferErrorInterruptEvent(&events[0], PORT_CAM1);
    CAMU_GetBufferErrorInterruptEvent(&events[1], PORT_CAM2);
    CAMU_ClearBuffer(PORT_BOTH);
    CAMU_SynchronizeVsyncTiming(SELECT_OUT1, SELECT_OUT2);
    CAMU_StartCapture(PORT_BOTH);
    CAMU_PlayShutterSound(SHUTTER_SOUND_TYPE_MOVIE);

    printf("3DS SCANNER BETA 1.0\n");
    printf("CAMARA EN VIVO\n");
    printf("A: mostrar/ocultar ficha\n");
    printf("ARRIBA/ABAJO: recorrer catalogo\n");
    printf("START: salir\n");

    bool interrupted = false;
    s32 index = 0;
    while (aptMainLoop()) {
        hidScanInput();
        u32 down = hidKeysDown();
        if (down & KEY_START) break;
        if (down & KEY_UP) { if (selected > 0) selected--; }
        if (down & KEY_DOWN) { if (selected < (int)ITEM_COUNT-1) selected++; }
        if (down & KEY_A) showInfo = !showInfo;

        if (!events[2]) CAMU_SetReceiving(&events[2], buf, PORT_CAM1, SCREEN_SIZE, (s16)transferSize);
        if (!events[3]) CAMU_SetReceiving(&events[3], buf + SCREEN_SIZE, PORT_CAM2, SCREEN_SIZE, (s16)transferSize);
        if (interrupted) { CAMU_StartCapture(PORT_BOTH); interrupted = false; }

        Result waitRc = svcWaitSynchronizationN(&index, events, 4, false, WAIT_TIMEOUT);
        if (R_FAILED(waitRc)) continue;
        if (index == 0 || index == 1) {
            if (events[index+2]) { svcCloseHandle(events[index+2]); events[index+2]=0; }
            interrupted = true;
            continue;
        }
        if (index == 2 || index == 3) {
            if (events[index]) { svcCloseHandle(events[index]); events[index]=0; }
        }

        blitRGB565(gfxGetFramebuffer(GFX_TOP, GFX_LEFT, NULL, NULL), buf);
        gfxSet3D(false);
        gfxFlushBuffers();
        gspWaitForVBlank();
        gfxSwapBuffers();

        consoleSelect(&bottomScreen);
        consoleClear();
        printf("3DS SCANNER  |  BETA 1.0\n");
        printf("CAMARA EXTERIOR EN VIVO\n\n");
        printf("Catalogo: %lu articulos\n", (unsigned long)ITEM_COUNT);
        printf("Seleccion: %d/%lu\n", selected+1, (unsigned long)ITEM_COUNT);
        if (showInfo) {
            const Item *it=&items[selected];
            printf("\n%s\n", it->name);
            printf("Tipo: %s  Ano: %s\n", it->category, it->year);
            printf("Precio registrado: %s\n", it->price);
            printf("Exclusivo: %s\n", it->exclusive);
            printf("%s\n", it->description);
        } else {
            printf("\nA: ficha del articulo seleccionado\n");
            printf("ARRIBA/ABAJO: cambiar articulo\n");
            printf("START: salir\n");
            printf("\nNota: la camara muestra video en vivo.\n");
            printf("No identifica objetos automaticamente.\n");
        }
    }

    CAMU_StopCapture(PORT_BOTH);
    for (int i=0;i<4;i++) if (events[i]) svcCloseHandle(events[i]);
    CAMU_Activate(SELECT_NONE);
    free(buf);
    cleanup();
    return 0;
}
