#include <bits/stdc++.h>
#include "perm.h"
#define si set<int>::iterator
using namespace std;
const int N=3e4+5;

int ans[N];

int C;
void init(int c,int t)
{
    C=c;
}
vector<int> perm(int n)
{
    vector<int> otp;
    if(C>=9 && C<=10)
    {
        for(int i=0;i<n;i++)
            ans[i]=-1;
        ans[0]=0;
        int now=1,lst=1;
        for(int i=1;i<n;i++)
        {
            int f=query(0,i);
            if(f>now)
            {
                ans[i]=now;
                for(int j=now+1;j<f;j++)
                {
                    while(ans[lst]!=-1)
                        lst++;
                    ans[lst]=j;
                }
                now=f;
            }
        }
        for(int i=0;i<n;i++)
            otp.push_back(ans[i]);
        return otp;
    }

    if(C>=11 && C<=12)
    {
        int l,r,f;
        for(int i=0;i<n;i++)
        {
            f=query(0,i);
            if(f)
            {
                l=r=i;
                break;
            }
        }
        ans[l]=0;
        for(int i=1;i<f;i++)
        {
            l--;
            ans[l]=i;
        }
        for(int i=r+1;i<n;i++)
        {
            ans[i]=f;
            int now=query(0,i);
            for(int j=f+1;j<now;j++)
            {
                l--;
                ans[l]=j;
            }
            f=now;
        }
        for(int i=l-1;i>=0;i--)
            ans[i]=n-i-1;
        for(int i=0;i<n;i++)
            otp.push_back(ans[i]);
        return otp;
    }

    set<int> s;
    for(int i=0;i<n;i++)
    {
        ans[i]=-1;
        s.insert(i);
    }
    int l=0,r=n-1,p=0;
    while(l<=r)
    {
        int mid=(l+r)>>1;
        int f=query(0,mid);
        if(f)
        {
            p=mid;
            r=mid-1;
        }
        else
            l=mid+1;
    }
    ans[p]=0;
    s.erase(p);

    if(C>=13 && C<=14)
    {
        int now=1,x=p,y=p;
        while(now<n)
        {
            int val=0;
            if(query(0,y)>now)
            {
                l=0,r=x-1;
                while(l<=r)
                {
                    int mid=(l+r)>>1;
                    int f=query(mid,y);
                    if(f>now)
                    {
                        val=f;
                        x=mid;
                        l=mid+1;
                    }
                    else
                        r=mid-1;
                }
                ans[x]=now;
                s.erase(x);
            }
            else
            {
                l=y+1,r=n-1;
                while(l<=r)
                {
                    int mid=(l+r)>>1;
                    int f=query(x,mid);
                    if(f>now)
                    {
                        val=f;
                        y=mid;
                        r=mid-1;
                    }
                    else
                        l=mid+1;
                }
                ans[y]=now;
                s.erase(y);
            }
            for(int i=now+1;i<val;i++)
            {
                si it=s.upper_bound(x);
                ans[*it]=i;
                s.erase(it);
            }
            now=val;
        }
        for(int i=0;i<n;i++)
            otp.push_back(ans[i]);
        return otp;
    }

    int now=1,x=p,y=p;
    while(now<n)
    {
        int val=0;
        if(query(0,y)>now)
        {
            while(1)
            {
                x--;
                val=query(x,y);
                if(val>now)
                    break;
            }
            ans[x]=now;
            s.erase(x);
        }
        else
        {
            while(1)
            {
                y++;
                val=query(x,y);
                if(val>now)
                    break;
            }
            ans[y]=now;
            s.erase(y);
        }
        for(int i=now+1;i<val;i++)
        {
            si it=s.upper_bound(x);
            ans[*it]=i;
            s.erase(it);
        }
        now=val;
    }
    for(int i=0;i<n;i++)
        otp.push_back(ans[i]);
    return otp;
}