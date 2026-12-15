#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/glut.h>
#include <GL/glu.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <queue>
#include <algorithm>

#define PI 3.14159265f
#define RAD(d) ((d) * PI / 180.0f)
#define YP   0.12f          // floor level
#define ZF   (-4.0f)        // front wall
#define ZB   (-20.0f)       // back wall
#define WH   7.0f           // wall height

static float clampf(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }
static float lerpf(float a, float b, float t) { return a + (b - a) * t; }
static void emitOn()  { glDisable(GL_LIGHTING); }
static void emitOff() { glEnable(GL_LIGHTING); }

static GLUquadricObj* Q;
static int   winW = 1280, winH = 720;
static float simT = 0, nightF = 0;
static int   nightTarget = 0, camAuto = 1, showHelp = 1;
static float eye[3] = {0, 16, 10}, ctr[3] = {0, 1.5f, -13};
static float mYaw = 0, mPitch = -0.2f, mPos[3] = {0, 16, 10};
static int   keys[256], skeys[256];
static int   mouseDown = 0, lastMx = 0, lastMy = 0;
static GLuint texBrick, texPave, texRoad, texGrass, texWood, texTile, texMarble;
static float gA = 1.0f;                       // alpha (ceiling / front wall fade korar jonno)
static bool  wL = true, wR = true, wB = true; // kon kon dewal ekhon dekhano hobe

struct Halo { float x, y, z, r, cr, cg, cb; };
static Halo hl[220];
static int  nh = 0;
static void addHalo(float x, float y, float z, float r, float cr, float cg, float cb) {
    if (nightF < 0.08f || nh >= 220) return;
    hl[nh].x = x; hl[nh].y = y; hl[nh].z = z; hl[nh].r = r; hl[nh].cr = cr; hl[nh].cg = cg; hl[nh].cb = cb; nh++;
}
static void col(float r, float g, float b) { glColor4f(r, g, b, gA); }

// simulation er globals
#define NT 8                                  // 8 ta table
static float storyT = 0, tourT = 0, doorOpen = 0;
static int   paused = 0, fireState = 0;       // 0 normal,1 alarm,2 sprinkler,3 smoke,4 recovery
static float fireT = 0, flame = 0, smoke = 0, wet = 0;
static bool  autoFireDone = false;


// ---------------- primitives ----------------
static float hashf(int n) {                          // -1..1 noise
    unsigned int h = (unsigned int)n;
    h = (h << 13) ^ h;
    return 1.0f - (float)((h * (h * h * 15731u + 789221u) + 1376312589u) & 0x7fffffffu) / 1073741824.0f;
}

static void box(float x, float y, float z, float sx, float sy, float sz) {
    glPushMatrix(); glTranslatef(x, y, z); glScalef(sx, sy, sz); glutSolidCube(1.0); glPopMatrix();
}

static void ball(float x, float y, float z, float r) {
    glPushMatrix(); glTranslatef(x, y, z); glutSolidSphere(r, r < 0.12f ? 8 : 14, r < 0.12f ? 6 : 10); glPopMatrix();
}

static void ellip(float x, float y, float z, float rx, float ry, float rz) {
    glPushMatrix(); glTranslatef(x, y, z); glScalef(rx, ry, rz); glutSolidSphere(1.0, 12, 9); glPopMatrix();
}

static void cylY(float x, float y, float z, float r1, float r2, float h) {      // upright, capped
    glPushMatrix(); glTranslatef(x, y, z); glRotatef(-90, 1, 0, 0);
    gluCylinder(Q, r1, r2, h, 22, 1); gluDisk(Q, 0, r1, 22, 1);
    glTranslatef(0, 0, h); gluDisk(Q, 0, r2, 22, 1); glPopMatrix();
}

static void discUp(float x, float y, float z, float r) {
    glPushMatrix(); glTranslatef(x, y, z); glRotatef(-90, 1, 0, 0); gluDisk(Q, 0, r, 24, 1); glPopMatrix();
}

static float strokeW(const char* s) {
    float w = 0; while (*s) { w += glutStrokeWidth(GLUT_STROKE_ROMAN, *s); s++; } return w;
}


// ---------------------------------------------------------------
//  Quads (winding nijei thik hoy) + textured quads
// ---------------------------------------------------------------
static void quadN(float x0, float y0, float z0, float x1, float y1, float z1,
                  float x2, float y2, float z2, float x3, float y3, float z3,
                  float u, float v, float nx, float ny, float nz) {
    float p[4][3] = {{x0,y0,z0},{x1,y1,z1},{x2,y2,z2},{x3,y3,z3}};
    float t[4][2] = {{0,0},{u,0},{u,v},{0,v}};
    float ax = x1-x0, ay = y1-y0, az = z1-z0, bx = x2-x0, by = y2-y0, bz = z2-z0;
    float cx = ay*bz - az*by, cy = az*bx - ax*bz, cz = ax*by - ay*bx;
    int o[4] = {0, 1, 2, 3};
    if (cx*nx + cy*ny + cz*nz < 0) { o[1] = 3; o[3] = 1; }
    glNormal3f(nx, ny, nz);
    glBegin(GL_QUADS);
    for (int k = 0; k < 4; k++) { glTexCoord2f(t[o[k]][0], t[o[k]][1]); glVertex3f(p[o[k]][0], p[o[k]][1], p[o[k]][2]); }
    glEnd();
}
static void flatQuad(float x0, float z0, float x1, float z1, float y) { quadN(x0,y,z0, x1,y,z0, x1,y,z1, x0,y,z1, 1,1, 0,1,0); }
static void ceilQuad(float x0, float z0, float x1, float z1, float y) { quadN(x0,y,z0, x1,y,z0, x1,y,z1, x0,y,z1, 1,1, 0,-1,0); }
static void quadZ(float x0, float x1, float y0, float y1, float z, float nz) { quadN(x0,y0,z, x1,y0,z, x1,y1,z, x0,y1,z, 1,1, 0,0,nz); }
static void quadX(float z0, float z1, float y0, float y1, float x, float nx) { quadN(x,y0,z0, x,y0,z1, x,y1,z1, x,y1,z0, 1,1, nx,0,0); }
static void texOn(GLuint t) { glBindTexture(GL_TEXTURE_2D, t); glEnable(GL_TEXTURE_2D); glColor4f(1, 1, 1, gA); }
static void texOff() { glDisable(GL_TEXTURE_2D); }
static void texFloor(GLuint t, float x0, float z0, float x1, float z1, float y, float tile) {
    texOn(t); quadN(x0,y,z0, x1,y,z0, x1,y,z1, x0,y,z1, (x1-x0)/tile, (z1-z0)/tile, 0,1,0); texOff();
}
static void texWallZ(GLuint t, float x0, float x1, float y0, float y1, float z, float nz, float tile) {
    texOn(t); quadN(x0,y0,z, x1,y0,z, x1,y1,z, x0,y1,z, (x1-x0)/tile, (y1-y0)/tile, 0,0,nz); texOff();
}
static void texWallX(GLuint t, float z0, float z1, float y0, float y1, float x, float nx, float tile) {
    texOn(t); quadN(x,y0,z0, x,y0,z1, x,y1,z1, x,y1,z0, (z1-z0)/tile, (y1-y0)/tile, nx,0,0); texOff();
}

