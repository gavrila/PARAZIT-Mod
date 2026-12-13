#pragma once

inline bool ParazitMagazineFits(int reserve, int capacity, int rounds) {
    return reserve >= 0 && capacity >= reserve && rounds > 0 && rounds <= capacity - reserve;
}
