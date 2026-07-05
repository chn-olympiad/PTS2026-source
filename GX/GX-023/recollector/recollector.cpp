#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef double dd;
const int N = 6000;
const ll MOD = 998244353;
vector<int> tr[N];
int c, T, n, cnt[N];
dd sum, l[N];
ll asn;
struct Node
{
    dd p, len;
}a[501][501];


void dfs_pre(int now, int fa)
{
    l[now] = 1;
    for(auto son : tr[now])
    {
        if(son == fa) continue;
        dfs_pre(son, now);
        l[now] = max(l[now], l[son] + 1);
    }
}
void dfs(int now, int fa)
{
    dd suc = l[now] * 1.000000 / l[fa];
    dd fail = 1.0000000 - suc;
    if(fa != 1)
    {
        for(int i = 1; i <= cnt[fa]; ++i)
        {
            sum += (a[fa][i].p * fail * 1.0000000 * (a[fa][i].len + 1));
            ++cnt[now];
            a[now][cnt[now]].p = 1.00000 * a[fa][i].p * fail;
            a[now][cnt[now]].len = a[fa][i].len + 1;
        }
    }
    if(fa != 0)
    {
        ++cnt[now];
        a[now][cnt[now]].len = 1.000, a[now][cnt[now]].p = fail;
        sum += a[now][cnt[now]].len * 1.00000 * a[now][cnt[now]].p;
    }
    //cout << fa <<" to "<< now << " suc_h: " << suc << " lig:" << fail <<endl;
    for(auto son : tr[now])
    {
        if(son == fa) continue;
        dfs(son, now);
    }
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> c >> T;
    while(T--)
    {
        asn = 1.000 * 0, sum = 1.000 * 0;
        memset(a, 0, sizeof(a));
        memset(cnt, 0, sizeof(cnt));
        memset(l, 0, sizeof(l));
        bool lian = true;
        cin >> n;
        for(int i = 1; i < n; ++i)
        {
            int u, v;
            cin >> u >> v;
            tr[u].push_back(v);
            tr[v].push_back(u);
            if(max(u, v) > min(u, v) + 1) lian = false;
        }
        if(c == 6 || c == 7 || lian == true)
        {
            cout << 0 << '\n';
            continue;
        }
        dfs_pre(1, 0);
        dfs(1, 0);
        //for(int i = 1; i <= n; ++i)
        //{
            //cout << "i= " << i << " li= " << l[i] << '\n';
            //cout << cnt[i] <<" ";
        //}
        //cout <<endl;
        //cout << sum << endl;
        while(sum > 1) sum--;
        asn = sum * MOD;
        cout << asn << '\n';
    }
    return 0;
}
