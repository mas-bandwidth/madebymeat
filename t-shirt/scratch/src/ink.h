#pragma once

#include <cairo.h>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>

// Hand-cut uppercase alphabet for the PSA cards. Dimensions are in cap units.
// A stroke follows a pen track with independent edges and a blunt, worn tip.
namespace ink {
namespace detail {
struct Pt {
    double x, y;
    Pt operator+(Pt b) const { return {x+b.x,y+b.y}; }
    Pt operator-(Pt b) const { return {x-b.x,y-b.y}; }
    Pt operator*(double s) const { return {x*s,y*s}; }
    double length() const { return std::sqrt(x*x+y*y); }
};
struct Pen {
    std::uint32_t state;
    std::vector<Pt> track, outline;
    std::vector<std::size_t> breaks;
    double cur=0, angle=0, shift=0, scale=1, size=1;
    double minx=1e9, miny=1e9, maxx=-1e9, maxy=-1e9;
    double left=1e9, right=-1e9;
    explicit Pen(int seed):state(std::uint32_t(seed)^0x9e3779b9u) {}
    double rnd() {
        state=1664525u*state+1013904223u;
        return double(state>>8)/8388608.0-1;
    }
    void point(Pt p) {
        double x=cur+p.x+angle*(p.y-50);
        double y=50+shift+scale*(p.y-50)-angle*(p.x-22);
        left=std::min(left,x); right=std::max(right,x);
        miny=std::min(miny,y); maxy=std::max(maxy,y);
        outline.push_back({x,y});
    }
    void move(double x,double y) { track.clear(); track.push_back({x,y}); }
    void bez(double ax,double ay,double bx,double by,double x,double y) {
        Pt p=track.back(), a={ax,ay}, b={bx,by}, q={x,y};
        int n=std::max(2,int(((a-p).length()+(b-a).length()+(q-b).length())*.83));
        for(int i=1;i<=n;i++) {
            double t=double(i)/n, u=1-t;
            track.push_back(p*(u*u*u)+a*(3*u*u*t)+b*(3*u*t*t)+q*(t*t*t));
        }
    }
    void stroke(double radius=7.5,double taper=0) {
        double r=radius*size*(1+.055*rnd());
        for(int side=0;side<2;++side) {
            double lag=0, drift=0, skip=0;
            Pt normal{},tangent{};
            for(std::size_t k=0;k<track.size();++k) {
                Pt v=track[std::min(k+2,track.size()-1)]-track[k>2?k-2:0];
                tangent=v*(1/std::max(.01,v.length()));
                normal=Pt{tangent.y,-tangent.x};
                lag=.86*lag+.35*rnd();
                drift=.97*drift+.12*rnd();
                double along=double(k)/(track.size()-1);
                double pressure=1-taper*(side?1-along:along);
                double nib=pressure*r*(1-.145*normal.y*normal.y+.105*normal.x*normal.y);
                double tear=rnd();
                skip=tear>.98 ? 1.9+1.25*rnd() : skip*.68;
                double nick=tear>.88 ? 1.1+.8*rnd() : skip;
                point(track[k]+normal*(nib+lag+drift+.36*rnd()-nick));
            }
            // Flatten the ends slightly, leaving a few fine bristle marks.
            for(int i=1;i<18;i++) {
                double a=i*3.141592653589793/18;
                double c=std::cos(a);
                double w=std::copysign(std::pow(std::abs(c),.69),c);
                double l=.79*std::pow(std::sin(a),.68)+.1*c;
                double tip=r*(side?1.:1.-taper);
                double tx=tip*w+.34*rnd(), ty=tip*l+.74*rnd();
                point(track.back()+normal*tx+tangent*ty);
            }
            std::reverse(track.begin(),track.end());
        }
        breaks.push_back(outline.size());
        // A dry marker skips along its direction of travel. Counter-wind a
        // slender sliver so overlapping strokes can still fill the gap.
        if(track.size()>38 && rnd()>.25) {
            std::size_t j=std::size_t((.5+.33*rnd())*(track.size()-1));
            Pt v=track[j+1]-track[j-1];
            Pt t=v*(1/std::max(.01,v.length())), n={t.y,-t.x};
            Pt p=track[j]+n*(.45*r*rnd());
            double h=3.8+2.6*rnd(), w=.35+.215*rnd();
            point(p-t*h);
            point(p-n*w);
            point(p+t*h);
            point(p+t*(h*.28)+n*(w*.65));
            point(p-t*(h*.43)+n*w);
            breaks.push_back(outline.size());
        }
    }
    void dash(double x0,double y0,double x1,double y1,double r=7.5,double bow=0) {
        move(x0,y0);
        double dx=(x1-x0)/3,dy=(y1-y0)/3;
        bez(x0+dx+bow*dy/30,y0+dy-bow*dx/30,x1-dx+bow*dy/32,y1-dy-bow*dx/32,x1,y1);
        stroke(r);
    }
    double letter(char c) {
        angle=.064*rnd(); shift=2.05*rnd(); scale=1+.045*rnd(); size=1.13+.06*rnd();
        switch(c) {
        case 'A':
            dash(7,94,24,7,7.3,1.6); dash(25,7,43,93,7.7,-.75);
            dash(14,67,36,65,6.3,-.7); return 50;
        case 'C':
            move(40,22); bez(38,3,15,-2,10,20); bez(6,38,7,67,9,80);
            bez(12,101,38,97,40,77); stroke(); return 47;
        case 'D':
            dash(8,7,7,93,7.7,.65);
            move(9,7); bez(35,3,40,11,40,47); bez(41,83,38,95,8,93);
            stroke(7.4); return 48;
        case 'E':case 'F':
            dash(8,7,7,94,7.9,.4);
            dash(7,8,35,6,7.8,-.6); dash(8,48,30,46,7.1,.9);
            if(c=='E') dash(7,94,36,92,7.9,1.1);
            return 41;
        case 'H':
            dash(8,7,7,93,7.8,1); dash(38,6,37,94,7.8,-.7);
            dash(8,50,37,48,7.3,.9); return 45;
        case 'I': dash(8,7,7,94,8.1,.5); return 15;
        case 'K': dash(8,7,7,94,8.1,.5);dash(39,6,9,55,7.8,.7);dash(21,36,42,94,7.8,-.1);return 50;
        case 'L':
            dash(8,6,7,94,7.6,.95); dash(7,93,35,92,7.7,-1); return 41;
        case 'N':
            dash(7,94,8,7,7.2,-.9); dash(8,7,40,93,7.2,-1.2);
            dash(40,94,41,6,7.1,-.7); return 48;
        case 'O':
            move(24,7); bez(10,6,7,15,7.5,53); bez(8,84,8,94,24,94);
            bez(40,94,41,81,41,46); bez(41,17,40,5,23,7); stroke(7.8); return 49;
        case 'P':case 'R':
            dash(8,7,7,94,7.6,.4);
            move(8,7); bez(34,3,39,9,39,29); bez(39,49,31,54,9,53); stroke(7.5);
            if(c=='R') { dash(21,54,40,93,7.9,-.8); return 47; }
            return 46;
        case 'S':
            move(37,21); bez(35,-1,7,1,8,25); bez(8,47,39,52,38,76);
            bez(38,99,7,100,7,79); stroke(7.7); return 46;
        case 'T':
            dash(23,9,22,94,7.9,.95); dash(6,8,40,6,7.8,-.8); return 46;
        case 'U':
            move(8,6); bez(8,27,6,61,8,79); bez(10,99,37,99,39,79);
            bez(40,60,39,36,40,7); stroke(7.8); return 47;
        case 'V':
            dash(7,7,23,94,7.4,-.6); dash(23,94,40,6,7.6,-.9); return 47;
        case 'W':
            dash(7,7,17,94,7.3,-1); dash(17,94,33,26,6.8,.3);
            dash(33,26,49,94,7.1,.7); dash(49,94,59,6,7.4,.9); return 66;
        case 'Y':
            dash(7,7,23,50,7.6,.7); dash(40,6,23,50,7.7,.3);
            dash(23,49,22,94,7.9,.25); return 47;
        case '\'':
            move(10,6); bez(12,14,10,21,4,27); stroke(8.5,.62); return 17;
        case '?':
            move(7,22); bez(8,1,38,0,38,23); bez(39,43,20,43,20,66); stroke();
            dash(20,87,20,94,8.6); return 45;
        case '!':
            move(10,7); bez(11,22,9,41,8,67); stroke(9.7,.34);
            dash(8,87,8,93,8.9); return 18;
        case '.': dash(9,86,9,93,9.1); return 18;
        default: return 23;
        }
    }
    void compose(const char* text) {
        for(const char* p=text;*p;p++) {
            std::size_t first=outline.size();
            left=1e9; right=-1e9;
            double advance=letter(*p);
            // Keep a small sliver of daylight even when adjacent capitals
            // lean into each other.
            if(first<outline.size()) {
                double offset=std::max(0.,maxx+3.85-left);
                if(offset>0) {
                    for(std::size_t i=first;i<outline.size();++i) outline[i].x+=offset;
                    cur+=offset;
                }
                minx=std::min(minx,left+offset); maxx=right+offset;
            }
            double gap=6.4+.95*rnd();
            if(*p==' ' || p[1]==' ') gap=5;
            if((*p=='T'&&p[1]=='E') || (*p=='Y'&&p[1]=='O') ||
               (*p=='?'&&p[1]=='!')) gap-=1.5;
            if(*p=='C'&&p[1]=='A') gap-=1.2;
            cur+=advance+gap;
        }
    }
};
} // namespace detail

inline void line(cairo_t* cr,const char* caps,double x,double y,double width,double height,int seed) {
    if(!cr || !caps || width<=0 || height<=0) return;
    detail::Pen pen(seed);
    pen.compose(caps);
    if(pen.outline.empty()) return;
    double sx=width/(pen.maxx-pen.minx), sy=height/(pen.maxy-pen.miny);
    cairo_save(cr);
    cairo_path_t* prior=cairo_copy_path(cr);
    cairo_new_path(cr);
    cairo_set_fill_rule(cr,CAIRO_FILL_RULE_WINDING);
    std::size_t i=0;
    for(std::size_t end:pen.breaks) {
        for(;i<end;i++) {
            auto p=pen.outline[i];
            cairo_line_to(cr,x+sx*(p.x-pen.minx),y+sy*(p.y-pen.miny));
        }
        cairo_close_path(cr);
        cairo_new_sub_path(cr);
    }
    cairo_fill(cr);
    cairo_append_path(cr,prior);
    cairo_path_destroy(prior);
    cairo_restore(cr);
}
} // namespace ink
