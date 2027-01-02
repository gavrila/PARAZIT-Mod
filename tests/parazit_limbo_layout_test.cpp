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
    for(float width: {640.f,768.f,853.333f,1120.f,1600.f}) {
        const auto l=Fit((width-640)/2,287,128);
        const auto m=CommandMap(l.rightX);
        assert(m.x+m.w<l.rightX && m.y+m.h<374);
        auto insideRail=[&](Rect r){assert(r.x>=10 && r.x+r.w<m.x && r.y>=36 && r.y+r.h<=357);};
        for(int i=0;i<8;++i) {
            const auto f=Filter(i); insideRail(f);
            if(i) assert(Filter(i-1).y+Filter(i-1).h<f.y);
        }
        insideRail(Zoom(0)); insideRail(Zoom(1)); insideRail(MapLayer());
        assert(Filter(7).y+Filter(7).h<Zoom(0).y);
        assert(Zoom(0).y+Zoom(0).h<Zoom(1).y);
        assert(Zoom(1).y+Zoom(1).h<MapLayer().y);
    }
    const auto r=SpawnRect(100,50,32);
    assert(r.x==84 && r.y==34 && r.w==32 && r.h==32);
    assert(NextWeapon(4,3,1,[](int){return true;})==0);
    assert(NextWeapon(4,0,-1,[](int){return true;})==3);
    assert(NextWeapon(4,0,1,[](int i){return i==3;})==3);
    assert(NextWeapon(4,0,1,[](int){return false;})==-1);
    assert(NextWeapon(0,0,1,[](int){return true;})==-1);
    assert(NextWeapon(1,0,1,[](int){return true;})==0);
    for(float width: {144.f,250.f,550.f}) {
        for(float y: {290.f,346.f}) {
            const Rect base{430.f,y,width,53.f};
            for(int count=1;count<=11;++count) {
                for(int current=0;current<count;++current) {
                    bool seen[11]={};
                    float previousTop=base.y;
                    for(int row=0;row<count-1;++row) {
                        const int index=DropdownIndex(count,current,row);
                        const Rect rr=DropdownRow(base,count,row);
                        assert(index>=0 && index<count && index!=current && !seen[index]);
                        seen[index]=true;
                        assert(rr.x==base.x && rr.w==base.w && rr.h>0);
                        assert(rr.y>=23.99f && rr.y+rr.h<previousTop);
                        assert(DropdownHit(base,count,current,rr.x+rr.w*.5f,rr.y+rr.h*.5f)==index);
                        assert(DropdownHit(base,count,current,rr.x-1,rr.y+rr.h*.5f)==-1);
                        assert(DropdownHit(base,count,current,rr.x+rr.w,rr.y+rr.h*.5f)==-1);
                        assert(DropdownHit(base,count,current,rr.x+1,rr.y+rr.h+1)==-1);
                        previousTop=rr.y;
                    }
                    for(int i=0;i<count;++i) assert(seen[i]==(i!=current));
                    assert(DropdownHit(base,count,current,base.x+2,base.y+2)==-1);
                    assert(DropdownRow(base,count,count-1).h==0);
                }
            }
        }
    }
    puts("Limbo layout / spawn / upward weapon dropdown PASS");
}
