/*
 * BeerDash
 * Copyright (c) 2026 Magnus
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 */
#if defined(ENABLE_EPD)

#include <Fonts/FreeSans12pt7b.h>
#include <Fonts/FreeSans18pt7b.h>
#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSansBold18pt7b.h>
#include <Fonts/FreeSansBold24pt7b.h>

#include <dashboard.hpp>
#include <time.h>

namespace {

constexpr int HEADER_HEIGHT = 40;
constexpr int LEVEL_BOTTOM = 420;  // Bottom of the level indicator
constexpr int LEVEL_MIN_TOP = 220;
constexpr int LEVEL_MAX_WIDTH = 110;

// Draw text centered on cx, baseline at y. Text is shortened if it does not fit in maxWidth.
void drawCentered(EpdDisplay& d, const String& text, int cx, int y, int maxWidth,
                  const GFXfont* font) {
  d.setFont(font);
  String s = text;
  int16_t x1, y1;
  uint16_t w, h;
  d.getTextBounds(s, 0, 0, &x1, &y1, &w, &h);
  while (w > maxWidth && s.length() > 2) {
    s.remove(s.length() - 1);
    d.getTextBounds(s + "..", 0, 0, &x1, &y1, &w, &h);
  }
  if (s.length() < text.length()) s += "..";
  d.getTextBounds(s, 0, 0, &x1, &y1, &w, &h);
  d.setCursor(cx - static_cast<int>(w) / 2 - x1, y);
  d.print(s);
}

void drawLeft(EpdDisplay& d, const String& text, int x, int y, const GFXfont* font) {
  d.setFont(font);
  d.setCursor(x, y);
  d.print(text);
}

// Draw text centered, broken at spaces over at most maxLines lines. Returns the number of lines.
int drawWrapped(EpdDisplay& d, const String& text, int cx, int y, int maxWidth, const GFXfont* font,
                int lineHeight, int maxLines) {
  d.setFont(font);
  String lines[3];
  int n = 0;
  int16_t x1, y1;
  uint16_t w, h;

  String rest = text;
  rest.trim();
  while (rest.length() > 0 && n < maxLines) {
    // Longest run of words that fits, the last line takes everything that is left
    String line = rest;
    if (n < maxLines - 1) {
      line = "";
      int pos = 0;
      while (pos < static_cast<int>(rest.length())) {
        int sp = rest.indexOf(' ', pos);
        const String candidate = rest.substring(0, sp < 0 ? rest.length() : sp);
        d.getTextBounds(candidate, 0, 0, &x1, &y1, &w, &h);
        if (w > maxWidth && line.length() > 0) break;
        line = candidate;
        if (sp < 0) break;
        pos = sp + 1;
      }
    }
    lines[n++] = line;
    rest = rest.substring(line.length());
    rest.trim();
  }

  for (int i = 0; i < n; i++) drawCentered(d, lines[i], cx, y + i * lineHeight, maxWidth, font);
  return max(n, 1);
}

// Rough level in quarters, 0 = nearly empty, 4 = full, -1 = unknown
int quarters(int pct) {
  if (pct < 0) return -1;
  return (pct + 12) / 25;
}

const char* levelText(int q) {
  switch (q) {
    case 4:
      return "Full";
    case 3:
      return "About 3/4";
    case 2:
      return "About half";
    case 1:
      return "About 1/4";
    case 0:
      return "Nearly empty";
    default:
      return "Level unknown";
  }
}

// Level indicator that only moves in quarter steps, the exact volume is not important
void drawLevel(EpdDisplay& d, int cx, int top, int width, int q) {
  const int height = LEVEL_BOTTOM - top;
  const int x = cx - width / 2;
  d.fillRect(x, top, width, height, EPD_BLACK);  // 3 px frame
  d.fillRect(x + 3, top + 3, width - 6, height - 6, EPD_WHITE);

  const int inner = height - 6;
  if (q > 0) {
    const int fill = inner * q / 4;
    d.fillRect(x + 3, top + 3 + inner - fill, width - 6, fill, EPD_BLACK);
  }
  // Quarter marks, white over the beer and black on the empty part
  for (int i = 1; i <= 3; i++) {
    const int y = top + 3 + inner - inner * i / 4;
    const bool filled = i <= q;
    d.fillRect(x + 3, y - 1, width - 6, 2, filled ? EPD_WHITE : EPD_BLACK);
  }
}

// Sizes for a keg column. Few kegs get wide columns so the text and the level indicator are scaled
// up to fill the screen.
struct KegStyle {
  const GFXfont* nameFont;
  const GFXfont* infoFont;
  const GFXfont* levelFont;
  int nameBaseline;  // Baseline of the first line of the name
  int nameLine;      // Line height for the name
  int nameLines;     // Max lines for the name
  int infoLine;      // Line height for style and ABV
  int levelWidth;    // Max width of the level indicator
};

const KegStyle STYLE_LARGE = {&FreeSansBold24pt7b, &FreeSans18pt7b, &FreeSansBold18pt7b,
                              100,                 44,                2,
                              36,                  200};
const KegStyle STYLE_SMALL = {&FreeSansBold18pt7b, &FreeSans12pt7b, &FreeSansBold12pt7b,
                              88,                  32,                3,
                              28,                  LEVEL_MAX_WIDTH};

void drawKeg(EpdDisplay& d, const KegData& k, int col, int colWidth) {
  const KegStyle& st = colWidth >= 360 ? STYLE_LARGE : STYLE_SMALL;  // 1-2 kegs or 3-4 kegs
  const int cx = col + colWidth / 2;
  const int textWidth = colWidth - 20;

  // Beer information
  const int lines =
      drawWrapped(d, k.name, cx, st.nameBaseline, textWidth, st.nameFont, st.nameLine, st.nameLines);
  int y = st.nameBaseline + (lines - 1) * st.nameLine + st.infoLine + 6;
  if (k.style.length() > 0) {
    drawCentered(d, k.style, cx, y, textWidth, st.infoFont);
    y += st.infoLine;
  }
  if (!isnan(k.abv) && k.abv > 0) {
    drawCentered(d, String(k.abv, 1) + "% ABV", cx, y, textWidth, st.infoFont);
    y += st.infoLine;
  }

  // Rough approximation of how much is left
  const int q = quarters(k.percent());
  const int top = max(LEVEL_MIN_TOP, y + 4);
  drawLevel(d, cx, top, min(st.levelWidth, colWidth - 60), q < 0 ? 0 : q);
  drawCentered(d, levelText(q), cx, LEVEL_BOTTOM + st.infoLine + 4, textWidth, st.levelFont);
}

// Title and when the screen was updated (upper right corner, the data is only refreshed now and then)
// Battery symbol and percent with the right edge at x. Returns the left edge of what was drawn.
int drawBattery(EpdDisplay& d, int percent, int right) {
  constexpr int W = 30, H = 14, TOP = 12;
  const int x = right - W - 3;  // Body, the nub is to the right of it
  d.fillRect(x, TOP, W, H, EPD_BLACK);
  d.fillRect(x + 2, TOP + 2, W - 4, H - 4, EPD_WHITE);
  d.fillRect(x + W, TOP + 4, 3, H - 8, EPD_BLACK);
  d.fillRect(x + 4, TOP + 4, (W - 8) * constrain(percent, 0, 100) / 100, H - 8, EPD_BLACK);

  const String text = String(percent) + "%";
  int16_t x1, y1;
  uint16_t w, h;
  d.setFont(&FreeSans9pt7b);
  d.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  const int tx = x - 8 - static_cast<int>(w);
  drawLeft(d, text, tx, 27, &FreeSans9pt7b);
  return tx;
}

void drawHeader(EpdDisplay& d, const KegList& kegs, int batteryPercent, const char* configInfo) {
  drawLeft(d, "BeerDash", 14, 29, &FreeSansBold12pt7b);

  // Config mode marker after the title, white text on a black label
  if (configInfo) {
    int16_t x1, y1;
    uint16_t w, h;
    d.setFont(&FreeSans9pt7b);
    d.getTextBounds("CONFIG", 0, 0, &x1, &y1, &w, &h);
    const int x = 150;
    d.fillRect(x, 9, w + 14, 22, EPD_BLACK);
    d.setTextColor(EPD_WHITE);
    drawLeft(d, "CONFIG", x + 7, 26, &FreeSans9pt7b);
    d.setTextColor(EPD_BLACK);
    drawLeft(d, configInfo, x + w + 24, 27, &FreeSans9pt7b);
  }
  d.fillRect(0, HEADER_HEIGHT - 2, EPD_WIDTH, 2, EPD_BLACK);

  // Right to left: battery, then when the screen was updated
  int right = EPD_WIDTH - 14;
  if (batteryPercent >= 0) right = drawBattery(d, batteryPercent, right) - 20;

  String updated = kegs.isSample() ? "Sample data" : "";
  struct tm t;
  if (getLocalTime(&t, 0)) {
    char buf[24];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", &t);
    updated += String(updated.length() ? "  -  " : "") + "Updated " + buf;
  }
  if (updated.length() > 0) {
    int16_t x1, y1;
    uint16_t w, h;
    d.setFont(&FreeSans9pt7b);
    d.getTextBounds(updated, 0, 0, &x1, &y1, &w, &h);
    drawLeft(d, updated, right - static_cast<int>(w), 27, &FreeSans9pt7b);
  }
}

// Layout 0: one column per keg with the beer information and a rough level
void drawLayoutColumns(EpdDisplay& d, const KegList& kegs) {
  const int count = max(1, kegs.size());
  const int colWidth = EPD_WIDTH / count;
  for (int i = 0; i < kegs.size(); i++) {
    const int col = i * colWidth;
    if (i > 0) d.fillRect(col - 1, HEADER_HEIGHT, 2, EPD_HEIGHT - HEADER_HEIGHT, EPD_BLACK);
    drawKeg(d, kegs.get(i), col, colWidth);
  }
}

}  // namespace

