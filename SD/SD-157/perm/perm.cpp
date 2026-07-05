#include <cstdio>
#include <algorithm>
#include <iostream>
#include <cstring>
#include <string>
#include <iomanip>
#include <map>
#include <set>
#include <vector>
#include <queue>
#include <stack>
#include <cstdint>
#include <cctype>
#include <cfloat>
#include <list>
#include "perm.h"
using namespace std;
/*
Lia<-33550313
093^phi(Lia)=093^0(mod Lia)
T1 10:11
*/

void init(int c,int t);
std::vector<int> perm(int n);
int C,T;
const int maxn=3e4+10;
void init(int c,int t)
{
    C=c,T=t;
}
struct He_ft
{
    int l,r,d;//d=query(l,r)
    He_ft(int ll=0,int rr=0,int dd=0)
    {
        l=ll,r=rr,d=dd;
    }
}h[maxn];
int hcnt;
vector<int> ans;
int tans[maxn];
bool vis[maxn];
queue<int> is_nused;
void htov(int n)
{
    while(!(is_nused.empty()))
    {
        is_nused.pop();
    }
    tans[h[hcnt].l]=0;
    vis[h[hcnt].l]=1;
    int l=h[hcnt].l;
    int r=h[hcnt].r;
    int d=h[hcnt].d;
    for(int i=hcnt-1;i>=1;--i)
    {
//        printf("%d %d %d\n",l,r,d);
//        printf("%d\t",i);
//        for(int j=0;j<n;++j)
//        {
//            printf("%d ",tans[j]);
//        }
//        printf("\n");
        if(h[i].l<l)
        {
            tans[h[i].l]=d;
//            printf("%d\t",i);
//        for(int j=0;j<n;++j)
//        {
//            printf("%d ",tans[j]);
//        }
//        printf("\n");
            for(int j=h[i].l+1;j<l;++j)
            {
                is_nused.push(j);
            }
            for(int k=d+1;k<h[i].d;++k)
            {
//                if(is_nused.empty())
//                {
//                    printf("MIAO!!!!!\n");
//                    return ;
//                }
                int z=is_nused.front();
                is_nused.pop();
                tans[z]=k;
                vis[z]=1;
            }
        }
        else
        {
            tans[h[i].r]=d;
//            printf("%d\t",i);
//        for(int j=0;j<n;++j)
//        {
//            printf("%d ",tans[j]);
//        }
//        printf("\n");
            for(int j=r+1;j<h[i].r;++j)
            {
                is_nused.push(j);
            }
            for(int k=d+1;k<h[i].d;++k)
            {
//                if(is_nused.empty())
//                {
//                    printf("MIAO!!!!!\n");
//                    return ;
//                }
                int z=is_nused.front();
                is_nused.pop();
                tans[z]=k;
                vis[z]=1;
            }
        }
        l=h[i].l;
        r=h[i].r;
        d=h[i].d;
//        printf("%d\t",i);
//        for(int j=0;j<n;++j)
//        {
//            printf("%d ",tans[j]);
//        }
//        printf("\n");
    }
}
int fQuery(int l,int r)
{
    if(l<=r)return query(l,r);
    else return 0;
}
std::vector<int> perm(int n)
{
    hcnt=0;
    ans.clear();
    memset(tans,-1,sizeof(tans));
    memset(vis,0,sizeof(vis));
    int l=0,r=n-1,ld,rd;
    h[++hcnt]=He_ft(0,n-1,n);
    ld=fQuery(1,n-1);
    rd=fQuery(0,n-2);
    while(1)
    {
        if(ld>rd)
        {
            int z;
            ++l;
            do
            {
                ++l;
                z=fQuery(l,r);
            }while(z==ld);
            --l;
            h[++hcnt]=He_ft(l,r,ld);
            ld=z;

//            rd=query(l,r-1);
        }
        else
        {
            int z;
            --r;
            do
            {
                --r;
                z=fQuery(l,r);
            }while(z==rd);
            ++r;
            h[++hcnt]=He_ft(l,r,rd);
            rd=z;

//            ld=query(l+1,r);
        }
        if(l==r)break;
    }
//    for(int i=hcnt;i>=1;--i)
//    {
//        printf("%d %d %d\n",h[i].l,h[i].r,h[i].d);
//    }
//    printf("\n");
    htov(n);
    for(int i=0;i<n;++i)
    {
        ans.push_back(tans[i]);
//        printf("%d ",tans[i]);
    }
//    printf("\n");
    return ans;
}
