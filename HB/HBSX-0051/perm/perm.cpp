#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
const int N = 3e4+10;
int a[N],b[N];

struct BIT
{
    int t[N];
    void init() {memset(t,0,sizeof(t));}
    inline int lowbit(int x) {return x&(-x);}
    inline void add(int x)
    {
        x++;
        for(int i=x;i<=30001;i+=lowbit(i))
        {
            t[i]++;
        }
    }
    inline int query(int x)
    {
        x++;
        int ret=0;
        for(int i=x;i;i-=lowbit(i))
        {
            ret += t[i];
        }
        return ret;
    }
    int get_id(int l,int r)
    {
        int lst = query(l);
        int L = l+1,R = r-1,ret = l+1;
        while(L <= R)
        {
            int now = L+R>>1;
            int sum = query(now)-lst;
            if(now - l == sum)
            {
                L = now+1;
            }
            else
            {
                ret = now;
                R = now-1;
            }
        }
        return ret;
    }
}t;

void init(int c,int t)
{
    return;
}

vector<int> perm(int n)
{
    t.init();
    vector<int> ret(n,-1);
    memset(a,-1,sizeof(a));
    memset(b,-1,sizeof(b));
    int l=0,r=n-1,id0=0;
    for(int i=0;i<n;i++)
    {
        id0 = i;
        if(i == n-1) break;
        if(a[i] == -1)
        {
            a[i] = query(i+1,n-1);
            if(a[i] == 0) break;
        }
    }
    for(int i=id0+1;i<n;i++)
    {
        if(b[i] == -1)
        {
            b[i] = query(0,i-1);
        }
    }
    a[id0] = b[id0] = 0;
    l = id0,r = id0;
    for(int x=0;x<n;x++)
    {
        int lst=-1;
        while(l >= 0 && a[l] == x)
        {
            lst = l--;
        }
        while(r < n && b[r] == x)
        {
            lst = r++;
        }
        if(lst != -1) 
        {
            ret[lst] = x;
            t.add(lst);
        }
        else
        {
            int lstid = t.get_id(l,r);
            ret[lstid] = x;
            t.add(lstid);
        }
    }
    return ret;
}