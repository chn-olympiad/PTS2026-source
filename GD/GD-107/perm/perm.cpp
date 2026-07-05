#include "perm.h"
#include<bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
#define fr(i,a,b) for(int i=a;i<=b;++i)
#define fd(i,a,b) for(int i=a;i>=b;--i)
using namespace std;
using ll=long long;
using ull=unsigned ll;
using ld=long double;
using pii=pair<int,int>;
template<typename T>
void chmax(T &x,T y){x=x>y?x:y;}
template<typename T>
void chmin(T &x,T y){x=x<y?x:y;}
constexpr int N=3e4;
int fa[N+5];
int getfa(int x)
{
    if(fa[x]==x) return x;
    return fa[x]=getfa(fa[x]);
}
void un(int x)
{
    int u=getfa(x),v=getfa(x+1);
    fa[u]=v;
}
int tag;
void init(int c, int t)
{
    tag=c;
}
mt19937 rnd(114514);
std::vector<int> perm(int n)
{
    fr(i,0,n) fa[i]=i;
    vector<int>ans(n);
    int l=0,r=n-1,res=-1;
    if(tag==9||tag==10) res=0;
    else
    {
        while(l<=r)
        {
            int mid=(l+r)>>1;
            if(query(0,mid)>0) res=mid,r=mid-1;
            else l=mid+1;
        }
    }
    int L,R,val=1;
    L=R=res;
    ans[res]=0;
    un(res);
    fr(i,1,n-1)
    {
        if(tag==11||tag==12)
        {
            if(R==n-1||(L&&query(L-1,R)>i))
            {
                --L;
                ans[L]=i;
                un(L);
            }
            else
            {
                ++R;
                ans[R]=i;
                un(R);
            }
            continue;
        }
        if(val>i)
        {
            res=getfa(L);
            ans[res]=i;
            un(res);
            continue;
        }
        if(R==n-1||(L&&query(0,R)>i))
        {
            --L;
            while((val=query(L,R))<=i) --L;
            ans[L]=i;
            un(L);
        }
        else
        {
            ++R;
            while((val=query(L,R))<=i) ++R;
            ans[R]=i;
            un(R);
        }
    }
    return ans;
}