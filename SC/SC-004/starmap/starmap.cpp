#include <bits/stdc++.h>
#include "starmap.h"
//#include "grader.cpp"
using namespace std;
const int N = 505;
int eg[N*N][2],id[N],f[N],du[N],n,m,k,p,mx,c;
vector<int> tmp;
vector<vector<int> > ans,res;
struct Bitset
{
    vector<uint64_t> b;
    Bitset(int n) {b.resize((n + 63) >> 6, 0);}
    void clr(int n){b.resize((n + 63) >> 6, 0);}
    void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
    void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
    void rev(int x){b[x >> 6] ^= 1ull << (x & 63);}
    int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
    void operator^=(const Bitset &B) {
        for (size_t i = 0; i < b.size(); i++)
            b[i] ^= B.b[i];
    }
    int count() {
        int r = 0;
        for (size_t i = 0; i < b.size(); i++)
            r += __builtin_popcountll(b[i]);
        return r;
    }
};
vector<Bitset> B,G;
void add(int u,int v){if(u > v)swap(u,v);B[--u].set(--v);}
void rev(int u,int v){if(u > v)swap(u,v);B[--u].rev(--v);}
bool get(int u,int v){if(u > v)swap(u,v);return B[--u].ask(--v);}
void init(int c,int t){return ;}
void sol(const vector<int> &s)
{
    Bitset F(n);res.push_back(s);
    for (int i = 0; i < k; i++)F.set(s[i]-1);
    for (int i = 0; i < n; i++)if(F.ask(i))
        F.reset(i),B[i] ^= F;
}
void sol4(int a,int b,int c,int d)
{
    rev(a,b);rev(b,c);rev(c,d);rev(d,a);
    tmp.clear();
    for(int i = 1;i <= n;i++)
        if(i != a&&i != b&&i != c&&i != d&&tmp.size() < k-2)tmp.push_back(i);
    tmp.push_back(a);tmp.push_back(b);res.push_back(tmp);tmp.pop_back();tmp.pop_back();
    tmp.push_back(b);tmp.push_back(c);res.push_back(tmp);tmp.pop_back();tmp.pop_back();
    tmp.push_back(c);tmp.push_back(d);res.push_back(tmp);tmp.pop_back();tmp.pop_back();
    tmp.push_back(d);tmp.push_back(a);res.push_back(tmp);tmp.pop_back();tmp.pop_back();
    // rev(a,b);rev(b,c);rev(c,d);rev(d,a);
}
void getdu()
{
    for(int i = 1;i <= n;i++)du[i] = 0;
    for(int i = 1;i <= n;i++)for(int j = i+1;j <= n;j++)
        if(get(i,j))du[i]++,du[j]++;
}
void niubi(int x,int y)
{
    tmp.clear();
    for(int i = 1;i <= n;i++)
        if(i != x&&i != y&&tmp.size() < k-1)tmp.push_back(i);
    for(int u : tmp)rev(x,u),rev(u,y);
    tmp.push_back(x);res.push_back(tmp);tmp.pop_back();
    tmp.push_back(y);res.push_back(tmp);tmp.pop_back();
}
void solve(int tp)
{
    B = G;res.clear();getdu();
    if(tp == 1)
    {
        tmp.clear();
        for(int i = 1;i <= k;i++)tmp.push_back(i);
        sol(tmp);
        getdu();
    }
    if(~k&1)
    {
        for(int i = 1,sh = 0;i <= n;i++)if(du[i]%2==n%2)
            if(!sh)sh = i;
            else niubi(i,sh),sh = 0;
    }
    if(tp == 2)niubi(1,2);
    getdu();
    for(int i = 1;i <= n;i++)f[i] = 0,id[i] = i;
    for(int i = 1,sh = 0;i <= n;i++)if(du[i]%2==n%2)
        if(!sh)sh = i;
        else f[sh] = i,f[i] = sh,sh = 0;
    sort(id+1,id+n+1,[](int x,int y){return f[x] < f[y];});
    for(int i = 1;i <= n-3;i++)
    {
        int x = id[i],y = f[x];
        if(y&&get(x,y))
        {
            int now1 = i+1,now2 = i+1;
            if(id[now1]==y)now1++;
            while(id[now2]==id[now1]||id[now2]==y)now2++;
            sol4(y,x,id[now1],id[now2]);
        }
        for(int j = i+1,sh = 0;j <= n;j++)if(id[j] != y&&!get(x,id[j]))
            if(!sh)sh = id[j];
            else
            {
                int now = n;
                while(id[now] == sh||id[now] == id[j])now--;
                sol4(sh,x,id[j],id[now]);
                sh = 0;
            }
    }
    int sum = 0;
    for(int i = 1;i <= n;i++)sum += B[i-1].count();
    if(sum > mx)mx = sum,ans = res;
    // for(int i = 0;i < res.size();i++)sol(res[i],0);
}
void sub()
{
    getdu();res.clear();
    for(int i = 1;i <= n;i++)f[i] = 0;
    for(int i = 1,sh = 0;i <= n;i++)if(du[i]%2==n%2)
        if(!sh)sh = i;
        else f[i] = sh,f[sh] = i,sh = 0;
    for(int i = 1;i <= n;i++)
    {
        int x = f[i];
        if(x&&get(i,x))sol({i,x,i+1==x?i+2:i+1});
        for(int j = i+1,sh = 0;j <= n;j++)if(j != x&&!get(i,j))
            if(!sh)sh = j;
            else sol({i,sh,j}),sh = 0;
    }
    int sum = 0;
    for(int i = 1;i <= n;i++)sum += B[i-1].count();
    mx = sum;ans = res;
}
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v)
{
	::n = n;::m = m;::k = k;::p = p;
    B.assign(n,n);ans.clear();mx = 0;
    for(int i = 0;i < m;i++)add(u[i],v[i]);
    G = B;
    if(k == 3)
    {
        sub();
        report(mx);
        for(auto x : ans)invert(x);
        return ;
    }
    solve(0);solve(1);
    if(~k&1)solve(2);
    report(mx);
    if(ans.size() > p)ans.clear();
    for(auto x : ans)invert(x);
    // int ss = 0;
    // for(int i = 1;i <= n;i++)
    //     ss += n-1-(k&1&&~(n^du[i])&1);
    // cout << "fuck " << k << ' ' << ss/2 << endl;
}