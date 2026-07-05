#include <iostream>
#include <cstring>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <vector>
#include <stack>
#include <set>
#include <map>
#include <unordered_map>
#include <random>
#include <time.h>
#include <iomanip>

#define pi pair<int,int>
#define fi first
#define se second

#define int long long
// #define db long double
#define db double
#define i128 __int128

using namespace std;

const int N=1e5+10;

int C;
int n,m,dep[N],f[N][21];
vector<int> g[N];

// inline void sol(){
//     return;
// }

inline void dfs(int u,int fa){
    dep[u]=dep[fa]+1;
    f[u][0]=fa;
    for(int k(1);k<=20;++k){
        f[u][k]=f[f[u][k-1]][k-1];
    }
    for(auto v:g[u]){
        if(v==fa){
            continue;
        }
        dfs(v,u);
    }
}

inline int lca(int a,int b){
    if(dep[a]<dep[b]){
        swap(a,b);
    }
    for(int k(20);k>=0;--k){
        if(dep[f[a][k]]>=dep[b]){
            a=f[a][k];
        }
    }
    if(a==b){
        return a;
    }
    for(int k(20);k>=0;--k){
        if(f[a][k]!=f[b][k]){
            a=f[a][k];
            b=f[b][k];
        }
    }
    return f[a][0];
}

inline int dis(int a,int b){
    int p=lca(a,b);
    return dep[a]+dep[b]-2*dep[p]+1;
}

inline void sol1(){
    cin>>n;
    vector<int> d(n+1,0);
    for(int i(1),a,b;i<n;++i){
        cin>>a>>b;
        d[a]++,d[b]++;
    }
    int cen=1;
    for(int i(2);i<=n;++i){
        if(d[i]==n-1){
            cen=i;
            break;
        }
    }
    cin>>m;
    while(m--){
        int a,b,tpx,tpy,r;
        cin>>a>>b>>tpx>>tpy>>r;
        if(a==cen&&b==cen){
            cout<<1<<'\n';
        }
        else if(a==cen||b==cen){
            if(b==cen){
                swap(a,b);
                swap(tpx,tpy);
            }
            if(tpx==0&&tpy==0){
                cout<<(r>=2)<<'\n';
            }
            else if(tpx==0&&tpy==1){
                cout<<1+(r>=2)<<'\n';
            }
            else if(tpx==1&&tpy==0){
                cout<<(r>=2)+1<<'\n';
            }
            else{
                cout<<2+2*(r>=2)<<'\n';
            }
        }
        else{
            if(tpx==0&&tpy==0){
                cout<<(r>=3)<<'\n';
            }
            else if(tpx==0&&tpy==1){
                cout<<1+(r>=2)+(r>=3)<<'\n';
            }
            else if(tpx==1&&tpy==0){
                cout<<1+(r>=2)+(r>=3)<<'\n';
            }
            else{
                cout<<2*(1+(r>=2)+(r>=3))+1+2*(r>=2)<<'\n';
            }
        }
    }
    return;
}

inline void sol2(){
    cin>>n;
    for(int i(1),a,b;i<n;++i){
        cin>>a>>b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    dfs(1,0);
    cin>>m;
    while(m--){
        int a,b,tpx,tpy,r;
        cin>>a>>b>>tpx>>tpy>>r;
        if(a==b){
            cout<<1<<'\n';
        }
        else if(tpx==1&&tpy==1){
            cout<<dis(a,b)<<'\n';
        }
        else if(tpx==1||tpy==1){
            cout<<1<<'\n';
        }
        else{
            cout<<0<<'\n';
        }
    }
}

signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>C;
    int T;
    T=1;
    // cin>>T;
    while(T--){
        // sol();
        if(C==1){
            sol1();
        }
        else if(C==2){
            sol2();
        }
    }
    return 0;
}