// ---------------------------------------------------------------
//  Procedural textures
// ---------------------------------------------------------------
static void makeTexture(GLuint& id, int kind) {
    const int N = 128;
    static unsigned char img[128][128][3];
    for (int y = 0; y < N; y++) for (int x = 0; x < N; x++) {
        float r = 200, g = 200, b = 200;
        float nz = hashf(x * 73 + y * 179 + kind * 977) * 6.0f;
        if (kind == 0) {                                   // brick
            int row = y / 16, off = (row & 1) * 16, bx = (x + off) % 32;
            float v = hashf(row * 31 + (x + off) / 32 + 5) * 20.0f;
            if (y % 16 < 2 || bx < 2) { r = 214; g = 206; b = 190; } else { r = 170 + v; g = 78 + v * 0.5f; b = 58 + v * 0.3f; }
        } else if (kind == 1) {                            // paving
            int row = y / 32, off = (row & 1) * 32, px = (x + off) / 64;
            float v = hashf(row * 17 + px * 13 + 3) * 14.0f; int jx = (x + off) % 64, jy = y % 32;
            if (jx < 2 || jy < 2) { r = 128; g = 122; b = 114; } else { r = 198 + v; g = 188 + v; b = 172 + v; }
        } else if (kind == 2) {                            // asphalt
            r = g = b = 58 + nz * 1.5f; if (hashf(x * 31 + y * 57 + 11) > 0.92f) { r += 40; g += 40; b += 40; }
        } else if (kind == 3) {                            // grass
            float t = hashf(x * 7 + y * 13) * 16.0f + hashf((x / 4) * 5 + (y / 4) * 3) * 14.0f;
            r = 64 + t * 0.5f; g = 130 + t; b = 44 + t * 0.3f;
        } else if (kind == 4) {                            // wood planks
            int row = y / 16, jx = (x + row * 37) % 64; int pl = (x + row * 37) / 64;
            float v = hashf(row * 7 + pl * 3 + 1) * 16.0f;
            float grain = sinf(x * 0.35f + hashf(row * 11) * 6.0f + y * 0.9f) * 4.0f;
            if (y % 16 < 1 || jx < 1) { r = 70; g = 42; b = 22; } else { r = 150 + v + grain; g = 98 + v * 0.7f + grain * 0.7f; b = 58 + v * 0.4f; }
        } else if (kind == 5) {                            // kitchen tile (checker)
            int cx = x / 32, cy = y / 32;
            if (x % 32 < 1 || y % 32 < 1) { r = 125; g = 130; b = 134; }
            else if ((cx + cy) & 1) { r = 232; g = 232; b = 228; } else { r = 172; g = 182; b = 190; }
        } else {                                           // marble
            float vv = sinf(x * 0.09f + y * 0.05f + hashf((x / 8) * 3 + (y / 8)) * 2.0f);
            r = 236; g = 234; b = 230;
            if (fabsf(vv) < 0.07f) { r = 158; g = 158; b = 168; } else if (fabsf(vv) < 0.14f) { r = 205; g = 205; b = 212; }
        }
        if (kind != 2 && kind != 5) { r += nz; g += nz; b += nz; }
        img[y][x][0] = (unsigned char)clampf(r, 0, 255);
        img[y][x][1] = (unsigned char)clampf(g, 0, 255);
        img[y][x][2] = (unsigned char)clampf(b, 0, 255);
    }
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    gluBuild2DMipmaps(GL_TEXTURE_2D, 3, N, N, GL_RGB, GL_UNSIGNED_BYTE, img);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

// ---------------------------------------------------------------
//  Text (alpha-aware) + small effects
// ---------------------------------------------------------------
static void textFit(const char* s, float cx, float cy, float z, float maxW, float maxH,
                    float r, float g, float b, float lw) {
    float sc = maxH / 119.05f, w = strokeW(s) * sc;
    if (w > maxW) { sc *= maxW / w; w = strokeW(s) * sc; }
    glDisable(GL_LIGHTING); glColor4f(r, g, b, gA); glLineWidth(lw);
    glPushMatrix(); glTranslatef(cx - w * 0.5f, cy - 52.0f * sc, z); glScalef(sc, sc, sc);
    for (const char* c = s; *c; c++) glutStrokeCharacter(GLUT_STROKE_ROMAN, *c);
    glPopMatrix(); glLineWidth(1); glEnable(GL_LIGHTING);
}
static void textWall(const char* s, float x, float y, float z, float rotY, float maxW, float maxH,
                     float r, float g, float b, float lw) {
    glPushMatrix(); glTranslatef(x, y, z); glRotatef(rotY, 0, 1, 0);
    textFit(s, 0, 0, 0, maxW, maxH, r, g, b, lw); glPopMatrix();
}
static void steamAt(float x, float y, float z, float s, int n) {
    glDisable(GL_LIGHTING); glColor4f(0.95f, 0.95f, 1.0f, 0.55f); glLineWidth(2.5f);
    for (int i = 0; i < n; i++) {
        glBegin(GL_LINE_STRIP);
        for (int k = 0; k < 12; k++)
            glVertex3f(x + (i - (n - 1) * 0.5f) * 0.12f * s + 0.07f * s * sinf(k * 0.7f + simT * 3 + i * 2), y + k * 0.1f * s, z);
        glEnd();
    }
    glLineWidth(1); glEnable(GL_LIGHTING);
}

// ---------------- outside world (outdoor design theke) ----------------
static void skyColors(float* top, float* hor) {
    float dt[3] = {0.14f, 0.40f, 0.82f}, dh[3] = {0.74f, 0.89f, 0.98f};
    float nt[3] = {0.01f, 0.02f, 0.10f}, nhh[3] = {0.10f, 0.12f, 0.28f};
    for (int i = 0; i < 3; i++) { top[i] = lerpf(dt[i], nt[i], nightF); hor[i] = lerpf(dh[i], nhh[i], nightF); }
}

static void drawSky() {
    float top[3], hor[3]; skyColors(top, hor);
    glDisable(GL_LIGHTING); glDepthMask(GL_FALSE);
    glPushMatrix(); glTranslatef(eye[0], eye[1], eye[2]);
    const int SEG = 36, RING = 12; const float R = 220.0f;
    for (int i = 0; i < RING; i++) {
        float e0 = RAD(-12.0f + 102.0f * i / RING), e1 = RAD(-12.0f + 102.0f * (i + 1) / RING);
        float t0 = powf(clampf(sinf(e0), 0, 1), 0.55f), t1 = powf(clampf(sinf(e1), 0, 1), 0.55f);
        glBegin(GL_QUAD_STRIP);
        for (int s = 0; s <= SEG; s++) {
            float az = 2 * PI * s / SEG;
            glColor3f(lerpf(hor[0], top[0], t0), lerpf(hor[1], top[1], t0), lerpf(hor[2], top[2], t0));
            glVertex3f(R * cosf(e0) * sinf(az), R * sinf(e0), -R * cosf(e0) * cosf(az));
            glColor3f(lerpf(hor[0], top[0], t1), lerpf(hor[1], top[1], t1), lerpf(hor[2], top[2], t1));
            glVertex3f(R * cosf(e1) * sinf(az), R * sinf(e1), -R * cosf(e1) * cosf(az));
        }
        glEnd();
    }
    if (nightF > 0.4f) {                                           // stars
        glPointSize(2.0f); glBegin(GL_POINTS);
        for (int i = 0; i < 220; i++) {
            float az = (hashf(i * 3 + 1) + 1) * PI, el = (hashf(i * 5 + 2) + 1) * 0.5f * 1.3f + 0.15f;
            float tw = 0.6f + 0.4f * sinf(simT * 2 + i);
            glColor4f(1, 1, 1, tw * (nightF - 0.4f) * 1.6f);
            glVertex3f(200 * cosf(el) * sinf(az), 200 * sinf(el), -200 * cosf(el) * cosf(az));
        }
        glEnd();
    }
    // sun (day) / moon (night)
    float sx = 78, sy = 72, sz = -165;
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    if (nightF < 0.5f) { glColor4f(1.0f, 0.9f, 0.5f, 0.18f * (1 - nightF * 2)); ball(sx, sy, sz, 22); ball(sx, sy, sz, 14); }
    else               { glColor4f(0.7f, 0.8f, 1.0f, 0.14f * (nightF * 2 - 1)); ball(sx, sy, sz, 18); }
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    if (nightF < 0.5f) glColor3f(1.0f, 0.95f, 0.65f); else glColor3f(0.93f, 0.94f, 1.0f);
    ball(sx, sy, sz, 7.5f);
    glPopMatrix();
    glDepthMask(GL_TRUE); glEnable(GL_LIGHTING);
}

static void drawClouds() {
    glDisable(GL_LIGHTING);
    float c = lerpf(1.0f, 0.22f, nightF);
    glColor4f(c, c, lerpf(1.0f, 0.34f, nightF), 0.93f);
    for (int i = 0; i < 8; i++) {
        float cx = fmodf(i * 53.0f + simT * 1.3f, 300.0f) - 150.0f;
        float cy = 52 + (i % 3) * 9, cz = -110 - (i % 4) * 14;
        ellip(cx, cy, cz, 11, 3.0f, 5); ellip(cx + 8, cy + 1.2f, cz, 8, 3.2f, 4.5f); ellip(cx - 8, cy + 0.6f, cz + 1, 7, 2.6f, 4);
    }
    glEnable(GL_LIGHTING);
}

static void drawGround() {
    texFloor(texGrass, -220, -220, 220, 80, -0.02f, 6.0f);
    glColor3f(0.62f, 0.60f, 0.56f); box(0, YP / 2, -1.0f, 150, YP, 6.0f);                 // near footpath base
    texFloor(texPave, -75, -4.0f, 75, 2.0f, YP + 0.003f, 2.5f);
    glColor3f(0.80f, 0.79f, 0.76f); box(0, YP / 2 + 0.02f, 2.12f, 150, YP + 0.04f, 0.24f);  // curb
    texFloor(texRoad, -100, 2.24f, 100, 10.6f, 0.02f, 4.0f);                              // road
    glColor3f(0.80f, 0.79f, 0.76f); box(0, YP / 2 + 0.02f, 10.7f, 150, YP + 0.04f, 0.24f);
    glColor3f(0.62f, 0.60f, 0.56f); box(0, YP / 2, 12.7f, 150, YP, 3.7f);                 // far footpath
    texFloor(texPave, -75, 10.82f, 75, 14.5f, YP + 0.003f, 2.5f);
    glColor3f(0.96f, 0.96f, 0.92f);                                                       // markings
    for (float x = -96; x < 96; x += 4.0f) flatQuad(x, 6.3f, x + 2.0f, 6.46f, 0.03f);
    flatQuad(-100, 2.75f, 100, 2.9f, 0.03f); flatQuad(-100, 9.95f, 100, 10.1f, 0.03f);
    for (float x = -3.5f; x < 3.4f; x += 1.0f) flatQuad(x, 3.2f, x + 0.55f, 9.6f, 0.031f); // zebra crossing
}

static void drawBackdrop() {
    float dn = 1.0f - nightF;
    for (int i = 0; i < 16; i++) {
        float x = -105 + i * 14.0f, h = 24 + hashf(i * 31 + 7) * 10, w = 11 + hashf(i * 17) * 2;
        glColor3f(lerpf(0.58f, 0.06f, nightF), lerpf(0.66f, 0.07f, nightF), lerpf(0.78f, 0.14f, nightF));
        box(x, h / 2, -78, w, h, 10);
        emitOn();
        for (float wy = 3; wy < h - 2; wy += 4) for (float wx = x - w / 2 + 1.5f; wx < x + w / 2 - 1; wx += 3.0f) {
            float on = hashf((int)(wx * 3 + wy * 7 + i * 101));
            if (nightF > 0.5f && on > 0.1f) glColor3f(1.0f, 0.85f, 0.45f);
            else glColor3f(0.40f * dn + 0.05f, 0.55f * dn + 0.06f, 0.72f * dn + 0.12f);
            quadZ(wx - 0.6f, wx + 0.6f, wy, wy + 1.8f, -72.9f, 1);
        }
        emitOff();
    }
}

static void drawTree(float x, float y, float z, float s, float ph) {
    float sw = sinf(simT * 0.9f + ph) * 1.3f;
    glPushMatrix(); glTranslatef(x, y, z); glScalef(s, s, s);
    glColor3f(0.36f, 0.22f, 0.12f); cylY(0, 0, 0, 0.28f, 0.17f, 2.4f);
    glTranslatef(0, 2.2f, 0); glRotatef(sw, 0, 0, 1); glRotatef(sw * 0.6f, 1, 0, 0);
    glColor3f(0.13f, 0.44f, 0.17f); ball(0, 1.2f, 0, 1.5f);
    glColor3f(0.20f, 0.57f, 0.22f); ball(0.9f, 0.8f, 0.25f, 1.1f); ball(-0.85f, 0.7f, -0.3f, 1.0f);
    glColor3f(0.28f, 0.65f, 0.26f); ball(0.1f, 2.1f, 0, 0.95f);
    glPopMatrix();
}

static void drawCup(float x, float y, float z, float s, float rotY) {
    glPushMatrix(); glTranslatef(x, y, z); glRotatef(rotY, 0, 1, 0); glScalef(s, s, s);
    glColor3f(0.92f, 0.92f, 0.94f); cylY(0, -0.08f, 0, 1.05f, 1.05f, 0.08f);          // saucer
    glColor3f(0.98f, 0.98f, 0.98f); cylY(0, 0, 0, 0.55f, 0.75f, 1.0f);                  // cup
    glColor3f(0.80f, 0.15f, 0.12f); cylY(0, 0.28f, 0, 0.615f, 0.635f, 0.14f);           // red band
    glColor3f(0.35f, 0.18f, 0.08f); discUp(0, 0.985f, 0, 0.68f);                        // coffee
    glColor3f(0.98f, 0.98f, 0.98f);
    glPushMatrix(); glTranslatef(0.8f, 0.52f, 0); glutSolidTorus(0.09, 0.28, 8, 16); glPopMatrix();
    emitOn(); glColor4f(1, 1, 1, 0.6f); glLineWidth(3);                                // steam
    for (int i = 0; i < 3; i++) {
        glBegin(GL_LINE_STRIP);
        for (int k = 0; k < 14; k++)
            glVertex3f(-0.3f + i * 0.3f + 0.1f * sinf(k * 0.7f + simT * 3 + i * 2), 1.15f + k * 0.12f, 0);
        glEnd();
    }
    glLineWidth(1); emitOff();
    glPopMatrix();
}

static void drawStreetLamp(float x, float z) {
    glColor3f(0.14f, 0.14f, 0.16f);
    cylY(x, YP, z, 0.22f, 0.14f, 0.5f); cylY(x, YP + 0.5f, z, 0.08f, 0.05f, 4.9f);
    box(x, 5.45f, z + 0.5f, 0.08f, 0.08f, 1.0f);
    glColor3f(0.22f, 0.22f, 0.24f); cylY(x, 5.2f, z + 1.0f, 0.3f, 0.12f, 0.22f);
    emitOn(); glColor3f(1.0f, 0.92f, 0.6f); ball(x, 5.15f, z + 1.0f, 0.19f); emitOff();
    addHalo(x, 5.1f, z + 1.0f, 1.8f, 1.0f, 0.85f, 0.45f);
}

static void drawWalker(float x, float z, float dirDeg, float ph, int k) {
    const float SH[4][3] = {{0.85f,0.25f,0.25f},{0.25f,0.5f,0.85f},{0.3f,0.7f,0.4f},{0.9f,0.7f,0.2f}};
    float sw = sinf(ph) * 28.0f;
    glPushMatrix(); glTranslatef(x, YP, z); glRotatef(dirDeg, 0, 1, 0);
    for (int s = -1; s <= 1; s += 2) {
        glPushMatrix(); glTranslatef(s * 0.1f, 0.92f, 0); glRotatef(s * sw, 1, 0, 0);
        glColor3f(0.18f, 0.2f, 0.32f); glTranslatef(0, -0.45f, 0); box(0, 0, 0, 0.14f, 0.9f, 0.15f);
        glColor3f(0.1f, 0.08f, 0.08f); box(0, -0.47f, 0.05f, 0.15f, 0.08f, 0.26f); glPopMatrix();
        glPushMatrix(); glTranslatef(s * 0.27f, 1.5f, 0); glRotatef(-s * sw, 1, 0, 0); glTranslatef(0, -0.27f, 0);
        glColor3f(0.85f, 0.65f, 0.5f); box(0, 0, 0, 0.1f, 0.54f, 0.1f); glPopMatrix();
    }
    glColor3f(SH[k % 4][0], SH[k % 4][1], SH[k % 4][2]); box(0, 1.22f, 0, 0.42f, 0.62f, 0.24f);
    glColor3f(0.85f, 0.65f, 0.5f); ball(0, 1.74f, 0, 0.14f);
    glColor3f(0.1f, 0.08f, 0.06f); ellip(0, 1.8f, -0.02f, 0.15f, 0.12f, 0.15f);
    glPopMatrix();
}

static void drawCar(float x, float z, float dirDeg, float r, float g, float b) {
    glPushMatrix(); glTranslatef(x, 0.02f, z); glRotatef(dirDeg, 0, 1, 0);
    glColor3f(r, g, b); box(0, 0.62f, 0, 4.2f, 0.6f, 1.8f); box(1.55f, 0.95f, 0, 1.0f, 0.1f, 1.7f);
    box(-0.2f, 1.5f, 0, 2.0f, 0.07f, 1.5f);
    glColor3f(0.12f, 0.2f, 0.28f); box(-0.2f, 1.2f, 0, 2.25f, 0.4f, 1.64f);
    glColor3f(r, g, b); box(-0.2f, 1.2f, 0.82f, 0.08f, 0.4f, 0.06f); box(-0.2f, 1.2f, -0.82f, 0.08f, 0.4f, 0.06f);
    glColor3f(0.15f, 0.15f, 0.17f); box(2.12f, 0.42f, 0, 0.14f, 0.2f, 1.7f); box(-2.12f, 0.42f, 0, 0.14f, 0.2f, 1.7f);
    emitOn(); glColor3f(1.0f, 0.95f, 0.7f); box(2.12f, 0.72f, 0.6f, 0.05f, 0.16f, 0.3f); box(2.12f, 0.72f, -0.6f, 0.05f, 0.16f, 0.3f);
    glColor3f(0.95f, 0.1f, 0.08f); box(-2.12f, 0.72f, 0.6f, 0.05f, 0.16f, 0.3f); box(-2.12f, 0.72f, -0.6f, 0.05f, 0.16f, 0.3f); emitOff();
    float spin = -x * 160.0f;
    for (int w = 0; w < 4; w++) {
        float wx = (w < 2) ? 1.3f : -1.3f; int pos = (w % 2 == 0);
        glPushMatrix(); glTranslatef(wx, 0.36f, pos ? 0.76f : -1.0f);
        glColor3f(0.04f, 0.04f, 0.04f); gluCylinder(Q, 0.36f, 0.36f, 0.24f, 18, 1);
        gluDisk(Q, 0, 0.36f, 18, 1); glTranslatef(0, 0, 0.24f); gluDisk(Q, 0, 0.36f, 18, 1);
        glColor3f(0.72f, 0.74f, 0.78f); glTranslatef(0, 0, 0.003f); gluDisk(Q, 0, 0.2f, 14, 1);
        glRotatef(spin, 0, 0, 1); glColor3f(0.35f, 0.35f, 0.38f); box(0, 0, 0.006f, 0.34f, 0.05f, 0.01f); box(0, 0, 0.006f, 0.05f, 0.34f, 0.01f);
        glPopMatrix();
    }
    glPopMatrix();
    float dx = (dirDeg == 0) ? 2.2f : -2.2f;
    addHalo(x + dx, 0.75f, z + 0.6f, 1.4f, 1.0f, 0.95f, 0.7f); addHalo(x + dx, 0.75f, z - 0.6f, 1.4f, 1.0f, 0.95f, 0.7f);
}

static void drawHalos() {
    if (nh == 0) return;
    glDisable(GL_LIGHTING); glDepthMask(GL_FALSE); glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    for (int i = 0; i < nh; i++) {
        Halo& h = hl[i];
        glColor4f(h.cr, h.cg, h.cb, 0.10f * nightF); ball(h.x, h.y, h.z, h.r);
        glColor4f(h.cr, h.cg, h.cb, 0.18f * nightF); ball(h.x, h.y, h.z, h.r * 0.5f);
    }
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_TRUE); glEnable(GL_LIGHTING);
    nh = 0;
}

