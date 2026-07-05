#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
#define fir fist
#define sec second
#define pii pair<int,int>
#define chmin(a,b) a=min(a,b)
#define chmax(a,b) a=max(a,b)
#define pb push_back
const int inf=0x3f3f3f3f;
const int mod=998244353;
int tid;
mt19937 rnd(1145141);
void init(int c,int t)
{
    tid=c;

}
int n,ans[30010];
vector<int>rpos;
vector<int>perm(int N)
{
    n=N;
    rpos.clear();
    for(int i=0;i<n;i++)ans[i]=-1;
    if(tid>=9&&tid<=10)
    {
        ans[0]=0;
        int lst=1;
        for(int i=1;i<n;i++)
        {
            int q=query(0,i);
            if(q>lst)
            {
                ans[i]=lst,lst++;
                while(lst<q)
                {
                    ans[rpos.back()]=lst;
                    lst++;
                    rpos.pop_back();
                }
            }
            else rpos.pb(i);
        }
        vector<int>ret;
        // for(int i=0;i<n;i++)cout<<ans[i]<<" ";
        // cout<<'\n';
        for(int i=0;i<n;i++)ret.pb(ans[i]);
        return ret;
    }
    if(tid>=11&&tid<=12)
    {
        int l=0,r=n-1,p=n-1;
        while(l<r)
        {
            int q=query(l,r-1);
            if(q==p)ans[r]=p,r--;
            else ans[l]=p,l++;
            p--;
        }
        ans[l]=0;
        vector<int>ret;
        // for(int i=0;i<n;i++)cout<<ans[i]<<" ";
        // cout<<'\n';
        for(int i=0;i<n;i++)ret.pb(ans[i]);
        return ret;
    }
    int l=0,r=n-2,p=n-1;
    while(l<=r)
    {
        int mid=l+r>>1;
        if(query(0,mid))p=mid,r=mid-1;
        else l=mid+1;
    }
    // cout<<"p="<<p<<'\n';
    l=p,r=p;
    int lst=1;
    ans[p]=0;
    while(l>0||r<n-1)
    {
        int tl=max(0,l-1),tr=min(n-1,r+1),pq;
        while(1)
        {
            pq=query(tl,tr);
            if(pq>lst)break;
            tl=max(0,tl-1);
            tr=min(n-1,tr+1);
        }
        // cout<<"..."<<tl<<" "<<tr<<" "<<pq<<endl;
        int ql,qr;
        bool op=rnd()&1;
        if(op==0)ql=query(tl,r);
        else qr=query(l,tr);
        if(op==0&&ql>lst||op==1&&qr==lst)
        {
            if(op==1)ql=query(tl,r);
            ans[tl]=lst;
            lst++;
            for(int i=tl+1;i<l;i++)if(ans[i]==-1)
            {
                if(lst<ql)ans[i]=lst,lst++;
                else rpos.pb(i);
            }
            while(lst<ql)
            {
                ans[rpos.back()]=lst;
                rpos.pop_back();
                lst++;
            }

            l=tl;
            while(r<tr&&lst<pq)
            {
                r++;
                if(lst<pq)
                {
                    int tq=(r==tr?pq:query(l,r));
                    if(tq>lst)
                    {
                        ans[r]=lst;lst++;
                        while(lst<tq)
                        {
                            ans[rpos.back()]=lst;
                            lst++;
                            rpos.pop_back();
                        }
                    }
                    else rpos.pb(r);
                }
            }
        }
        else
        {
            ans[tr]=lst;
            lst++;
            if(op==0)qr=query(l,tr);
            // cout<<".qr="<<qr<<endl;
            for(int i=tr-1;i>r;i--)if(ans[i]==-1)
            {
                if(lst<qr)ans[i]=lst,lst++;
                else rpos.pb(i);
            }
            while(lst<qr)
            {
                ans[rpos.back()]=lst;
                rpos.pop_back();
                lst++;
            }

            r=tr;
            while(l>tl&&lst<pq)
            {
                l--;
                if(lst<pq)
                {
                    int tq=(l==tl?pq:query(l,r));
                    if(tq>lst)
                    {
                        ans[l]=lst;lst++;
                        while(lst<tq)
                        {
                            ans[rpos.back()]=lst;
                            lst++;
                            rpos.pop_back();
                        }
                    }
                    else rpos.pb(l);
                }
                else rpos.pb(l);
            }
        }
        // for(auto x:rpos)cout<<" "<<x;
        // cout<<endl;
    }
    while(l>0)
    {
        l--;
        int pq=query(l,r);
        if(pq>lst)
        {
            ans[l]=lst;
            lst++;
            while(lst<pq)
            {
                ans[rpos.back()]=lst;
                lst++;
                rpos.pop_back();
            }
        }
        else rpos.pb(l);
    }
    while(r<n-1)
    {
        r++;
        int pq=query(l,r);
        if(pq>lst)
        {
            ans[r]=lst;
            lst++;
            while(lst<pq)
            {
                ans[rpos.back()]=lst;
                lst++;
                rpos.pop_back();
            }
        }
        else rpos.pb(r);
    }
    vector<int>ret;
    // for(int i=0;i<n;i++)cout<<ans[i]<<" ";
    // cout<<'\n';
    for(int i=0;i<n;i++)ret.pb(ans[i]);
    return ret;
}