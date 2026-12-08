#ifndef EYES_H
#define EYES_H

#include "config.h"
#include "bitmaps.h"
#include "time.h"

struct Eye {
  float x, y, w, h;
  float targetX, targetY, targetW, targetH;
  float pupilX, pupilY, targetPupilX, targetPupilY;
  float velX = 0, velY = 0, velW = 0, velH = 0;
  float pVelX = 0, pVelY = 0;

  const float k  = 0.12;
  const float d  = 0.60;
  const float pk = 0.08;
  const float pd = 0.50;

  bool blinking = false;
  unsigned long lastBlink     = 0;
  unsigned long nextBlinkTime = 0;

  void init(float _x, float _y, float _w, float _h) {
    x = targetX = _x;
    y = targetY = _y;
    w = targetW = _w;
    h = targetH = _h;
    pupilX = targetPupilX = 0;
    pupilY = targetPupilY = 0;
    nextBlinkTime = millis() + random(1500, 4000);
  }

  void update() {
    velX = (velX + (targetX - x) * k) * d;
    velY = (velY + (targetY - y) * k) * d;
    velW = (velW + (targetW - w) * k) * d;
    velH = (velH + (targetH - h) * k) * d;

    x += velX; y += velY; w += velW; h += velH;

    pVelX = (pVelX + (targetPupilX - pupilX) * pk) * pd;
    pVelY = (pVelY + (targetPupilY - pupilY) * pk) * pd;
    pupilX += pVelX; pupilY += pVelY;
  }
};

Eye leftEye, rightEye;
unsigned long lastSaccade     = 0;
unsigned long saccadeInterval = 2500;

void drawEyelidMask(float x, float y, float w, float h, int mood, bool isLeft) {
  int ix = (int)x, iy = (int)y, iw = (int)w, ih = (int)h;

  if (mood == MOOD_ANGRY) {
    for (int i = 0; i < 16; i++) {
      if (isLeft) display.drawLine(ix, iy + i, ix + iw, iy - 6 + i, SH110X_BLACK);
      else        display.drawLine(ix, iy - 6 + i, ix + iw, iy + i, SH110X_BLACK);
    }
  } else if (mood == MOOD_SAD) {
    for (int i = 0; i < 16; i++) {
      if (isLeft) display.drawLine(ix, iy - 6 + i, ix + iw, iy + i, SH110X_BLACK);
      else        display.drawLine(ix, iy + i, ix + iw, iy - 6 + i, SH110X_BLACK);
    }

  
  } else if (mood == MOOD_HAPPY || mood == MOOD_LOVE || mood == MOOD_EXCITED) {
    // === [UPDATED: Fuller Happy Eyes with Gentle Smile Curve] ===
    int r = (int)(iw / 1.3);
    int lift = ih / 4; // Carves only the bottom 25% so the pupil & sparkle stay visible
    display.fillCircle(ix + iw / 2, iy + ih + r - lift, r, SH110X_BLACK);
    // === [END: Fuller Happy Eyes] ===



    
  } else if (mood == MOOD_SLEEPY) {
    display.fillRect(ix, iy, iw, ih / 2 + 2, SH110X_BLACK);
  } else if (mood == MOOD_SUSPICIOUS) {
    if (isLeft) display.fillRect(ix, iy, iw, ih / 2 - 2, SH110X_BLACK);
    else        display.fillRect(ix, iy + ih - 8, iw, 8, SH110X_BLACK);
  }
}

void drawEye(Eye& e, bool isLeft) {
  int ix = (int)e.x, iy = (int)e.y, iw = (int)e.w, ih = (int)e.h;
  if (iw < 2 || ih < 2) return;

  int r = (iw < 20) ? 3 : 8;
  display.fillRoundRect(ix, iy, iw, ih, r, SH110X_WHITE);

  int cx = ix + iw / 2, cy = iy + ih / 2;
  int pw = (int)(iw / 2.2), ph = (int)(ih / 2.2);
  int px = constrain(cx + (int)e.pupilX - (pw / 2), ix, ix + iw - pw);
  int py = constrain(cy + (int)e.pupilY - (ph / 2), iy, iy + ih - ph);

  display.fillRoundRect(px, py, pw, ph, r / 2, SH110X_BLACK);
  if (iw > 15 && ih > 15) display.fillCircle(px + pw - 4, py + 4, 2, SH110X_WHITE);

  drawEyelidMask(e.x, e.y, e.w, e.h, currentMood, isLeft);
}