static void setLight(int id, float x, float y, float z, float w, float r, float g, float b, float a1, float a2) {
    GLfloat pos[4] = {x, y, z, w}, dif[4] = {r, g, b, 1}, amb[4] = {0, 0, 0, 1}, spc[4] = {r * 0.3f, g * 0.3f, b * 0.3f, 1};
    glEnable(id);
    glLightfv(id, GL_POSITION, pos); glLightfv(id, GL_DIFFUSE, dif); glLightfv(id, GL_AMBIENT, amb); glLightfv(id, GL_SPECULAR, spc);
    glLightf(id, GL_CONSTANT_ATTENUATION, 1.0f); glLightf(id, GL_LINEAR_ATTENUATION, a1); glLightf(id, GL_QUADRATIC_ATTENUATION, a2);
}

static void drawText(float x, float y, const char* s) {
    glRasterPos2f(x, y); for (const char* c = s; *c; c++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
}



#define MAISHA_PART 1
#include "Maisha.cpp"          // Maisha r part 1
#undef MAISHA_PART

// ===============================================================
//  OUTSIDE WORLD (window theke dekha jay)
// ===============================================================
//  OUTSIDE : outdoor design er baki jinish
// ===============================================================
static void drawNeighbor(float x0, float x1, float h, float r, float g, float b, int seed) {
    float cx = (x0 + x1) / 2, w = x1 - x0;
    glColor3f(r, g, b); box(cx, h / 2, -8, w, h, 8);
    glColor3f(r * 0.7f, g * 0.7f, b * 0.7f); box(cx, h + 0.2f, -7.9f, w + 0.4f, 0.4f, 8.4f);
    glColor3f(r * 0.6f, g * 0.6f, b * 0.6f); box(cx, 2.65f, ZF + 0.03f, w, 0.25f, 0.1f);
    emitOn();
    int idx = 0;
    for (float wy = 3.4f; wy < h - 1.5f; wy += 2.6f)
        for (float wx = x0 + 1.5f; wx < x1 - 1.0f; wx += 2.8f, idx++) {
            if (nightF > 0.5f && hashf(seed + idx * 13) > -0.2f) glColor3f(1.0f, 0.84f, 0.45f);
            else glColor3f(lerpf(0.50f, 0.07f, nightF), lerpf(0.68f, 0.09f, nightF), lerpf(0.82f, 0.18f, nightF));
            quadZ(wx - 0.8f, wx + 0.8f, wy, wy + 1.6f, ZF + 0.09f, 1);
        }
    // ground floor shop window
    glColor3f(nightF > 0.5f ? 1.0f : 0.55f, nightF > 0.5f ? 0.85f : 0.72f, nightF > 0.5f ? 0.5f : 0.85f);
    quadZ(x0 + 1.2f, x1 - 1.2f, 0.6f, 2.2f, ZF + 0.09f, 1);
    emitOff();
}
static void drawPlanter(float x, float z) {
    glColor3f(0.62f, 0.30f, 0.18f); cylY(x, YP, z, 0.42f, 0.32f, 0.7f);
    glColor3f(0.40f, 0.22f, 0.14f); cylY(x, YP + 0.66f, z, 0.46f, 0.46f, 0.08f);
    glColor3f(0.2f, 0.12f, 0.08f); discUp(x, YP + 0.75f, z, 0.38f);
    glColor3f(0.35f, 0.22f, 0.12f); cylY(x, YP + 0.7f, z, 0.05f, 0.04f, 0.5f);
    glColor3f(0.12f, 0.48f, 0.18f); ball(x, YP + 1.25f, z, 0.46f);
    glColor3f(0.18f, 0.58f, 0.22f); ball(x, YP + 1.78f, z, 0.32f); ball(x, YP + 2.15f, z, 0.2f);
}
static void drawFlowerBox(float cx, float w) {
    glColor3f(0.32f, 0.18f, 0.09f); box(cx, 0.88f, ZF + 0.38f, w, 0.45f, 0.55f);
    const float FC[5][3] = {{0.95f,0.25f,0.40f},{1.0f,0.82f,0.15f},{0.95f,0.95f,0.95f},{0.65f,0.30f,0.85f},{1.0f,0.5f,0.15f}};
    int n = (int)(w / 0.42f);
    for (int i = 0; i < n; i++) {
        float x = cx - w / 2 + 0.3f + i * (w - 0.6f) / (n - 1);
        glColor3f(0.12f, 0.50f, 0.17f); ball(x, 1.22f, ZF + 0.38f, 0.26f);
        const float* c = FC[(i + (int)(cx + 20)) % 5];
        glColor3f(c[0], c[1], c[2]); ball(x + 0.05f * sinf(simT + i), 1.46f, ZF + 0.42f, 0.11f);
    }
}
static void drawSignBulbs() {
    int tick = (int)(simT * 6), idx = 0;
    emitOn();
    for (float x = -7.2f; x <= 7.21f; x += 0.6f, idx++) {
        for (int k = 0; k < 2; k++) {
            float y = k ? 6.72f : 4.78f;
            int on = ((idx + tick) % 3 == 0);
            if (on) glColor3f(1.0f, 0.92f, 0.5f); else glColor3f(0.5f, 0.4f, 0.18f);
            ball(x, y, ZF + 0.38f, 0.07f);
            if (on) addHalo(x, y, ZF + 0.38f, 0.45f, 1.0f, 0.85f, 0.3f);
        }
    }
    for (float y = 5.0f; y < 6.6f; y += 0.4f, idx++) for (int k = 0; k < 2; k++) {
        int on = ((idx + tick) % 3 == 0);
        if (on) glColor3f(1.0f, 0.92f, 0.5f); else glColor3f(0.5f, 0.4f, 0.18f);
        ball(k ? 7.2f : -7.2f, y, ZF + 0.38f, 0.07f);
    }
    emitOff();
}
static void drawWallLamp(float x) {
    glColor3f(0.15f, 0.12f, 0.1f); box(x, 3.0f, ZF + 0.18f, 0.1f, 0.1f, 0.3f); box(x, 2.78f, ZF + 0.3f, 0.12f, 0.08f, 0.12f);
    emitOn(); glColor3f(1.0f, 0.88f, 0.55f); ball(x, 3.1f, ZF + 0.36f, 0.17f); emitOff();
    addHalo(x, 3.1f, ZF + 0.36f, 1.1f, 1.0f, 0.75f, 0.35f);
}
static void drawNeon() {
    int on = (fmodf(simT, 3.0f) < 2.5f);
    emitOn(); glLineWidth(3);
    if (on) { glColor3f(1.0f, 0.2f, 0.25f); glBegin(GL_LINE_LOOP); glVertex3f(-7.2f, 3.2f, ZF - 0.5f); glVertex3f(-4.8f, 3.2f, ZF - 0.5f); glVertex3f(-4.8f, 4.1f, ZF - 0.5f); glVertex3f(-7.2f, 4.1f, ZF - 0.5f); glEnd(); }
    if (on) glLineWidth(4);
    emitOff();
    if (on) { textFit("OPEN", -6.0f, 3.65f, ZF - 0.5f, 2.0f, 0.55f, 1.0f, 0.3f, 0.35f, 4.0f); addHalo(-6.0f, 3.65f, ZF - 0.7f, 1.8f, 1.0f, 0.2f, 0.25f); }
    textFit("COFFEE", 6.0f, 3.65f, ZF - 0.5f, 2.4f, 0.55f, 0.3f, 0.9f, 1.0f, 4.0f);
    emitOn(); glColor3f(0.3f, 0.9f, 1.0f); glLineWidth(3);
    glBegin(GL_LINE_LOOP); glVertex3f(4.6f, 3.2f, ZF - 0.5f); glVertex3f(7.4f, 3.2f, ZF - 0.5f); glVertex3f(7.4f, 4.1f, ZF - 0.5f); glVertex3f(4.6f, 4.1f, ZF - 0.5f); glEnd();
    glLineWidth(1); emitOff();
    addHalo(6.0f, 3.65f, ZF - 0.7f, 1.9f, 0.2f, 0.8f, 1.0f);
}
static void drawChalkboard(float x, float z) {
    glPushMatrix(); glTranslatef(x, YP, z);
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix(); glTranslatef(0, 0.72f, side * 0.26f); glRotatef(-side * 11.0f, 1, 0, 0);
        glColor3f(0.45f, 0.28f, 0.14f); box(0, 0, 0, 0.98f, 1.4f, 0.06f);
        glColor3f(0.08f, 0.14f, 0.11f); box(0, 0, side * 0.032f, 0.86f, 1.28f, 0.02f);
        if (side == 1) {
            textFit("TODAY'S SPECIAL", 0, 0.42f, 0.05f, 0.78f, 0.13f, 1.0f, 0.85f, 0.4f, 1.5f);
            textFit("COFFEE   80 TK", 0, 0.12f, 0.05f, 0.76f, 0.12f, 0.95f, 0.95f, 0.9f, 1.4f);
            textFit("FRESH CAKE 120", 0, -0.14f, 0.05f, 0.76f, 0.12f, 0.95f, 0.95f, 0.9f, 1.4f);
            textFit("WELCOME", 0, -0.42f, 0.05f, 0.7f, 0.14f, 1.0f, 0.55f, 0.65f, 1.6f);
        }
        glPopMatrix();
    }
    glPopMatrix();
}
static void drawBunting(float xa, float xb, float y, float z, int phase) {
    const float FC[5][3] = {{0.9f,0.2f,0.25f},{0.98f,0.8f,0.2f},{0.2f,0.6f,0.9f},{0.3f,0.75f,0.4f},{0.95f,0.95f,0.95f}};
    emitOn(); glColor3f(0.2f, 0.2f, 0.2f); glLineWidth(1.5f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 20; i++) { float u = -1 + 2 * i / 20.0f; glVertex3f(lerpf(xa, xb, i / 20.0f), y - 0.8f * (1 - u * u), z); }
    glEnd(); emitOff();
    int n = 12;
    for (int i = 1; i < n; i++) {
        float t = i / (float)n, u = -1 + 2 * t, x = lerpf(xa, xb, t), yy = y - 0.8f * (1 - u * u);
        float sw = sinf(simT * 1.6f + i * 0.9f) * 0.06f;
        const float* c = FC[(i + phase) % 5]; glColor3f(c[0], c[1], c[2]);
        glNormal3f(0, 0, 1);
        glBegin(GL_TRIANGLES); glVertex3f(x - 0.23f, yy, z); glVertex3f(x + 0.23f, yy, z); glVertex3f(x + sw, yy - 0.55f, z + sw); glEnd();
    }
}
static void drawFrontDecor() {
    drawSignBulbs(); drawNeon();
    drawFlowerBox(-6, 6.0f); drawFlowerBox(6, 6.0f);
    drawWallLamp(-2.2f); drawWallLamp(2.2f);
}
static void drawOutside() {
    gA = 1;
    drawNeighbor(-34, -12.3f, 10.0f, 0.74f, 0.68f, 0.58f, 11);
    drawNeighbor(12.3f, 34, 8.5f, 0.60f, 0.67f, 0.76f, 29);
    drawTree(-13.8f, YP, 0.8f, 1.0f, 0); drawTree(13.8f, YP, 0.8f, 1.1f, 1.5f);
    for (int i = 0; i < 6; i++) drawTree(-27 + i * 11.0f, YP, 12.6f, 1.0f + 0.15f * hashf(i), i * 0.8f);
    for (int i = 0; i < 9; i++) drawTree(-44 + i * 11.0f, 0, -30, 1.4f, i * 0.5f);
    drawPlanter(-2.4f, ZF + 0.8f); drawPlanter(2.4f, ZF + 0.8f);
    drawChalkboard(4.2f, -2.6f);
    glColor3f(0.62f, 0.08f, 0.10f); flatQuad(-1.4f, ZF + 0.1f, 1.4f, 1.9f, YP + 0.012f);     // entrance carpet
    glColor3f(0.86f, 0.66f, 0.22f); flatQuad(-1.5f, ZF + 0.1f, -1.4f, 1.9f, YP + 0.013f); flatQuad(1.4f, ZF + 0.1f, 1.5f, 1.9f, YP + 0.013f);
    for (int k = -1; k <= 1; k += 2) {
        drawPlanter(k * 5.6f, -2.4f); drawPlanter(k * 8.4f, -2.4f); drawPlanter(k * 11.2f, -2.4f);
    }
    for (int i = 0; i < 4; i++) drawStreetLamp(-15 + i * 10.0f, 1.9f);
    for (int i = 0; i < 3; i++) drawBunting(-15 + i * 10.0f, -5 + i * 10.0f, 4.9f, 1.9f, i * 2);
    drawWalker(fmodf(simT * 1.1f + 10, 60) - 30, 11.8f, 90, simT * 5.0f, 0);
    drawWalker(30 - fmodf(simT * 0.9f + 25, 60), 13.2f, -90, simT * 4.5f + 1, 1);
    drawCar(fmodf(simT * 6.0f + 10, 140) - 70, 4.6f, 0, 0.82f, 0.12f, 0.14f);
    drawCar(fmodf(simT * 6.0f + 80, 140) - 70, 4.6f, 0, 0.18f, 0.6f, 0.3f);
    drawCar(70 - fmodf(simT * 5.5f + 20, 140), 8.2f, 180, 0.2f, 0.4f, 0.8f);
    drawCar(70 - fmodf(simT * 5.5f + 90, 140), 8.2f, 180, 0.95f, 0.78f, 0.15f);
}


