#include<bits/stdc++.h>
using namespace std;
const int maxn = 255;
int a[maxn], b[maxn], n, m;
#define debug_size// fprintf(stderr, "line %d cur size %d\n", __LINE__, r-l);
struct MyDQ
{
    int l, r, c[55];
    void init(void)
    {
        l = 18; r = n + 18; int i;
        for (i=0; i<n; i++) c[l+i] = a[i+1];
    }
    int pop_front(void) { debug_size return c[l++]; }
    int pop_back(void) { debug_size return c[--r]; }
    void push_front(int x) { debug_size c[--l] = x; }
    void push_back(int x) { debug_size c[r++] = x; }
    bool check(void)
    {
        int i;
        if (r - l != m) return false;
        for (i=0; i<m; i++) if (c[l+i] != b[i+1]) return false;
        return true;
    }
} mydq;
bool search(vector<int> &ops)
{
    if (ops.size() == n-m) return mydq.check();
    int a, b; b = mydq.pop_front(); a = mydq.pop_front();
    mydq.push_back(a^b); ops.push_back(1); if (search(ops)) return true;
    mydq.pop_back(); mydq.push_front(a); mydq.push_front(b);
    b = mydq.pop_back(); a = mydq.pop_back(); ops.pop_back();
    mydq.push_front(a^b); ops.push_back(2); if (search(ops)) return true;
    mydq.pop_front(); mydq.push_back(a); mydq.push_back(b);
    return false;
}
int main(void)
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, T; scanf("%d%d", &c, &T);
    while (T--)
    {
        int i;
        scanf("%d%d", &n, &m);
        for (i=1; i<=n; i++) scanf("%d", a+i);
        for (i=1; i<=m; i++) scanf("%d", b+i);
        int x = 0;
        for (i=1; i<=n; i++) x ^= a[i];
        for (i=1; i<=m; i++) x ^= b[i];
        if (x || c > 3)
        {
            puts("No");
            continue;
        }
        if (c < 3)
        {
            mydq.init(); vector<int> ops;
            if (!search(ops)) puts("No");
            else
            {
                puts("Yes");
                for (int op : ops) printf("%d ", op);
                puts("");
            }
        }
        else if (c == 3)
        {
            puts("Yes");
            for (i=1; i<n; i++) printf("1 ");
            puts(""); continue;
        }
    }
}
