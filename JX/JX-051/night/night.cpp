#include <iostream>
#include <cstring>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <vector>
#include <queue>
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

const int N=5e3+10;

int C;
int n,m,a[N],b[N],t[N];
bool flag;

inline bool check(){
    deque<int> q;
    for(int i(1);i<=n;++i){
        q.push_back(a[i]);
    }
    for(int i(1);i<=n-m;++i){
        if(t[i]==1){
            int x=q.front();
            q.pop_front();
            int y=q.front();
            q.pop_front();
            q.push_back(x^y);
        }
        else{
            int x=q.back();
            q.pop_back();
            int y=q.back();
            q.pop_back();
            q.push_front(x^y);
        }
    }
    for(int i(1);i<=m;++i){
        if(b[i]!=q.front()){
            while(!q.empty()){
                q.pop_back();
            }
            return false;
        }
        q.pop_front();
    }
    return true;
}

inline void dfs(int u){
    if(u==n-m+1){
        if(check()){
            cout<<"Yes\n";
            for(int i(1);i<=n-m;++i){
                cout<<t[i]<<' ';
            }
            cout<<'\n';
            flag=true;
        }
        return;
    }
    if(flag){
        return;
    }
    t[u]=1;
    dfs(u+1);
    t[u]=2;
    dfs(u+1);
}

inline void sol(){
    flag=false;
    cin>>n>>m;
    for(int i(1);i<=n;++i){
        cin>>a[i];
    }
    for(int i(1);i<=m;++i){
        cin>>b[i];
    }
    t[1]=2,t[2]=1,t[3]=2,t[4]=1,t[5]=1;
    dfs(1);
    if(!flag){
        cout<<"No\n";
    }
    return;
}

signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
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