#define MAISHA_PART 2
#include "Maisha.cpp"
#undef MAISHA_PART

// ---------------- fire emergency ----------------
static int evacN;
static void evacuate(Person& p) {
    float gx = -3.2f + (evacN % 9) * 0.8f, gz = 1.15f - ((evacN / 9) % 5) * 0.72f; evacN++;
    p.panic = true; p.tray = false;
    Path path = route(P2(p.x, p.z), P2(gx, gz));
    walkPath(p, path);
}
static void startFire() {
    if (fireState) return;
    fireState = 1; fireT = 0; flame = 0.15f; smoke = 0; evacN = 0; autoFireDone = true; beepT = 0;
    for (int t = 0; t < NT; t++) if (G[t].state != T_FREE) {
        for (int k = 0; k < G[t].n; k++) { Person p = G[t].m[k]; evacuate(p); leavers.push_back(p); }
        G[t] = Group();
    }
    for (size_t i = 0; i < parcels.size(); i++) { evacuate(parcels[i].p); leavers.push_back(parcels[i].p); }
    parcels.clear(); orders.clear();
    for (int i = 0; i < 2; i++) { W[i].job = -1; W[i].step = 0; evacuate(W[i].p); }
    for (int i = 0; i < 3; i++) { C[i].step = 0; C[i].order = -1; evacuate(C[i].p); }
    evacuate(cashier);
}
static void startRecovery() {
    fireState = 4; fireT = 0;
    for (size_t i = 0; i < leavers.size(); i++) {
        leavers[i].panic = false; walkTo(leavers[i], i % 2 ? 20.0f : -20.0f, 1.35f);
    }
    for (int i = 0; i < 2; i++) { W[i].p.panic = false; walkTo(W[i].p, WHOME[i][0], WHOME[i][1]); }
    for (int i = 0; i < 3; i++) { C[i].p.panic = false; walkTo(C[i].p, CST[i][0], CST[i][1]); }
    cashier.panic = false; walkTo(cashier, 11.4f, -8.9f);
}
static void updateFire(float dt) {
    if (!fireState) { wet = clampf(wet - dt * 0.08f, 0, 1); return; }
    fireT += dt;
    for (int i = 0; i < 2; i++) stepPerson(W[i].p, dt);
    for (int i = 0; i < 3; i++) stepPerson(C[i].p, dt);
    stepPerson(cashier, dt);
    if (fireState < 4) {
        if (!cashier.moving) cashier.faceYaw = 180;
        beepT -= dt; if (beepT <= 0) { beep(2400); beepT = 0.6f; }
    }
    if (fireState == 1) {
        flame = clampf(flame + dt * 0.28f, 0, 1); smoke = clampf(smoke + dt * 0.26f, 0, 1);
        if (fireT > 4) { fireState = 2; fireT = 0; }
    } else if (fireState == 2) {
        flame = clampf(flame - dt * 0.16f, 0, 1); wet = clampf(wet + dt * 0.18f, 0, 1);
        if (flame <= 0) { fireState = 3; fireT = 0; }
    } else if (fireState == 3) {
        smoke = clampf(smoke - dt * 0.35f, 0, 1);
        bool moving = false; for (size_t i = 0; i < leavers.size(); i++) moving = moving || leavers[i].moving;
        if (smoke <= 0 && !moving && fireT > 1.5f) startRecovery();
    } else {
        bool busy = cashier.moving;
        for (int i = 0; i < 2; i++) busy = busy || W[i].p.moving;
        for (int i = 0; i < 3; i++) busy = busy || C[i].p.moving;
        if (!busy) {
            fireState = 0; spawnT = 1; parcelT = 4;
            for (int i = 0; i < 2; i++) W[i].p.faceYaw = 0;
            for (int i = 0; i < 3; i++) C[i].p.faceYaw = CST[i][2];
            cashier.faceYaw = -90;
        }
    }
}

