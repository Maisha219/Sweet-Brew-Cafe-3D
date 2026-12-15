
#if MAISHA_PART == 1        // indoor design

// ===============================================================
//  DATA : dining tables
// ===============================================================
struct Tbl { float x, z; int cloth; };
static Tbl TB[NT] = {
    {-5.6f, -6.8f, 1}, {5.6f, -6.8f, 2},
    {-2.8f, -10.6f, 0}, {2.6f, -10.6f, 1}, {6.6f, -13.2f, 2},
    {-2.8f, -14.6f, 2}, {2.4f, -14.6f, 0}, {6.4f, -16.5f, 1}
};
static const float CUSH[5][3] = {{0.75f,0.20f,0.20f},{0.20f,0.45f,0.60f},{0.25f,0.55f,0.30f},{0.85f,0.60f,0.20f},{0.55f,0.30f,0.60f}};

// ===============================================================
//  ROOM SHELL : floor, walls, wainscot, rugs
// ===============================================================
static void drawRoomShell() {
    col(0.55f, 0.53f, 0.50f); box(0, YP / 2, -12, 24.4f, YP, 16.4f);
    texFloor(texWood, -12, ZB, 12, ZF - 0.15f, YP + 0.002f, 3.0f);
    texFloor(texTile, -12, ZB, -6, -12, YP + 0.006f, 2.0f);                           // kitchen tile
    if (wL) texWallX(texBrick, ZB, ZF - 0.15f, 0, WH, -12.0f, 1, 2.0f);              // brick left wall
    col(0.94f, 0.88f, 0.76f); if (wR) quadX(ZB, ZF - 0.15f, 0, WH, 12.0f, -1);       // cream right wall
    col(0.86f, 0.57f, 0.42f); if (wB) quadZ(-12, 12, 0, WH, ZB, 1);                  // terracotta back wall
    col(0.38f, 0.24f, 0.13f);                                                         // wood wainscot
    if (wB) box(0, 0.85f, ZB + 0.06f, 24, 1.5f, 0.1f);
    if (wR) box(11.94f, 0.85f, -12, 0.1f, 1.5f, 15.7f);
    if (wL) box(-11.94f, 0.85f, -12, 0.1f, 1.5f, 15.7f);
    col(0.86f, 0.66f, 0.22f);                                                         // gold trim
    if (wB) box(0, 1.62f, ZB + 0.07f, 24, 0.06f, 0.12f);
    if (wR) box(11.93f, 1.62f, -12, 0.12f, 0.06f, 15.7f);
    if (wL) box(-11.93f, 1.62f, -12, 0.12f, 0.06f, 15.7f);
    col(0.38f, 0.10f, 0.10f); flatQuad(-1.3f, -6.1f, 1.3f, -4.4f, YP + 0.008f);      // door mat
    col(0.55f, 0.15f, 0.12f); flatQuad(-1.15f, -5.95f, 1.15f, -4.55f, YP + 0.010f);
    col(0.30f, 0.12f, 0.12f); flatQuad(8.8f, -17.8f, 11.6f, -8.2f, YP + 0.008f);     // bakery runner
    col(0.62f, 0.24f, 0.18f); flatQuad(9.0f, -17.6f, 11.4f, -8.4f, YP + 0.010f);
}

// ===============================================================
//  BACK SIGN + BACK BAR (coffee counter)
// ===============================================================
static void drawBackSign() {
    if (!wB) return;
    col(0.13f, 0.07f, 0.04f); box(0, 5.45f, ZB + 0.14f, 12.6f, 1.9f, 0.22f);
    col(0.86f, 0.66f, 0.22f);
    box(0, 6.42f, ZB + 0.14f, 12.8f, 0.1f, 0.26f); box(0, 4.48f, ZB + 0.14f, 12.8f, 0.1f, 0.26f);
    box(-6.35f, 5.45f, ZB + 0.14f, 0.1f, 1.9f, 0.26f); box(6.35f, 5.45f, ZB + 0.14f, 0.1f, 1.9f, 0.26f);
    textFit("SWEET BREW CAFE", 0.06f, 5.6f, ZB + 0.255f, 11.6f, 1.0f, 0.12f, 0.06f, 0.02f, 7.0f);
    textFit("SWEET BREW CAFE", 0, 5.65f, ZB + 0.27f, 11.6f, 1.0f, 1.0f, 0.82f, 0.28f, 4.5f);
    textFit("COFFEE & BAKERY", 0, 4.85f, ZB + 0.27f, 6.0f, 0.34f, 1.0f, 0.97f, 0.9f, 2.5f);
    int tick = (int)(simT * 6), idx = 0;
    emitOn();
    for (float x = -6.3f; x <= 6.31f; x += 0.6f, idx++) for (int k = 0; k < 2; k++) {
        float y = k ? 6.42f : 4.48f; int on = ((idx + tick) % 3 == 0);
        if (on) glColor3f(1.0f, 0.92f, 0.5f); else glColor3f(0.5f, 0.4f, 0.18f);
        ball(x, y, ZB + 0.28f, 0.07f); if (on) addHalo(x, y, ZB + 0.3f, 0.45f, 1.0f, 0.85f, 0.3f);
    }
    emitOff();
}
static void drawBackBar() {
    col(0.43f, 0.26f, 0.13f); box(0, 0.62f, -18.95f, 11.2f, 1.0f, 1.3f);
    col(0.30f, 0.17f, 0.08f); box(0, 0.25f, -18.28f, 11.0f, 0.25f, 0.05f); box(0, 0.8f, -18.28f, 11.0f, 0.08f, 0.04f);
    col(0.92f, 0.91f, 0.88f); box(0, 1.15f, -18.95f, 11.5f, 0.08f, 1.5f);
    texFloor(texMarble, -5.75f, -19.7f, 5.75f, -18.2f, 1.196f, 1.5f);
    // espresso machine
    col(0.66f, 0.68f, 0.72f); box(-3.0f, 1.65f, -19.0f, 2.0f, 0.9f, 0.8f);
    col(0.85f, 0.85f, 0.88f); box(-3.0f, 2.14f, -19.0f, 2.1f, 0.08f, 0.85f);
    col(0.12f, 0.12f, 0.14f);
    for (int i = 0; i < 2; i++) {
        float x = -3.5f + i * 1.0f; box(x, 1.6f, -18.55f, 0.36f, 0.16f, 0.2f); box(x, 1.52f, -18.35f, 0.07f, 0.07f, 0.38f);
        col(0.85f, 0.85f, 0.88f); cylY(x, 1.2f, -18.5f, 0.1f, 0.1f, 0.14f); col(0.12f, 0.12f, 0.14f);
    }
    col(0.2f, 0.2f, 0.22f); box(-3.0f, 1.24f, -18.58f, 1.8f, 0.04f, 0.4f);
    emitOn(); glColor3f(0.95f, 0.95f, 0.85f); ball(-3.9f, 1.95f, -18.58f, 0.09f); glColor3f(0.4f, 0.9f, 0.5f); ball(-2.3f, 1.95f, -18.58f, 0.04f); emitOff();
    col(0.7f, 0.7f, 0.74f); box(-2.0f, 1.55f, -18.6f, 0.04f, 0.5f, 0.04f);
    steamAt(-2.0f, 1.85f, -18.6f, 0.9f, 2);
    for (int i = 0; i < 4; i++) drawCup(-3.7f + i * 0.5f, 2.2f, -19.0f, 0.13f, 0);
    // grinder
    col(0.15f, 0.15f, 0.17f); box(-0.7f, 1.65f, -19.1f, 0.5f, 0.9f, 0.5f);
    col(0.45f, 0.27f, 0.14f); cylY(-0.7f, 2.1f, -19.1f, 0.22f, 0.16f, 0.4f);
    // cake stands
    col(0.9f, 0.9f, 0.92f); cylY(1.5f, 1.2f, -18.8f, 0.5f, 0.5f, 0.04f); cylY(1.5f, 1.24f, -18.8f, 0.05f, 0.05f, 0.3f);
    cylY(1.5f, 1.54f, -18.8f, 0.42f, 0.42f, 0.03f);
    col(0.95f, 0.72f, 0.82f); cylY(1.5f, 1.57f, -18.8f, 0.34f, 0.34f, 0.2f);
    col(0.9f, 0.15f, 0.2f); for (int i = 0; i < 6; i++) ball(1.5f + cosf(i * 1.05f) * 0.22f, 1.8f, -18.8f + sinf(i * 1.05f) * 0.22f, 0.05f);
    col(0.9f, 0.9f, 0.92f); cylY(3.0f, 1.2f, -18.8f, 0.5f, 0.5f, 0.04f);
    col(0.85f, 0.55f, 0.22f); for (int i = 0; i < 5; i++) ellip(2.75f + i * 0.13f, 1.34f, -18.8f + (i % 2) * 0.12f, 0.14f, 0.07f, 0.09f);
    // register + bell + vase
    col(0.12f, 0.12f, 0.14f); box(4.6f, 1.32f, -18.7f, 0.7f, 0.22f, 0.5f); box(4.6f, 1.55f, -18.85f, 0.5f, 0.35f, 0.04f);
    emitOn(); glColor3f(0.3f, 0.75f, 0.45f); quadZ(4.38f, 4.82f, 1.4f, 1.7f, -18.82f, 1); emitOff();
    col(0.9f, 0.7f, 0.2f); cylY(5.2f, 1.2f, -18.5f, 0.1f, 0.1f, 0.03f); ball(5.2f, 1.26f, -18.5f, 0.09f);
    col(0.8f, 0.85f, 0.92f); cylY(-5.0f, 1.2f, -18.6f, 0.1f, 0.08f, 0.3f);
    col(0.15f, 0.5f, 0.2f); cylY(-5.0f, 1.5f, -18.6f, 0.01f, 0.01f, 0.35f);
    col(0.95f, 0.3f, 0.4f); ball(-5.0f, 1.88f, -18.6f, 0.09f); ball(-4.9f, 1.8f, -18.55f, 0.07f);
    // back shelves with jars, mugs, plants
    if (wB) {
        for (int s = 0; s < 2; s++) {
            float y = 2.75f + s * 0.8f;
            col(0.4f, 0.25f, 0.13f); box(0, y, ZB + 0.3f, 11.6f, 0.07f, 0.5f);
            for (float x = -5.4f; x < 5.5f; x += 0.62f) {
                int k = (int)((hashf((int)(x * 10) + s * 77) + 1) * 2.99f) % 3;
                if (k == 0) col(0.8f, 0.55f, 0.25f); else if (k == 1) col(0.35f, 0.2f, 0.12f); else col(0.92f, 0.88f, 0.75f);
                cylY(x, y + 0.04f, ZB + 0.3f, 0.16f, 0.16f, 0.34f);
            }
        }
        col(0.1f, 0.18f, 0.14f); box(8.5f, 3.9f, ZB + 0.1f, 3.4f, 2.2f, 0.1f);          // chalk menu
        col(0.4f, 0.27f, 0.15f); box(8.5f, 5.03f, ZB + 0.1f, 3.6f, 0.1f, 0.14f); box(8.5f, 2.77f, ZB + 0.1f, 3.6f, 0.1f, 0.14f);
        textFit("TODAY'S MENU", 8.5f, 4.6f, ZB + 0.17f, 2.8f, 0.34f, 1.0f, 0.85f, 0.4f, 2.0f);
        textFit("ESPRESSO  100", 8.5f, 4.05f, ZB + 0.17f, 2.8f, 0.24f, 0.95f, 0.95f, 0.9f, 1.5f);
        textFit("LATTE  150", 8.5f, 3.6f, ZB + 0.17f, 2.8f, 0.24f, 0.95f, 0.95f, 0.9f, 1.5f);
        textFit("BURGER  350", 8.5f, 3.15f, ZB + 0.17f, 2.8f, 0.24f, 0.95f, 0.95f, 0.9f, 1.5f);
    }
}

