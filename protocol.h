#pragma once
#include <array>
#include <cstdint>
using Program=std::array<uint8_t,66>;
inline std::array<uint8_t,9> request(int slot){return {0xf0,0x47,0x7f,0x75,0x63,0,1,uint8_t(slot),0xf7};}
inline bool valid(const Program& p){if(p[0]!=0xf0||p[1]!=0x47||p[2]!=0x7f||p[3]!=0x75||(p[4]!=0x63&&p[4]!=0x61)||p[5]!=0||p[6]!=0x3a||p[7]<1||p[7]>4||p[8]>15||p[65]!=0xf7)return false;for(int i=9;i<65;++i)if(p[i]>127)return false;for(int i=12;i<41;i+=4)if(p[i]>1)return false;return true;}

// Reference: mungewell/mpd-utils, sysex/sysex_lpd8.md (four hardware readbacks).
inline Program factoryProgram(int slot){
    Program p{0xf0,0x47,0x7f,0x75,0x61,0,0x3a,uint8_t(slot),0};
    for(int i=0;i<8;++i){
        p[9+4*i]=uint8_t(36+i);
        p[10+4*i]=uint8_t(i);
        p[11+4*i]=uint8_t(9+i);
        p[41+3*i]=uint8_t(1+i);
        p[43+3*i]=127;
    }
    p[65]=0xf7;
    return p;
}
