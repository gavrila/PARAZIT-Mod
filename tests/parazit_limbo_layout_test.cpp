// SPDX-License-Identifier: GPL-3.0-or-later
#include "../src/bgame/parazit_limbo_layout.h"
#include <cassert>
#include <initializer_list>
#include <cstdio>
int main() {
    using namespace parazit_limbo;
    for(float width: {640.f,768.f,853.333f,1120.f,1600.f}) {
        const auto l=Fit((width-640)/2,287,128);
        assert(l.rightX>=l.cameraX+l.cameraW+12);
        assert(l.rightW>=160);
        assert(l.rightX+l.rightW==width-12 || l.rightX+l.rightW>width-12.01f);
        assert(l.cameraX-47>14);
    }
    const auto r=SpawnRect(100,50,32);
    assert(r.x==84 && r.y==34 && r.w==32 && r.h==32);
    assert(NextWeapon(4,3,1,[](int){return true;})==0);
    assert(NextWeapon(4,0,-1,[](int){return true;})==3);
    assert(NextWeapon(4,0,1,[](int i){return i==3;})==3);
    assert(NextWeapon(4,0,1,[](int){return false;})==-1);
    assert(NextWeapon(0,0,1,[](int){return true;})==-1);
    assert(NextWeapon(1,0,1,[](int){return true;})==0);
    puts("Limbo layout / spawn / weapon selection PASS");
}