static void updateSim(float dt) {
    storyT += dt;
    if (!autoFireDone && storyT > 75) startFire();
    if (!fireState) {
        spawnT -= dt; parcelT -= dt;
        if (spawnT <= 0) {
            int freeT[NT], n = 0; for (int t = 0; t < NT; t++) if (G[t].state == T_FREE) freeT[n++] = t;
            if (n > 0) makeGroup(freeT[rand() % n], false);
            spawnT = rnd(3, 5);
        }
        if (parcelT <= 0) { if (parcels.size() < 4) addParcelCustomer(); parcelT = rnd(5, 8); }
        updateTables(dt); updateWaiters(dt); updateChefs(dt); updateParcels(dt); stepPerson(cashier, dt);
        bool ringing = false; for (int t = 0; t < NT; t++) ringing = ringing || G[t].state == T_READY || (G[t].state == T_PICK && !G[t].m[0].tray);
        if (ringing) { beepT -= dt; if (beepT <= 0) { beep(1800); beepT = 1.2f; } }
    }
    updateFire(dt);
    for (size_t i = 0; i < leavers.size(); i++) stepPerson(leavers[i], dt);
    for (size_t i = 0; i < leavers.size();)
        if (!leavers[i].moving && fabsf(leavers[i].x) > 15) leavers.erase(leavers.begin() + i); else i++;

    bool someone = false;
    std::vector<const Person*> all; allPeople(all);
    for (size_t i = 0; i < all.size(); i++) { float dx = all[i]->x, dz = all[i]->z - ZF; if (dx * dx + dz * dz < 5.0f) someone = true; }
    doorOpen = clampf(doorOpen + (someone ? dt : -dt) * 2.0f, 0, 1);
}
static void allPeople(std::vector<const Person*>& v) {
    for (int t = 0; t < NT; t++) for (int k = 0; k < G[t].n; k++) v.push_back(&G[t].m[k]);
    for (size_t i = 0; i < leavers.size(); i++) v.push_back(&leavers[i]);
    for (size_t i = 0; i < parcels.size(); i++) v.push_back(&parcels[i].p);
    for (int i = 0; i < 2; i++) v.push_back(&W[i].p);
    for (int i = 0; i < 3; i++) v.push_back(&C[i].p);
    v.push_back(&cashier);
}

