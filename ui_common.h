#pragma once
#include <windows.h>
#include <cmath>
#include <cwchar>
#include <algorithm>
namespace ui {
constexpr int normal=15, bold=15, brand=28, subtitle=20;
constexpr COLORREF green=RGB(36,83,59), status=RGB(25,42,33), disabled=RGB(155,155,150);
inline RECT outer(HWND h,int w,int ht){RECT r{0,0,w,ht};AdjustWindowRect(&r,(DWORD)GetWindowLongPtrW(h,GWL_STYLE),TRUE);return r;}
inline void minimum(HWND h,MINMAXINFO* m,int w,int ht){auto r=outer(h,int(w*.85),int(ht*.85));m->ptMinTrackSize={r.right-r.left,r.bottom-r.top};}
inline void sizing(HWND h,RECT* r,WPARAM edge,int w,int ht){auto o=outer(h,0,0);int dx=o.right-o.left,dy=o.bottom-o.top;int cw=r->right-r->left-dx,ch=r->bottom-r->top-dy;double s=(edge==WMSZ_TOP||edge==WMSZ_BOTTOM)?double(ch)/ht:double(cw)/w;s=std::max(.85,s);int nw=int(std::lround(w*s))+dx,nh=int(std::lround(ht*s))+dy;if(edge==WMSZ_LEFT||edge==WMSZ_TOPLEFT||edge==WMSZ_BOTTOMLEFT)r->left=r->right-nw;else r->right=r->left+nw;if(edge==WMSZ_TOP||edge==WMSZ_TOPLEFT||edge==WMSZ_TOPRIGHT)r->top=r->bottom-nh;else r->bottom=r->top+nh;}
inline void start(HWND h,int w,int ht){auto r=outer(h,int(w*.85),int(ht*.85));SetWindowPos(h,nullptr,0,0,r.right-r.left,r.bottom-r.top,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);}
inline bool combo(HWND h){wchar_t c[32]{};GetClassNameW(h,c,32);return lstrcmpiW(c,L"ComboBox")==0;}
inline bool numeric(HWND h){wchar_t c[32]{};GetClassNameW(h,c,32);return lstrcmpiW(c,L"Edit")==0 && (GetWindowLongPtrW(h,GWL_STYLE)&ES_NUMBER);}
inline void icons(HWND h){auto inst=GetModuleHandleW(nullptr);for(int isSmallIcon=0;isSmallIcon<2;isSmallIcon++){auto icon=LoadImageW(inst,MAKEINTRESOURCEW(101),IMAGE_ICON,GetSystemMetrics(isSmallIcon?SM_CXSMICON:SM_CXICON),GetSystemMetrics(isSmallIcon?SM_CYSMICON:SM_CYICON),LR_SHARED);if(icon)SendMessageW(h,WM_SETICON,isSmallIcon?ICON_SMALL:ICON_BIG,(LPARAM)icon);}}
// Native controls need room for the actual font metrics and non-client borders.
inline int textHeight(HWND h,HFONT f){HDC dc=GetDC(h);auto old=SelectObject(dc,f);TEXTMETRICW tm{};GetTextMetricsW(dc,&tm);SelectObject(dc,old);ReleaseDC(h,dc);return tm.tmHeight;}
inline void place(HWND h,HFONT f,int x,int y,int w,int ht){
 SendMessageW(h,WM_SETFONT,(WPARAM)f,FALSE);
 int text=textHeight(h,f);
 if(combo(h)){
   MoveWindow(h,x,y,w,std::max(ht,3*(text+6)+12),FALSE);
   SendMessageW(h,CB_SETITEMHEIGHT,-1,text+3);
   SendMessageW(h,CB_SETITEMHEIGHT,0,text+5);
 }else{
   if(numeric(h)) ht=std::max(ht,text+2*GetSystemMetrics(SM_CYBORDER)+4);
   MoveWindow(h,x,y,w,ht,FALSE);
 }
 RedrawWindow(h,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_FRAME);
}
inline bool range(HWND h,int lo,int hi){wchar_t s[32],*e;GetWindowTextW(h,s,32);long v=wcstol(s,&e,10);return *s&&!*e&&v>=lo&&v<=hi;}
}
