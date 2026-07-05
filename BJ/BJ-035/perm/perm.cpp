#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
int a[N],mp[N],qz[N],hz[N];
vector<int> v,hv,ans;
int c;
void init(int qwqc,int t)
{
    c=qwqc;
}
vector<int> perm(int n)
{
    for(int i=0;i<n;i++)a[i]=-1,mp[i]=-1;
    if(c==9||c==10)
    {
        v.clear();
        hv.clear();
        ans.clear();
        int x,nw=1,lst=0;
        a[0]=0;
        mp[0]=1;
        for(int i=1;i<n;i++)
        {
            x=query(0,i);
            if(x>nw)
            {
                a[i]=nw;
                mp[nw]=1;
                nw=x;
                for(int j=lst+1;j<i;j++)v.push_back(j);
                lst=i;
            }
        }
        for(int i=0;i<n;i++)if(mp[i]==-1)hv.push_back(i);
        for(int i=0;i<v.size();i++)a[v[i]]=hv[i];
        for(int i=0;i<n;i++)ans.push_back(a[i]);
        return ans;
    }
    else
    {
        v.clear();
        hv.clear();
        ans.clear();
        for(int i=0;i<n;i++)a[i]=-1,mp[i]=-1,qz[i]=hz[i]=-1;
        int x,nw=1,l,r,fl,fr,op;
        for(int i=0;i<n;i++)
        {
            x=query(0,i);
            qz[i]=x;
            if(x>0)
            {
                l=i;
                r=i;
                a[i]=0;
                mp[0]=1;
                break;
            }
        }
        fl=l;
        fr=r;
        while(r-l+1<n-1)
        {
            op=0;
            if(qz[r]!=-1)
            {
                if(qz[r]>nw)op=-1;
                else op=1;
            }
            else if(hz[l]!=-1)
            {
                if(hz[l]>nw)op=1;
                else op=-1;
            }
            else
            {
                x=query(0,r);
                qz[r]=x;
                if(x>nw)op=-1;
                else op=1;
            }
            if(op==-1)
            {
                while(r-l+1<n-1)
                {
                    l--;
                    x=query(l,r);
                    if(x>nw)
                    {
                        a[l]=nw;
                        mp[nw]=1;
                        nw=x;
                        for(int i=l+1;i<fl;i++)v.push_back(i);
                        fl=l;
                        break;
                    }
                }
            }
            else if(op==1)
            {
                while(r-l+1<n-1)
                {
                    r++;
                    x=query(l,r);
                    if(x>nw)
                    {
                        a[r]=nw;
                        mp[nw]=1;
                        nw=x;
                        for(int i=fr+1;i<r;i++)v.push_back(i);
                        fr=r;
                        break;
                    }
                }
            }
        }
        if(l>0)
        {
            for(int i=1;i<fl;i++)v.push_back(i);
            a[0]=nw;
            mp[nw]=1;
        }
        else if(r<n-1)
        {
            for(int i=fr+1;i<n-1;i++)v.push_back(i);
            a[n-1]=nw;
            mp[nw]=1;
        }
        for(int i=0;i<n;i++)if(mp[i]==-1)hv.push_back(i);
        for(int i=0;i<v.size();i++)a[v[i]]=hv[i];
        for(int i=0;i<n;i++)ans.push_back(a[i]);
        return ans;
    }
}
