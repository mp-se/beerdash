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
#ifndef SRC_DASHBOARD_HPP_
#define SRC_DASHBOARD_HPP_

#if defined(ENABLE_EPD)

#include <epd_display.hpp>
#include <keg.hpp>

// Layouts are selected by number (config "layout"), add new ones here and in drawDashboard().
constexpr int LAYOUT_COLUMNS = 0;  // One column per keg (1-4)

// Draws the keg overview using the selected layout into the display buffer. Does not update the
// panel. An unknown layout uses layout 0.
// batteryPercent < 0 hides the battery indicator in the upper right corner.
// configInfo (e.g. the ip address) marks that the device is in config mode, shown in the header.
void drawDashboard(EpdDisplay& d, const KegList& kegs, int layout = LAYOUT_COLUMNS,
                   int batteryPercent = -1, const char* configInfo = nullptr);

// Draws a message screen, used during wifi setup and for errors. Does not update the panel.
void drawMessage(EpdDisplay& d, const char* title, const char* line1, const char* line2 = "",
                 const char* line3 = "");

#endif  // ENABLE_EPD

#endif  // SRC_DASHBOARD_HPP_

// EOF
