/**
 * Projekt:   gameoflife_amoled
 * Hardware:  LilyGo T-Display-S3-AMOLED-Plus (1.91" RM67162, 536x240)
 *
 * Init & Touch: LilyGo_AMOLED-Bibliothek (amoled.beginAMOLED_191_SPI,
 *               amoled.getPoint, amoled.pushColors) — kein LVGL.
 * Rendering:    TFT_eSPI-Sprite als Framebuffer (wie snake_amoled).
 *
 * Steuerung:
 *   - Tippen (im Pause-Modus): Zelle unter dem Finger umschalten (lebendig/tot)
 *   - Tippen (waehrend die Simulation laeuft): pausieren
 *   - Wischen hoch:    Simulation starten/fortsetzen
 *   - Wischen runter:  Simulation pausieren
 *   - Wischen links:   Spielfeld zufaellig neu befuellen
 *   - Wischen rechts:  Spielfeld loeschen
 *   - BOOT-Taste (GPIO39, im Pause-Modus): eine Generation einzeln weiterschalten
 */

#include <Arduino.h>
#include <esp_system.h>
#include <TFT_eSPI.h>
#include <LilyGo_AMOLED.h>

// ---- Display ----
#define DISP_W 536
#define DISP_H 240

LilyGo_Class amoled;
TFT_eSPI     tft;
TFT_eSprite  spr(&tft);

// ---- Spielfeld-Raster ----
static const uint16_t CELL     = 8;
static const uint16_t GRID_W   = 67;                  // 536 px, exakt
static const uint16_t GRID_H   = 27;                  // 216 px
static const uint16_t OFFSET_X = (DISP_W - GRID_W * CELL) / 2; // 0
static const uint16_t OFFSET_Y = DISP_H - GRID_H * CELL;       // 24 (Statusleiste oben)

// ---- Farben ----
#define COL_BG      TFT_BLACK
#define COL_ALIVE   TFT_GREEN
#define COL_TEXT    TFT_WHITE
#define COL_BAR_BG  0x1082 // dunkelgrau

// ---- BOOT-Taste ----
static const uint8_t PIN_BOOT = 39;

// ---- Spielzustand ----
enum GameState { STATE_START, STATE_PAUSED, STATE_RUNNING };
GameState state = STATE_START;

static uint8_t bufA[GRID_H][GRID_W];
static uint8_t bufB[GRID_H][GRID_W];
uint8_t (*curGrid)[GRID_W] = bufA;
uint8_t (*nxtGrid)[GRID_W] = bufB;

uint32_t generation = 0;
uint32_t stepIntervalMs = 150;
uint32_t lastStepMs = 0;
bool     dirty = true; // Neuzeichnen noetig?

// ---- Touch-Wischgesten ----
bool    wasTouched = false;
int16_t touchStartX, touchStartY;
int16_t touchLastX, touchLastY;
static const int16_t SWIPE_THRESHOLD = 15;

// ---- BOOT-Taste Entprellen ----
bool     lastBootPressed = false;
uint32_t lastBootMs = 0;
static const uint32_t BOOT_DEBOUNCE_MS = 200;

// ============================================================
// Framebuffer -> Display
// ============================================================
void flush() {
    amoled.pushColors(0, 0, DISP_W, DISP_H, (uint16_t*)spr.getPointer());
}

// ============================================================
// Spielfeld-Operationen
// ============================================================
void clearGrid() {
    memset(curGrid, 0, sizeof(bufA));
    generation = 0;
    dirty = true;
}

void randomizeGrid(uint8_t percentAlive = 30) {
    for (uint16_t y = 0; y < GRID_H; y++) {
        for (uint16_t x = 0; x < GRID_W; x++) {
            curGrid[y][x] = (random(100) < percentAlive) ? 1 : 0;
        }
    }
    generation = 0;
    dirty = true;
}

uint32_t countAlive() {
    uint32_t n = 0;
    for (uint16_t y = 0; y < GRID_H; y++)
        for (uint16_t x = 0; x < GRID_W; x++)
            n += curGrid[y][x];
    return n;
}

uint8_t countNeighbors(int16_t x, int16_t y) {
    uint8_t n = 0;
    for (int8_t dy = -1; dy <= 1; dy++) {
        for (int8_t dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;
            int16_t nx = (x + dx + GRID_W) % GRID_W; // Rand umlaufend (Torus)
            int16_t ny = (y + dy + GRID_H) % GRID_H;
            n += curGrid[ny][nx];
        }
    }
    return n;
}

void stepLife() {
    for (uint16_t y = 0; y < GRID_H; y++) {
        for (uint16_t x = 0; x < GRID_W; x++) {
            uint8_t n = countNeighbors(x, y);
            uint8_t alive = curGrid[y][x];
            nxtGrid[y][x] = (alive && (n == 2 || n == 3)) || (!alive && n == 3) ? 1 : 0;
        }
    }
    auto tmp = curGrid;
    curGrid = nxtGrid;
    nxtGrid = tmp;
    generation++;
    dirty = true;
}