// ===============================================================
//  KITCHEN (left-back, tiled floor)
// ===============================================================
static void drawKitchen() {
    // left-wall cabinet run with stove
    col(0.40f, 0.43f, 0.47f); box(-11.3f, 0.6f, -16.0f, 1.4f, 1.0f, 7.6f);
    col(0.80f, 0.82f, 0.85f); box(-11.2f, 1.15f, -16.0f, 1.6f, 0.08f, 7.8f);
    col(0.30f, 0.32f, 0.36f); for (int i = 0; i < 6; i++) box(-10.58f, 0.6f, -19.0f + i * 1.25f, 0.03f, 0.8f, 0.03f);
    col(0.08f, 0.08f, 0.09f); box(-11.2f, 1.21f, -16.0f, 1.3f, 0.04f, 1.7f);          // hob
    const float bx[4][2] = {{-11.5f, -16.4f}, {-10.95f, -16.4f}, {-11.5f, -15.6f}, {-10.95f, -15.6f}};
    for (int i = 0; i < 4; i++) { col(0.2f, 0.2f, 0.22f); cylY(bx[i][0], 1.23f, bx[i][1], 0.18f, 0.18f, 0.02f); }
    emitOn();
    for (int i = 0; i < 4; i++) for (int k = 0; k < 10; k++) {
        float a = k * 2 * PI / 10, f = 0.8f + 0.4f * sinf(simT * 14 + k * 1.7f + i);
        glColor3f(0.35f, 0.55f, 1.0f); ball(bx[i][0] + cosf(a) * 0.12f, 1.26f, bx[i][1] + sinf(a) * 0.12f, 0.02f * f);
    }
    emitOff();
    col(0.72f, 0.74f, 0.78f); cylY(bx[0][0], 1.25f, bx[0][1], 0.24f, 0.24f, 0.3f); cylY(bx[0][0], 1.55f, bx[0][1], 0.25f, 0.2f, 0.03f);
    col(0.2f, 0.2f, 0.22f); cylY(bx[1][0], 1.25f, bx[1][1], 0.2f, 0.2f, 0.1f); box(bx[1][0] + 0.45f, 1.36f, bx[1][1], 0.4f, 0.03f, 0.04f);
    steamAt(bx[0][0], 1.9f, bx[0][1], 1.0f, 3);
    col(0.12f, 0.12f, 0.14f); box(-10.55f, 0.58f, -16.0f, 0.05f, 0.62f, 1.4f);         // oven door
    col(0.75f, 0.75f, 0.78f); box(-10.50f, 0.8f, -16.0f, 0.04f, 0.04f, 1.0f);
    col(0.65f, 0.67f, 0.70f); box(-11.3f, 3.3f, -16.0f, 1.4f, 0.5f, 2.2f); box(-11.7f, 5.2f, -16.0f, 0.6f, 3.3f, 0.9f);   // hood
    emitOn(); glColor3f(1.0f, 0.95f, 0.75f); box(-10.62f, 3.04f, -16.0f, 0.04f, 0.04f, 1.8f); emitOff();
    if (wL) {
        texWallX(texTile, ZB + 0.3f, -12.3f, 1.25f, 3.2f, -11.98f, 1, 1.5f);
        textWall("LIVE KITCHEN", -11.9f, 4.9f, -13.4f, 90, 2.6f, 0.4f, 1.0f, 0.82f, 0.3f, 3.0f);
    }
    // back-wall cabinet + sink + fridge
    col(0.40f, 0.43f, 0.47f); box(-9.0f, 0.6f, -19.3f, 3.6f, 1.0f, 1.3f);
    col(0.80f, 0.82f, 0.85f); box(-9.0f, 1.15f, -19.3f, 3.8f, 0.08f, 1.5f);
    col(0.45f, 0.48f, 0.52f); box(-9.0f, 1.2f, -19.3f, 1.2f, 0.03f, 0.7f);
    col(0.85f, 0.87f, 0.9f); cylY(-9.0f, 1.2f, -19.6f, 0.03f, 0.03f, 0.4f); box(-9.0f, 1.58f, -19.45f, 0.04f, 0.04f, 0.32f);
    if (wB) texWallZ(texTile, -10.8f, -7.2f, 1.25f, 3.2f, ZB + 0.02f, 1, 1.5f);
    col(0.78f, 0.74f, 0.66f); box(-9.0f, 4.0f, ZB + 0.35f, 3.6f, 1.1f, 0.7f);
    col(0.5f, 0.46f, 0.4f); box(-9.9f, 4.0f, ZB + 0.72f, 0.03f, 1.0f, 0.03f); box(-9.0f, 4.0f, ZB + 0.72f, 0.03f, 1.0f, 0.03f); box(-8.1f, 4.0f, ZB + 0.72f, 0.03f, 1.0f, 0.03f);
    col(0.82f, 0.84f, 0.87f); box(-6.6f, 1.2f, -19.2f, 1.2f, 2.4f, 1.2f);
    col(0.25f, 0.25f, 0.27f); box(-6.0f, 1.5f, -18.65f, 0.04f, 0.7f, 0.04f); box(-6.0f, 0.8f, -18.65f, 0.04f, 0.4f, 0.04f);
    // prep island + marble top + food
    col(0.45f, 0.29f, 0.17f); box(-8.6f, 0.6f, -14.0f, 3.8f, 1.0f, 1.1f);
    col(0.9f, 0.9f, 0.88f); box(-8.6f, 1.15f, -14.0f, 4.0f, 0.08f, 1.3f);
    texFloor(texMarble, -10.6f, -14.65f, -6.6f, -13.35f, 1.196f, 1.5f);
    col(0.6f, 0.4f, 0.2f); box(-9.6f, 1.22f, -14.0f, 0.8f, 0.04f, 0.5f);
    col(0.85f, 0.15f, 0.10f); ball(-8.5f, 1.3f, -14.1f, 0.1f); ball(-8.3f, 1.3f, -13.9f, 0.09f); ball(-8.2f, 1.3f, -14.3f, 0.09f);
    col(0.25f, 0.65f, 0.2f); ball(-7.6f, 1.31f, -14.0f, 0.12f); col(0.95f, 0.6f, 0.15f); ball(-7.2f, 1.3f, -13.8f, 0.09f);
    col(0.9f, 0.9f, 0.95f); cylY(-7.0f, 1.2f, -14.3f, 0.18f, 0.22f, 0.12f);
    for (int i = 0; i < 3; i++) {                                                     // stools
        float sx = -10.0f + i * 1.4f;
        col(0.2f, 0.2f, 0.22f); for (int l = 0; l < 3; l++) box(sx + cosf(l * 2.09f) * 0.15f, 0.5f, -12.7f + sinf(l * 2.09f) * 0.15f, 0.04f, 0.76f, 0.04f);
        col(0.75f, 0.30f, 0.18f); cylY(sx, 0.9f, -12.7f, 0.24f, 0.24f, 0.08f);
    }
}

// ===============================================================
//  BAKERY + CASHIER (right side)
// ===============================================================
static void drawBakery() {
    col(0.43f, 0.26f, 0.13f); box(10.4f, 0.6f, -13.0f, 1.4f, 1.0f, 9.0f);
    col(0.30f, 0.17f, 0.08f); box(9.68f, 0.6f, -13.0f, 0.04f, 0.8f, 8.6f);
    col(0.92f, 0.91f, 0.88f); box(10.3f, 1.14f, -13.0f, 1.7f, 0.08f, 9.2f);
    texFloor(texMarble, 9.45f, -17.6f, 11.15f, -8.4f, 1.186f, 1.5f);
    col(0.25f, 0.18f, 0.12f);                                                         // glass case frame
    for (int i = 0; i < 5; i++) box(9.78f, 1.67f, -17.4f + i * 2.15f, 0.05f, 0.9f, 0.05f);
    box(9.78f, 1.2f, -13.0f, 0.05f, 0.05f, 8.7f); box(9.78f, 2.12f, -13.0f, 0.05f, 0.05f, 8.7f);
    col(0.88f, 0.88f, 0.9f); box(10.4f, 1.58f, -13.0f, 1.2f, 0.03f, 8.4f); box(10.4f, 2.14f, -13.0f, 1.3f, 0.04f, 8.6f);
    emitOn(); glColor3f(1.0f, 0.93f, 0.75f); box(10.4f, 2.08f, -13.0f, 0.9f, 0.03f, 8.0f); emitOff();
    for (int i = 0; i < 8; i++) {                                                     // items
        float z = -17.0f + i * 1.0f;
        int k = i % 4;
        if (k == 0) { col(0.92f, 0.68f, 0.82f); cylY(10.4f, 1.24f, z, 0.26f, 0.26f, 0.18f); col(0.9f, 0.15f, 0.2f); ball(10.4f, 1.46f, z, 0.05f); }
        else if (k == 1) { col(0.55f, 0.32f, 0.18f); cylY(10.4f, 1.24f, z, 0.26f, 0.26f, 0.18f); col(0.98f, 0.9f, 0.8f); cylY(10.4f, 1.42f, z, 0.26f, 0.26f, 0.02f); }
        else if (k == 2) { col(0.88f, 0.58f, 0.22f); for (int j = 0; j < 3; j++) ellip(10.4f, 1.3f, z - 0.25f + j * 0.25f, 0.2f, 0.09f, 0.12f); }
        else { col(0.8f, 0.5f, 0.22f); ellip(10.4f, 1.34f, z, 0.35f, 0.11f, 0.14f); }
        int m = (i + 2) % 4;                                                          // upper shelf
        if (m == 0) { col(0.95f, 0.45f, 0.55f); for (int j = 0; j < 3; j++) { cylY(10.4f, 1.62f, z - 0.25f + j * 0.25f, 0.09f, 0.1f, 0.1f); col(0.98f, 0.85f, 0.9f); ball(10.4f, 1.75f, z - 0.25f + j * 0.25f, 0.09f); col(0.95f, 0.45f, 0.55f); } }
        else if (m == 1) { col(0.85f, 0.50f, 0.22f); for (int j = 0; j < 3; j++) { glPushMatrix(); glTranslatef(10.4f, 1.7f, z - 0.25f + j * 0.25f); glRotatef(90, 1, 0, 0); glutSolidTorus(0.03, 0.08, 10, 16); glPopMatrix(); } }
        else if (m == 2) { col(0.9f, 0.62f, 0.25f); ellip(10.4f, 1.68f, z, 0.3f, 0.1f, 0.14f); ellip(10.4f, 1.68f, z + 0.3f, 0.28f, 0.1f, 0.13f); }
        else { const float MC[3][3] = {{0.95f,0.5f,0.6f},{0.5f,0.85f,0.55f},{0.95f,0.85f,0.4f}}; for (int j = 0; j < 3; j++) { col(MC[j][0], MC[j][1], MC[j][2]); ball(10.4f, 1.64f, z - 0.2f + j * 0.2f, 0.07f); } }
    }
    col(0.12f, 0.12f, 0.14f); box(10.3f, 1.34f, -8.9f, 0.5f, 0.24f, 0.6f);          // register
    emitOn(); glColor3f(0.3f, 0.75f, 0.45f); quadX(-9.1f, -8.7f, 1.4f, 1.62f, 10.04f, -1); emitOff();
    col(0.2f, 0.2f, 0.22f); box(10.7f, 1.22f, -9.4f, 0.2f, 0.06f, 0.14f);
    col(0.85f, 0.9f, 0.95f); cylY(10.7f, 1.18f, -8.45f, 0.1f, 0.1f, 0.22f); col(0.9f, 0.75f, 0.2f); ball(10.7f, 1.3f, -8.45f, 0.05f);
    col(0.92f, 0.8f, 0.55f); box(10.0f, 1.28f, -8.45f, 0.3f, 0.2f, 0.18f);
    if (wR) {
        for (int s = 0; s < 3; s++) {
            float y = 2.8f + s * 0.75f;
            col(0.4f, 0.25f, 0.13f); box(11.7f, y, -13.0f, 0.6f, 0.06f, 8.6f);
            for (int i = 0; i < 6; i++) {
                float z = -16.8f + i * 1.45f;
                col(0.66f, 0.5f, 0.28f); box(11.7f, y + 0.18f, z, 0.45f, 0.28f, 0.7f);
                col(0.82f, 0.52f, 0.22f); ellip(11.7f, y + 0.36f, z - 0.12f, 0.17f, 0.1f, 0.3f); ellip(11.7f, y + 0.36f, z + 0.2f, 0.17f, 0.1f, 0.26f);
            }
        }
        col(0.13f, 0.07f, 0.04f); box(11.88f, 5.95f, -13.0f, 0.12f, 1.1f, 6.6f);
        textWall("FRESH BAKERY", 11.8f, 5.95f, -13.0f, -90, 6.0f, 0.75f, 1.0f, 0.82f, 0.28f, 4.0f);
    }
}

