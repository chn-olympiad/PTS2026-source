#include<bits/stdc++.h>
#include "perm.h"
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define rrep(i,r,l) for(int i=r;i>=l;i--)
#define pb push_back
#define pq priority_queue
using namespace std;
typedef long long ll;
void init(int c,int t){
    return;
}
int A[60005],B[60005];
int ans[60005];
bool f[60005];
vector<int> perm(int n){
    rep(i,0,n-1){
        f[i]=true;
        A[i]=0;
        B[i]=0;
    }
    int x=n-1;
    rep(i,0,n-2){
        A[i]=query(i+1,n-1);
        if(A[i]==0){
            x=i;
            break;
        }
    }
    rep(i,1,n-1){
        if(i>x){
            B[i]=query(0,i-1);
        }
    }
    rep(i,1,n-2){
        ans[i]=-1;
    }
    ans[0]=A[0];ans[n-1]=B[n-1];
    rep(i,1,n-2){
        if(A[i]<A[i-1]){
            ans[i]=A[i];
        }
        if(B[i]<B[i+1]){
            ans[i]=B[i];
        }
    }
    pq<pair<int,int>> Q;
    rep(i,0,n-1){
        if(ans[i]==-1){
            Q.push({max(A[i],B[i]),i});
        }else{
            f[ans[i]]=false;
        }
    }
    x=n;
    while(!Q.empty()){
        int a=Q.top().first,b=Q.top().second;Q.pop();
        while(!f[x])x--;
        assert(x>a);
        ans[b]=x;
        f[x]=false;
    }
    vector<int>V;
    rep(i,0,n-1){
        V.pb(ans[i]);
    }
    return V;
}