bool screenToGrid(int16_t sx, int16_t sy, int16_t *gx, int16_t *gy) {
    if (sy < OFFSET_Y) return false;
    int16_t x = (sx - OFFSET_X) / CELL;
    int16_t y = (sy - OFFSET_Y) / CELL;
    if (x < 0 || x >= GRID_W || y < 0 || y >= GRID_H) return false;
    *gx = x;
    *gy = y;
    return true;
}

void toggleCell(int16_t gx, int16_t gy) {
    curGrid[gy][gx] ^= 1;
    dirty = true;
}

// ============================================================
// Touch -> Wischrichtung / Tipp
// ============================================================
void handleTouch() {
    int16_t tx, ty;
    bool touched = amoled.getPoint(&tx, &ty);

    if (touched && !wasTouched) {
        touchStartX = touchLastX = tx;
        touchStartY = touchLastY = ty;
    } else if (touched) {
        touchLastX = tx;
        touchLastY = ty;
    } else if (!touched && wasTouched) {
        int16_t dx = touchLastX - touchStartX;
        int16_t dy = touchLastY - touchStartY;
        bool isSwipe = (abs(dx) >= SWIPE_THRESHOLD || abs(dy) >= SWIPE_THRESHOLD);

        if (state == STATE_START) {
            randomizeGrid();
            state = STATE_PAUSED;
        } else if (isSwipe) {
            if (abs(dx) > abs(dy)) {
                if (dx > 0) { clearGrid(); state = STATE_PAUSED; }     // rechts: loeschen
                else        { randomizeGrid(); state = STATE_PAUSED; } // links: zufaellig
            } else {
                if (dy < 0) state = STATE_RUNNING; // hoch: starten
                else        state = STATE_PAUSED;  // runter: pausieren
            }
            dirty = true;
        } else {
            // Tipp (kaum Bewegung)
            if (state == STATE_RUNNING) {
                state = STATE_PAUSED;
                dirty = true;
            } else {
                int16_t gx, gy;
                if (screenToGrid(touchLastX, touchLastY, &gx, &gy)) toggleCell(gx, gy);
            }
        }
    }
    wasTouched = touched;
}

// ============================================================
// BOOT-Taste -> Einzelschritt
// ============================================================
void handleBootButton() {
    bool pressed = (digitalRead(PIN_BOOT) == LOW);
    uint32_t now = millis();
    if (pressed && !lastBootPressed && (now - lastBootMs) >= BOOT_DEBOUNCE_MS) {
        lastBootMs = now;
        if (state != STATE_RUNNING) {
            stepLife();
        }
    }
    lastBootPressed = pressed;
}

// ============================================================
// Zeichnen
// ============================================================
void drawPlaying() {
    spr.fillRect(0, OFFSET_Y, DISP_W, DISP_H - OFFSET_Y, COL_BG);

    for (uint16_t y = 0; y < GRID_H; y++) {
        for (uint16_t x = 0; x < GRID_W; x++) {
            if (curGrid[y][x]) {
                spr.fillRect(OFFSET_X + x * CELL, OFFSET_Y + y * CELL, CELL - 1, CELL - 1, COL_ALIVE);
            }
        }
    }

    spr.fillRect(0, 0, DISP_W, OFFSET_Y, COL_BAR_BG);
    spr.setTextDatum(ML_DATUM);
    spr.setTextColor(COL_TEXT, COL_BAR_BG);
    const char* stateLabel = (state == STATE_RUNNING) ? "LAUF" : "PAUSE";
    String line = String(stateLabel) + "  Gen:" + String(generation) + "  Leben:" + String(countAlive());
    spr.drawString(line, 6, OFFSET_Y / 2, 2);
}

void drawCentered(const char* line1, const char* line2 = nullptr) {
    spr.fillScreen(COL_BG);
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(COL_TEXT, COL_BG);
    spr.drawString(line1, DISP_W / 2, DISP_H / 2 - (line2 ? 16 : 0), 4);
    if (line2) {
        spr.setTextColor(TFT_DARKGREY, COL_BG);
        spr.drawString(line2, DISP_W / 2, DISP_H / 2 + 20, 2);
    }
}

// ============================================================
// Setup / Loop
// ============================================================
void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("=== Game of Life AMOLED ===");

    pinMode(PIN_BOOT, INPUT_PULLUP);

    bool ok = amoled.beginAMOLED_191_SPI();
    if (!ok) {
        while (1) {
            Serial.println("FEHLER: Board konnte nicht initialisiert werden!");
            delay(1000);
        }
    }
    Serial.println("Display+Touch init OK");

    spr.createSprite(DISP_W, DISP_H);
    spr.setSwapBytes(true);

    randomSeed((uint32_t)esp_random());
    clearGrid();

    drawCentered("GAME OF LIFE", "Tippen/Wischen zum Start");
    flush();
}

void loop() {
    handleTouch();
    handleBootButton();

    if (state == STATE_RUNNING) {
        uint32_t now = millis();
        if (now - lastStepMs >= stepIntervalMs) {
            lastStepMs = now;
            stepLife();
        }
    }

    if (dirty && state != STATE_START) {
        drawPlaying();
        flush();
        dirty = false;
    }

    delay(5);
}
