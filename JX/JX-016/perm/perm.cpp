#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define int long long
#define ull unsigned long long
#define fir first
#define sec second
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define lowbit(x) ((x)&(-x))
int Tid;
int erfen_zero(int n)
{
    if(9<=Tid&&Tid<=10) return 0;
    int l=0,r=n-1,res=0;
    while(l<=r)
    {
        int mid=l+r>>1;
        if(query(l,mid)) r=mid-1,res=mid;
        else l=mid+1;
    }
    return res;
}
std::vector<int> solve1(int n)
{
    int zid=erfen_zero(n);           //zero-id
    int L=zid,R=zid;
    int mex=1;          //mex_in_range
    vector<int>a(n);
    queue<int>q;
    a[zid]=0;
    while(0<L||R<n-1)
    {
        if(L==0||query(0,R)==mex)       //next qi will in [R+1,n-1]
        {
            int l=R+1,r=n-1,res=R+1,tmp,nmex;
            while(l<=r)
            {
                int mid=l+r>>1;
                tmp=query(L,mid);
                if(tmp==mex) l=mid+1;
                else r=mid-1,res=mid,nmex=tmp;
            }
            a[res]=mex;
            for(int i=R+1;i<=res-1;i++) q.push(i);
            for(int i=mex+1;i<=nmex-1;i++)
            {
                a[q.front()]=i;
                q.pop();
            }
            R=res;
            mex=nmex;
        }
        else
        {
            int l=0,r=L-1,res=L-1,tmp,nmex;
            while(l<=r)
            {
                int mid=l+r>>1;
                tmp=query(mid,R);
                if(tmp==mex) r=mid-1;
                else l=mid+1,res=mid,nmex=tmp;
            }
            a[res]=mex;
            for(int i=L-1;i>=res+1;i--) q.push(i);
            for(int i=mex+1;i<=nmex-1;i++)
            {
                a[q.front()]=i;
                q.pop();
            }
            L=res;
            mex=nmex;
        }
    }
    return a;
}
std::vector<int> solve2(int n)
{
    int zid=erfen_zero(n);
    int L=zid,R=zid;
    int mex=1;
    vector<int>a(n);
    a[zid]=0;
    while(0<L||R<n-1)
    {
        if(L==0||(L>0&&query(L-1,R)==mex))
        {
            a[R+1]=mex++;
            R++;
        }
        else
        {
            a[L-1]=mex++;
            L--;
        }
    }
    return a;
}
std::vector<int> solve3(int n)
{
    int zid=erfen_zero(n);           //zero-id
    int L=zid,R=zid;
    int mex=1;          //mex_in_range
    vector<int>a(n);
    queue<int>q;
    a[zid]=0;
    while(R<n-1)
    {
        int nmex=query(0,++R);
        if(nmex>mex)
        {
            a[R]=mex;
            for(int i=mex+1;i<=nmex-1;i++)
            {
                a[q.front()]=i;
                q.pop();
            }
            mex=nmex;
        }
        else q.push(R);
    }
    return a;
}
std::vector<int> perm(int n)
{
    if(9<=Tid&&Tid<=10) return solve3(n);
    else if(11<=Tid&&Tid<=12) return solve2(n);
    else return solve1(n);
}
void init(int c,int t)
{
    Tid=c;
    return;
}
