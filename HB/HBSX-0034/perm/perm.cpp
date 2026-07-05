#include <bits/stdc++.h>
#include "perm.h"
#define pii pair<int,int>
#define f first
#define s second

using namespace std;

struct NODE_t{
    int L,R,v;
    bool operator < (const struct NODE_t &other)const{return L<other.L;}
};
void init(int c,int T)
{
    return;
}
set <pii> s;

vector <int> perm(int n)
{
    s.clear();
    int p0=-1,L=0,R=n-1;
    while(L<=R)  // Find 0 
    { 
        int mid=L+R>>1;
        if(query(L,mid)>0)p0=mid,R=mid-1;
        else L=mid+1;
    }
    vector <int> ans(n);
    vector <NODE_t> e;
    ans[p0]=1;
    L=p0,R=p0;
    for(int i=1;i<n;i++)
    {
        if(query(L,R)>i)
        {
            e.push_back({L,R,i+1});
            continue;
        }
        if(R<n-1&&query(L,n-1)>i)   // if the answer exist at the right 
        {
            int ql=R+1,qr=n-1,res=-1;
            while(ql<=qr)
            {
                int mid=ql+qr>>1;
                if(query(L,mid)>i)res=mid,qr=mid-1;
                else ql=mid+1;
            }
            if(res!=-1)
            {
                ans[res]=i+1;
                R=res;
                continue;
            }
        }
        if(L>0)
        {
            int ql=0,qr=L-1,res=-1;
            while(ql<=qr)
            {
                int mid=ql+qr>>1;
                if(query(mid,R)>i)res=mid,ql=mid+1;
                else qr=mid-1;
            }
            if(res!=-1)
            {
                ans[res]=i+1;
                L=res;
                continue;
            }
        }
    }
    sort(e.begin(),e.end());
    int it=0;
    for(int i=0;i<n;i++)
    {
        while(it<e.size()&&e[it].L==i)s.insert({e[it].R,e[it].v}),it++;
        if(ans[i])continue;
        ans[i]=s.begin()->s;
        s.erase(s.begin());
    }
    for(int i=0;i<n;i++)ans[i]--;
    return ans;
}