void updateEyePhysics() {
  unsigned long now = millis();
  float breathVal = sin(now / 800.0) * 1.5;

  // Time-aware + continuous auto-cycling
  if (moodAutoCycle && (now - lastMoodChange >= MOOD_CYCLE_MS)) {
    lastMoodChange = now;
    struct tm t;
    // Late night (11 PM - 5 AM): lean sleepy 50% of the time
    if (getLocalTime(&t, 10) && (t.tm_hour >= 23 || t.tm_hour < 5) && random(0, 2) == 0) {
      currentMood = MOOD_SLEEPY;
    } else {
      currentMood = (currentMood + 1) % 9;
    }
    lastSaccade = 0;
  }

  if (now > leftEye.nextBlinkTime) {
    leftEye.blinking = rightEye.blinking = true;
    leftEye.lastBlink = now;
    leftEye.nextBlinkTime = now + random(2000, 5500);
  }
  if (leftEye.blinking) {
    leftEye.targetH = rightEye.targetH = 2;
    if (now - leftEye.lastBlink > 120) leftEye.blinking = rightEye.blinking = false;
  }

  if (!leftEye.blinking && (now - lastSaccade > saccadeInterval)) {
    lastSaccade = now;
    saccadeInterval = random(700, 2800);
    int dir = random(0, 10);
    float lx = 0, ly = 0;
    if      (dir == 4) { lx = -6; ly = -4; }
    else if (dir == 5) { lx =  6; ly = -4; }
    else if (dir == 6) { lx = -6; ly =  4; }
    else if (dir == 7) { lx =  6; ly =  4; }
    else if (dir == 8) { lx =  8; ly =  0; }
    else if (dir == 9) { lx = -8; ly =  0; }

    leftEye.targetPupilX = rightEye.targetPupilX = lx;
    leftEye.targetPupilY = rightEye.targetPupilY = ly;
    leftEye.targetX      = 18 + (lx * 0.3);
    leftEye.targetY      = 14 + (ly * 0.3);
    rightEye.targetX     = 74 + (lx * 0.3);
    rightEye.targetY     = 14 + (ly * 0.3);
  }

  if (!leftEye.blinking) {
    float baseW = 36, baseH = 36 + breathVal;
    switch (currentMood) {
      case MOOD_NORMAL:     leftEye.targetW = rightEye.targetW = baseW; leftEye.targetH = rightEye.targetH = baseH; break;
      case MOOD_HAPPY:
      case MOOD_LOVE:       leftEye.targetW = rightEye.targetW = 40; leftEye.targetH = rightEye.targetH = 32; break;
      case MOOD_EXCITED:    leftEye.targetW = rightEye.targetW = 42; leftEye.targetH = rightEye.targetH = 38; break;
      case MOOD_SURPRISED:  leftEye.targetW = rightEye.targetW = 30; leftEye.targetH = rightEye.targetH = 44; leftEye.targetPupilX += random(-1, 2); break;
      case MOOD_SLEEPY:     leftEye.targetW = rightEye.targetW = 38; leftEye.targetH = rightEye.targetH = 30; break;
      case MOOD_ANGRY:      leftEye.targetW = rightEye.targetW = 34; leftEye.targetH = rightEye.targetH = 32; break;
      case MOOD_SAD:        leftEye.targetW = rightEye.targetW = 34; leftEye.targetH = rightEye.targetH = 40; break;
      case MOOD_SUSPICIOUS: leftEye.targetW = 36; leftEye.targetH = 20; rightEye.targetW = 36; rightEye.targetH = 42; break;
    }
  }

  leftEye.update();
  rightEye.update();
}

void drawEyesPage() {
  updateEyePhysics();
  if (currentMood == MOOD_LOVE)       display.drawBitmap(56, 0, bmp_heart, 16, 16, SH110X_WHITE);
  else if (currentMood == MOOD_SLEEPY) display.drawBitmap(110, 0, bmp_zzz, 16, 16, SH110X_WHITE);
  else if (currentMood == MOOD_ANGRY)  display.drawBitmap(56, 0, bmp_anger, 16, 16, SH110X_WHITE);
  drawEye(leftEye, true);
  drawEye(rightEye, false);
}

#endif