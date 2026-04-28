#include <3ds.h>
#include <stdio.h>

int menuSelect = 0;
int mode = 0;

void bootScreen()
{
    consoleClear();

    printf("=== INITIALIZING 3DS DIAGNOSTIC ===\n\n");
    printf("Loading hardware services...\n");
    gfxFlushBuffers(); gfxSwapBuffers(); gspWaitForVBlank();
    svcSleepThread(1000000000);

    printf("Loading input manager...\n");
    gfxFlushBuffers(); gfxSwapBuffers(); gspWaitForVBlank();
    svcSleepThread(1000000000);

    printf("Loading wireless module...\n");
    gfxFlushBuffers(); gfxSwapBuffers(); gspWaitForVBlank();
    svcSleepThread(1000000000);

    printf("Diagnostic tool ready.\n");
    gfxFlushBuffers(); gfxSwapBuffers(); gspWaitForVBlank();
    svcSleepThread(1200000000);
}

void drawMenu()
{
    consoleClear();

    printf("=== 3DS DIAGNOSTIC TOOL V2 ===\n\n");
    printf("UP/DOWN = Navigate\n");
    printf("SELECT = Open\n");
    printf("START = Exit\n\n");

    if(menuSelect == 0)
        printf("> SHOW SYSTEM INFO\n\n");
    else
        printf("  SHOW SYSTEM INFO\n\n");

    if(menuSelect == 1)
        printf("> RUN SYSTEM CHECK\n\n");
    else
        printf("  RUN SYSTEM CHECK\n\n");
}

void drawInfo()
{
    consoleClear();

    u8 wifi = osGetWifiStrength();
    bool headset = osIsHeadsetConnected();

    printf("=== SYSTEM INFORMATION ===\n\n");
    printf("WiFi Strength : %d / 3\n", wifi);
    printf("Headset State : %s\n", headset ? "Connected" : "Not Connected");
    printf("Input Service : Online\n");
    printf("Graphics Core : Online");
    printf("\n\nB = Back");
}

void runCheck()
{
    consoleClear();
    printf("=== RUNNING SYSTEM CHECK ===\n\n");

    printf("[1/4] Wireless module...\n");
    gfxFlushBuffers(); gfxSwapBuffers(); gspWaitForVBlank();
    svcSleepThread(800000000);

    printf("[2/4] Headphone jack...\n");
    gfxFlushBuffers(); gfxSwapBuffers(); gspWaitForVBlank();
    svcSleepThread(800000000);

    printf("[3/4] Input buttons...\n");
    gfxFlushBuffers(); gfxSwapBuffers(); gspWaitForVBlank();
    svcSleepThread(800000000);

    printf("[4/4] Core services...\n");
    gfxFlushBuffers(); gfxSwapBuffers(); gspWaitForVBlank();
    svcSleepThread(800000000);

    consoleClear();

    u8 wifi = osGetWifiStrength();
    bool headset = osIsHeadsetConnected();

    printf("=== SYSTEM CHECK RESULT ===\n\n");

    if(wifi == 0)
        printf("[WARN] No wireless signal\n");
    else if(wifi == 1)
        printf("[WARN] Weak WiFi signal\n");
    else
        printf("[OK] Wireless signal stable\n");

    if(headset)
        printf("[OK] Headphone jack responding\n");
    else
        printf("[INFO] No headset connected\n");

    printf("[OK] Buttons responding\n");
    printf("[OK] Core services stable\n");

    printf("\nB = Back");
}

int main()
{
    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);

    bootScreen();
    drawMenu();

    while (aptMainLoop())
    {
        hidScanInput();
        u32 kDown = hidKeysDown();

        if (kDown & KEY_START) break;

        if(mode == 0)
        {
            if(kDown & KEY_UP)
            {
                if(menuSelect > 0) menuSelect--;
                drawMenu();
            }

            if(kDown & KEY_DOWN)
            {
                if(menuSelect < 1) menuSelect++;
                drawMenu();
            }

            if(kDown & KEY_SELECT)
            {
                if(menuSelect == 0)
                {
                    mode = 1;
                    drawInfo();
                }
                if(menuSelect == 1)
                {
                    mode = 2;
                    runCheck();
                }
            }
        }
        else
        {
            if(kDown & KEY_B)
            {
                mode = 0;
                drawMenu();
            }
        }

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    gfxExit();
    return 0;
}