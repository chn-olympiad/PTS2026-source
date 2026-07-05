#include "starmap.h"
#include <bits/stdc++.h>
#define rept(i,a,b) for(int i(a);i<=b;++i)
#define pert(i,a,b) for(int i(a);i>=b;--i)
#define rep(i,a,b) for(int i(a);i<b;++i)
#define per(i,a,b) for(int i(a);i>b;--i)
#define ll long long
#define ull unsigned long long
#define fi first
#define se second
#define eb emplace_back
#define umap unordered_map
#define uset unordered_set
#define mmap multimap
#define mset multiset
#define lb lower_bound
#define ub upper_bound
#define lowbit(x) ((x)&-(x))
#define ls(x) ((x)<<1)
#define rs(x) ((x)<<1|1)
using namespace std;
constexpr int N=505;
int C,T;
int deg[N];
bool f[N][N];
vector<vector<int>> ans;
void init(int c,int t){
    C=c,T=t;
    return;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    ans.clear();
    rept(i,1,n){
        rept(j,1,n) f[i][j]=false;
        deg[i]=0;
    }
    if(k==3){
        int cnt=m;
        rep(i,0,m){
            f[u[i]][v[i]]=f[v[i]][u[i]]=true;
            ++deg[u[i]],++deg[v[i]];
        }
        while(p--){
            rept(i,1,n){
                if(deg[i]>n-3) continue;
                int a=0,b=0;
                rept(j,1,n){
                    if(j==i) continue;
                    if(!f[i][j]){
                        if(!a) a=j;
                        else{
                            b=j;
                            break;
                        }
                    }
                }
                ans.eb(vector<int>{i,a,b});
                cnt+=3-f[a][b]*2;
                deg[i]+=2;
                deg[a]+=2-f[a][b]*2;
                deg[b]+=2-f[a][b]*2;;
                f[i][a]^=1,f[a][i]^=1;
                f[i][b]^=1,f[b][i]^=1;
                f[b][a]^=1,f[a][b]^=1;
                goto nxt;
            }
            break;
            nxt:;
        }
        report(cnt);
        rep(i,0,ans.size()){
            invert(ans[i]);
        }
    }else{
        rept(i,1,n) deg[i]=n-1;
        rep(i,0,m) --deg[u[i]],--deg[v[i]];
        int cnt=0;
        rept(i,1,n){
            cnt+=deg[i]&1;
        }
        report(n*(n-1)/2-cnt);
    }
}
