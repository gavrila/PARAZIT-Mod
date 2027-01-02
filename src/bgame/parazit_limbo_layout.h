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
// Separate filter rail from the live command map. All coordinates are
// shared between painting and input dispatch by the panel button rectangles.
constexpr Rect CommandMap(float rightX) { return {47,37,rightX-60,320}; }
constexpr Rect Filter(int i) { return {16,52+i*28.f,24,24}; }
constexpr Rect Zoom(int i) { return {16,283+i*23.f,24,20}; }
constexpr Rect MapLayer() { return {12,332,32,19}; }
constexpr Rect SpawnRect(float x,float y,float size) {
    return {x-size*(39.f+25.f)/128.f,y+size*(31.f-95.f)/128.f,size,size};
}
// Row zero is directly above the selected card. The selected index is
// excluded from the popup, so each actual alternative is shown exactly once.
constexpr int DropdownIndex(int count,int current,int row) {
    return count<2 || current<0 || current>=count || row<0 || row>=count-1
        ? -1 : row<current ? row : row+1;
}
constexpr Rect DropdownRow(Rect base,int count,int row,float top=24.f,float gap=2.f) {
    if(count<2 || row<0 || row>=count-1 || base.y<=top) return {0,0,0,0};
    const float available=(base.y-top)/(count-1)-gap;
    const float height=available<base.h?available:base.h;
    return height>0 ? Rect{base.x,base.y-(height+gap)*(row+1),base.w,height} : Rect{0,0,0,0};
}
constexpr bool Contains(Rect r,float x,float y) {
    return r.w>0 && r.h>0 && x>=r.x && x<r.x+r.w && y>=r.y && y<r.y+r.h;
}
constexpr int DropdownHit(Rect base,int count,int current,float x,float y) {
    for(int row=0; row<count-1; ++row)
        if(Contains(DropdownRow(base,count,row),x,y)) return DropdownIndex(count,current,row);
    return -1;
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