// ===============================================================
//  LOUNGE (sofa, armchair, coffee table, bookshelf, lamp)
// ===============================================================
static void drawLounge() {
    col(0.50f, 0.16f, 0.14f); flatQuad(-11.6f, -10.8f, -6.4f, -5.4f, YP + 0.008f);   // rug
    col(0.93f, 0.86f, 0.70f); flatQuad(-11.35f, -10.55f, -6.65f, -5.65f, YP + 0.010f);
    col(0.70f, 0.28f, 0.20f); flatQuad(-11.1f, -10.3f, -6.9f, -5.9f, YP + 0.012f);
    // sofa
    col(0.20f, 0.26f, 0.40f);
    box(-11.0f, 0.4f, -8.2f, 1.0f, 0.35f, 3.4f); box(-11.55f, 0.85f, -8.2f, 0.3f, 0.95f, 3.4f);
    box(-11.0f, 0.55f, -6.55f, 1.0f, 0.6f, 0.3f); box(-11.0f, 0.55f, -9.85f, 1.0f, 0.6f, 0.3f);
    col(0.15f, 0.1f, 0.08f); for (int i = 0; i < 4; i++) box(-10.6f + (i % 2) * -0.8f, 0.12f, -9.7f + (i / 2) * 3.0f, 0.08f, 0.14f, 0.08f);
    col(0.30f, 0.36f, 0.52f);
    for (int k = -1; k <= 1; k++) { box(-10.85f, 0.64f, -8.2f + k * 1.05f, 0.8f, 0.18f, 0.95f); box(-11.3f, 1.0f, -8.2f + k * 1.05f, 0.22f, 0.55f, 0.95f); }
    col(0.9f, 0.7f, 0.2f); ellip(-11.0f, 1.0f, -9.3f, 0.12f, 0.25f, 0.25f); col(0.8f, 0.25f, 0.25f); ellip(-11.0f, 1.0f, -7.1f, 0.12f, 0.25f, 0.25f);
    // coffee table
    col(0.35f, 0.2f, 0.1f); cylY(-8.9f, YP + 0.4f, -8.2f, 0.62f, 0.62f, 0.05f);
    for (int l = 0; l < 3; l++) box(-8.9f + cosf(l * 2.09f) * 0.4f, YP + 0.2f, -8.2f + sinf(l * 2.09f) * 0.4f, 0.05f, 0.4f, 0.05f);
    col(0.7f, 0.2f, 0.2f); box(-9.1f, YP + 0.47f, -8.1f, 0.4f, 0.05f, 0.3f); col(0.2f, 0.4f, 0.6f); box(-9.1f, YP + 0.52f, -8.1f, 0.35f, 0.05f, 0.26f);
    drawCup(-8.6f, YP + 0.46f, -8.3f, 0.13f, 0);
    col(0.15f, 0.5f, 0.2f); ball(-8.8f, YP + 0.6f, -8.5f, 0.1f);
    // armchair
    glPushMatrix(); glTranslatef(-8.9f, YP, -10.4f);
    col(0.62f, 0.28f, 0.2f); box(0, 0.38f, 0, 0.9f, 0.3f, 0.9f); box(0, 0.85f, -0.4f, 0.9f, 0.9f, 0.14f);
    box(-0.45f, 0.6f, 0, 0.14f, 0.55f, 0.9f); box(0.45f, 0.6f, 0, 0.14f, 0.55f, 0.9f);
    col(0.72f, 0.36f, 0.26f); box(0, 0.58f, 0.02f, 0.7f, 0.14f, 0.7f);
    col(0.15f, 0.1f, 0.08f); for (int i = 0; i < 4; i++) box((i % 2 ? 0.35f : -0.35f), 0.1f, (i < 2 ? 0.35f : -0.35f), 0.07f, 0.2f, 0.07f);
    glPopMatrix();
    // floor lamp
    col(0.15f, 0.15f, 0.16f); cylY(-11.2f, YP, -5.6f, 0.15f, 0.15f, 0.03f); cylY(-11.2f, YP, -5.6f, 0.025f, 0.025f, 1.7f);
    col(0.95f, 0.85f, 0.6f); cylY(-11.2f, YP + 1.55f, -5.6f, 0.3f, 0.2f, 0.34f);
    emitOn(); glColor3f(1.0f, 0.92f, 0.65f); ball(-11.2f, YP + 1.62f, -5.6f, 0.12f); emitOff();
    addHalo(-11.2f, YP + 1.65f, -5.6f, 1.6f, 1.0f, 0.8f, 0.4f);
    // bookshelf
    if (wL) {
        col(0.35f, 0.2f, 0.1f); box(-11.75f, 1.5f, -11.1f, 0.5f, 3.0f, 1.9f);
        col(0.22f, 0.12f, 0.06f); box(-11.97f, 1.5f, -11.1f, 0.06f, 2.9f, 1.8f);
        for (int s = 0; s < 4; s++) {
            float y = 0.45f + s * 0.68f;
            col(0.4f, 0.24f, 0.12f); box(-11.7f, y, -11.1f, 0.48f, 0.05f, 1.85f);
            for (int b = 0; b < 12; b++) {
                float h = 0.32f + 0.1f * hashf(b * 3 + s * 17), z = -11.95f + b * 0.145f; int c = (b + s * 3) % 5;
                col(CUSH[c][0], CUSH[c][1], CUSH[c][2]); box(-11.7f, y + 0.03f + h / 2, z, 0.3f, h, 0.1f);
            }
        }
    }
}

// ===============================================================
//  DINING : chairs, tables, items
// ===============================================================
static void drawChairI(float x, float z, float yaw, int ci) {
    glPushMatrix(); glTranslatef(x, YP, z); glRotatef(yaw, 0, 1, 0);
    col(0.28f, 0.16f, 0.08f);
    for (int i = 0; i < 4; i++) box((i % 2 ? 0.2f : -0.2f), 0.24f, (i < 2 ? 0.2f : -0.2f), 0.05f, 0.48f, 0.05f);
    col(0.34f, 0.2f, 0.1f); box(0, 0.5f, 0, 0.5f, 0.06f, 0.5f);
    col(CUSH[ci % 5][0], CUSH[ci % 5][1], CUSH[ci % 5][2]); box(0, 0.56f, 0, 0.44f, 0.07f, 0.44f);
    col(0.28f, 0.16f, 0.08f); box(-0.21f, 0.8f, -0.23f, 0.04f, 0.6f, 0.05f); box(0.21f, 0.8f, -0.23f, 0.04f, 0.6f, 0.05f);
    box(0, 1.08f, -0.23f, 0.5f, 0.08f, 0.05f); box(0, 0.7f, -0.23f, 0.38f, 0.04f, 0.03f);
    col(CUSH[ci % 5][0], CUSH[ci % 5][1], CUSH[ci % 5][2]); box(0, 0.9f, -0.2f, 0.38f, 0.26f, 0.05f);
    glPopMatrix();
}
static void drawTableI(int i) {
    Tbl t = TB[i];
    col(0.55f, 0.38f, 0.18f); discUp(t.x, YP + 0.009f + i * 0.0001f, t.z, 1.72f);
    col(0.34f, 0.17f, 0.15f); discUp(t.x, YP + 0.012f + i * 0.0001f, t.z, 1.62f);
    glPushMatrix(); glTranslatef(t.x, YP, t.z);
    col(0.18f, 0.12f, 0.08f); cylY(0, 0, 0, 0.42f, 0.42f, 0.05f); cylY(0, 0.05f, 0, 0.08f, 0.08f, 0.72f);
    if (t.cloth == 0) { col(0.50f, 0.28f, 0.12f); cylY(0, 0.77f, 0, 0.95f, 0.95f, 0.07f); }
    else {
        if (t.cloth == 1) col(0.93f, 0.9f, 0.82f); else col(0.78f, 0.14f, 0.14f);
        cylY(0, 0.5f, 0, 0.99f, 0.99f, 0.3f); cylY(0, 0.76f, 0, 0.96f, 0.96f, 0.07f);
        if (t.cloth == 1) col(0.85f, 0.8f, 0.7f); else col(0.62f, 0.1f, 0.1f);
        cylY(0, 0.5f, 0, 1.0f, 1.0f, 0.04f);
    }
    float top = 0.84f;
    col(0.8f, 0.85f, 0.9f); cylY(0, top, 0, 0.07f, 0.06f, 0.16f);
    col(0.15f, 0.5f, 0.2f); cylY(0, top + 0.14f, 0, 0.008f, 0.008f, 0.2f);
    const float FC[4][3] = {{0.95f,0.25f,0.4f},{1.0f,0.8f,0.15f},{0.95f,0.95f,0.95f},{0.65f,0.3f,0.85f}};
    col(FC[i % 4][0], FC[i % 4][1], FC[i % 4][2]); ball(0, top + 0.37f, 0, 0.07f); ball(0.06f, top + 0.3f, 0.02f, 0.05f);
    col(0.95f, 0.9f, 0.75f); cylY(0.5f, top, -0.4f, 0.04f, 0.04f, 0.1f);                // candle
    emitOn(); glColor3f(1.0f, 0.8f, 0.3f); ball(0.5f, top + 0.13f, -0.4f, 0.025f + 0.005f * sinf(simT * 12 + i)); emitOff();
    addHalo(t.x + 0.5f, YP + top + 0.13f, t.z - 0.4f, 0.5f, 1.0f, 0.75f, 0.3f);
    glPopMatrix();
    drawChairI(t.x, t.z - 1.3f, 0, t.cloth == 2 ? 3 : 0); drawChairI(t.x, t.z + 1.3f, 180, t.cloth == 2 ? 3 : 0);
    drawChairI(t.x - 1.3f, t.z, 90, t.cloth == 2 ? 3 : 0); drawChairI(t.x + 1.3f, t.z, -90, t.cloth == 2 ? 3 : 0);
}
static void drawDining() { for (int i = 0; i < NT; i++) drawTableI(i); }

