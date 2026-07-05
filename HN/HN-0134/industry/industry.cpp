#include<bits/stdc++.h>
using namespace std;
const string CCF = "Which Wants Too Much Money.";
const int P=998244353,INF=1e9;
#define debug(a) cout<<(#a)<<" = "<<a<<"\n";
using ll=long long;
int Type,n,m;
const int N=1e5;
vector<int> gph[N+5];
int dep[N+5],fa[N+5][17];
void dfs(int u){
    dep[u]=dep[fa[u][0]]+1;
    for(int i=1;i<=16;++i){
        fa[u][i]=fa[fa[u][i-1]][i-1];
    }
    for(int v:gph[u]){
        if(v==fa[u][0]) continue;
        fa[v][0]=u;
        dfs(v);
    }
}
int lca(int x,int y){
    if(dep[x]<dep[y]) swap(x,y);
    for(int i=16;i>=0;--i){
        if(dep[fa[x][i]]>=dep[y]) x=fa[x][i];
    }
    if(x==y) return x;
    for(int i=16;i>=0;--i){
        if(fa[x][i]!=fa[y][i]){
            x=fa[x][i];
            y=fa[y][i];
        }
    }
    return fa[x][0];
}
bool check(int s,int t,int p,int r){
    if(s==t) return 1;
    if(s==p||t==p){
        return 2<=r;
    }
    return 3<=r;
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;++i){
        gph[i].clear();
    }
    for(int i=1,u,v;i<n;++i){
        cin>>u>>v;
        gph[u].emplace_back(v);
        gph[v].emplace_back(u);
    }
    cin>>m;
    if(Type==1){
        int p=1;
        for(int i=1;i<=n;++i){
            if(gph[i].size()==n-1){
                p=i;
                break;
            }
        }
        for(int i=1;i<=m;++i){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            set<int> st;
            st.insert(s);
            if(s!=t) st.insert(t);
            if(s!=p&&t!=p&&s!=t){
                st.insert(p);
            }
            if(ox==0&&oy==0) cout<<check(s,t,p,r)<<"\n";
            else if(ox==0&&oy==1){
                int res=0;
                for(int i:st){
                    res+=check(s,i,p,r);
                }
                cout<<res<<"\n";
            }
            else if(ox==1&&oy==0){
                int res=0;
                for(int i:st){
                    res+=check(i,t,p,r);
                }
                cout<<res<<"\n";
            }
            else{
                int res=0;
                for(int i:st){
                    for(int j:st){
                        res+=check(i,j,p,r);
                    }
                }
                cout<<res<<"\n";
            }
        }
    }
    else{
        dfs(1);
        for(int i=1;i<=m;++i){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0){
                if(s==t) cout<<"1\n";
                else cout<<"0\n";
            }
            else if(ox==1&&oy==0){
                cout<<"1\n";
            }
            else if(ox==0&&oy==1){
                cout<<"1\n";
            }
            else if(ox==1&&oy==1){
                cout<<dep[s]+dep[t]-(dep[lca(s,t)]<<1)+1<<"\n";
            }
        }
    }
}
int main(){
    // freopen
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0);
    int Tcases=1;
    cin>>Type;
    while(Tcases--) solve();
    return 0;
}
/*

AFOed

你说的对，但是明日方舟终末地是一款由鹰角网络开发的一款开放式模拟工厂游戏，在游戏中玩家将扮演“管理员”的角色……后面忘了。

T1 什么神秘题，花了我 2.5h。

现在还剩 1.5 h，如何翻盘？

翻不了。

T2 完全不会

输出 n(n-1)/2 有分吗？

T3 可以拿 8pts。
  __________
 |          |
 |  A.F.O.  |
 |          |
 |          |
 |          |
/____________\
    ___    ___   _____
   / __|  / __| |  ___|
  | |    | |    | |__
  | |__  | |__  |  __|
   \___|  \___| |_|
 ________________________________________________________________
|    ___   _    _  _    _      __                                |
|   / __|  \\  //  \\  //     //\\    || //  ====  //==\\  ====  |
|  | |      \\//    \\//     //  \\   ||//    ||  ||    ||  ||   |
|  | |__     ||     //\\    //====\\  ||\\    ||  ||    ||  ||   |
|   \___|    ||    //  \\  //      \\ || \\  ====  \\==//  ====  |
|    ___   _    _  _    _      __                                |
|   / __|  \\  //  \\  //     //\\    || //  ====  //==\\  ====  |
|  | |      \\//    \\//     //  \\   ||//    ||  ||    ||  ||   |
|  | |__     ||     //\\    //====\\  ||\\    ||  ||    ||  ||   |
|   \___|    ||    //  \\  //      \\ || \\  ====  \\==//  ====  |
|    ___   _    _  _    _      __                                |
|   / __|  \\  //  \\  //     //\\    || //  ====  //==\\  ====  |
|  | |      \\//    \\//     //  \\   ||//    ||  ||    ||  ||   |
|  | |__     ||     //\\    //====\\  ||\\    ||  ||    ||  ||   |
|   \___|    ||    //  \\  //      \\ || \\  ====  \\==//  ====  |
|    ___   _    _  _    _      __                                |
|   / __|  \\  //  \\  //     //\\    || //  ====  //==\\  ====  |
|  | |      \\//    \\//     //  \\   ||//    ||  ||    ||  ||   |
|  | |__     ||     //\\    //====\\  ||\\    ||  ||    ||  ||   |
|   \___|    ||    //  \\  //      \\ || \\  ====  \\==//  ====  |
|________________________________________________________________|
我想上迷惑行为大赏，如果有这种东西的话。

显然的是 HNOI 不会再有 SSH 了。

要不然我也不是这个分数。

Luogu:pursuewind

退役了。

下周开学考。


*/