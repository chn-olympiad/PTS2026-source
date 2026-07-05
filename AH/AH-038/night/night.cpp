/*
Win@2026SX_Day1#AK!

有一束光 那瞬间 是什么痛得刺眼
你的视线 是谅解 为什么舍不得熄灭
我逆着光 却看见

那是泪光 那力量 我不想再去抵挡
面对希望 逆着光 感觉爱存在的地方
一直就在 我身旁

我以为我能后退
反复证明 这份爱 有多不对

是不是多了将近半年时间学习文化课？哈哈哈那也很好啊！
*/

#include <bits/stdc++.h>

using namespace std;

const int N = 560;

int n, m;
int a[N], c[N], b[N];

namespace BF {

void work () {
    scanf ("%d%d", &n, &m);
    for (int i = 1; i <= n; i ++) scanf ("%d", a + i), c[i] = a[i];
    for (int i = 1; i <= m; i ++) scanf ("%d", b + i);
    for (int msk = 0; msk < 1 << n - m; msk ++) {
        for (int i = 1; i <= n; i ++) c[i] = a[i];
        int l = 1, r = n; 
        for (int i = 0; i < n - m; i ++)
            if (!(msk >> i & 1)) c[++ r] = c[l] ^ c[l + 1], l += 2;
            else              c[-- l] = c[r] ^ c[r - 1], r -= 2;
        bool flag = true;
        for (int i = l; i <= r; i ++) if (b[i - l + 1] != c[i]) { flag = false; break; }
        if (flag) {
            puts ("Yes");
            for (int i = l; i <= r; i ++) fprintf (stderr, "%d ", c[i]); fprintf (stderr, "\n");
            for (int i = 0; i < n - m; i ++) printf ("%d ", (msk >> i & 1) + 1);
            puts ("");
            return ;
        }
    }
    puts ("No");
}

int main (int t) {
    while (t --) work ();
    return 0;
}
}

namespace Trick {

void work () {
    scanf ("%d%d", &n, &m);
    int xorsum = 0;
    for (int i = 1; i <= n; i ++) scanf ("%d", a + i), xorsum ^= a[i];
    for (int i = 1; i <= m; i ++) scanf ("%d", b + i);
    if (b[1] != xorsum) return puts ("No"), void ();
    puts ("Yes");
    for (int i = 1; i <= n - m; i ++) printf ("%d ", 1);
    puts ("");
}

int main (int t) {
    while (t --) work ();
    return 0;
}
}

int main (void) {

    freopen ("night.in", "r", stdin);
    freopen ("night.out", "w", stdout);

    int c, t; scanf ("%d%d", &c, &t);
    if (c <= 2) return BF :: main (t);
    if (c == 3) return Trick :: main (t); 

    return 0;
}

/*
勇敢的告别
勇敢地向过去和未来告别
*/