// ===============================================================
//  DRAW : table buzzer,food, fire effects, door
// ===============================================================
static void drawMeal(int kind, float amount) {
    glColor3f(0.98f, 0.98f, 0.98f); cylY(0, 0, 0, 0.19f, 0.2f, 0.02f);
    if (amount < 0.05f) return;
    glPushMatrix(); glTranslatef(0, 0.025f, 0); glScalef(amount, amount, amount);
    if (kind == 0) { glColor3f(0.82f, 0.52f, 0.2f); cylY(0, 0, 0, 0.12f, 0.12f, 0.03f); glColor3f(0.35f, 0.18f, 0.08f); cylY(0, 0.03f, 0, 0.13f, 0.13f, 0.035f);
                     glColor3f(0.3f, 0.65f, 0.2f); cylY(0, 0.065f, 0, 0.135f, 0.135f, 0.015f); glColor3f(0.86f, 0.58f, 0.22f); ellip(0, 0.09f, 0, 0.12f, 0.06f, 0.12f); }
    else if (kind == 1) { glColor3f(0.9f, 0.68f, 0.3f); cylY(0, 0, 0, 0.17f, 0.17f, 0.025f); glColor3f(0.8f, 0.2f, 0.12f); for (int i = 0; i < 5; i++) ball(cosf(i * 1.26f) * 0.09f, 0.032f, sinf(i * 1.26f) * 0.09f, 0.028f); }
    else if (kind == 2) { glColor3f(0.95f, 0.78f, 0.32f); ellip(0, 0.035f, 0, 0.14f, 0.065f, 0.14f); glColor3f(0.8f, 0.18f, 0.1f); ellip(0, 0.09f, 0, 0.07f, 0.03f, 0.07f); }
    else { glColor3f(0.55f, 0.3f, 0.18f); box(0, 0.05f, 0, 0.2f, 0.1f, 0.13f); glColor3f(0.98f, 0.8f, 0.85f); box(0, 0.11f, 0, 0.2f, 0.025f, 0.13f); glColor3f(0.9f, 0.12f, 0.18f); ball(0, 0.15f, 0, 0.03f); }
    glPopMatrix();
}
static void drawTableService() {
    for (int t = 0; t < NT; t++) {
        const Group& g = G[t];
        float x = TB[t].x, z = TB[t].z, top = YP + 0.85f;
        bool ring = (g.state == T_READY || g.state == T_PICK);
        blobShadow(x, z, 1.15f);
        bool people = false;
        for (int k = 0; k < g.n; k++) people = people || g.m[k].sitting;
        if (people) {
        // buzzer
        glColor3f(0.08f, 0.08f, 0.1f); cylY(x - 0.22f, top, z + 0.12f, 0.14f, 0.12f, 0.07f);
        emitOn();
        if (ring) { if (sinf(simT * 14) > 0) glColor3f(1.0f, 0.15f, 0.1f); else glColor3f(0.2f, 1.0f, 0.3f); }
        else if (g.state == T_COOK) glColor3f(1.0f, 0.7f, 0.1f);
        else glColor3f(0.25f, 0.3f, 0.35f);
        ball(x - 0.22f, top + 0.08f, z + 0.12f, ring ? 0.075f : 0.045f);
        if (ring) {                                           // signal ring
            glLineWidth(2.5f);
            for (int r = 0; r < 3; r++) {
                float f = fmodf(simT * 1.4f + r / 3.0f, 1.0f);
                glColor4f(1.0f, 0.2f, 0.15f, 1 - f); glBegin(GL_LINE_LOOP);
                for (int i = 0; i < 24; i++) glVertex3f(x - 0.22f + cosf(i * PI / 12) * (0.18f + f * 0.8f), top + 0.1f + f * 0.5f, z + 0.12f + sinf(i * PI / 12) * (0.18f + f * 0.8f));
                glEnd();
            }
            glLineWidth(1);
        }
        emitOff();
        }

        char s[24];
        glPushMatrix(); glTranslatef(x + 0.2f, top, z); glRotatef(atan2f(eye[0] - x, eye[2] - z) * 180 / PI, 0, 1, 0);
        glColor3f(0.1f, 0.07f, 0.05f); box(0, 0.2f, 0, 0.34f, 0.26f, 0.03f); box(0, 0.04f, 0, 0.04f, 0.08f, 0.03f);
        sprintf(s, "T%d", t + 1); textFit(s, 0, 0.2f, 0.022f, 0.27f, 0.16f, 1.0f, 0.85f, 0.3f, 2.0f);
        if (ring) { sprintf(s, "#%d READY", g.serial); textFit(s, 0, 1.0f + 0.05f * sinf(simT * 6), 0, 1.4f, 0.26f, 1.0f, 0.15f, 0.1f, 3.5f); }
        glPopMatrix();
        if (g.state == T_EAT) {
            float amt = clampf(g.timer / EAT_TIME, 0, 1);
            for (int k = 0; k < g.n; k++) {
                float sx, sz, yaw; seatOf(t, k, sx, sz, yaw);
                glPushMatrix(); glTranslatef(x + (sx - x) * 0.52f, top, z + (sz - z) * 0.52f); glRotatef(yaw, 0, 1, 0);
                drawMeal((g.serial + k) % 4, amt);
                glColor3f(0.9f, 0.5f, 0.12f); cylY(0.26f, 0, 0, 0.05f, 0.065f, 0.15f * (0.4f + 0.6f * amt));
                glPopMatrix();
            }
        }
        if (g.onPass) {
            float pz = slotZ(t);
            glColor3f(0.35f, 0.18f, 0.08f); box(-5.58f, 1.22f, pz, 0.46f, 0.035f, 0.38f);
            glPushMatrix(); glTranslatef(-5.6f, 1.24f, pz); drawMeal(g.serial % 4, 0.9f); glPopMatrix();
            sprintf(s, "%d", g.serial); textWall(s, -5.25f, 1.34f, pz, 90, 0.34f, 0.14f, 0.8f, 0.05f, 0.05f, 2.0f);
        }
    }
    int waiting = 0;
    for (size_t i = 0; i < parcels.size(); i++) if (parcels[i].step == 2) {
        float bz = -10.0f - 0.55f * (waiting++);
        glPushMatrix(); glTranslatef(9.95f, 2.52f, bz); drawBag(); glPopMatrix();
        char s[16]; sprintf(s, "%d", parcels[i].serial); textWall(s, 9.8f, 2.62f, bz, -90, 0.3f, 0.14f, 0.9f, 0.1f, 0.1f, 2.0f);
    }
}
static void drawEntryWall(float cutA) {
    float a = 1.0f - cutA;
    if (a < 0.02f) return;
    const float zc = ZF - 0.08f;
    for (int k = -1; k <= 1; k += 2) {
        float in = k * 1.4f, out = k * 3.0f, x0 = k < 0 ? out : in, x1 = k < 0 ? in : out;
        texWallZ(texBrick, x0, x1, 0, 4.3f, ZF, 1, 2.0f);
        glColor3f(0.94f, 0.88f, 0.76f); quadZ(x0, x1, 0, 4.3f, ZF - 0.15f, -1);
        glColor3f(0.93f, 0.88f, 0.78f); box(out, 2.2f, zc, 0.22f, 4.4f, 0.34f);
        float s0 = k < 0 ? -11.9f : 3.0f, s1 = k < 0 ? -3.0f : 11.9f;
        texWallZ(texBrick, s0, s1, 0, 0.85f, ZF, 1, 2.0f);
        glColor3f(0.94f, 0.88f, 0.76f); quadZ(s0, s1, 0, 0.85f, ZF - 0.15f, -1);
        glColor3f(0.86f, 0.66f, 0.22f); box((s0 + s1) / 2, 0.9f, zc, s1 - s0, 0.1f, 0.26f);
    }
    texWallZ(texBrick, -1.4f, 1.4f, 3.5f, 4.3f, ZF, 1, 2.0f);
    glColor3f(0.94f, 0.88f, 0.76f); quadZ(-1.4f, 1.4f, 3.5f, 4.3f, ZF - 0.15f, -1);
    glColor3f(0.93f, 0.88f, 0.78f); box(0, 4.4f, zc, 6.3f, 0.2f, 0.38f);
    glColor3f(0.13f, 0.07f, 0.04f); box(0, 3.9f, ZF + 0.05f, 2.5f, 0.5f, 0.06f);
    textFit("WELCOME", 0, 3.9f, ZF + 0.09f, 2.2f, 0.32f, 1.0f, 0.82f, 0.3f, 3.0f);
    glColor3f(0.20f, 0.11f, 0.06f);
    box(-1.45f, 1.8f, zc, 0.14f, 3.5f, 0.34f); box(1.45f, 1.8f, zc, 0.14f, 3.5f, 0.34f); box(0, 3.52f, zc, 3.0f, 0.14f, 0.34f);
}
static void drawDoor() {
    float slide = doorOpen * 1.3f;
    for (int k = -1; k <= 1; k += 2) {
        float c = k * (0.69f + slide), z = ZF - 0.14f - 0.06f;
        glColor3f(0.20f, 0.11f, 0.06f);
        box(c - 0.66f, 1.8f, z, 0.07f, 3.36f, 0.07f); box(c + 0.66f, 1.8f, z, 0.07f, 3.36f, 0.07f);
        box(c, 3.45f, z, 1.38f, 0.09f, 0.07f);
        glColor3f(0.52f, 0.42f, 0.22f); box(c, 0.4f, z, 1.3f, 0.5f, 0.05f);
        glColor3f(0.9f, 0.7f, 0.2f); box(c - k * 0.52f, 1.8f, z - 0.06f, 0.05f, 0.9f, 0.05f);
    }
}
static void drawDoorGlass() {
    glDisable(GL_LIGHTING); glDepthMask(GL_FALSE); glColor4f(0.62f, 0.82f, 0.94f, 0.2f);
    float s = doorOpen * 1.3f, z = ZF - 0.2f;
    quadZ(-1.35f - s, -0.03f - s, 0.65f, 3.4f, z, 1); quadZ(0.03f + s, 1.35f + s, 0.65f, 3.4f, z, 1);
    glDepthMask(GL_TRUE); glEnable(GL_LIGHTING);
}
static void drawAlarmLights() {
    const float P[4][3] = {{-11.75f, 4.2f, -16.0f}, {-3.0f, 4.4f, -19.75f}, {11.75f, 4.6f, -9.0f}, {2.2f, 4.2f, -4.4f}};
    bool on = fireState && fireState < 4 && sinf(simT * 12) > 0;
    for (int i = 0; i < 4; i++) {
        glColor3f(0.75f, 0.75f, 0.78f); box(P[i][0], P[i][1] - 0.18f, P[i][2], 0.26f, 0.12f, 0.26f);
        emitOn(); if (on) glColor3f(1.0f, 0.08f, 0.05f); else glColor3f(0.4f, 0.05f, 0.05f);
        ball(P[i][0], P[i][1], P[i][2], 0.17f);
        if (on) { glDepthMask(GL_FALSE); glColor4f(1, 0.1f, 0.05f, 0.25f); ball(P[i][0], P[i][1], P[i][2], 0.55f); glDepthMask(GL_TRUE); }
        emitOff();
    }
}
static void drawFireEffects(float cutA) {
    glDisable(GL_LIGHTING); glDepthMask(GL_FALSE);
    if (wet > 0.01f) {
        const float PD[7][3] = {{-9.0f,-16.2f,1.2f},{-7.8f,-17.4f,0.8f},{0,-8,1.1f},{-6,-10,0.9f},{0.3f,-15,1.2f},{8,-8,0.9f},{8,-14.5f,1.0f}};
        glColor4f(0.35f, 0.6f, 0.95f, 0.38f);
        for (int i = 0; i < 7; i++) discUp(PD[i][0], YP + 0.025f + i * 0.001f, PD[i][1], PD[i][2] * wet);
    }
    if (fireState == 2) {
        const float H[6][2] = {{-9.2f,-16.0f},{0,-8},{8,-8},{-6,-10},{0,-15},{8,-14.5f}};
        for (int h = 0; h < 6; h++) {
            glColor3f(0.75f, 0.76f, 0.8f); cylY(H[h][0], 6.2f, H[h][1], 0.12f, 0.05f, 0.18f);
            glColor4f(0.55f, 0.75f, 1.0f, 0.9f); glLineWidth(2.5f); glBegin(GL_LINES);
            for (int i = 0; i < 170; i++) {
                float f = fmodf(simT * 1.5f + (hashf(i * 7 + h) + 1) * 0.5f, 1.0f);
                float a = (hashf(i * 13 + h * 5) + 1) * PI, r = (hashf(i * 29 + h) + 1) * 0.9f * f;
                float x = H[h][0] + cosf(a) * r, z = H[h][1] + sinf(a) * r, y = 6.2f - 6.0f * f * f;
                glVertex3f(x, y, z); glVertex3f(x, y - 0.22f, z);
            }
            glEnd(); glLineWidth(1);
        }
    }
    if (flame > 0.01f) {
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        for (int i = 0; i < 46; i++) {
            float f = fmodf(simT * (1.1f + 0.4f * (hashf(i) + 1)) + (hashf(i * 3 + 1) + 1), 1.0f);
            float x = -11.1f + hashf(i * 5) * 0.55f, z = -16.0f + hashf(i * 11) * 1.1f * (0.4f + flame * 0.6f);
            float r = (0.34f * (1 - f) + 0.05f) * (0.4f + flame);
            glColor4f(1.0f, 0.75f * (1 - f) + 0.1f, 0.08f, 0.55f * (1 - f * 0.7f));
            ellip(x, 1.3f + f * 2.6f * flame, z, r, r * 1.7f, r);
        }
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }
    float steam = fireState ? 0 : 1;
    for (int i = 0; i < 10 && steam > 0; i++) {
        float f = fmodf(simT * 0.35f + i * 0.1f, 1.0f);
        glColor4f(0.95f, 0.95f, 1.0f, 0.2f * (1 - f));
        ball(-11.3f + 0.15f * sinf(simT + i * 2), 1.65f + f * 1.3f, -16.4f + 0.1f * hashf(i), 0.07f + f * 0.16f);
    }
    if (smoke > 0.01f) {
        for (int i = 0; i < 60; i++) {
            float f = fmodf(simT * 0.16f + i / 60.0f, 1.0f);
            float x = -11.0f + f * (3.0f + 3.0f * (hashf(i * 3) + 1)), z = -16.0f + hashf(i * 7) * 3.0f * f;
            glColor4f(0.22f, 0.21f, 0.2f, 0.22f * smoke * (1 - f * 0.5f));
            ball(x, 2.3f + f * 3.8f, z, 0.3f + f * 1.0f);
        }
    }
    glDepthMask(GL_TRUE); glEnable(GL_LIGHTING);
    (void)cutA;
}

