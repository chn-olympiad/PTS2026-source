#include"perm.h"

#include<vector>
#include<cstdio>
using namespace std;

const int nn=30004;

void init(int,int);
vector<int> perm(int);
void Clear();

//int Find(int);
//int fa[nn];

int n;
int ans[nn];

void solve1(int,int,int,int);
void solve2(int,int,int,int);

void Del(int);
int Get();
bool did[nn];
int dx,now;

void init(int qc,int qt)
{
    return;
}
vector<int> perm(int nS)
{
    if(nS==1)
    {
        vector<int> res;
        res.push_back(0);
        return res;
    }

    n=nS;

    dx=n-1;
    now=n;

//    for(int i=0;i<n;i++) fa[i]=i;

    ans[0]=query(1,n-1);
    Del(ans[0]);
//    printf("perm-OK1 n=%d\n",n);//
    solve1(0,n-1,ans[0],n);

    vector<int> res;
    for(int i=0;i<n;i++) res.push_back(ans[i]);
//    printf("ans[]=");for(int i=0;i<n;i++)printf("%d ",ans[i]);puts("");//

    Clear();

    return res;
}
void Clear()
{
    for(int i=0;i<n;i++) ans[i]=0,did[i]=0;
    n=0,dx=0,now=0;
    return;
}

void solve1(int l,int r,int x,int op)
{
    if(l==r) return;
//    printf("solve1-OK1 l=%d,r=%d,x=%d\n",l,r,x);//

    int jie1=query(l,r-1);
    int jie2=now;

    if(jie1<op) ans[r]=jie1;
    else ans[r]=Get();
    Del(ans[r]);

    if(ans[l]<ans[r])
    {
        solve1(l,r-1,ans[l],jie1);
    }
    else
    {
        solve2(l+1,r,ans[r],jie2);
    }

    return;
}
void solve2(int l,int r,int x,int op)
{
    if(l==r) return;
//    printf("solve2-OK1 l=%d,r=%d,x=%d\n",l,r,x);//

    int jie1=query(l+1,r);
    int jie2=now;

    if(jie1<op) ans[l]=jie1;
    else ans[l]=Get();
    Del(ans[l]);

    if(ans[r]<ans[l])
    {
        solve2(l+1,r,ans[r],jie1);
    }
    else
    {
        solve1(l,r-1,ans[l],jie2);
    }

    return;
}

void Del(int x)
{
    if(x<now) now=x;
    did[x]=1;
    return;
}
int Get()
{
    while(did[dx]) dx--;
    return dx;
}

//int Find(int x)
//{
//    if(fa[x]==x) return x;
//    return fa[x]=Find(fa[x]);
//}
