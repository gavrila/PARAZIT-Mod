// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod contributors.
#ifndef PARAZIT_LIMBO_LAYOUT_H
#define PARAZIT_LIMBO_LAYOUT_H
namespace parazit_limbo {
struct Layout { float rightX,rightW,cameraX,cameraW; };
constexpr Layout Fit(float offset,float cameraX,float cameraW) {
    const float cameraRight=cameraX+offset+cameraW;
    const float preferred=426.f+offset*.68f;
    const float right=preferred>cameraRight+12?preferred:cameraRight+12;
    return {right,640+2*offset-right-12,cameraX+offset,cameraW};
}
struct Rect { float x,y,w,h; };
constexpr Rect SpawnRect(float x,float y,float size) {
    return {x-size*(39.f+25.f)/128.f,y+size*(31.f-95.f)/128.f,size,size};
}
template<class Allowed>
int NextWeapon(int count,int current,int direction,Allowed allowed) {
    if(count<=0 || (direction!=1 && direction!=-1)) return -1;
    if(current<0 || current>=count) current=0;
    for(int step=1;step<=count;++step) {
        const int n=(current+count+direction*step)%count;
        if(allowed(n)) return n;
    }
    return -1;
}
}
#endif
