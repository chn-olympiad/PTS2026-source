/*
last dance.

TeamA$2026SX_Day2*AC~

某一天你走进了我的生命 
谢谢你曾经是我的几分之几

那是泪光 那力量 我不想再去抵挡
面对希望 逆着光 感觉爱存在的地方
一直就在 我身旁

你和我曾有茫茫的羽毛 跳着名为青春的舞蹈
不知道未来 不知道烦恼 不知道世界有角
*/

#include "perm.h"
#include <bits/stdc++.h>

#define pb push_back
#define fi first
#define se second

using ll = long long;
using ull = unsigned long long;

using namespace std;

namespace SubtaskA {

vector <int> ans;

vector <int> main (int n) {
    ans.resize (n);
    ans[0] = 0; int lst = 1;
    stack <int> sub;
    for (int i = 1; i < n; i ++) {
        int q = query (0, i);
        if (q > lst) {
            ans[i] = lst;
            // fprintf (stderr, "Size of stack = %d, with %d new elements.\n", sub.size (), q - lst - 1);
            for (int j = lst + 1; j < q; j ++) ans[ sub.top () ] = j, sub.pop ();  
            lst = q;
        }
        else sub.push (i); 
    }
    return ans;
}
}

int divide (int l, int r) {
    if (l == r) return l;
    int mid = l + r >> 1;
    if (query (l, mid)) return divide (l, mid);
    else                return divide (mid + 1, r);
}

namespace SubtaskB {

vector <int> ans;

vector <int> main (int n) {
    ans.resize (n);
    int p0 = divide (0, n - 1);
    int l = p0, r = p0, now = 1;
    ans[l] = 0;
    while (l != 0 || r != n - 1) {
        if (l > 0) {
            if (r == n - 1 || query (l - 1, r) == now + 1) ans[-- l] = now ++;
            else  ans[++ r] = now ++;
        } else ans[++ r] = now ++;
    }
    // fprintf (stderr, "OK, the array shows:\n");
    // for (auto& x : ans) fprintf (stderr, "%d ", x);
    // fprintf (stderr, "\n");
    return ans;
}
}

int mode;

vector <int> perm (int n) {
    if (mode == 1) return SubtaskA :: main (n);
    if (mode == 2) return SubtaskB :: main (n); 
    int p0 = divide (0, n - 1);
    int l = p0, r = p0, lst = 1;
    stack <int> L, R;
    vector <int> ans (n); 
    fill (ans.begin (), ans.end (), -1);
    ans[p0] = 0;

    auto extR = [&]() {
        for (r = r + 1; r < n; r ++) {
            int qR = query (0, r);
            if (qR > lst) {
                // fprintf (stderr, "More %d elements for %d + %d = %d\n", qR - lst - 1, L.size (), R.size (), L.size () + R.size ());
                ans[r] = lst;
                for (int i = qR - 1; i > lst; i --) 
                    if (!R.empty ()) ans[R.top ()] = i, R.pop ();
                    else             ans[L.top ()] = i, L.pop ();
                lst = qR;
            } else R.push (r);
        }
    };

    auto extL = [&]() {
        for (l = l - 1; ~l; l --) {
            int qL = query (l, r);
            if (qL > lst) {
                // fprintf (stderr, "More %d elements for %d + %d = %d\n", qL - lst - 1, L.size (), R.size (), L.size () + R.size ());
                // fprintf (stderr, "Extling, found %d > %d on l = %d\n", qL, lst, l);
                ans[l] = lst;
                for (int i = qL - 1; i > lst; i --)
                    if (!L.empty ()) ans[L.top ()] = i, L.pop ();
                    else             ans[R.top ()] = i, R.pop ();
                lst = qL;
            } else L.push (l);
        }
    };

    while (l != 0 || r != n - 1) {
        if (!l) { extR (); break ; }
        if (r == n - 1) { extL (); break ; }
        // fprintf (stderr, "[%d, %d]\n", l, r);
        int qR = query (0, r);
        if (qR > lst) {
            for (l = l - 1; ~l; -- l) {
                int qry = query (l, r);
                if (qry > lst) {
                    ans[l] = lst;
                // fprintf (stderr, "More %d elements for %d + %d = %d\n", qry - lst - 1, L.size (), R.size (), L.size () + R.size ());
                    for (int i = qry - 1; i > lst; i --) 
                        if (!L.empty ()) ans[L.top ()] = i, L.pop ();
                        else             ans[R.top ()] = i, R.pop ();
                    lst = qry;
                }
                else L.push (l);
                if (qry == qR) break ;  
            }
        } else {
            for (r = r + 1; ~r; r ++) {
                int qry = query (l, r);
                if (qry > lst) {
                // fprintf (stderr, "More %d elements for %d + %d = %d\n", qry - lst - 1, L.size (), R.size (), L.size () + R.size ());
                    ans[r] = lst;
                    for (int i = qry - 1; i > lst; i --) 
                        if (!R.empty ()) ans[R.top ()] = i, R.pop ();
                        else             ans[L.top ()] = i, L.pop ();
                    lst = qry;
                    break ;
                } else R.push (r);
            }
        }
    }
    // fprintf (stderr, "Size of lstack = %d\nSize of rstack = %d\n", L.size (), R.size ());
    // fprintf (stderr, "[l, r] = [%d, %d]\nlst = %d\n", l, r, lst);

    // fprintf (stderr, "OK, the array shows:\n");
    // for (auto& x : ans) fprintf (stderr, "%d ", x);
    // fprintf (stderr, "\n");

    return ans;
}

void init (int c, int t) {
    if (c == 9 || c == 10) mode = 1;
    if (c == 11 || c == 12) mode = 2;
}
/*
想把你写成一首歌 想养一只猫
想要回到每个场景 拨慢每只表

我们都要把自己照顾好 好到遗憾无法打扰

刮风这天 我试过我着你手
但偏偏 雨渐渐 大到我看你不见
还要多就 我才能在你身边
等到放晴的那天也许我会比较好一点
从前从前 有个人爱你很久
但偏偏 风渐渐 把距离吹得好远
好不容易 又能再多爱一天
但故事的最后你好像还是说了 拜拜

那一天你离开了我的生命 
谢谢你曾经是我的几分之几

对不起。
*/