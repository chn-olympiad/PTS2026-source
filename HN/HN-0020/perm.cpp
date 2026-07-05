#include "perm.h"
#include <bits/stdc++.h>
#define ll int
#define pll pair<ll,ll>
#define fs first
#define sc second
#define all(v) v.begin(),v.end()
#define pb push_back
#define ppb pop_back
using namespace std;
void MAX(ll &x,ll y){x=x>y?x:y;}
void MIN(ll &x,ll y){x=x<y?x:y;}
const ll N=3e4+5;
void init(ll C,ll T){}
ll pl[N],pr[N];
vector<ll> perm(ll n)
{
    ll l=0,r=n-1,x=n-1,lst=-1;
    vector<ll> a(n,-1);
    while(l<r)
    {
        if(!lst)
        {
            if((a[l]==-1||a[l]>x)&&(a[l]=query(l+1,r))==x+1)
                l++,lst=0;
            else if((a[r]==-1||a[r]>x)&&(a[r]=query(l,r-1))==x+1)
                r--,lst=1;
            else lst=-1;
        }
        else
        {
            if((a[r]==-1||a[r]>x)&&(a[r]=query(l,r-1))==x+1)
                r--,lst=1;
            else if((a[l]==-1||a[l]>x)&&(a[l]=query(l+1,r))==x+1)
                l++,lst=0;
            else lst=-1;
        }
        if(lst==-1)
        {
            pl[x]=l,pr[x]=r;
            if(a[l]==x) l++,x--,lst=0;
            else if(a[r]==x) r--,x--,lst=1;
            else
            {
                while(x>=max(a[l],a[r]))
                    pl[x]=l,pr[x]=r,x--;
                if(a[l]>a[r]) l++,lst=0;
                else r--,lst=1;
            }
        }
    }
    a[pl[0]=pr[0]=l]=0;
    stack<ll> st;
    for(ll i=1;i<n;i++)
    {
        if(pl[i]<pl[i-1])
        {
            a[pl[i]]=i;
            for(ll j=pl[i]+1;j<pl[i-1];j++)
                st.push(j);
        }
        else if(pr[i]>pr[i-1])
        {
            a[pr[i]]=i;
            for(ll j=pr[i-1]+1;j<pr[i];j++)
                st.push(j);
        }
        else a[st.top()]=i,st.pop();
    }
    return a;
}