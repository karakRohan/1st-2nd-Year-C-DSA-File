
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<double, double> P;
typedef pair<P, P> Seg;

const double EPS = 1e-7;

static ll q(double x)
{
    return llround(x * 1e5);
}

static array<ll, 2> rk(const P &p)
{
    return {q(p.first), q(p.second)};
}

static array<ll, 4> segkey(const Seg &s)
{
    auto a = rk(s.first);
    auto b = rk(s.second);

    if (b < a)
        swap(a, b);

    return {a[0], a[1], b[0], b[1]};
}

static double dist(const P &a, const P &b)
{
    return hypot(a.first - b.first, a.second - b.second);
}

static vector<P> cleanPoly(vector<P> in)
{
    vector<P> pts;

    for (auto &p : in)
    {
        if (pts.empty() || dist(p, pts.back()) > EPS)
            pts.push_back(p);
    }

    if (pts.size() > 1 && dist(pts[0], pts.back()) <= EPS)
        pts.pop_back();

    bool changed = true;

    while (changed && pts.size() > 3)
    {
        changed = false;
        int n = pts.size();

        for (int i = 0; i < n; i++)
        {
            P a = pts[(i + n - 1) % n];
            P b = pts[i];
            P c = pts[(i + 1) % n];

            double cr =
                (b.first - a.first) * (c.second - b.second) -
                (b.second - a.second) * (c.first - b.first);

            if (fabs(cr) <= 1e-6)
            {
                pts.erase(pts.begin() + i);
                changed = true;
                break;
            }
        }
    }

    return pts;
}

static vector<pair<P, P>> axes(const vector<P> &poly)
{
    vector<pair<P, P>> res;
    int n = poly.size();

    if (n == 4)
    {
        double cx = 0, cy = 0;

        for (auto &p : poly)
        {
            cx += p.first;
            cy += p.second;
        }

        P c(cx / 4, cy / 4);

        P e0(
            poly[1].first - poly[0].first,
            poly[1].second - poly[0].second
        );

        P e1(
            poly[2].first - poly[1].first,
            poly[2].second - poly[1].second
        );

        res.push_back({c, e0});
        res.push_back({c, e1});

        if (fabs(hypot(e0.first, e0.second) -
                 hypot(e1.first, e1.second)) < 1e-6)
        {
            res.push_back({
                c,
                P(
                    poly[2].first - poly[0].first,
                    poly[2].second - poly[0].second
                )
            });

            res.push_back({
                c,
                P(
                    poly[3].first - poly[1].first,
                    poly[3].second - poly[1].second
                )
            });
        }
    }
    else if (n == 3)
    {
        for (int i = 0; i < 3; i++)
        {
            P a = poly[i];
            P b = poly[(i + 1) % 3];
            P c = poly[(i + 2) % 3];

            double d =
                (b.first - a.first) * (c.first - a.first) +
                (b.second - a.second) * (c.second - a.second);

            if (fabs(d) < 1e-6)
            {
                P m(
                    (b.first + c.first) / 2,
                    (b.second + c.second) / 2
                );

                res.push_back({
                    a,
                    P(m.first - a.first, m.second - a.second)
                });
            }
        }
    }

    return res;
}

static bool foldIt(
    const vector<P> &poly,
    const vector<Seg> &segs,
    P o,
    P d,
    vector<P> &outPoly,
    vector<Seg> &outSegs
)
{
    double nx = -d.second;
    double ny = d.first;
    double nn = nx * nx + ny * ny;

    auto sd = [&](const P &p)
    {
        return (p.first - o.first) * nx +
               (p.second - o.second) * ny;
    };

    auto refl = [&](const P &p)
    {
        double t = 2 * sd(p) / nn;

        return P(
            p.first - t * nx,
            p.second - t * ny
        );
    };

    outSegs.clear();

    for (auto s : segs)
    {
        double da = sd(s.first);
        double db = sd(s.second);

        if ((da > EPS && db < -EPS) ||
            (da < -EPS && db > EPS))
            return false;

        if (fabs(da) <= EPS && fabs(db) <= EPS)
            return false;

        if (da + db < 0)
        {
            s.first = refl(s.first);
            s.second = refl(s.second);
        }

        outSegs.push_back(s);
    }

    vector<P> out;
    int m = poly.size();

    for (int i = 0; i < m; i++)
    {
        P p = poly[i];
        P r = poly[(i + 1) % m];

        double sp = sd(p);
        double sq = sd(r);

        if (sp >= -EPS)
            out.push_back(p);

        if ((sp > EPS && sq < -EPS) ||
            (sp < -EPS && sq > EPS))
        {
            double t = sp / (sp - sq);

            out.push_back(P(
                p.first + t * (r.first - p.first),
                p.second + t * (r.second - p.second)
            ));
        }
    }

    outPoly = cleanPoly(out);
    return true;
}

int best;
map<vector<ll>, int> seen;

static void dfs(
    const vector<P> &poly,
    const vector<Seg> &segs,
    int folds
)
{
    set<array<ll, 4>> keys;

    for (auto &s : segs)
        keys.insert(segkey(s));

    int groups = keys.size();

    best = min(best, folds + groups);

    if (folds + 2 >= best)
        return;

    vector<array<ll, 2>> pk;

    for (auto &p : poly)
        pk.push_back(rk(p));

    sort(pk.begin(), pk.end());

    vector<ll> key;

    for (auto &a : pk)
    {
        key.push_back(a[0]);
        key.push_back(a[1]);
    }

    key.push_back(LLONG_MIN);

    for (auto &k : keys)
    {
        for (ll v : k)
            key.push_back(v);
    }

    auto it = seen.find(key);

    if (it != seen.end() && it->second <= folds)
        return;

    seen[key] = folds;

    for (auto &ax : axes(poly))
    {
        vector<P> np;
        vector<Seg> ns;

        if (!foldIt(poly, segs, ax.first, ax.second, np, ns))
            continue;

        dfs(np, ns, folds + 1);
    }
}

int main()
{
    int n;

    if (scanf("%d", &n) != 1)
        return 0;

    vector<Seg> segs(n);

    for (int i = 0; i < n; i++)
    {
        double a, b, c, d;

        scanf("%lf %lf %lf %lf", &a, &b, &c, &d);

        segs[i] = {P(a, b), P(c, d)};
    }

    map<array<ll, 2>, int> cnt;

    for (auto &s : segs)
    {
        cnt[rk(s.first)]++;
        cnt[rk(s.second)]++;
    }

    vector<Seg> cuts;
    set<array<ll, 2>> vs;

    for (auto &s : segs)
    {
        if (cnt[rk(s.first)] > 1 &&
            cnt[rk(s.second)] > 1)
        {
            vs.insert(rk(s.first));
            vs.insert(rk(s.second));
        }
        else
        {
            cuts.push_back(s);
        }
    }

    vector<P> poly;

    for (auto &v : vs)
    {
        poly.push_back(P(
            v[0] / 1e5,
            v[1] / 1e5
        ));
    }

    double cx = 0, cy = 0;

    for (auto &p : poly)
    {
        cx += p.first;
        cy += p.second;
    }

    cx /= poly.size();
    cy /= poly.size();

    sort(
        poly.begin(),
        poly.end(),
        [&](const P &a, const P &b)
        {
            return atan2(a.second - cy, a.first - cx) <
                   atan2(b.second - cy, b.first - cx);
        }
    );

    best = cuts.size();

    dfs(poly, cuts, 0);

    printf("%d\n", best);

    return 0;
}
