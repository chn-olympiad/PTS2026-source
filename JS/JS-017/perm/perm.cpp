#include "perm.h"
#include <bits/stdc++.h>
#define ll long long
using namespace std;

void init(int c, int t) {
    return;
}

unordered_map<ll,ll> vis[30005];
ll ans[30005],lb[30005],rb[30005],vv[30005],Q[30005],N;
ll Query(ll l,ll r){
    if (l==0&&r==N-1)return N;
    if (vis[l].count(r))return vis[l][r];
    return vis[l][r]=query(l,r);
}

std::vector<int> perm(int n) {
    N=n;
    for (ll i=0;i<n;i++)vis[i].clear(),vv[i]=0,ans[i]=-1,lb[i]=0,rb[i]=n-1;
    /*ll l=-1,r=n;
    while (l+1<r){
        ll mid=(l+r)>>1;
        if (Query(0,mid)!=0)r=mid;
        else l=mid;
    }*/
    ll p0=0;
    ll ls=0;
    for (ll i=n-1;i>=0;i--){
        Q[i]=Query(0,i);
        if (!Q[i]){
            p0=i+1;ans[i+1]=0;
            break;
        }
        /*
        ll nw=Query(0,i);
        if (nw!=ls){
            for (ll j=ls;j<nw;j++)rb[j]=i;
            ans[i]=ls;
        }
        ls=nw;*/
    }
    ls=Q[p0];
    for (ll i=p0+1;i<n;i++){
        if (Q[i]!=ls){
            for (ll j=ls;j<Q[i];j++)rb[j]=i;
            ans[i]=ls;
        }
        ls=Q[i];
    }
    ls=0;
    for (ll i=p0;i>=0;i--){
        ll nw=Query(i,n-1);
        if (nw!=ls){
            for (ll j=ls;j<nw;j++)lb[j]=i;
            ans[i]=ls;
        }
        ls=nw;
    }
    set<ll> st;
    for (ll i=0;i<n;i++)if (ans[i]!=-1)vv[ans[i]]=1;else st.insert(i);
    for (ll i=0;i<n;i++){
        if (!vv[i]){
            //cout<<"??"<<i<<":"<<lb[i]<<","<<rb[i]<<"\n";
            auto ps=st.lower_bound(lb[i]);
            ans[*ps]=i;st.erase(ps);
        }
    }
    vector<int> A;
    for (ll i=0;i<n;i++){
        //cout<< ans[i]<<" ";
        A.push_back(ans[i]);
    }
    //cout<<"\n";
    return A;
}

