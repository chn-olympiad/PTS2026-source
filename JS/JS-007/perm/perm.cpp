#include<bits/stdc++.h>
#include "perm.h"
#define REP(i,a,n) for(int i=(a);i<(int)(n);++i)
#define pb push_back
#define pii pair<int,int>
#define all(v) v.begin(),v.end()
#define over(x) {cout<<(x)<<'\n';return;}
using namespace std;
void init(int c,int t){

}
vector<int>perm(int n){
    vector<int>res(n,-1),vis(n,0);
    int mn=n,mrk=0;
    for(int i=n-1;i>=1;--i){
        int x=query(0,i-1);
        if(x<mn)res[i]=x,mn=x;
        mrk=i;
        if(!x)break;
    }
    if(mrk==0)res[0]=0;
    mn=n;
    REP(i,0,mrk){
        int x=query(i+1,n-1);
        if(x<mn)mn=x,res[i]=x;
    }
    REP(i,0,n)if(res[i]!=-1)vis[res[i]]=1;
    // REP(i,0,n)cout<<res[i]<<' ';
    // cout<<endl;
    int x=0,y=mrk;
    for(int i=mrk;i>=0;--i)if(res[i]==-1){
        y=min(y,i-1);
        while(res[y]==-1)--y;
        x=max(x,res[y]);
        while(vis[x])++x;
        vis[x]=1;res[i]=x;
    }
    x=0;
    REP(i,mrk,n)if(res[i]==-1){
        while(vis[x])++x;
        vis[x]=1;res[i]=x;
    }
    // REP(i,0,n)cout<<res[i]<<' ';
    // cout<<endl;
    return res;
}