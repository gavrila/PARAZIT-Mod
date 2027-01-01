/*
 * Wolfenstein: Enemy Territory GPL Source Code
 * Copyright (C) 1999-2010 id Software LLC, a ZeniMax Media company.
 *
 * ET: Legacy
 * Copyright (C) 2012-2024 ET:Legacy team <mail@etlegacy.com>
 *
 * This file is part of ET: Legacy - http://www.etlegacy.com
 *
 * ET: Legacy is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * ET: Legacy is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with ET: Legacy. If not, see <http://www.gnu.org/licenses/>.
 *
 * In addition, Wolfenstein: Enemy Territory GPL Source Code is also
 * subject to certain additional terms. You should have received a copy
 * of these additional terms immediately following the terms and conditions
 * of the GNU General Public License which accompanied the source code.
 * If not, please request a copy in writing from id Software at the address below.
 *
 * id Software LLC, c/o ZeniMax Media Inc., Suite 120, Rockville, Maryland 20850 USA.
 */

/* Adapted for PARAZIT-Mod; GeoIP credited by upstream to mcwf/ETPub.
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Applicable Wolf ET terms: LICENSES/ET-COPYING.txt.
 */
/*
 * g_geoip.h
 *
 * GeoIP country flag support for parazit
 * Based on ET Legacy implementation
 */

#ifndef GAME_G_GEOIP_H
#define GAME_G_GEOIP_H

///////////////////////////////////////////////////////////////////////////////

typedef struct GeoIPTag {
    fileHandle_t GeoIPDatabase;
    unsigned char *cache;
    unsigned int memsize;
} GeoIP;

extern GeoIP *gidb;

// GeoIP functions
unsigned long GeoIP_addr_to_num(const char *addr);
unsigned int GeoIP_seek_record(GeoIP *gi, unsigned long ipnum);
void GeoIP_open(void);
void GeoIP_close(void);

///////////////////////////////////////////////////////////////////////////////

#endif // GAME_G_GEOIP_H