// ===============================================================
//  LIGHTS, HUD, CAMERA
// ===============================================================
static void setupLights() {
    GLfloat ga[4] = {lerpf(0.42f, 0.16f, nightF), lerpf(0.40f, 0.15f, nightF), lerpf(0.38f, 0.22f, nightF), 1};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ga);
    float d = 1 - nightF, wl = 0.55f + 0.45f * nightF;
    setLight(GL_LIGHT0, 0.45f, 0.75f, 0.6f, 0, 0.62f * d + 0.08f * nightF, 0.60f * d + 0.10f * nightF, 0.56f * d + 0.20f * nightF, 0, 0);
    setLight(GL_LIGHT1, -6, 5.8f, -8, 1, 1.0f * wl, 0.84f * wl, 0.55f * wl, 0.02f, 0.003f);
    setLight(GL_LIGHT2, 6, 5.8f, -8, 1, 1.0f * wl, 0.84f * wl, 0.55f * wl, 0.02f, 0.003f);
    setLight(GL_LIGHT3, 0, 5.8f, -15, 1, 1.0f * wl, 0.84f * wl, 0.55f * wl, 0.02f, 0.003f);
    setLight(GL_LIGHT4, -8.5f, 5.5f, -16.5f, 1, 0.8f * wl, 0.88f * wl, 1.0f * wl, 0.03f, 0.004f);
    setLight(GL_LIGHT5, 8.5f, 5.5f, -14, 1, 1.0f * wl, 0.80f * wl, 0.5f * wl, 0.03f, 0.004f);
    setLight(GL_LIGHT6, 0, 5.2f, 3.0f, 1, 1.0f * nightF, 0.85f * nightF, 0.5f * nightF, 0.03f, 0.006f);
    float fl = flame * (1.3f + 0.4f * sinf(simT * 23) + 0.2f * sinf(simT * 37));   // agun er alo
    setLight(GL_LIGHT7, -10.5f, 2.4f, -16.0f, 1, 1.4f * fl, 0.55f * fl, 0.08f * fl, 0.05f, 0.01f);
}
static void panel(float x0, float y0, float x1, float y1, float r, float g, float b, float a) {
    glColor4f(r, g, b, a); glBegin(GL_QUADS); glVertex2f(x0, y0); glVertex2f(x1, y0); glVertex2f(x1, y1); glVertex2f(x0, y1); glEnd();
}
static bool musicOn = true, musicPlaying = false, musicFound = false;
static void drawHUD() {
    glDisable(GL_LIGHTING); glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION); glPushMatrix(); glLoadIdentity(); gluOrtho2D(0, winW, 0, winH);
    glMatrixMode(GL_MODELVIEW); glPushMatrix(); glLoadIdentity();
    char buf[220];
    panel(0, winH - 30.0f, (float)winW, (float)winH, 0, 0, 0, 0.55f);
    sprintf(buf, "SWEET BREW CAFE 3D   |   Income: %d TK   |   Customers served: %d   |   Parcels: %d   |   %s   |   Camera: %s%s",
            income, served, parcelDone, nightF > 0.5f ? "NIGHT" : "DAY", camAuto ? "AUTO" : "MANUAL", paused ? "   |   PAUSED" : "");
    sprintf(buf + strlen(buf), "   |   Speed: %.1fx   |   Music: %s", simSpeed, !musicFound ? "FILE NOT FOUND" : (musicPlaying ? "ON" : (musicOn ? "PAUSED" : "OFF")));
    glColor3f(1, 0.9f, 0.5f); drawText(12, winH - 20.0f, buf);
    float y = winH - 52.0f;
    panel(6, winH - 38.0f - NT * 17 - 8, 250, winH - 36.0f, 0, 0, 0, 0.45f);
    for (int t = 0; t < NT; t++, y -= 17) {
        const Group& g = G[t];
        if (g.serial) sprintf(buf, "T%d  #%d  %s", t + 1, g.serial, TNAME[g.state]);
        else sprintf(buf, "T%d  %s", t + 1, TNAME[g.state]);
        if (g.state == T_PICK || g.state == T_READY) glColor3f(1.0f, 0.35f, 0.3f); else glColor3f(1, 1, 1);
        drawText(14, y, buf);
    }
    if (fireState) {
        const char* msg = fireState == 1 ? "FIRE ALARM!  EVERYONE GET OUT!" : (fireState == 2 ? "SPRINKLERS ON - PUTTING OUT THE FIRE" :
                          (fireState == 3 ? "FIRE IS OUT - SMOKE CLEARING" : "ALL SAFE - STAFF RETURNING"));
        float a = (fireState == 1 && sinf(simT * 10) < 0) ? 0.45f : 0.85f;
        panel(winW / 2.0f - 190, winH - 76.0f, winW / 2.0f + 190, winH - 42.0f, fireState < 3 ? 0.75f : 0.1f, fireState < 3 ? 0.05f : 0.45f, 0.08f, a);
        int len = 0; for (const char* c = msg; *c; c++) len += glutBitmapWidth(GLUT_BITMAP_HELVETICA_12, *c);
        glColor3f(1, 1, 1); drawText(winW / 2.0f - len / 2.0f, winH - 63.0f, msg);
    }
    if (showHelp) {
        panel(0, 0, (float)winW, 26, 0, 0, 0, 0.55f); glColor3f(1, 1, 1);
        drawText(12, 9, "F: fire | M: music | +/-: speed | C: auto camera | 1-6: views | WASD Q/Z: move | Arrows/Mouse: look | B: boost | P: pause | N: day/night | R: restart | H: help | ESC: exit");
    }
    glMatrixMode(GL_PROJECTION); glPopMatrix(); glMatrixMode(GL_MODELVIEW); glPopMatrix();
    glEnable(GL_DEPTH_TEST); glEnable(GL_LIGHTING);
}
static void setManualFrom(const float* e, const float* c) {
    float f[3] = {c[0] - e[0], c[1] - e[1], c[2] - e[2]};
    float l = sqrtf(f[0] * f[0] + f[1] * f[1] + f[2] * f[2]); if (l < 0.001f) l = 1;
    mYaw = atan2f(f[0] / l, -f[2] / l); mPitch = asinf(clampf(f[1] / l, -1, 1));
    mPos[0] = e[0]; mPos[1] = e[1]; mPos[2] = e[2];
}
static void setView(float ex, float ey, float ez, float cx, float cy, float cz) {
    float e[3] = {ex, ey, ez}, c[3] = {cx, cy, cz}; camAuto = 0; setManualFrom(e, c);
}
static void toManual() { if (camAuto) { camAuto = 0; setManualFrom(eye, ctr); } }

