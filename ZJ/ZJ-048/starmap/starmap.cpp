#include "starmap.h"
#include<bits/stdc++.h>
#define For(i,j,k) for(int i=(j);i<=(k);i++)
#define ForD(i,j,k) for(int i=(j);i>=(k);i--)
#define ll long long
#define endl '\n'
using namespace std;
bool Mbe;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    report(n*(n-1)/2);
}
// const int inf=1e9;
// int dis[10000000];
// int n,k;
// int arr[1000];
// int len=0;
// int trans[10000000];
// void dfs(int p){
//     if(p==k){
//         int S=0;
//         For(i,1,k) For(j,i+1,k){
//             int u=arr[i]-1,v=arr[j]-1;
//             if(u<v) swap(u,v);
//             S^=(1<<(u*(u-1)/2+v));
//         }
//         trans[++len]=S;
//         return;
//     }
//     For(i,arr[p]+1,n){
//         arr[p+1]=i;
//         dfs(p+1);
//     }
// }
// void solve(){
//     cin>>n>>k;
//     arr[0]=0;
//     dfs(0);
//     int m=n*(n-1)/2;
//     queue<int> Q;
//     Q.push(0);
//     For(S,0,(1<<m)-1){
//         dis[S]=inf;
//     }
//     dis[0]=0;
//     while(!Q.empty()){
//         int S=Q.front(); Q.pop();
//         For(i,1,len){
//             int T=trans[i];
//             if(dis[S^T]>dis[S]+1){
//                 dis[S^T]=dis[S]+1;
//                 Q.push(S^T);
//             }
//         }
//     }
//     For(S,0,(1<<m)-1) if(dis[S]!=inf){
//         if(__builtin_popcount(S)==1) cerr<<S<<' '<<dis[S]<<endl;
//         // cerr<<S<<endl;
//     }
// }
// bool Med;
// signed main(){
//     fprintf(stderr,"%.3lf MB\n",(&Mbe-&Med)/1048576.0);
//     ios::sync_with_stdio(false); cin.tie(0),cout.tie(0);
//     int _=1;
//     // cin>>_;
//     while(_--) solve();
//     cerr<<1e3*clock()/CLOCKS_PER_SEC<<" ms\n";
//     return 0;
// }