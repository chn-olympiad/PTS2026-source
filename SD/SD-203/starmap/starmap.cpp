#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

int c;
void init(int C, int t) {
    c=C;
    return;
}
const int N=5e2+5;
bool mp[N][N];
#define pb push_back

// void report(int x){
//     cout<<x<<endl;
// }
// void invert(vector<int>vec){
//     for(int i:vec)
//         cout<<i<<" ";cout<<endl;
// }

void starmap(int n, int m, int k, int p, std::vector<int> U,std::vector<int> V) {
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            mp[i][j]=0;
    for(int i=1;i<=m;i++){
        int u=U[i-1],v=V[i-1];
        mp[u][v]=mp[v][u]=1;
    }
    vector<vector<int> >upd;
    int ans=0;
    for(int u=1;u+k<=n;u++){
        // cerr<<u<<endl;
        int cnt=0;
        for(int v=u+1;v<=n;v++)
            cnt+=mp[u][v];
        while(n-u-cnt>(k-1)/2){
            vector<int>q;q.pb(u);
            for(int i=u+1;i<=n&&q.size()<k;i++){
                if(!mp[u][i])
                    q.pb(i),cnt++;
            }if(q.size()<k){
                for(int i=u+1;i<=n&&q.size()<k;i++){
                    if(mp[u][i])
                        q.pb(i),cnt--;
                }
            }
            for(int i:q){
                for(int j:q)
                    mp[i][j]^=1;
            }
            upd.pb(q);
        }ans+=cnt;
    }int dudu=k*(k-1)/2,les=0;
    for(int i=n+1-k;i<=n;i++)
        for(int j=i+1;j<=n;j++)
            les+=mp[i][j];
    if(les*2<dudu){
        vector<int>q;
        for(int i=n+1-k;i<=n;i++)
            q.pb(i);upd.pb(q);
        ans+=dudu-les;
    }else
        ans+=les;
    report(ans);
    for(vector<int>i:upd){
        invert(i);
    }
}

// signed main(){
//     int n,m,k,p;cin>>n>>m>>k>>p;
//     vector<int>U,V;
//     for(int i=1;i<=m;i++){
//         int u,v;cin>>u>>v;
//         U.pb(u),V.pb(v);
//     }
//     starmap(n,m,k,p,U,V);
//     return 0;
// }