// ===============================================================
//  DECOR : plants, wall art, clock
// ===============================================================
static void drawPlantI(float x, float z, float s) {
    glPushMatrix(); glTranslatef(x, YP, z); glScalef(s, s, s);
    col(0.70f, 0.32f, 0.16f); cylY(0, 0, 0, 0.3f, 0.25f, 0.55f);
    col(0.86f, 0.66f, 0.22f); cylY(0, 0.5f, 0, 0.33f, 0.33f, 0.05f);
    col(0.2f, 0.12f, 0.07f); discUp(0, 0.56f, 0, 0.27f);
    for (int i = 0; i < 9; i++) {
        float a = i * 40.0f * PI / 180.0f; float g = 0.40f + 0.12f * (i % 3);
        col(0.12f, g, 0.18f); ellip(sinf(a) * 0.28f, 1.1f + 0.15f * (i % 3), cosf(a) * 0.28f, 0.14f, 0.5f, 0.14f);
    }
    col(0.16f, 0.55f, 0.2f); ellip(0, 1.5f, 0, 0.18f, 0.6f, 0.18f);
    glPopMatrix();
}
static void drawFrameArt(float x, float y, float z, float rotY, float w, float h, int idx) {
    glPushMatrix(); glTranslatef(x, y, z); glRotatef(rotY, 0, 1, 0);
    col(0.30f, 0.17f, 0.08f); box(0, 0, 0, w, h, 0.08f);
    col(0.96f, 0.93f, 0.86f); box(0, 0, 0.03f, w - 0.12f, h - 0.12f, 0.03f);
    const float P[4][3] = {{0.85f,0.45f,0.25f},{0.25f,0.5f,0.6f},{0.9f,0.75f,0.3f},{0.6f,0.3f,0.5f}};
    col(P[idx % 4][0], P[idx % 4][1], P[idx % 4][2]); box(-w * 0.12f, h * 0.08f, 0.055f, w * 0.35f, h * 0.4f, 0.01f);
    col(P[(idx + 1) % 4][0], P[(idx + 1) % 4][1], P[(idx + 1) % 4][2]); box(w * 0.14f, -h * 0.1f, 0.06f, w * 0.3f, h * 0.3f, 0.01f);
    glPopMatrix();
}
static void drawClock(float x, float y, float z) {
    col(0.3f, 0.17f, 0.08f); cylY(x, y, z, 0.62f, 0.62f, 0.1f);
    glPushMatrix(); glTranslatef(x, y, z); glRotatef(0, 0, 1, 0);
    col(0.97f, 0.95f, 0.9f); glTranslatef(0, 0, 0.11f); gluDisk(Q, 0, 0.54f, 28, 1);
    glDisable(GL_LIGHTING); glColor4f(0.1f, 0.1f, 0.1f, gA);
    for (int k = 0; k < 12; k++) { float a = k * PI / 6; glPushMatrix(); glTranslatef(sinf(a) * 0.46f, cosf(a) * 0.46f, 0.005f); glScalef(0.03f, 0.08f, 0.01f); glRotatef(0, 0, 0, 1); glutSolidCube(1); glPopMatrix(); }
    float sec = fmodf(simT, 60.0f) * 6.0f, mn = 120.0f + simT * 0.1f, hr = 300.0f + simT * 0.00833f;
    glPushMatrix(); glRotatef(-hr, 0, 0, 1); glTranslatef(0, 0.15f, 0.01f); glScalef(0.04f, 0.3f, 0.01f); glutSolidCube(1); glPopMatrix();
    glPushMatrix(); glRotatef(-mn, 0, 0, 1); glTranslatef(0, 0.21f, 0.015f); glScalef(0.03f, 0.42f, 0.01f); glutSolidCube(1); glPopMatrix();
    glColor4f(0.8f, 0.1f, 0.1f, gA);
    glPushMatrix(); glRotatef(-sec, 0, 0, 1); glTranslatef(0, 0.22f, 0.02f); glScalef(0.015f, 0.46f, 0.01f); glutSolidCube(1); glPopMatrix();
    glEnable(GL_LIGHTING); glPopMatrix();
}
static void drawDecor() {
    drawPlantI(-5.2f, -19.0f, 1.1f); drawPlantI(5.4f, -19.0f, 1.1f);
    drawPlantI(-1.9f, -5.0f, 1.0f);  drawPlantI(1.9f, -5.0f, 1.0f);
    drawPlantI(-11.2f, -4.9f, 0.9f); drawPlantI(11.2f, -5.4f, 1.1f); drawPlantI(-11.0f, -19.0f, 0.8f);
    if (wR) { drawFrameArt(11.92f, 3.6f, -6.6f, -90, 1.5f, 1.1f, 0); drawFrameArt(11.92f, 3.6f, -5.0f, -90, 1.0f, 1.4f, 1); }
    if (wB) { drawClock(8.5f, 6.0f, ZB + 0.06f); drawFrameArt(-9.0f, 5.9f, ZB + 0.06f, 0, 1.6f, 0.9f, 2); }
    if (wL) { drawFrameArt(-11.92f, 3.9f, -7.4f, 90, 1.6f, 1.2f, 3); drawFrameArt(-11.92f, 3.9f, -9.4f, 90, 1.0f, 1.0f, 1); }
}

// ===============================================================
//  CEILING GROUP (beams, fans, pendants, string lights) - fades when camera goes up
// ===============================================================
static void drawFan(float x, float z) {
    glPushMatrix(); glTranslatef(x, 6.15f, z);
    col(0.2f, 0.14f, 0.1f); cylY(0, 0, 0, 0.03f, 0.03f, 0.8f); cylY(0, -0.1f, 0, 0.2f, 0.2f, 0.16f);
    glPushMatrix(); glRotatef(simT * 220.0f, 0, 1, 0);
    for (int k = 0; k < 4; k++) { glPushMatrix(); glRotatef(k * 90.0f, 0, 1, 0); col(0.45f, 0.28f, 0.14f); box(0.75f, -0.03f, 0, 1.1f, 0.03f, 0.22f); glPopMatrix(); }
    glPopMatrix();
    emitOn(); glColor4f(1.0f, 0.93f, 0.7f, gA); ball(0, -0.22f, 0, 0.11f); emitOff();
    if (gA > 0.6f) addHalo(x, 5.9f, z, 1.2f, 1.0f, 0.85f, 0.45f);
    glPopMatrix();
}
static void drawCeilingGroup() {
    glDepthMask(gA < 0.99f ? GL_FALSE : GL_TRUE);
    col(0.94f, 0.89f, 0.78f); ceilQuad(-12, ZB, 12, ZF - 0.15f, WH - 0.05f);
    col(0.3f, 0.17f, 0.08f);
    for (int i = 0; i < 4; i++) box(0, 6.72f, -6.0f - i * 4.0f, 24, 0.3f, 0.34f);
    for (int i = -1; i <= 1; i++) box(i * 8.0f, 6.8f, -12, 0.28f, 0.18f, 16);
    col(0.93f, 0.88f, 0.78f); box(0, 6.85f, ZB + 0.1f, 24, 0.2f, 0.2f); box(-11.9f, 6.85f, -12, 0.2f, 0.2f, 16); box(11.9f, 6.85f, -12, 0.2f, 0.2f, 16);
    drawFan(-3.5f, -12.5f); drawFan(4.0f, -12.5f);
    // pendants over tables
    for (int i = 0; i < NT; i++) {
        float x = TB[i].x, z = TB[i].z;
        col(0.1f, 0.1f, 0.1f); cylY(x, 3.75f, z, 0.012f, 0.012f, 3.1f);
        col(0.92f, 0.58f, 0.22f); cylY(x, 3.3f, z, 0.45f, 0.12f, 0.4f);
        emitOn(); glColor4f(1.0f, 0.93f, 0.7f, gA); ball(x, 3.32f, z, 0.11f); emitOff();
        if (gA > 0.6f) addHalo(x, 3.2f, z, 1.5f, 1.0f, 0.8f, 0.4f);
    }
    // chandelier
    col(0.86f, 0.66f, 0.22f); cylY(0, 5.0f, -8.6f, 0.025f, 0.025f, 1.9f); ball(0, 5.0f, -8.6f, 0.16f);
    glPushMatrix(); glTranslatef(0, 5.0f, -8.6f); glRotatef(90, 1, 0, 0); glutSolidTorus(0.05, 0.9, 8, 28); glPopMatrix();
    for (int i = 0; i < 8; i++) {
        float cx = cosf(i * PI / 4) * 0.9f, cz = -8.6f + sinf(i * PI / 4) * 0.9f;
        col(0.86f, 0.66f, 0.22f); cylY(cx, 5.0f, cz, 0.07f, 0.05f, 0.14f);
        emitOn(); glColor4f(1.0f, 0.93f, 0.7f, gA); ball(cx, 5.22f, cz, 0.09f); emitOff();
        if (gA > 0.6f) addHalo(cx, 5.22f, cz, 0.6f, 1.0f, 0.85f, 0.45f);
    }
    // pot rack above kitchen island
    col(0.15f, 0.15f, 0.16f); box(-8.6f, 4.5f, -14.0f, 3.0f, 0.05f, 0.05f);
    box(-9.8f, 5.7f, -14.0f, 0.02f, 2.3f, 0.02f); box(-7.4f, 5.7f, -14.0f, 0.02f, 2.3f, 0.02f);
    for (int i = 0; i < 4; i++) { col(0.7f, 0.72f, 0.76f); cylY(-9.7f + i * 0.8f, 3.95f, -14.0f, 0.2f, 0.18f, 0.12f); col(0.15f, 0.15f, 0.16f); box(-9.7f + i * 0.8f, 4.3f, -14.0f, 0.02f, 0.4f, 0.02f); }
    // hanging plants
    for (int i = 0; i < 3; i++) {
        float x = -7.5f + i * 7.5f, z = -17.2f;
        col(0.12f, 0.12f, 0.12f); box(x, 5.6f, z, 0.015f, 2.5f, 0.015f);
        col(0.7f, 0.32f, 0.16f); cylY(x, 4.3f, z, 0.3f, 0.2f, 0.3f);
        for (int k = 0; k < 7; k++) { col(0.12f, 0.5f, 0.18f); float a = k * 0.9f; ellip(x + sinf(a) * 0.3f, 4.1f - 0.15f * (k % 3), z + cosf(a) * 0.3f, 0.08f, 0.3f + 0.1f * (k % 3), 0.08f); }
    }
    // string lights
    for (int row = 0; row < 2; row++) {
        float z = row ? -16.0f : -7.2f;
        emitOn(); glColor4f(0.2f, 0.2f, 0.2f, gA); glBegin(GL_LINE_STRIP);
        for (int i = 0; i <= 24; i++) { float x = -11.8f + i * 0.98f, u = (x / 11.8f); glVertex3f(x, 6.55f - 0.5f * (1 - u * u), z); }
        glEnd();
        for (int i = 0; i <= 24; i++) {
            float x = -11.8f + i * 0.98f, u = (x / 11.8f), y = 6.5f - 0.5f * (1 - u * u);
            int on = (sinf(simT * 2.2f + i * 0.9f + row) > -0.4f);
            if (on) glColor4f(1.0f, 0.88f, 0.5f, gA); else glColor4f(0.55f, 0.45f, 0.25f, gA);
            ball(x, y, z, 0.06f); if (on && gA > 0.6f && (i % 2 == 0)) addHalo(x, y, z, 0.5f, 1.0f, 0.8f, 0.4f);
        }
        emitOff();
    }
    glDepthMask(GL_TRUE);
}

