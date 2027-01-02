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
 * g_geoip.cpp
 *
 * GeoIP country flag support for parazit
 * Based on ET Legacy implementation
 */

#include <bgame/impl.h>
#include "g_geoip.h"
#include "g_local.h"
#include "parazit_geoip_rules.h"

// GeoIP database handle
GeoIP *gidb = NULL;

/*
=================
GeoIP_addr_to_num

Converts an IP address string to a long integer
=================
*/
unsigned long GeoIP_addr_to_num(const char *addr) {
    std::uint32_t ip = 0;
    return addr && parazit::geoip::ipv4(addr, ip) ? ip : 0ul;
}

/*
=================
GeoIP_seek_record

Binary search in GeoIP database for country code
Requires the database to be loaded into memory cache

GeoIP database is a binary tree where each node is 6 bytes:
- Bytes 0-2: pointer to left child (when IP bit is 0)
- Bytes 3-5: pointer to right child (when IP bit is 1)
=================
*/
unsigned int GeoIP_seek_record(GeoIP *gi, unsigned long ipnum) {
    if (!gi || ipnum > UINT32_MAX) return parazit::geoip::unknown;
    return parazit::geoip::lookup(gi->cache, gi->memsize, static_cast<std::uint32_t>(ipnum));
}

/*
=================
GeoIP_open

Open and cache the GeoIP database into memory
=================
*/
void GeoIP_open(void) {
    int len;
    fileHandle_t f = 0;

    if (gidb != NULL) {
        return;
    }

    gidb = (GeoIP *)malloc(sizeof(GeoIP));
    if (gidb == NULL) {
        G_Printf("GeoIP: Memory allocation error for GeoIP struct\n");
        return;
    }

    gidb->cache = NULL;
    gidb->memsize = 0;
    gidb->GeoIPDatabase = 0;

    len = trap_FS_FOpenFile("GeoIP.dat", &f, FS_READ);
    if (len < 0) {
        if (f) trap_FS_FCloseFile(f);
        G_Printf("GeoIP: GeoIP.dat not found. Country flags will not be available.\n");
        free(gidb);
        gidb = NULL;
        return;
    }

    if (!f || !parazit::geoip::validSize(static_cast<std::size_t>(len))) {
        if (f) trap_FS_FCloseFile(f);
        G_Printf("GeoIP: Invalid database size. Country flags will not be available.\n");
        free(gidb);
        gidb = NULL;
        return;
    }

    gidb->cache = (unsigned char *)calloc(1, (size_t)len);
    if (gidb->cache != NULL) {
        gidb->memsize = (unsigned int)len;
        trap_FS_Read(gidb->cache, len, f);
        trap_FS_FCloseFile(f);
        G_Printf("GeoIP: Loaded GeoIP.dat (%d bytes) into memory.\n", len);
    } else {
        trap_FS_FCloseFile(f);
        G_Printf("GeoIP: Memory allocation error. Country flags will not be available.\n");
        free(gidb);
        gidb = NULL;
    }
}

/*
=================
GeoIP_close

Close and free the GeoIP database
=================
*/
void GeoIP_close(void) {
    if (gidb == NULL) {
        return;
    }

    if (gidb->GeoIPDatabase) {
        trap_FS_FCloseFile(gidb->GeoIPDatabase);
    }
    if (gidb->cache != NULL) {
        free(gidb->cache);
    }
    free(gidb);
    gidb = NULL;
}
