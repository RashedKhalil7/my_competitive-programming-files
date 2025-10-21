#include <stdio.h>
#include <math.h>
#include <vector>
#define EPS 1e-9
#define INF 1e5
#define Point pair<double, double>
#define x first
#define y second
#define mp make_pair
#define LINE 0
#define CIRCLE 1
using namespace std;

struct Line {
    Point p1, p2;
};

struct Circle {
    Point O;
    double r;
};

struct Object {
    bool type;
    Circle c;
    Line l;
};

Circle ci[3];

inline double dist(Point A, Point B) {
    return sqrt((A.x - B.x) * (A.x - B.x) + (A.y - B.y) * (A.y - B.y));
}

void getObject(Circle c1, Circle c2, Object &ans) {
    if(fabs(c1.r - c2.r) < EPS) {
        ans.type = LINE;
        double xm = (c1.O.x + c2.O.x) / 2, ym = (c1.O.y + c2.O.y) / 2;
        ans.l.p1 = mp(xm, ym);
        double dx = c2.O.x - c1.O.x, dy = c2.O.y - c1.O.y;
        swap(dx, dy); dx = -dx;
        ans.l.p2 = mp(xm + dx, ym + dy);
    }
    else {
        if(c1.r < c2.r) swap(c1, c2);
        double rat = c1.r / c2.r;
        Point A = mp(c1.O.x * (1 / (1 + rat)) + c2.O.x * (rat / (1 + rat)), c1.O.y * (1 / (1 + rat)) + c2.O.y * (rat / (1 + rat)));
        Point B = mp(-c1.O.x * (1 / (rat - 1)) + c2.O.x * (rat / (rat - 1)), -c1.O.y * (1 / (rat - 1)) + c2.O.y * (rat / (rat - 1)));

        ans.type = CIRCLE;
        ans.c.O = mp((A.x + B.x) / 2, (A.y + B.y) / 2);
        ans.c.r = dist(A, B) / 2;
    }
}

inline void lineConvertPToABC(Line &l, double &a, double &b, double &c) {
    a = l.p1.y - l.p2.y;
    b = l.p2.x - l.p1.x;
    c = a * l.p1.x + b * l.p1.y;
}

inline double det(double a11, double a12, double a21, double a22) {
    return a11 * a22 - a12 * a21;
}

Point intersectionL2L(Line l1, Line l2) {
    double a1, b1, c1, a2, b2, c2;
    lineConvertPToABC(l1, a1, b1, c1);
    lineConvertPToABC(l2, a2, b2, c2);

    double dets = det(a1, b1, a2, b2);
    double detx = det(c1, b1, c2, b2);
    double dety = det(a1, c1, a2, c2);

    return mp(detx / dets, dety / dets);
}

void intersectionL2C(Line l, Circle C, vector<Point> &ans, bool abc, double aa, double bb, double cc) {
    double a, b, c;
    if(abc) a = aa, b = bb, c = cc;
    else lineConvertPToABC(l, a, b, c);

    //printf("a: %f  b: %f  c: %f\n", a, b, c);

    double aux = sqrt(a * a + b * b);

    c -= a * C.O.x + b * C.O.y;
    a /= aux, b /= aux, c /= aux;

    double d = fabs(c);
    //printf("d: %f\n", d);

    if(d > C.r) return;

    double x0 = a * c, y0 = b * c;
    double d1 = sqrt(C.r * C.r - d * d);

    swap(a, b); a = -a;
    ans.push_back(mp(x0 + d1 * a + C.O.x, y0 + d1 * b + C.O.y));
    ans.push_back(mp(x0 - d1 * a + C.O.x, y0 - d1 * b + C.O.y));
}

void intersectionC2C(Circle C1, Circle C2, vector<Point> &ans) {
    double x0 = C1.O.x, y0 = C1.O.y;

    C1.O.x = C1.O.y = 0;
    C2.O.x -= x0;
    C2.O.y -= y0;

    double a = 2 * C2.O.x, b = 2 * C2.O.y, c = C1.r * C1.r - C2.r * C2.r + C2.O.x * C2.O.x + C2.O.y * C2.O.y;
    Line l;

    //printf("a: %f  b: %f  c: %f\n", a, b, c);
    intersectionL2C(l, C1, ans, 1, a, b, c);

    for(auto &p: ans) {
        p.x += x0;
        p.y += y0;
    }
}

void intersectObjects(Object o1, Object o2, vector<Point> &ans) {
    if(o1.type == LINE && o2.type == LINE) {
        ans.push_back(intersectionL2L(o1.l, o2.l));
        return;
    }
    if(o1.type == CIRCLE && o2.type == CIRCLE)
        return intersectionC2C(o1.c, o2.c, ans);
    if(o1.type == LINE)
        return intersectionL2C(o1.l, o2.c, ans, 0, 0, 0, 0);
    return intersectionL2C(o2.l, o1.c, ans, 0, 0, 0, 0);
}

int main()
{
    #ifndef ONLINE_JUDGE
    freopen("in", "r", stdin);
    freopen("out", "w", stdout);
    #endif // ONLINE_JUDGE

    for(int i = 0; i < 3; i++)
        scanf("%lf %lf %lf", &ci[i].O.x, &ci[i].O.y, &ci[i].r);

    Object o1, o2;
    getObject(ci[0], ci[1], o1);
    getObject(ci[0], ci[2], o2);
    //printf("x1:%.5f y1:%.5f x2:%.5f y2:%.5f\n", o1.l.p1.x, o1.l.p1.y, o1.l.p2.x, o1.l.p2.y);
    //printf("x1:%.5f y1:%.5f x2:%.5f y2:%.5f\n", o2.l.p1.x, o2.l.p1.y, o2.l.p2.x, o2.l.p2.y);
    //printf("r: %.5f   x0: %.5f   y0: %.5f\n", o1.c.r, o1.c.O.x, o1.c.O.y);
    //printf("r: %.5f   x0: %.5f   y0: %.5f\n", o2.c.r, o2.c.O.x, o2.c.O.y);

    vector<Point> posSol;
    intersectObjects(o1, o2, posSol);

    if(!posSol.size()) return 0;
    double dsol = INF;
    Point sol;

    for(auto p:posSol) {
        //printf("solx: %f  soly: %f\n", p.x, p.y);
        if(dist(p, ci[0].O) < dsol) {
            dsol = dist(p, ci[0].O);
            sol = p;
        }
    }

    printf("%.5f %.5f\n", sol.x, sol.y);
    return 0;
}