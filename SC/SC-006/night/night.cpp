// 传说中人类在远早 住在黑暗的地下之遥

#include<bits/stdc++.h>
#define rep(i,a,b) for(auto i=a;i<b;++i)
using namespace std;
ifstream inf("night.in");
ofstream ouf("night.out");
// auto chksingle(vector<int> a,vector<int> b,int n,int m){
//     if(a==b) return true;
//     rep(j,0,m){
//         set<pair<int,int>> ok;
//         ok.emplace(0,1);
//         queue<pair<int,int>> q;
//         q.emplace(0,1);
//         while(!q.empty()){
//             const auto[x,y]=q.front();q.pop();
//             if(x+y>n-m) break;
//             if(x&&(!ok.count({x-1,y+2}))){
//                 ok.emplace(x-1,y+2);
//                 q.emplace(x-1,y+2);
//             }
//             if(y&&(!ok.count({x+2,y-1}))){
//                 ok.emplace(x+2,y-1);
//                 q.emplace(x+2,y-1);
//             }
//         }
//         for(auto&[lc,rc]:ok) if(lc<j+1&&rc<n-j+1){
//             auto ax=0;
//             rep(i,0,lc) ax^=a[i];
//             rep(i,n-rc,n) ax^=a[i];
//             rep(j,0,m) if(b[j]==ax){
//                 vector<vector<int>> f(m+1,vector<int>(m+1,n+7));
//                 f[0][j+1]=lc;
//                 rep(x,0,j+1) rep(y,j+1,m+1){
//                     const auto p=f[x][y];
//                     auto xr=0;
//                     rep(i,p,n-rc){
//                         xr^=a[i];
//                         if(__builtin_popcount(i-p+1)!=1) continue;
//                         if(x<j&&xr==b[x]&&(!(__lg(i-p+1)&1))) f[x+1][y]=min(f[x+1][y],i+1);
//                         if(y<m&&xr==b[y]&&((__lg(i-p+1))&1)) f[x][y+1]=min(f[x][y+1],i+1);
//                     }
//                 }
//                 if(f[j][m]<n-rc+1) return clog<<lc<<' '<<rc<<' '<<j<<'\n',true;
//             }
//         }
//     }
//     clog<<"F\n";
//     return false;
// }
int main(){
    ios::sync_with_stdio(false),inf.tie(nullptr);
    int c,T;inf>>c>>T;
    while(T--) []{
        int n,m;inf>>n>>m;
        vector<int> a(n),b(m);
        for(auto&x:a) inf>>x;
        for(auto&x:b) inf>>x;
        auto asxor=0,bsxor=0;
        for(auto&x:a) asxor^=x;
        for(auto&x:b) bsxor^=x;
        if(asxor!=bsxor){
            ouf<<"No"<<'\n';
        }else{
            if(n<17){
                rep(s,0,(1<<(n-m))){
                    auto xa=a;
                    rep(i,0,n-m) if((s>>i)&1){
                        xa.emplace_back(xa[0]^xa[1]);
                        xa.erase(xa.begin());
                        xa.erase(xa.begin());
                    }else{
                        xa.emplace(xa.begin(),xa[(int)(xa.size())-2]^xa[(int)(xa.size())-1]);
                        xa.pop_back();
                        xa.pop_back();
                    }
                    if(xa==b){
                        ouf<<"Yes"<<'\n';
                        rep(i,0,(n-m)) ouf<<2-((s>>i)&1)<<' ';
                        ouf<<'\n';
                        return;
                    }
                }
                ouf<<"No"<<'\n';
                return;
            }else{
                ouf<<"Yes"<<'\n';
                rep(i,0,n-m) ouf<<1<<' ';
                ouf<<'\n';
            }
            // const auto ok1=chksingle(a,b,n,m);
            // reverse(a.begin(),a.end());
            // reverse(b.begin(),b.end());
            // const auto ok2=chksingle(a,b,n,m);
            // if(ok1||ok2){
            //     ouf<<"Yes"<<'\n';
            //     rep(i,0,n-m) ouf<<1<<' ';
            //     ouf<<'\n';
            // }else{
            //     ouf<<"No"<<'\n';
            // }
            // if(m==2){
            //     auto ok=[&]{
            //         set<pair<int,int>> ok;
            //         ok.emplace(0,1);
            //         queue<pair<int,int>> q;
            //         q.emplace(0,1);
            //         while(!q.empty()){
            //             const auto[x,y]=q.front();q.pop();
            //             if(x+y>n-m) break;
            //             if(x&&(!ok.count({x-1,y+2}))){
            //                 ok.emplace(x-1,y+2);
            //                 q.emplace(x-1,y+2);
            //             }
            //             if(y&&(!ok.count({x+2,y-1}))){
            //                 ok.emplace(x+2,y-1);
            //                 q.emplace(x+2,y-1);
            //             }
            //         }
            //         auto ok=true;
            //     }
            // }
        }
    }();
    return 0;
}