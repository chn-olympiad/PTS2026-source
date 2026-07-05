#include "perm.h"
#include<bits/stdc++.h>
#define For(i,j,k) for(int i=(j);i<=(k);i++)
#define ForD(i,j,k) for(int i=(j);i>=(k);i--)
#define ll long long
#define endl '\n'
using namespace std;
bool Mbe;
const int N=3e4+5;
int n;
void init(int c, int t) {
    return;
}
int calc0(int p){
    if(p<n-1) return query(p+1,n-1);
    return 0;
}
int calc1(int p){
    if(p>0) return query(0,p-1);
    return 0;
}
int pre[N],suf[N];
int ans[N],vis[N];
#define pb emplace_back
int Cnt=0;
std::vector<int> perm(int n) {
    ::n=n;
    For(i,0,n-1) pre[i]=suf[i]=0;
    For(i,0,n-1) vis[i]=ans[i]=-1;
    int pos=0;
    For(i,0,n-1){
        pre[i]=calc0(i);
        pos=i;
        if(pre[i]==0) break;
    }
    ForD(i,n-1,pos+1){
        suf[i]=calc1(i);
    }
    suf[pos]=0;
    For(i,0,n-1){
        if(i==0||pre[i]!=pre[i-1]){
            ans[i]=pre[i];
            vis[pre[i]]=i;
        }
    }
    ForD(i,n-1,0){
        if(i==n-1||suf[i]!=suf[i+1]){
            ans[i]=suf[i];
            vis[suf[i]]=i;
        }
    }
    int pt=n-1;
    ForD(i,n-1,0) if(vis[i]!=-1){
        if(vis[i]<=pos){
            int nw=vis[i]+1;
            while(nw<n&&-1==ans[nw]){
                while(vis[pt]!=-1) pt--;
                // assert(pt>i);
                ans[nw]=pt--;
                nw++;
            }
        }
        if(vis[i]>=pos){
            int nw=vis[i]-1;
            while(nw>=0&&-1==ans[nw]){
                while(vis[pt]!=-1) pt--;
                // assert(pt>i);
                ans[nw]=pt--;
                nw--;
            }
        }
    }
    // cerr<<"Case: "<<++Cnt<<endl;
    // For(i,0,n-1) cerr<<' '<<ans[i];
    // cerr<<endl;
    vector<int> Ans; Ans.clear();
    For(i,0,n-1) Ans.pb(ans[i]);
    return Ans;
}
// void solve(){

// }
// bool Med;
// signed main(){
//     fprintf(stderr,"%.3lf MB\n",(&Mbe-&Med)/1048576.0);
//     ios::sync_with_stdio(false); cin.tie(0),cout.tie(0);
//     int _=1;
//     cin>>_;
//     while(_--) solve();
//     cerr<<1e3*clock()/CLOCKS_PER_SEC<<" ms\n";
//     return 0;
// }