// ===============================================================
//  FRONT WALL (outside = brick facade + sign, inside = cream plaster, curtains)
// ===============================================================
static const float FR[7][4] = {{-12,-1.4f,0,1.1f},{1.4f,12,0,1.1f},{-12,-9,1.1f,4.5f},{-3,-1.4f,1.1f,4.5f},{1.4f,3,1.1f,4.5f},{9,12,1.1f,4.5f},{-12,12,4.5f,7.0f}};
static void frameRect(float x0, float x1, float y0, float y1, float t) {
    col(0.20f, 0.11f, 0.06f);
    box((x0 + x1) / 2, y1, ZF - 0.08f, x1 - x0 + t, t, 0.3f); box((x0 + x1) / 2, y0, ZF - 0.08f, x1 - x0 + t, t, 0.3f);
    box(x0, (y0 + y1) / 2, ZF - 0.08f, t, y1 - y0, 0.3f);     box(x1, (y0 + y1) / 2, ZF - 0.08f, t, y1 - y0, 0.3f);
}
static void drawAwningI(float cx, float w) {
    int n = (int)(w / 0.5f + 0.5f); float sw = w / n;
    const float y0 = 4.5f, z0 = ZF + 0.05f, y1 = 3.85f, z1 = ZF + 1.7f;
    for (int i = 0; i < n; i++) {
        float x = cx - w / 2 + i * sw;
        if (i % 2) col(0.97f, 0.95f, 0.90f); else col(0.78f, 0.10f, 0.13f);
        quadN(x,y0,z0, x+sw,y0,z0, x+sw,y1,z1, x,y1,z1, 1,1, 0,0.93f,0.37f);
        quadZ(x, x + sw, y1 - 0.22f, y1, z1, 1);
        glNormal3f(0, 0, 1); glBegin(GL_TRIANGLES); glVertex3f(x, y1 - 0.22f, z1); glVertex3f(x + sw, y1 - 0.22f, z1); glVertex3f(x + sw * 0.5f, y1 - 0.5f, z1); glEnd();
    }
}
static void drawFrontWall() {
    glDepthMask(gA < 0.99f ? GL_FALSE : GL_TRUE);
    for (int i = 0; i < 7; i++) {                                                     // outer brick + inner plaster
        texWallZ(texBrick, FR[i][0], FR[i][1], FR[i][2], FR[i][3], ZF, 1, 2.0f);
        col(0.94f, 0.88f, 0.76f); quadZ(FR[i][0], FR[i][1], FR[i][2], FR[i][3], ZF - 0.15f, -1);
    }
    // window + door frames
    for (int w = 0; w < 2; w++) {
        float x0 = w ? 3.0f : -9.0f, x1 = w ? 9.0f : -3.0f;
        frameRect(x0, x1, 1.1f, 4.5f, 0.16f);
        col(0.20f, 0.11f, 0.06f); box((x0 + x1) / 2, 2.8f, ZF - 0.1f, x1 - x0, 0.09f, 0.1f); box((x0 + x1) / 2, 2.8f, ZF - 0.1f, 0.09f, 3.4f, 0.1f);
        col(0.86f, 0.83f, 0.76f); box((x0 + x1) / 2, 1.05f, ZF + 0.12f, x1 - x0 + 0.5f, 0.12f, 0.55f);       // outer sill
        box((x0 + x1) / 2, 1.18f, ZF - 0.32f, x1 - x0 + 0.3f, 0.08f, 0.28f);                                   // inner sill
        // inner curtains + rod
        col(0.80f, 0.25f, 0.22f);
        for (int k = 0; k < 3; k++) { box(x0 + 0.05f + k * 0.17f, 2.9f, ZF - 0.3f, 0.14f, 3.7f, 0.05f); box(x1 - 0.05f - k * 0.17f, 2.9f, ZF - 0.3f, 0.14f, 3.7f, 0.05f); }
        col(0.86f, 0.66f, 0.22f); box((x0 + x1) / 2, 4.85f, ZF - 0.3f, x1 - x0 + 0.5f, 0.06f, 0.06f);
        col(0.7f, 0.32f, 0.16f); cylY((x0 + x1) / 2, 1.26f, ZF - 0.34f, 0.12f, 0.1f, 0.14f); col(0.15f, 0.55f, 0.2f); ball((x0 + x1) / 2, 1.55f, ZF - 0.34f, 0.15f);
    }
    frameRect(-1.4f, 1.4f, 3.5f, 4.5f, 0.16f);
    col(0.20f, 0.11f, 0.06f); box(-1.45f, 1.8f, ZF - 0.08f, 0.14f, 3.4f, 0.3f); box(1.45f, 1.8f, ZF - 0.08f, 0.14f, 3.4f, 0.3f);
    textWall("THANK YOU - COME AGAIN", 0, 4.0f, ZF - 0.22f, 180, 2.3f, 0.3f, 1.0f, 0.82f, 0.3f, 2.5f);
    // outside decoration: cornice, pilasters, sign, awnings
    col(0.93f, 0.88f, 0.78f); box(0, 6.98f, ZF + 0.1f, 24.8f, 0.28f, 0.5f);
    box(-11.85f, 3.5f, ZF + 0.1f, 0.5f, 7.0f, 0.35f); box(11.85f, 3.5f, ZF + 0.1f, 0.5f, 7.0f, 0.35f);
    col(0.42f, 0.23f, 0.13f); box(0, 7.5f, ZF - 0.1f, 24.4f, 0.55f, 0.3f);
    col(0.93f, 0.88f, 0.78f); box(0, 7.82f, ZF - 0.1f, 24.8f, 0.1f, 0.46f);
    col(0.13f, 0.07f, 0.04f); box(0, 5.75f, ZF + 0.2f, 14.4f, 1.9f, 0.3f);
    col(0.86f, 0.66f, 0.22f); box(0, 6.72f, ZF + 0.2f, 14.6f, 0.1f, 0.34f); box(0, 4.78f, ZF + 0.2f, 14.6f, 0.1f, 0.34f);
    box(-7.25f, 5.75f, ZF + 0.2f, 0.1f, 1.9f, 0.34f); box(7.25f, 5.75f, ZF + 0.2f, 0.1f, 1.9f, 0.34f);
    if (gA > 0.9f) {
        textFit("SWEET BREW CAFE", 0.06f, 5.9f, ZF + 0.355f, 12.9f, 1.0f, 0.12f, 0.06f, 0.02f, 7.0f);
        textFit("SWEET BREW CAFE", 0, 5.95f, ZF + 0.37f, 12.9f, 1.0f, 1.0f, 0.82f, 0.28f, 4.5f);
        textFit("COFFEE & BAKERY", 0, 5.12f, ZF + 0.37f, 6.6f, 0.36f, 1.0f, 0.97f, 0.9f, 2.5f);
    }
    drawAwningI(-6, 6.8f); drawAwningI(6, 6.8f);
    glDepthMask(GL_TRUE);
}

// ===============================================================
//  GLASS (transparent, drawn last)
// ===============================================================
static void drawGlass(float cutA) {
    glDisable(GL_LIGHTING); glDepthMask(GL_FALSE);
    glColor4f(0.72f, 0.88f, 0.96f, 0.16f);                                            // bakery display case
    quadX(-17.4f, -8.6f, 1.22f, 2.1f, 9.72f, 1); quadZ(9.75f, 11.0f, 1.22f, 2.1f, -17.4f, 1); quadZ(9.75f, 11.0f, 1.22f, 2.1f, -8.6f, 1);
    glColor4f(0.72f, 0.88f, 0.96f, 0.10f); quadN(9.75f,2.14f,-17.4f, 11.0f,2.14f,-17.4f, 11.0f,2.14f,-8.6f, 9.75f,2.14f,-8.6f, 1,1, 0,1,0);
    if (cutA > 0.02f) {
        float z = ZF - 0.14f;
        glColor4f(0.62f, 0.82f, 0.94f, 0.12f * cutA);
        quadZ(-9, -3, 1.1f, 4.5f, z, 1); quadZ(3, 9, 1.1f, 4.5f, z, 1); quadZ(-1.4f, 1.4f, 3.5f, 4.5f, z, 1);
        glColor4f(1, 1, 1, 0.12f * cutA * (1 - nightF * 0.6f));
        for (int w = 0; w < 2; w++) {
            float x = w ? 3.0f : -9.0f;
            glBegin(GL_QUADS); glVertex3f(x + 0.8f, 1.2f, z + 0.01f); glVertex3f(x + 1.5f, 1.2f, z + 0.01f); glVertex3f(x + 3.1f, 4.4f, z + 0.01f); glVertex3f(x + 2.4f, 4.4f, z + 0.01f); glEnd();
        }
    }
    glDepthMask(GL_TRUE); glEnable(GL_LIGHTING);
}


#elif MAISHA_PART == 2      // people, path finding, service

// ===============================================================
//  PASS COUNTER (self-service pickup), PIZZA OVEN, HEAT LAMPS
// ===============================================================
static float slotZ(int t) { return -13.75f - t * 0.43f; }      // table t er tray kothay thakbe

static void drawPassAndOven() {
    col(0.43f, 0.26f, 0.13f); box(-5.7f, 0.62f, -15.2f, 0.7f, 1.0f, 3.6f);
    col(0.92f, 0.91f, 0.88f); box(-5.7f, 1.15f, -15.2f, 0.85f, 0.08f, 3.75f);
    col(0.2f, 0.2f, 0.22f); box(-5.7f, 2.2f, -13.38f, 0.07f, 2.1f, 0.07f); box(-5.7f, 2.2f, -17.02f, 0.07f, 2.1f, 0.07f);
    box(-5.7f, 3.25f, -15.2f, 0.1f, 0.08f, 3.7f);
    for (int i = 0; i < 4; i++) {                                // heat lamps
        float z = -13.9f - i * 0.9f;
        col(0.8f, 0.3f, 0.15f); cylY(-5.7f, 2.9f, z, 0.2f, 0.07f, 0.24f);
        emitOn(); glColor3f(1.0f, 0.6f, 0.2f); ball(-5.7f, 2.9f, z, 0.08f); emitOff();
        addHalo(-5.7f, 2.85f, z, 0.7f, 1.0f, 0.55f, 0.2f);
    }
    col(0.13f, 0.07f, 0.04f); box(-5.7f, 3.62f, -15.2f, 0.1f, 0.62f, 3.0f);
    textWall("PICK UP HERE", -5.63f, 3.62f, -15.2f, 90, 2.7f, 0.36f, 1.0f, 0.82f, 0.3f, 3.0f);
    // pizza oven (dome)
    col(0.68f, 0.33f, 0.22f); ellip(-11.3f, 1.2f, -18.3f, 0.7f, 0.85f, 0.75f);
    cylY(-11.5f, 1.9f, -18.3f, 0.14f, 0.14f, 1.3f);
    emitOn(); float g = 0.75f + 0.25f * sinf(simT * 9);
    glColor3f(0.08f, 0.04f, 0.02f); ellip(-10.65f, 1.45f, -18.3f, 0.06f, 0.3f, 0.34f);
    glColor3f(1.0f, 0.5f * g, 0.05f); ellip(-10.6f, 1.38f, -18.3f, 0.04f, 0.18f * g, 0.24f);
    emitOff();
    addHalo(-10.55f, 1.4f, -18.3f, 0.7f, 1.0f, 0.5f, 0.1f);
}

