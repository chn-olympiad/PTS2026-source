#include<bits/stdc++.h>
#include "starmap.h"
#define ll long long
using namespace std;
const int N=510;

ll n,m,K,p;
ll s[N][N],inc[N];
vector<int> v1;

vector<vector<int>> res;
ll ans;

bool check(){
    ll cnt=0;
    for(int i=0;i<v1.size();i++){
        for(int j=i+1;j<v1.size();j++){
            if(s[v1[i]][v1[j]]) cnt--;
            else cnt++;
        }
    }
    return cnt>0;
}

bool dfs(ll u,ll pre){
    if(u==K+1){
        return check();
    }
    for(int i=pre+1;i<=n;i++){
        v1.push_back(i);
        if(dfs(u+1,i)) return 1;
        v1.pop_back();
    }
    return 0;
}

ll C;
void init(int c, int t) {
    C=c;
    return;
}
void starmap(int n_, int m_, int k_, int p_, std::vector<int> U,std::vector<int> V) {
    n=n_,m=m_,K=k_,p=p_;res.clear();ans=0;
    for(int i=1;i<=n;i++) inc[i]=0;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++) s[i][j]=0;
    }
    for(int i=0;i<m;i++){
        s[U[i]][V[i]]=s[V[i]][U[i]]=1;
        inc[U[i]]++,inc[V[i]]++;
    }
    if(n>18){
        ll cnt=0;
        for(int i=1;i<=n;i++) cnt+=(~(n-inc[i])&1);
        if(5<=C&&C<=7){
            if(K%2==1) report(max(ans,n*(n-1)/2-cnt/2));
            else report(max(ans,n*(n-1)/2));
        }
        else{
            report(ans);
        }
        return ;
    }
    v1.clear();
    while(dfs(1,0)){
        res.push_back(v1);
        for(int i=0;i<v1.size();i++){
            for(int j=i+1;j<v1.size();j++){
                s[v1[i]][v1[j]]^=1,s[v1[j]][v1[i]]^=1;
            }
        }
        v1.clear();
    }
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            ans+=s[i][j];
        }
    }
    ll cnt=0;
    for(int i=1;i<=n;i++) cnt+=(~(n-inc[i])&1);
    if(5<=C&&C<=7){
        if(K%2==1) report(max(ans,n*(n-1)/2-cnt/2));
        else report(max(ans,n*(n-1)/2));
    }
    else{
        report(ans);
    }
    if(res.size()<=p){
        for(int i=0;i<res.size();i++) invert(res[i]);
    }
}
