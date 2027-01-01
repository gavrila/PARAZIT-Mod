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

// GeoIP database handle
GeoIP *gidb = NULL;

#define GEOIP_COUNTRY_BEGIN 16776960
#define GEOIP_STANDARD      0
#define GEOIP_MEMORY_CACHE  1
#define GEOIP_SEEK_SET      0

/*
=================
GeoIP_addr_to_num

Converts an IP address string to a long integer
=================
*/
unsigned long GeoIP_addr_to_num(const char *addr) {
    unsigned int    c, octet, t;
    unsigned long   ipnum;
    int             i = 3;

    octet = ipnum = 0;
    while ((c = *addr++)) {
        if (c == '.') {
            if (octet > 255) {
                return 0;
            }
            ipnum <<= 8;
            ipnum += octet;
            i--;
            octet = 0;
        } else {
            t = octet;
            octet <<= 3;
            octet += t;
            octet += t;
            c -= '0';
            if (c > 9) {
                return 0;
            }
            octet += c;
        }
    }
    if ((octet > 255) || (i != 0)) {
        return 0;
    }
    ipnum <<= 8;
    return ipnum + octet;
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
    int             depth;
    unsigned int    x = 0;
    unsigned int    step;
    const unsigned char *buf;

    if (gi == NULL || gi->cache == NULL) {
        return 0;
    }

    for (depth = 31; depth >= 0; depth--) {
        step = 6 * x;

        if (step + 6 > gi->memsize) {
            return 255;
        }

        buf = gi->cache + step;

        if (ipnum & (1 << depth)) {
            // Right branch: read bytes 3-5
            x = (buf[3] << 0) + (buf[4] << 8) + (buf[5] << 16);
        } else {
            // Left branch: read bytes 0-2
            x = (buf[0] << 0) + (buf[1] << 8) + (buf[2] << 16);
        }

        if (x >= GEOIP_COUNTRY_BEGIN) {
            return x - GEOIP_COUNTRY_BEGIN;
        }
    }

    return 255;
}

/*
=================
GeoIP_open

Open and cache the GeoIP database into memory
=================
*/
void GeoIP_open(void) {
    int len;
    fileHandle_t f;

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
        G_Printf("GeoIP: GeoIP.dat not found. Country flags will not be available.\n");
        free(gidb);
        gidb = NULL;
        return;
    }

    gidb->cache = (unsigned char *)malloc((size_t)len);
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