// ===============================================================
//  PATH FINDING  (grid A* : table / furniture er upor diye hatbe na)
// ===============================================================
struct P2 { float x, z; P2() : x(0), z(0) {} P2(float a, float b) : x(a), z(b) {} };
typedef std::vector<P2> Path;
#define CELL 0.25f
#define GW 96
#define GH 64
static unsigned char blocked[GH][GW];

static void blockRect(float x0, float x1, float z0, float z1) {
    for (int j = 0; j < GH; j++) for (int i = 0; i < GW; i++) {
        float x = -12 + (i + 0.5f) * CELL, z = ZB + (j + 0.5f) * CELL;
        if (x > x0 - 0.2f && x < x1 + 0.2f && z > z0 - 0.2f && z < z1 + 0.2f) blocked[j][i] = 1;
    }
}
static void blockCircle(float cx, float cz, float r) {
    for (int j = 0; j < GH; j++) for (int i = 0; i < GW; i++) {
        float x = -12 + (i + 0.5f) * CELL - cx, z = ZB + (j + 0.5f) * CELL - cz;
        if (x * x + z * z < (r + 0.2f) * (r + 0.2f)) blocked[j][i] = 1;
    }
}
static void buildGrid() {
    memset(blocked, 0, sizeof(blocked));
    blockRect(-12, 12, ZB, -19.8f); blockRect(-12, -11.8f, ZB, -4); blockRect(11.8f, 12, ZB, -4);
    blockRect(-12, -1.5f, -4.3f, -4); blockRect(1.5f, 12, -4.3f, -4);
    for (int i = 0; i < NT; i++) blockCircle(TB[i].x, TB[i].z, 1.0f);
    blockRect(-5.75f, 5.75f, -20, -18.2f);                      // back bar
    blockRect(-12, -10.4f, -20, -12.1f); blockRect(-11, -7.2f, -20, -18.6f); blockRect(-7.2f, -6, -20, -18.6f);
    blockRect(-10.6f, -6.6f, -14.65f, -13.35f);                 // island
    blockRect(-10.3f, -7.0f, -12.9f, -12.5f);                   // stools
    blockRect(-6.1f, -5.3f, -17.0f, -13.4f);                    // pass counter
    blockRect(9.5f, 12, -17.6f, -8.4f);                         // bakery counter
    blockRect(-12, -10.5f, -10.0f, -6.4f);                      // sofa
    blockCircle(-8.9f, -8.2f, 0.62f); blockCircle(-8.9f, -10.4f, 0.55f);
    blockRect(-12, -11.4f, -12.1f, -10.1f);
    blockCircle(-1.9f, -5.0f, 0.35f); blockCircle(1.9f, -5.0f, 0.35f); blockCircle(11.2f, -5.4f, 0.4f);
    blockCircle(-11.2f, -5.2f, 0.45f);
}
static int cellI(float x) { int i = (int)((x + 12) / CELL); return i < 0 ? 0 : (i >= GW ? GW - 1 : i); }
static int cellJ(float z) { int j = (int)((z - ZB) / CELL); return j < 0 ? 0 : (j >= GH ? GH - 1 : j); }
static P2 cellPos(int c) { return P2(-12 + (c % GW + 0.5f) * CELL, ZB + (c / GW + 0.5f) * CELL); }
static int nearestFree(float x, float z) {
    int best = 0; float bd = 1e9f;
    for (int c = 0; c < GW * GH; c++) {
        if (blocked[c / GW][c % GW]) continue;
        P2 p = cellPos(c); float d = (p.x - x) * (p.x - x) + (p.z - z) * (p.z - z);
        if (d < bd) { bd = d; best = c; }
    }
    return best;
}
static bool lineFree(P2 a, P2 b) {
    float d = sqrtf((b.x - a.x) * (b.x - a.x) + (b.z - a.z) * (b.z - a.z));
    int n = (int)(d / 0.1f) + 1;
    for (int k = 0; k <= n; k++) {
        float t = k / (float)n;
        if (blocked[cellJ(lerpf(a.z, b.z, t))][cellI(lerpf(a.x, b.x, t))]) return false;
    }
    return true;
}
static void findInside(P2 a, P2 b, Path& out) {
    static float g[GW * GH]; static int from[GW * GH]; static char closed[GW * GH];
    int s = nearestFree(a.x, a.z), t = nearestFree(b.x, b.z);
    for (int c = 0; c < GW * GH; c++) { g[c] = 1e9f; from[c] = -1; closed[c] = 0; }
    std::priority_queue<std::pair<float, int> > open;
    g[s] = 0; open.push(std::make_pair(0.0f, s));
    while (!open.empty()) {
        int c = open.top().second; open.pop();
        if (c == t) break;
        if (closed[c]) continue;
        closed[c] = 1;
        int ci = c % GW, cj = c / GW;
        for (int dj = -1; dj <= 1; dj++) for (int di = -1; di <= 1; di++) {
            int i = ci + di, j = cj + dj;
            if ((!di && !dj) || i < 0 || j < 0 || i >= GW || j >= GH || blocked[j][i]) continue;
            if (di && dj && (blocked[cj][i] || blocked[j][ci])) continue;
            int n = j * GW + i; float ng = g[c] + ((di && dj) ? 1.414f : 1.0f);
            if (ng < g[n]) {
                g[n] = ng; from[n] = c;
                float hx = (float)(i - t % GW), hz = (float)(j - t / GW);
                open.push(std::make_pair(-(ng + sqrtf(hx * hx + hz * hz)), n));
            }
        }
    }
    Path raw;
    for (int c = t; c >= 0; c = from[c]) raw.push_back(cellPos(c));
    std::reverse(raw.begin(), raw.end());
    size_t i = 0;
    while (i < raw.size()) {                                    // path smooth kora
        out.push_back(raw[i]);
        if (i + 1 >= raw.size()) break;
        size_t k = raw.size() - 1;
        while (k > i + 1 && !lineFree(raw[i], raw[k])) k--;
        i = k;
    }
}
// bhitor / bahir jekono jayga theke path (darja diye)
static Path route(P2 a, P2 b) {
    Path p; bool ain = a.z < ZF, bin = b.z < ZF;
    float dx = ((rand() % 100) / 100.0f - 0.5f) * 0.9f;
    if (ain && bin) findInside(a, b, p);
    else if (!ain && !bin) { p.push_back(P2(a.x, 1.35f)); p.push_back(P2(b.x, 1.35f)); }
    else if (!ain) {
        p.push_back(P2(a.x, 1.35f)); p.push_back(P2(dx, 1.35f)); p.push_back(P2(dx, -3.0f)); p.push_back(P2(dx, -4.9f));
        findInside(P2(dx, -4.9f), b, p);
    } else {
        findInside(a, P2(dx, -4.9f), p);
        p.push_back(P2(dx, -4.9f)); p.push_back(P2(dx, -3.0f));
        if (b.z > 0.9f) { p.push_back(P2(dx, 1.35f)); p.push_back(P2(b.x, 1.35f)); }
    }
    p.push_back(b);
    return p;
}

// ===============================================================
//  PEOPLE : data, walking, drawing
// ===============================================================
enum { MAN, WOMAN, BOY, GIRL, CHEF, WAITER, CASHIER };
enum { A_STAND, A_SIT, A_EAT, A_WRITE, A_CHOP, A_STIR, A_PEEL, A_PAY };

struct Person {
    int role, look, act;
    float x, z, yaw, faceYaw, phase, speed;
    bool moving, sitting, tray, bag, panic;
    Path path; size_t pi;
    Person() : role(MAN), look(0), act(A_STAND), x(0), z(0), yaw(0), faceYaw(0), phase(0), speed(3.8f),
               moving(false), sitting(false), tray(false), bag(false), panic(false), pi(0) {}
};
static void walkPath(Person& p, const Path& path) { p.path = path; p.pi = 0; p.moving = true; p.sitting = false; p.act = A_STAND; }
static void walkTo(Person& p, float x, float z) { walkPath(p, route(P2(p.x, p.z), P2(x, z))); }
static void stepPerson(Person& p, float dt) {
    if (!p.moving) {
        float d = fmodf(p.faceYaw - p.yaw + 540.0f, 360.0f) - 180.0f;
        p.yaw += d * clampf(dt * 8, 0, 1);
        return;
    }
    float left = (p.panic ? 6.8f : p.speed) * dt;
    p.phase += dt * (p.panic ? 17.0f : 12.0f);
    while (left > 0 && p.pi < p.path.size()) {
        float dx = p.path[p.pi].x - p.x, dz = p.path[p.pi].z - p.z, d = sqrtf(dx * dx + dz * dz);
        if (d > 0.001f) p.yaw = atan2f(dx, dz) * 180.0f / PI;
        if (d <= left) { p.x = p.path[p.pi].x; p.z = p.path[p.pi].z; left -= d; p.pi++; }
        else { p.x += dx / d * left; p.z += dz / d * left; left = 0; }
    }
    if (p.pi >= p.path.size()) { p.moving = false; p.faceYaw = p.yaw; }
}

