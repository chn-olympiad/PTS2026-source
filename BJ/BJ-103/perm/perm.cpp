#include<bits/stdc++.h>
#include "perm.h"
#define rep(i,n) for(int i=1;i<=n;++i)
#define reb(i,n) for(int i=0;i<n;++i)
#define lob(i,n) for(int i=n;~i;--i)
#define pii pair<int,int>
#define X first
#define Y second
#define hh(i,a,b) for(int i=a;i<=b;++i)
#define pb push_back
#define prq priority_queue
using namespace std;
const int N=30007;
double Time(){
    return 1.*clock()/CLOCKS_PER_SEC;
}
map<pii,int>mp;
void init(int c, int t) {
    return;
}
int pos0,n,pr[N];
int ask(int l,int r){
    if(l==0&&r==n-1)return n;
    if(l==r&&n!=2){
        if(l==pos0)return 1;
        return 0;
    }
    if(mp.find({l,r})!=mp.end())return mp[{l,r}];
    int k=query(l,r);
    return mp[{l,r}]=k;
}
vector<pii>req;
prq<int,vector<int>,greater<int> >q;
std::vector<int> perm(int nn) {
    // while(1);
    mp.clear();req.clear();
    n=nn;
    vector<int>ans(n),vis(n);
    vis[0]=1;
    pos0=0;
    lob(i,n-1){
        pr[i]=ask(0,i);
        if(!pr[i]){pos0=i+1;break;}
    }
    hh(i,pos0+1,n-1){
        int las=pr[i-1],now=pr[i];
        if(las==now)req.pb({now,i});
        else{
            // while(las<0||las>=n);
            // assert(las<n);
            ans[i]=las,vis[las]=1;
        }
    }
    int las=ask(pos0,n-1);
    // cout<<"^ "<<pos0<<"\n";
    lob(i,pos0-1){
        int now=ask(i,n-1);
        if(las==now){
            // cout<<"WTF "<<i<<"\n";
            req.pb({now,i});
        }
        else{
            // cout<<"WTF "<<i<<"\n";
            ans[i]=las,vis[las]=1;
        }
        las=now;
    }
    reb(i,n)if(!vis[i])q.push(i);//,cout<<"IST "<<i<<"\n";
    sort(req.begin(),req.end());
    // for(int v:ans)cout<<"% "<<v<<"\n";
    // cout<<"** "<<req.size()<<"\n";
    for(pii tmp:req){
        // assert(q.size());
        // while(!q.size());
        ans[tmp.Y]=q.top();q.pop();
    }
    // cout<<"ORZ\n";
    // for(int v:ans)cout<<v<<" ";cout<<"\n";
    return ans;
}
/*
int solve(){
    int m=30000,q=30015;
    cout<<1-sqrt(107-100)/50<<'\n';
    // cout<<0.75-sqrt(q-30015)/700;
    cout<<1-7.*(q-m)/5./(5*q-149991);
    return 0;
}
main(){
    // FILE("txt");
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int T=1;
    // cin>>T;
    while(T--)solve();
    // cerr << Time() << "\n";
    return 0;
}
*/