void drawDashboard(EpdDisplay& d, const KegList& kegs, int layout, int batteryPercent,
                   const char* configInfo) {
  d.fillScreen(EPD_WHITE);
  d.setTextColor(EPD_BLACK);
  d.setTextWrap(false);

  drawHeader(d, kegs, batteryPercent, configInfo);

  switch (layout) {
    case LAYOUT_COLUMNS:
    default:  // Unknown layouts fall back to the first one
      drawLayoutColumns(d, kegs);
      break;
  }
}

void drawMessage(EpdDisplay& d, const char* title, const char* line1, const char* line2,
                 const char* line3) {
  d.fillScreen(EPD_WHITE);
  d.setTextColor(EPD_BLACK);
  d.setTextWrap(false);

  drawLeft(d, "BeerDash", 14, 29, &FreeSansBold12pt7b);
  d.fillRect(0, HEADER_HEIGHT - 2, EPD_WIDTH, 2, EPD_BLACK);

  drawCentered(d, title, EPD_WIDTH / 2, 150, EPD_WIDTH - 40, &FreeSansBold18pt7b);
  drawCentered(d, line1, EPD_WIDTH / 2, 220, EPD_WIDTH - 40, &FreeSans12pt7b);
  drawCentered(d, line2, EPD_WIDTH / 2, 260, EPD_WIDTH - 40, &FreeSans12pt7b);
  drawCentered(d, line3, EPD_WIDTH / 2, 300, EPD_WIDTH - 40, &FreeSans12pt7b);
}

#endif  // ENABLE_EPD

// EOF