static void blobShadow(float x, float z, float r) {
    glDisable(GL_LIGHTING); glDepthMask(GL_FALSE); glColor4f(0, 0, 0, 0.22f);
    discUp(x, YP + 0.016f, z, r); glDepthMask(GL_TRUE); glEnable(GL_LIGHTING);
}
// gol hat-paa : upper part + lower part (hierarchical model)
static void tube(float len, float r1, float r2) {              // niche namano cylinder
    glPushMatrix(); glRotatef(90, 1, 0, 0); gluCylinder(Q, r1, r2, len, 10, 1); glPopMatrix();
}
static void joint(float r) { glutSolidSphere(r, 10, 8); }
static void limb(float len1, float len2, float rot1, float rot2, float w, const float* c1, const float* c2) {
    glRotatef(rot1, 1, 0, 0);
    glColor3f(c1[0], c1[1], c1[2]); joint(w * 0.62f); tube(len1, w * 0.6f, w * 0.48f);
    glTranslatef(0, -len1, 0); glRotatef(rot2, 1, 0, 0);
    glColor3f(c2[0], c2[1], c2[2]); joint(w * 0.48f); tube(len2, w * 0.47f, w * 0.34f);
}
static void drawBag() {
    glColor3f(0.78f, 0.6f, 0.36f); box(0, -0.2f, 0, 0.16f, 0.34f, 0.3f);
    glColor3f(0.45f, 0.25f, 0.12f); box(0, 0.0f, 0, 0.02f, 0.1f, 0.14f); box(0, -0.2f, 0, 0.165f, 0.08f, 0.31f);
}
static void part(float x, float y, float z, float rx, float ry, float rz) {
    glPushMatrix(); glTranslatef(x, y, z); glScalef(rx, ry, rz); glutSolidSphere(1.0, 14, 10); glPopMatrix();
}
static void drawPerson(const Person& p) {
    static const float SHIRT[6][3] = {{0.80f,0.22f,0.26f},{0.18f,0.40f,0.72f},{0.18f,0.55f,0.42f},{0.93f,0.64f,0.16f},{0.55f,0.28f,0.60f},{0.88f,0.45f,0.55f}};
    static const float SKIN[3][3] = {{0.95f,0.76f,0.60f},{0.85f,0.63f,0.46f},{0.72f,0.50f,0.35f}};
    static const float PANT[3][3] = {{0.14f,0.18f,0.32f},{0.20f,0.20f,0.22f},{0.45f,0.36f,0.26f}};
    static const float HAIR[3][3] = {{0.08f,0.05f,0.04f},{0.24f,0.13f,0.07f},{0.14f,0.09f,0.06f}};
    const float white[3] = {0.96f, 0.96f, 0.96f}, black[3] = {0.12f, 0.12f, 0.14f};
    bool female = (p.role == WOMAN || p.role == GIRL), kid = (p.role == BOY || p.role == GIRL);
    const float* skin = SKIN[(p.look + p.role) % 3]; const float* hair = HAIR[(p.look * 2 + p.role) % 3];
    const float* top = SHIRT[p.look % 6]; const float* leg = PANT[(p.look + 1) % 3];
    if (p.role == CHEF) { top = white; leg = black; }
    if (p.role == WAITER) { top = white; leg = black; }
    float s = kid ? 0.72f : 1.0f;
    float sw = p.moving ? sinf(p.phase) * 32.0f : 0.0f;
    float bob = p.moving ? fabsf(cosf(p.phase)) * 0.04f : 0.0f;
    float hip = p.sitting ? 0.66f : 0.92f * s + bob;
    blobShadow(p.x, p.z, 0.34f * s);
    glPushMatrix(); glTranslatef(p.x, YP + hip, p.z); glRotatef(p.yaw, 0, 1, 0); glScalef(s, s, s);
    for (int k = -1; k <= 1; k += 2) {                           // paa + juta
        glPushMatrix(); glTranslatef(k * 0.11f, 0, 0);
        float th = p.sitting ? -88.0f : k * sw;
        float kn = p.sitting ? 88.0f : (p.moving ? 22.0f + 22.0f * sinf(p.phase + k * 1.57f) : 0.0f);
        const float* shin = (female && p.role != CHEF) ? skin : leg;
        limb(0.45f, 0.43f, th, kn, 0.17f, leg, shin);
        glColor3f(0.10f, 0.07f, 0.05f); part(0, -0.45f, 0.05f, 0.085f, 0.055f, 0.15f);
        glPopMatrix();
    }
    glColor3f(leg[0], leg[1], leg[2]); part(0, 0.03f, 0, 0.2f, 0.12f, 0.14f);          // komor
    glColor3f(top[0], top[1], top[2]);                                                 // shorir
    glPushMatrix(); glTranslatef(0, 0.05f, 0); glScalef(1.0f, 1.0f, 0.66f); glRotatef(-90, 1, 0, 0);
    gluCylinder(Q, female ? 0.17f : 0.18f, female ? 0.2f : 0.24f, 0.48f, 14, 1); glPopMatrix();
    part(0, 0.53f, 0, female ? 0.21f : 0.25f, 0.12f, 0.135f);                          // kaadh
    if (female) {                                                                      // dress / kameez
        if (p.sitting) part(0, 0.04f, 0.16f, 0.22f, 0.12f, 0.28f);
        else { glPushMatrix(); glTranslatef(0, -0.28f, 0); glScalef(1, 1, 0.75f); glRotatef(-90, 1, 0, 0); gluCylinder(Q, 0.28f, 0.17f, 0.38f, 14, 1); glPopMatrix(); }
    }
    if (p.role == MAN || p.role == BOY) { glColor3f(0.12f, 0.08f, 0.06f); box(0, 0.07f, 0.115f, 0.28f, 0.04f, 0.02f); glColor3f(0.97f, 0.97f, 0.97f); box(0, 0.54f, 0.13f, 0.07f, 0.1f, 0.02f); }
    if (p.role == WAITER)  { glColor3f(0.12f, 0.12f, 0.14f); box(0, 0.26f, 0.135f, 0.27f, 0.42f, 0.02f); glColor3f(0.8f, 0.1f, 0.12f); part(-0.04f, 0.55f, 0.14f, 0.045f, 0.03f, 0.02f); part(0.04f, 0.55f, 0.14f, 0.045f, 0.03f, 0.02f); }
    if (p.role == CASHIER) { glColor3f(0.55f, 0.1f, 0.12f); box(0, 0.24f, 0.14f, 0.3f, 0.46f, 0.02f); }
    if (p.role == CHEF)    { glColor3f(0.8f, 0.12f, 0.12f); part(0, 0.6f, 0.1f, 0.08f, 0.05f, 0.05f); glColor3f(0.2f, 0.2f, 0.22f); for (int i = 0; i < 3; i++) ball(0.05f, 0.18f + i * 0.13f, 0.14f, 0.018f); }
    glColor3f(skin[0], skin[1], skin[2]); cylY(0, 0.6f, 0, 0.06f, 0.06f, 0.1f);        // gola
    part(0, 0.82f, 0, 0.15f, 0.175f, 0.155f);                                          // matha
    part(-0.15f, 0.82f, 0, 0.025f, 0.045f, 0.03f); part(0.15f, 0.82f, 0, 0.025f, 0.045f, 0.03f);
    part(0, 0.8f, 0.155f, 0.022f, 0.032f, 0.025f);                                     // naak
    for (int k = -1; k <= 1; k += 2) {                                                 // chokh + bhru
        glColor3f(0.98f, 0.98f, 0.98f); part(k * 0.055f, 0.845f, 0.138f, 0.031f, 0.022f, 0.012f);
        glColor3f(0.07f, 0.04f, 0.03f); part(k * 0.055f, 0.845f, 0.15f, 0.015f, 0.016f, 0.008f);
        glColor3f(hair[0], hair[1], hair[2]); box(k * 0.058f, 0.883f, 0.142f, 0.06f, 0.012f, 0.012f);
    }
    glColor3f(0.65f, 0.25f, 0.25f); part(0, 0.745f, 0.14f, 0.042f, 0.012f, 0.012f);     // thot
    glColor3f(hair[0], hair[1], hair[2]);                                              // chul
    part(0, 0.915f, -0.02f, 0.165f, 0.105f, 0.17f); part(0, 0.85f, -0.065f, 0.158f, 0.14f, 0.12f);
    if (female) {
        part(-0.13f, 0.76f, -0.03f, 0.05f, 0.17f, 0.08f); part(0.13f, 0.76f, -0.03f, 0.05f, 0.17f, 0.08f);
        if (p.role == GIRL) { part(0, 0.9f, -0.2f, 0.07f, 0.12f, 0.07f); glColor3f(0.95f, 0.3f, 0.5f); ball(0, 0.99f, -0.17f, 0.035f); }
        else part(0, 0.7f, -0.09f, 0.15f, 0.21f, 0.08f);
    }
    if (p.role == CHEF) { glColor3f(0.98f, 0.98f, 0.98f); cylY(0, 0.94f, 0, 0.13f, 0.14f, 0.14f); part(0, 1.12f, 0, 0.19f, 0.11f, 0.19f); }
    for (int k = -1; k <= 1; k += 2) {                           // haat
        float up = -k * sw, fore = -12;
        if (p.sitting) { up = -25; fore = -60; }
        if (p.tray) { up = -30; fore = -62; }
        else if (p.panic) { up = -150 + 25 * sinf(p.phase * 1.5f + k); fore = -20; }
        else if (!p.moving) {
            if (p.act == A_EAT && k == 1)   { float m = 0.5f + 0.5f * sinf(simT * 7 + p.look); up = -35 - 20 * m; fore = -55 - 70 * m; }
            if (p.act == A_WRITE)           { up = -35; fore = -65 + (k == 1 ? 10 * sinf(simT * 18) : 0); }
            if (p.act == A_CHOP)            { up = -35; fore = -55 + (k == 1 ? 28 * sinf(simT * 16) : 0); }
            if (p.act == A_STIR)            { up = -45 + (k == 1 ? 10 * sinf(simT * 9) : 0); fore = -35 + (k == 1 ? 10 * cosf(simT * 9) : 0); }
            if (p.act == A_PEEL)            { up = -55 + 22 * sinf(simT * 4.5f); fore = -30; }
            if (p.act == A_PAY && k == 1)   { up = -60; fore = -30; }
        }
        glPushMatrix(); glTranslatef(k * (female ? 0.23f : 0.265f), 0.53f, 0); glRotatef(k * 5.0f, 0, 0, 1);
        limb(0.28f, 0.26f, up, fore, 0.12f, top, female ? skin : top);
        glColor3f(skin[0], skin[1], skin[2]); part(0, -0.3f, 0, 0.045f, 0.065f, 0.045f);      // haater talu
        if (k == 1 && p.act == A_PAY && !p.moving) { glColor3f(0.2f, 0.65f, 0.3f); box(0, -0.36f, 0, 0.14f, 0.02f, 0.1f); }
        if (k == 1 && p.act == A_WRITE && !p.moving) { glColor3f(0.1f, 0.2f, 0.7f); box(0, -0.36f, 0, 0.03f, 0.03f, 0.16f); }
        if (k == -1 && p.act == A_WRITE && !p.moving) { glColor3f(0.98f, 0.97f, 0.85f); box(0.06f, -0.33f, 0, 0.18f, 0.03f, 0.24f); }
        glPopMatrix();
    }
    if (p.tray) {                                                // khabar er tray
        glColor3f(0.35f, 0.18f, 0.08f); box(0, 0.22f, 0.52f, 0.7f, 0.035f, 0.44f);
        glColor3f(0.97f, 0.97f, 0.97f); cylY(-0.17f, 0.24f, 0.52f, 0.14f, 0.14f, 0.02f);
        glColor3f(0.82f, 0.5f, 0.18f); ellip(-0.17f, 0.31f, 0.52f, 0.11f, 0.07f, 0.11f);
        glColor3f(0.85f, 0.2f, 0.15f); cylY(0.18f, 0.24f, 0.52f, 0.07f, 0.09f, 0.2f);
    }
    if (p.bag) { glPushMatrix(); glTranslatef(0.38f, 0.0f, 0.02f); drawBag(); glPopMatrix(); }
    glPopMatrix();
}

// ===============================================================
//  SIMULATION : state machines (table, waiter, chef, parcel, fire)
// ===============================================================
#define EAT_TIME 7.0f
static float simSpeed = 1.0f;
enum { T_FREE, T_ARRIVE, T_WAIT, T_ORDER, T_PAY, T_COOK, T_READY, T_PICK, T_BRING, T_EAT };
static const char* TNAME[] = {"free", "coming in", "waiting for waiter", "ordering", "paying",
                              "food cooking", "BUZZER! ready", "collecting food", "bringing food", "eating"};
struct Group { int state, n, serial, bill, waiter; bool slip, onPass; float timer, wait; Person m[4]; };
struct Waiter { Person p; int job, step; float timer; };      // step: 0 free,1 to table,2 at table,3 to kitchen,4 going home
struct Chef { Person p; int step, order; float timer; };      // step: 0 idle,1 cooking,2 to pass,3 returning
struct Parcel { Person p; int step, serial, price; float timer; };  // 0 queue,1 paying,2 waiting,3 leaving

static Group G[NT];
static Waiter W[2];
static Chef C[3];
static Person cashier;
static std::vector<Parcel> parcels;
static std::vector<Person> leavers;
static std::vector<int> orders;                               // kitchen e joma order (table no)
static float spawnT, parcelT, beepT;
static int   income, served, parcelDone, nextSerial;

static const float WHOME[2][2] = {{-4.5f, -12.3f}, {0.0f, -17.3f}};
static const float CST[3][3] = {{-9.95f, -16.0f, -90}, {-8.6f, -15.05f, 0}, {-9.95f, -18.1f, -90}};
static const int   CACT[3] = {A_STIR, A_CHOP, A_PEEL};

static float rnd(float a, float b) { return a + (b - a) * (rand() % 1000) / 1000.0f; }

#ifdef _WIN32
static DWORD WINAPI beepThread(LPVOID v) { DWORD f = (DWORD)(size_t)v; Beep(f, 180); return 0; }
static void beep(int freq) { HANDLE h = CreateThread(NULL, 0, beepThread, (LPVOID)(size_t)freq, 0, NULL); if (h) CloseHandle(h); }
#else
static void beep(int) { putchar('\a'); fflush(stdout); }
#endif

