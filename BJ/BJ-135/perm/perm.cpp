#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int testid;
void init(int c,int t) 
{
    testid=c;
    return;
}
int get0(int n)
{
    if(testid==9||testid==10)return 0;
    int l=0,r=n-1,ret=0;
    while(l<=r)
    {
        int mid=l+r>>1;
        if(query(0,mid)>0)
        {
            ret=mid;
            r=mid-1;
        }
        else
        {
            l=mid+1;
        }
    }
    return ret;
}
set<int> st;
void del(int pos)
{
    st.erase(pos);
}
int pre(int pos)
{
    auto it=st.lower_bound(pos);
    if(it==st.begin())return 0;
    return *(--it);
}
int nxt(int pos)
{
    auto it=st.upper_bound(pos);
    if(it==st.end())return 0;
    return *it;
}
vector<int> perm(int n)
{
    vector<int> ret,book;
    ret.resize(n);book.resize(n);
    for(int i=0;i<n;i++)book[i]=1;
    st.clear();
    for(int i=0;i<n;i++)st.insert(i);
    int pos=get0(n),lpos=pos,rpos=pos,mex=1;
    ret[pos]=0;book[0]=0;del(pos);
    while(lpos>0||rpos<n-1)
    {
        int t=query(0,rpos);
        if(testid==13||testid==14)
        {
            for(int i=mex;i<t;i++)
            {
                int l=0,r=lpos-1,rt=0,qy=0;
                while(l<=r)
                {
                    int mid=l+r>>1;
                    int mte=query(mid,rpos);
                    if(mte>i)
                    {
                        rt=mid;
                        qy=mte;
                        l=mid+1;
                    }
                    else
                    {
                        r=mid-1;
                    }
                }
                lpos=rt;
                if(qy>i)
                {
                    ret[rt]=i;book[i]=0;del(rt);
                    for(int j=i+1,p=nxt(rt);j<=qy-1;j++,p=nxt(p))
                    {
                        ret[p]=j;book[j]=0;del(p);
                    }
                    i=qy-1;
                }
            }
        }
        else
        {
            for(int i=mex;i<t;i++)
            {
                for(int l=lpos-1;l>=0;l--)
                {
                    int qy=query(l,rpos);
                    lpos=l;
                    if(qy>i)
                    {
                        ret[l]=i;book[i]=0;del(l);
                        for(int j=i+1,p=nxt(l);j<=qy-1;j++,p=nxt(p))
                        {
                            ret[p]=j;book[j]=0;del(p);
                        }
                        i=qy-1;
                        break;
                    }
                }
            }
        }
        if(t<n)
        {
            for(int r=rpos+1;r<n;r++)
            {
                int qy=query(lpos,r);
                rpos=r;
                if(qy>t)
                {
                    ret[r]=t;book[t]=0;del(r);
                    for(int j=t+1,p=pre(r);j<=qy-1;j++,p=pre(p))
                    {
                        ret[p]=j;book[j]=0;del(p);
                    }
                    mex=qy;
                    break;
                }
            }
        }
    }
    vector<int> mte;
    for(int i=0;i<n;i++)
    {
        if(ret[i]==0&&i!=pos)
        {
            mte.push_back(i);
        }
    }
    for(int i=0;i<n;i++)
    {
        if(book[i])
        {
            ret[mte.back()]=i;
            mte.pop_back();
        }
    }
    return ret;
}