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

const int N=5e3+10,inf=1e18;

int C;
int n,m,len,cost[N],goal;
int f[N];
string g[N];
string add[N];
bool flag;
string s,t;

inline bool check(){
    bool flag=false;
    for(int i(0);i+n-1<=len;++i){
        string tmp="";
        for(int j(i);j<=i+n-1;++j){
            tmp+=t[j];
        }
        if(s==tmp){
            flag=true;
            break;
        }
    }
    if(!flag){
        return false;
    }
    int cnt=0;
    for(int l(0);l<len;++l){
        for(int r(l);r<len;++r){
            string tmp="";
            for(int i(l);i<=r;++i){
                tmp+=t[i];
            }
            if(tmp<s){
                cnt++;
            }
        }
    }
    return cnt==m;
}

inline void dfs(int u){
    if(u==len){
        if(check()){
            for(int i(0);i<len;++i){
                cout<<t[i];
            }
            cout<<'\n';
            flag=true;
        }
        return;
    }
    if(flag){
        return;
    }
    t[u]='0';
    dfs(u+1);
    t[u]='1';
    dfs(u+1);
}

inline int calc(int len){
    int res=0;
    for(int i(1);i<n;++i){
        if(i>len){
            break;
        }
        res+=len-i+1;
    }
    return res;
}

inline void init(){
    for(int i(1);i<N;++i){
        cost[i]=0;
        add[i]="";
    }
    for(int i(1);i<N;++i){
        int id=calc(i);
        if(id>m){
            break;
        }
        if(id==m){
            goal=i;
            return;
        }
        cost[id]=i+1;
        add[id]="1";
        for(int j(1);j<=i;++j){
            add[id]+='0';
        }
        
    }
}

inline void sol(){
    flag=false;
    cin>>n>>m;
    cin>>s;
    if(C<4){
        flag=false;
        for(len=n;len<=15;++len){
            dfs(0);
            if(flag){
                return;
            }
        }
        cout<<"Impossible\n";
        return;
    }
    else if(C>3&&C<7){
        goal=0;
        init();
        if(goal){
            if(goal<n){
                cout<<"Impossible\n";
                return;
            }
            for(int i(1);i<=goal;++i){
                cout<<'0';
            }
            cout<<'\n';
            return;
        }
        int st=calc(n);
        if(st>m){
            cout<<"Impossible\n";
            return;
        }
        for(int i(0);i<=m;++i){
            f[i]=inf;
            g[i]="";
        }
        f[st]=n;
        for(int i(1);i<=n;++i){
            g[st]+='0';
        }
        for(int i(1);i<=m;++i){
            if(cost[i]==0){
                continue;
            }
            for(int j(st);j+i<=m;++j){
                if(f[j+i]>f[j]+cost[i]){
                    f[j+i]=f[j]+cost[i];
                    g[j+i]=g[j]+add[i];
                }
            }
        }
        if(f[m]!=inf){
            cout<<g[m]<<'\n';
        }
        else{
            cout<<"Impossible\n";
        }
    }
}

signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>C;
    int T;
    // T=1;
    cin>>T;
    // init();
    while(T--){
        sol();
    }
    return 0;
}