static void seatOf(int t, int k, float& x, float& z, float& yaw) {
    const float off[4][3] = {{0, -1.3f, 0}, {0, 1.3f, 180}, {-1.3f, 0, 90}, {1.3f, 0, -90}};
    x = TB[t].x + off[k][0]; z = TB[t].z + off[k][1]; yaw = off[k][2];
}
static void goToSeat(Person& p, int t, int k) {
    float x, z, yaw; seatOf(t, k, x, z, yaw);
    float ax = TB[t].x + (x - TB[t].x) * 1.35f, az = TB[t].z + (z - TB[t].z) * 1.35f;
    Path path = route(P2(p.x, p.z), P2(ax, az));
    path.back() = path.size() > 1 ? path[path.size() - 2] : path.back();
    path.push_back(P2(x, z));
    walkPath(p, path);
}
static void sitAt(Person& p, int t, int k, int act) {
    float x, z, yaw; seatOf(t, k, x, z, yaw);
    p.x = x; p.z = z; p.yaw = p.faceYaw = yaw; p.sitting = true; p.act = act; p.moving = false;
}
static void makeGroup(int t, bool seated) {
    Group& g = G[t]; g = Group();
    int kind = rand() % 3;                                    // 0 couple, 1 friends, 2 family
    g.n = kind == 0 ? 2 : (kind == 1 ? 3 : 4);
    g.state = T_ARRIVE; g.waiter = -1;
    float sx = (rand() % 2 ? 19.0f : -19.0f);
    for (int k = 0; k < g.n; k++) {
        Person& p = g.m[k]; p = Person();
        if (kind == 2) p.role = k == 0 ? MAN : (k == 1 ? WOMAN : (k == 2 ? BOY : GIRL));
        else if (kind == 0) p.role = k == 0 ? MAN : WOMAN;
        else p.role = rand() % 2 ? MAN : WOMAN;
        p.look = rand() % 6; p.speed = 3.8f - k * 0.2f;
        p.x = sx + (sx > 0 ? k * 0.8f : -k * 0.8f); p.z = 1.35f;
        if (seated) sitAt(p, t, k, A_SIT); else goToSeat(p, t, k);
    }
}
static void addParcelCustomer() {
    Parcel c; c.step = 0; c.serial = 0; c.price = 0; c.timer = 0;
    c.p.role = rand() % 2 ? MAN : WOMAN; c.p.look = rand() % 6;
    c.p.x = rand() % 2 ? 19.0f : -19.0f; c.p.z = 1.35f;
    parcels.push_back(c);
    walkTo(parcels.back().p, 8.9f, -8.9f + 1.05f * (parcels.size() - 1));
}

static void startFire();
static void allPeople(std::vector<const Person*>& v);
static void resetSim() {
    buildGrid();
    orders.clear(); parcels.clear(); leavers.clear();
    income = served = parcelDone = 0; nextSerial = 101;
    fireState = 0; flame = smoke = wet = 0; autoFireDone = false; storyT = 0;
    spawnT = 1.5f; parcelT = 3; beepT = 0; doorOpen = 0;
    for (int t = 0; t < NT; t++) G[t] = Group();
    for (int i = 0; i < 2; i++) { W[i] = Waiter(); W[i].p.role = WAITER; W[i].p.look = 5; W[i].p.speed = 5.0f; W[i].p.x = WHOME[i][0]; W[i].p.z = WHOME[i][1]; W[i].job = -1; }
    for (int i = 0; i < 3; i++) { C[i] = Chef(); C[i].p.role = CHEF; C[i].p.x = CST[i][0]; C[i].p.z = CST[i][1]; C[i].p.yaw = C[i].p.faceYaw = CST[i][2]; C[i].p.act = CACT[i]; C[i].order = -1; }
    cashier = Person(); cashier.role = CASHIER; cashier.look = 4; cashier.x = 11.4f; cashier.z = -8.9f; cashier.yaw = cashier.faceYaw = -90;
    // shuru thekei cafe te manush thakbe
    makeGroup(0, true); G[0].state = T_EAT;  G[0].timer = 6; G[0].serial = nextSerial++;
    for (int k = 0; k < G[0].n; k++) G[0].m[k].act = A_EAT;
    makeGroup(3, true); G[3].state = T_WAIT;
    makeGroup(5, true); G[5].state = T_COOK; G[5].serial = nextSerial++; orders.push_back(5);
    addParcelCustomer();
}

static void updateTables(float dt) {
    for (int t = 0; t < NT; t++) {
        Group& g = G[t];
        if (g.state == T_FREE) continue;
        for (int k = 0; k < g.n; k++) stepPerson(g.m[k], dt);
        for (int k = 0; k < g.n; k++) {                       // pouchhe gele chair e bosha
            Person& p = g.m[k]; float x, z, yaw; seatOf(t, k, x, z, yaw);
            if (!p.moving && !p.sitting && fabsf(p.x - x) < 0.05f && fabsf(p.z - z) < 0.05f) sitAt(p, t, k, g.state == T_EAT ? A_EAT : A_SIT);
        }
        g.wait += dt;
        if (g.state == T_ARRIVE) {
            bool all = true; for (int k = 0; k < g.n; k++) all = all && g.m[k].sitting;
            if (all) { g.state = T_WAIT; g.wait = 0; }
        } else if (g.state == T_READY) {                      // age buzzer baje, tarpor uthe
            g.timer += dt; if (g.timer < 1.0f) continue;
            Person& p = g.m[0];
            walkTo(p, -4.75f, slotZ(t)); g.state = T_PICK; g.timer = 1.0f;
        } else if (g.state == T_PICK) {                       // nije giye khabar ana (self service)
            Person& p = g.m[0];
            if (!p.moving) {
                p.faceYaw = -90; g.timer -= dt;
                if (g.timer <= 0) { g.onPass = false; p.tray = true; goToSeat(p, t, 0); g.state = T_BRING; }
            }
        } else if (g.state == T_BRING) {
            if (g.m[0].sitting) {
                g.m[0].tray = false; g.state = T_EAT; g.timer = EAT_TIME;
                for (int k = 0; k < g.n; k++) g.m[k].act = A_EAT;
            }
        } else if (g.state == T_EAT) {
            g.timer -= dt;
            if (g.timer <= 0) {
                served += g.n;
                float ex = rand() % 2 ? 20.0f : -20.0f;
                for (int k = 0; k < g.n; k++) { Person p = g.m[k]; walkTo(p, ex + k * 0.6f, 1.35f); leavers.push_back(p); }
                g = Group();
            }
        }
    }
}

static void updateWaiters(float dt) {
    for (int i = 0; i < 2; i++) {
        Waiter& w = W[i]; stepPerson(w.p, dt);
        if (w.step == 0 || w.step == 4) {
            int best = -1;                                    // sob cheye beshi wait kora table age
            for (int t = 0; t < NT; t++) if (G[t].state == T_WAIT && G[t].waiter < 0 && (best < 0 || G[t].wait > G[best].wait)) best = t;
            if (best >= 0) {
                G[best].waiter = i; w.job = best; w.step = 1;
                float side = TB[best].x > 0 ? -1.0f : 1.0f;
                walkTo(w.p, TB[best].x + side * 1.25f, TB[best].z + 1.05f);
            } else if (w.step == 4 && !w.p.moving) { w.step = 0; w.p.faceYaw = 0; }
        } else if (w.step == 1 && !w.p.moving) {
            w.step = 2; w.timer = 1.4f; G[w.job].state = T_ORDER;
            w.p.faceYaw = atan2f(TB[w.job].x - w.p.x, TB[w.job].z - w.p.z) * 180 / PI;
        } else if (w.step == 2) {
            Group& g = G[w.job]; w.timer -= dt;
            if (g.state == T_ORDER) {
                w.p.act = A_WRITE;
                if (w.timer <= 0) {                           // order shesh -> age payment
                    g.state = T_PAY; w.timer = 0.9f; g.serial = nextSerial++;
                    g.bill = 0; for (int k = 0; k < g.n; k++) g.bill += 150 + 50 * (rand() % 6);
                    g.m[0].act = A_PAY;
                }
            } else if (w.timer <= 0) {
                income += g.bill; g.state = T_COOK; g.m[0].act = A_SIT;
                w.step = 3; walkTo(w.p, -4.7f, -13.2f);
            }
        } else if (w.step == 3 && !w.p.moving) {              // kitchen e slip joma
            orders.push_back(w.job); G[w.job].slip = true; w.job = -1;
            w.step = 4; walkTo(w.p, WHOME[i][0], WHOME[i][1]);
        }
    }
}

static void updateChefs(float dt) {
    for (int i = 0; i < 3; i++) {
        Chef& c = C[i]; stepPerson(c.p, dt);
        if (c.step == 0) {
            c.p.act = CACT[i];
            if (!orders.empty()) { c.order = orders.front(); orders.erase(orders.begin()); c.step = 1; c.timer = 2.0f + 0.5f * G[c.order].n; }
        } else if (c.step == 1) {
            c.timer -= dt;
            if (c.timer <= 0) { c.step = 2; Path p; p.push_back(P2(-6.45f, clampf(slotZ(c.order), -17.2f, -15.0f))); walkPath(c.p, p); c.p.tray = true; }
        } else if (c.step == 2 && !c.p.moving) {
            c.p.tray = false; G[c.order].onPass = true; G[c.order].state = T_READY; G[c.order].timer = 0; beep(1800);
            c.step = 3; Path p; p.push_back(P2(CST[i][0], CST[i][1])); walkPath(c.p, p);
        } else if (c.step == 3 && !c.p.moving) { c.step = 0; c.p.faceYaw = CST[i][2]; c.order = -1; }
    }
}

static void updateParcels(float dt) {
    int q = 0;
    for (size_t i = 0; i < parcels.size(); i++) {
        Parcel& c = parcels[i]; stepPerson(c.p, dt);
        if (c.step == 0) {                                    // line e dara, shamne gele pay
            if (!c.p.moving) {
                float qz = -8.9f + 1.05f * q;
                if (fabsf(c.p.z - qz) > 0.1f) { Path p; p.push_back(P2(8.9f, qz)); walkPath(c.p, p); }
                else if (q == 0) { c.step = 1; c.timer = 1.0f; c.p.faceYaw = 90; c.p.act = A_PAY; }
                else c.p.faceYaw = 180;
            }
            q++;
        } else if (c.step == 1) {
            c.timer -= dt; q++;
            if (c.timer <= 0) {
                c.price = 200 + 50 * (rand() % 7); income += c.price; c.serial = nextSerial++;
                c.step = 2; c.timer = 2.5f;
                walkTo(c.p, 8.85f, -11.0f - 1.1f * (c.serial % 4));
            }
        } else if (c.step == 2) {                             // parcel packing er jonno opekkha
            if (!c.p.moving) {
                c.p.faceYaw = 90; c.timer -= dt;
                if (c.timer <= 0) { c.p.bag = true; c.step = 3; parcelDone++; served++; walkTo(c.p, rand() % 2 ? 20.0f : -20.0f, 1.35f); }
            }
        }
    }
    for (size_t i = 0; i < parcels.size();)
        if (parcels[i].step == 3 && !parcels[i].p.moving) parcels.erase(parcels.begin() + i); else i++;
    cashier.act = A_STAND;
    for (size_t i = 0; i < parcels.size(); i++) if (parcels[i].step == 1) cashier.act = A_PAY;
}


#endif