#define NK 15
static const float TW[NK][6] = {
    {  0, 6.0f, 25,      0, 3.5f, -8},
    {-13, 4.5f, 12,      0, 3.0f, -5},
    { -3, 2.8f, 5.5f,    0, 2.2f, -5},
    {  0, 8.5f, 4,       0, 1.0f, -11},
    {  0, 15,   5,       0, 0.5f, -13},
    { -7, 9,   -3,      -1, 1.0f, -12},
    { -2.6f, 3.0f, -12.0f,  -6.8f, 1.2f, -15.8f},
    { -6.5f, 3.4f, -11.6f, -9.8f, 1.4f, -16.8f},
    { -7, 3.8f, -17.6f, -3, 1.2f, -12},
    {  0, 4.5f, -17.5f,  0, 1.2f, -8},
    {  4, 3.8f, -15,    10, 1.4f, -11},
    {  5.0f, 3.1f, -8.4f,  10, 1.2f, -10.6f},
    {  8, 10,   -2,      0, 0.5f, -12},
    {  7, 6,     9,      0, 2.0f, -6},
    { 14, 6.5f, 20,      0, 3.5f, -8}
};
static float catmull(float a, float b, float c, float d, float t) {
    return 0.5f * (2 * b + (c - a) * t + (2 * a - 5 * b + 4 * c - d) * t * t + (3 * b - a - 3 * c + d) * t * t * t);
}
static void updateCamera(float dt) {
    if (camAuto) {
        float want[6];
        if (fireState) {                                      // fire camera
            const float KIT[6] = {-2.5f, 8.5f, -7.0f,  -9.0f, 1.5f, -16.0f};
            const float GATHER[6] = { 8.0f, 6.0f, 11.0f,   0.0f, 1.5f,  -3.0f};
            const float ALL[6] = { 0.0f, 14.0f, 5.0f,   0.0f, 0.5f, -12.0f};
            const float* v = fireState == 1 ? (fireT < 3.5f ? KIT : GATHER) : (fireState == 2 ? KIT : ALL);
            for (int k = 0; k < 6; k++) want[k] = v[k];
        } else {
            tourT += dt;
            float seg = tourT / 3.5f; int i = (int)seg; float f = seg - i;
            for (int k = 0; k < 6; k++)
                want[k] = catmull(TW[(i + NK - 1) % NK][k], TW[i % NK][k], TW[(i + 1) % NK][k], TW[(i + 2) % NK][k], f);
        }
        float s = clampf(dt * 4.0f, 0, 1);
        for (int k = 0; k < 3; k++) { eye[k] += (want[k] - eye[k]) * s; ctr[k] += (want[3 + k] - ctr[k]) * s; }
    } else {
        float sp = (keys['b'] || keys['B']) ? 12.0f : 5.0f;
        float fw[3] = {sinf(mYaw) * cosf(mPitch), sinf(mPitch), -cosf(mYaw) * cosf(mPitch)};
        float r[3] = {cosf(mYaw), 0, sinf(mYaw)};
        if (keys['w'] || keys['W']) for (int k = 0; k < 3; k++) mPos[k] += fw[k] * sp * dt;
        if (keys['s'] || keys['S']) for (int k = 0; k < 3; k++) mPos[k] -= fw[k] * sp * dt;
        if (keys['d'] || keys['D']) for (int k = 0; k < 3; k++) mPos[k] += r[k] * sp * dt;
        if (keys['a'] || keys['A']) for (int k = 0; k < 3; k++) mPos[k] -= r[k] * sp * dt;
        if (keys['q'] || keys['Q']) mPos[1] += sp * dt;
        if (keys['e'] || keys['E'] || keys['z'] || keys['Z']) mPos[1] -= sp * dt;
        if (skeys[GLUT_KEY_LEFT])  mYaw -= 1.6f * dt;
        if (skeys[GLUT_KEY_RIGHT]) mYaw += 1.6f * dt;
        if (skeys[GLUT_KEY_UP])    mPitch += 1.2f * dt;
        if (skeys[GLUT_KEY_DOWN])  mPitch -= 1.2f * dt;
        mPitch = clampf(mPitch, -1.4f, 1.4f);
        if (mPos[1] < 0.5f) mPos[1] = 0.5f;
        eye[0] = mPos[0]; eye[1] = mPos[1]; eye[2] = mPos[2];
        ctr[0] = mPos[0] + sinf(mYaw) * cosf(mPitch); ctr[1] = mPos[1] + sinf(mPitch); ctr[2] = mPos[2] - cosf(mYaw) * cosf(mPitch);
    }
}


#ifdef _WIN32
typedef BOOL (WINAPI *PlaySoundFn)(LPCSTR, HMODULE, DWORD);
static PlaySoundFn pPlaySound = NULL;
static char musicPath[MAX_PATH * 2];
static bool fileExists(const char* f) { DWORD a = GetFileAttributesA(f); return a != 0xFFFFFFFF && !(a & FILE_ATTRIBUTE_DIRECTORY); }
static void musicInit() {
    HMODULE h = LoadLibraryA("winmm.dll");
    if (h) pPlaySound = (PlaySoundFn)GetProcAddress(h, "PlaySoundA");
    char dir[MAX_PATH]; GetModuleFileNameA(NULL, dir, MAX_PATH);
    char* sl = strrchr(dir, '\\'); if (sl) *sl = 0;               // exe er folder
    const char* where[] = {"\\cafe_music.wav", "\\..\\..\\cafe_music.wav", "\\..\\cafe_music.wav", "\\music\\cafe_music.wav"};
    for (int i = 0; i < 4 && !musicFound; i++) {
        sprintf(musicPath, "%s%s", dir, where[i]);
        if (fileExists(musicPath)) musicFound = true;
    }
    if (!musicFound && fileExists("cafe_music.wav")) { strcpy(musicPath, "cafe_music.wav"); musicFound = true; }
}
static void musicSet(bool on) {
    if (!pPlaySound || !musicFound || on == musicPlaying) return;
    if (on) pPlaySound(musicPath, NULL, 0x1 | 0x8 | 0x20000);       // ASYNC | LOOP | FILENAME
    else    pPlaySound(NULL, NULL, 0);
    musicPlaying = on;
}
#else
static void musicInit() {}
static void musicSet(bool) {}
#endif
static void musicUpdate() { musicSet(musicOn && fireState == 0); }

static void display() {
    float top[3], hor[3]; skyColors(top, hor);
    glClearColor(hor[0], hor[1], hor[2], 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    gluPerspective(58.0, (double)winW / (double)winH, 0.25, 600.0);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    gluLookAt(eye[0], eye[1], eye[2], ctr[0], ctr[1], ctr[2], 0, 1, 0);
    nh = 0;
    wL = eye[0] > -12.2f; wR = eye[0] < 12.2f; wB = eye[2] > ZB + 0.2f;
    float cutA = clampf((7.6f - eye[1]) / 1.4f, 0, 1);
    drawSky(); drawClouds();
    setupLights();
    drawGround(); drawBackdrop(); drawOutside();
    gA = 1;
    drawRoomShell(); drawBackSign(); drawBackBar(); drawKitchen(); drawPassAndOven();
    drawBakery(); drawLounge(); drawDining(); drawDecor(); drawAlarmLights();
    drawTableService();
    std::vector<const Person*> all; allPeople(all);
    for (size_t i = 0; i < all.size(); i++) drawPerson(*all[i]);
    if (cutA < 0.5f) drawEntryWall(cutA);
    drawDoor();
    gA = cutA;
    if (gA > 0.02f) { drawCeilingGroup(); drawFrontWall(); }
    gA = 1;
    if (cutA > 0.9f) drawFrontDecor();
    drawGlass(cutA);
    drawDoorGlass();
    drawFireEffects(cutA);
    drawHalos();
    drawHUD();
    glutSwapBuffers();
}
static void reshape(int w, int h) { winW = w; winH = h > 0 ? h : 1; glViewport(0, 0, winW, winH); }
static void timerFunc(int) {
    static int last = 0;
    int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = (now - last) / 1000.0f; last = now;
    if (dt > 0.25f) dt = 0.25f;
    if (!paused) {
        float left = dt * simSpeed;
        while (left > 0.0001f) { float h = left > 0.04f ? 0.04f : left; simT += h; updateSim(h); left -= h; }
    }
    nightF += ((float)nightTarget - nightF) * clampf(dt * 1.2f, 0, 1);
    updateCamera(paused && camAuto ? 0.0f : dt);
    musicUpdate();
    glutPostRedisplay();
    glutTimerFunc(16, timerFunc, 0);
}
static void keyDown(unsigned char k, int, int) {
    keys[k] = 1;
    if (k == 27) exit(0);
    if (k == 'f' || k == 'F') startFire();
    if (k == 'p' || k == 'P') paused = !paused;
    if (k == '+' || k == '=') simSpeed = clampf(simSpeed + 0.5f, 0.5f, 3.0f);
    if (k == '-' || k == '_') simSpeed = clampf(simSpeed - 0.5f, 0.5f, 3.0f);
    if (k == 'c' || k == 'C') { if (camAuto) toManual(); else camAuto = 1; }
    if (k == 'n' || k == 'N') nightTarget = !nightTarget;
    if (k == 'h' || k == 'H') showHelp = !showHelp;
    if (k == 'm' || k == 'M') musicOn = !musicOn;
    if (k == 'r' || k == 'R') { camAuto = 1; tourT = 0; resetSim(); }
    if (k == 'w' || k == 'W' || k == 'a' || k == 'A' || k == 's' || k == 'S' || k == 'd' || k == 'D' ||
        k == 'q' || k == 'Q' || k == 'e' || k == 'E' || k == 'z' || k == 'Z') toManual();
    if (k == '1') setView(0, 15, 6, 0, 0.5f, -13);
    if (k == '2') setView(0, 6, 25, 0, 3.5f, -8);
    if (k == '3') setView(-2.6f, 2.9f, -12.2f, -6.8f, 1.2f, -15.8f);
    if (k == '4') setView(-6.5f, 3.3f, -11.6f, -9.8f, 1.4f, -16.8f);
    if (k == '5') setView(5.0f, 3.0f, -8.4f, 10, 1.2f, -10.6f);
    if (k == '6') setView(8, 6, 11, 0, 1.5f, -3);
}
static void keyUp(unsigned char k, int, int) { keys[k] = 0; }
static void specialDown(int k, int, int) { if (k >= 0 && k < 256) skeys[k] = 1; if (k >= 100 && k <= 103) toManual(); }
static void specialUp(int k, int, int) { if (k >= 0 && k < 256) skeys[k] = 0; }
static void mouseBtn(int b, int s, int x, int y) {
    if (b == GLUT_LEFT_BUTTON) { mouseDown = (s == GLUT_DOWN); lastMx = x; lastMy = y; if (mouseDown) toManual(); }
}
static void mouseMove(int x, int y) {
    if (!mouseDown) return;
    mYaw += (x - lastMx) * 0.005f; mPitch -= (y - lastMy) * 0.005f; mPitch = clampf(mPitch, -1.4f, 1.4f);
    lastMx = x; lastMy = y;
}
static void initGL() {
    glEnable(GL_DEPTH_TEST); glEnable(GL_LIGHTING); glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL); glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glShadeModel(GL_SMOOTH); glEnable(GL_LINE_SMOOTH);
    GLfloat spec[4] = {0.2f, 0.2f, 0.2f, 1};
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec); glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 25);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    Q = gluNewQuadric(); gluQuadricNormals(Q, GLU_SMOOTH);
    makeTexture(texBrick, 0); makeTexture(texPave, 1); makeTexture(texRoad, 2); makeTexture(texGrass, 3);
    makeTexture(texWood, 4); makeTexture(texTile, 5); makeTexture(texMarble, 6);
}
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("Sweet Brew Cafe 3D");
    initGL();
    musicInit();
    resetSim();
    glutDisplayFunc(display); glutReshapeFunc(reshape);
    glutKeyboardFunc(keyDown); glutKeyboardUpFunc(keyUp);
    glutSpecialFunc(specialDown); glutSpecialUpFunc(specialUp);
    glutMouseFunc(mouseBtn); glutMotionFunc(mouseMove);
    glutIgnoreKeyRepeat(1);
    glutTimerFunc(16, timerFunc, 0);
    glutMainLoop();
    musicSet(false);
    return 0;
}
