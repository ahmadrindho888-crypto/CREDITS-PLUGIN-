#include <mod/amlmod.h>
#include <stdint.h>

MYMOD(net.zwinter.credittext, CreditText, 1.0, ZWINTERCAM)

// ====== EDIT DI SINI ======
static const char* TEKS    = "ZWINTERCAM";
static const float UKURAN  = 1.5f;   // besar huruf
static const float POS_Y   = 0.02f;  // jarak dari atas (0.02 = 2% layar)
static const int   OUTLINE = 2;      // tebal garis hitam
// ==========================

struct RGBA { uint8_t r, g, b, a; };
struct RsGlobalType { char* appName; int width; int height; };

static RsGlobalType* rs;
static void (*PrintString)(float, float, uint16_t*);
static void (*SetScale)(float);
static void (*SetFontStyle)(uint8_t);
static void (*SetColor)(RGBA*);
static void (*SetDropColor)(RGBA*);
static void (*SetEdge)(int8_t);
static void (*SetOrientation)(uint8_t);
static void (*SetProportional)(uint8_t);
static void (*SetBackground)(uint8_t, uint8_t);
static void (*SetCentreSize)(float);
static void (*RenderFontBuffer)();
static void (*DrawOrig)();

static void DrawHook()
{
    DrawOrig();

    uint16_t gxt[64];
    int i = 0;
    for (; TEKS[i] && i < 63; ++i) gxt[i] = (uint8_t)TEKS[i];
    gxt[i] = 0;

    RGBA hitam = {0, 0, 0, 255};
    RGBA putih = {240, 240, 240, 255};

    SetBackground(0, 0);
    SetProportional(1);
    SetOrientation(0);                  // rata tengah
    SetCentreSize((float)rs->width);
    SetFontStyle(3);                    // font Pricedown GTA
    SetScale(UKURAN * rs->height / 448.0f);
    SetEdge(OUTLINE);
    SetDropColor(&hitam);
    SetColor(&putih);
    PrintString(rs->width * 0.5f, rs->height * POS_Y, gxt);
    RenderFontBuffer();
}

template <class T>
static bool Cari(void* lib, T& out, const char* nama)
{
    out = (T)aml->GetSym(lib, nama);
    return out != nullptr;
}

extern "C" void OnModLoad()
{
    void* lib = aml->GetLibHandle("libGTASA.so");
    if (!lib) return;

    void* hud = nullptr;
    bool ok = Cari(lib, rs, "RsGlobal")
        && Cari(lib, PrintString, "_ZN5CFont11PrintStringEffPt")
        && Cari(lib, SetScale, "_ZN5CFont8SetScaleEf")
        && Cari(lib, SetFontStyle, "_ZN5CFont12SetFontStyleEh")
        && Cari(lib, SetColor, "_ZN5CFont8SetColorE5CRGBA")
        && Cari(lib, SetDropColor, "_ZN5CFont12SetDropColorE5CRGBA")
        && Cari(lib, SetEdge, "_ZN5CFont7SetEdgeEa")
        && Cari(lib, SetOrientation, "_ZN5CFont14SetOrientationEh")
        && Cari(lib, SetProportional, "_ZN5CFont15SetProportionalEh")
        && Cari(lib, SetBackground, "_ZN5CFont13SetBackgroundEhh")
        && Cari(lib, SetCentreSize, "_ZN5CFont13SetCentreSizeEf")
        && Cari(lib, RenderFontBuffer, "_ZN5CFont16RenderFontBufferEv")
        && Cari(lib, hud, "_ZN4CHud4DrawEv");
    if (ok) aml->Hook(hud, (void*)DrawHook, (void**)&DrawOrig);
}
