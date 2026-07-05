#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
const int MAXN = 500 + 12;
int C;
void init(int c, int t) {
    C = c;
    return;
}
int a[MAXN][MAXN],b[MAXN][MAXN],deg[MAXN];
int opt[MAXN][MAXN],p[MAXN],cnt;
void work1(int n)
{
    //cerr << a[1][2] << endl;
    for (int i=2;i<=n;i++)
        for (int j=i+1;j<=n;j++)
            if (a[i][j]==0) opt[i][j] = 1,a[i][j] ^= 1,a[1][i] ^= 1,a[1][j] ^= 1;
    cnt = 0;
    for (int i=2;i<=n;i++) if (a[1][i]==0) p[++cnt] = i;//,cerr << i << ' ';
    //cerr << cnt << endl;
    for (int i=1;i*2<=cnt;i++)
        opt[p[i*2-1]][p[i*2]] ^= 1;
    for (int i=2;i<=n;i++)
        for (int j=i+1;j<=n;j++)
            if (opt[i][j])
            {
                vector<int> tp;
                tp.clear();
                tp.push_back(1),tp.push_back(i),tp.push_back(j);
                invert(tp);
            }
}
int t[MAXN][MAXN];
mt19937 rd(20100415);
int id[MAXN][MAXN],idx;
void work2(int n,int m,int tar,int k,int p)
{
    for (int i=1;i<=n;i++) 
        for (int j=1;j<=n;j++)
            b[i][j] = a[i][j];
    for (int i=1;i<=p;i++)
        for (int j=1;j<=n;j++)
            t[i][j] = j;
    for (int tim=1;tim<=1000;tim++)
    {
        for (int i=1;i<=n;i++)
            for (int j=1;j<=n;j++)
                a[i][j] = b[i][j];
        for (int i=1;i<=p;i++) shuffle(t[i]+1,t[i]+n+1,rd);
        int cur = m;
        for (int i=1;i<=p;i++)
        {
            for (int x=1;x<=k;x++)
                for (int y=x+1;y<=k;y++)
                {
                    if (a[t[i][x]][t[i][y]]) cur --;
                    else cur ++;
                    a[t[i][x]][t[i][y]] ^= 1;
                    a[t[i][y]][t[i][x]] ^= 1;
                }
            if (cur==tar)
            {
                for (int j=1;j<=i;j++)
                {
                    vector<int> tp;
                    tp.clear();
                    for (int o=1;o<=k;o++)
                        tp.push_back(t[j][o]);
                    invert(tp);
                }
                return ;
            }
        }
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    memset(a,0,sizeof(a)),memset(deg,0,sizeof(deg));
    memset(opt,0,sizeof(opt)),memset(::p,0,sizeof(::p));
    cnt = 0;
    for (int i=0;i<m;i++)
    {
        int cu = u[i],cv = v[i];
        a[cu][cv] = a[cv][cu] = 1;
        deg[cu] ++,deg[cv] ++;
    }
    int ans,off;
    if (k%2==1)
    {
        ans = n*(n-1)/2,off = 0;
        for (int i=1;i<=n;i++)
        {
            if (deg[i]%2!=(n-1)%2) off ++;
        }
        ans -= off / 2;
        if ((k*(k-1)/2)%2==0&&ans%2!=m%2)
        {
            if (off) ans --;
            else ans -= 3; // off wei 0 ze bu neng zhi que yi tiao bian
        }
    }
    else 
    {
        ans = n*(n-1)/2;
        off = (k*(k-1))/2;
        if (off%2==0&&ans%2!=m%2) ans --;
    }
    report(ans);
    if (k==3)
    {
        work1(n);
        return ;
    }
    else if (n<=4&&p==500) work2(n,m,ans,k,p);
}
