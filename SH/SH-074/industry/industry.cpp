#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll M = 1e5+9;
vector<ll> to[M];
ll c, m, n;
ll center;
ll solve_1(ll x, ll y){
    if(x==center){
        if(y==center) return 1;
        return 2;
    }
    if(y==x) return 1;
    else if(y==center) return 2;
    return 3;
}
ll depth[M], fa[M][30], subtree_depth[M];
void bfs(){
    queue<ll> q;
    q.push(1);
    depth[1] = 1;
    while(!q.empty()){
        ll fr = q.front();
        q.pop();
        for(ll i = 0;i<to[fr].size();i++){
            ll point = to[fr][i];
            if(depth[point]) continue;
            q.push(point);
            fa[point][0] = fr;
            depth[point] = depth[fr]+1;
            for(ll j = 1;j<=28;j++){
                fa[point][j] = fa[fa[point][j-1]][j-1];
            }
        }
    }
}
ll lca(ll u, ll v){
    if(u==v) return u;
    if(depth[u]>depth[v]) swap(u,v);
    for(ll j = 28;j>=0;j--){
        if(depth[fa[v][j]]>=depth[u]){
            v = fa[v][j];
        }
    }
    if(u==v) return u;
    for(ll j = 28;j>=0;j--){
        if(fa[u][j]!=fa[v][j]){
            u = fa[u][j];
            v = fa[v][j];
        }
    }
    return fa[u][0];
}

ll dis(ll u, ll v){
    return depth[u] + depth[v] - 2 * depth[lca(u,v)];
}

ll sz[M];
void dfs(ll cur, ll dep, ll f){
    fa[cur][0] = f;
    depth[cur] = dep;
    sz[cur] = 1;
    for(ll i = 0;i<to[cur].size();i++){
        ll point = to[cur][i];
        if(point==f) continue;
        dfs(point, dep+1, cur);
        sz[cur]+=sz[point];
        subtree_depth[cur] = max(subtree_depth[cur], subtree_depth[point]);
    }
}
struct Struct{
    ll d, s;
    ll id;
};
ll chosen = 0;
bool operator <(const Struct &A, const Struct &B){
    if(A.d==B.d && A.s == B.s){
        if(A.id==chosen) return 1;
        if(B.id==chosen) return 0;
        return 0; 
    }
    if(A.d==B.d){
        return A.s>B.s;
    }
    return A.d>B.d;
}
Struct lst[M];
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin >> c;
    cin >> n;
    if(c==1){
        //ll u1, v1, u2, v2;
        for(ll i = 1;i<n;i++){
            ll u, v;
            cin >> u >> v;
            // if(i==1){
            //     u1 = u, v1 = v;
            // }else if(i==2){
            //     u2 = u, v2 = v;
            // }
            to[u].push_back(v);
            to[v].push_back(u);
        }
        for(ll i = 1;i<n;i++){
            if(to[i].size()>1){
                center = i; break;
            }
        }
        vector<ll> X, Y;
        cin >> m;
        while(m--){
            X.clear(); Y.clear();
            ll s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if(ox==0){
                X.push_back(s);
            }else{
                X.push_back(s);
                X.push_back(t);
                if(s!=center && t!=center){
                    X.push_back(center);
                }
            }
            if(oy==0){
                Y.push_back(t);
            }else{
                Y.push_back(t);
                Y.push_back(s);
                if(s!=center && t!=center){
                    Y.push_back(center);
                }
            }
            ll ans = 0;
            //cout<<"question "<<100000-m+1<<"\n";
            for(ll i = 0;i<X.size();i++){
                for(ll j = 0;j<Y.size();j++){
                    ll pointX = X[i];
                    ll pointY = Y[j];
                    ll solve_res = solve_1(pointX, pointY);
                    //cout<<"solve_1("<<pointX<<", "<<pointY<<") = "<<solve_res<<"\n";
                    if(solve_res<=r){
                        ans++;
                    }
                }
            }
            cout<<ans<<"\n";
        }
    }else if(c==2){
        for(ll i = 1;i<n;i++){
            ll u, v;
            cin >> u >> v;
            to[u].push_back(v);
            to[v].push_back(u);
        }
        bfs();
        // for(ll i = 1;i<=n;i++){
        //     for(ll j = 0;j<=2;j++){
        //         cout<<"fa["<<i<<"]["<<j<<"] = "<<fa[i][j]<<", ";
        //     }
        //     cout<<"\n";
        // }
        // cout<<"lca(4,5) = "<<lca(4,5)<<"\n";
        // cout<<"lca(5,6) = "<<lca(5,6)<<"\n";
        // cout<<"lca(3,8) = "<<lca(3,8)<<"\n";
        cin >> m;
        while(m--){
            ll s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if(ox==1 && oy==1){
                cout<<dis(s,t)+1<<"\n";
            }else if(ox+oy==1){
                cout<<"1\n";
            }else{
                cout<<"0\n";
            }
        }
    }else if(c==5||c==6){
        for(ll i = 1;i<n;i++){
            ll u, v;
            cin >> u >> v;
            to[u].push_back(v);
            to[v].push_back(u);
        }
        cin >> m;
        while(m--){
            ll s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            memset(fa,0,sizeof(fa));
            memset(sz,0,sizeof(sz));
            memset(depth, 0, sizeof(depth));
            memset(subtree_depth, 0, sizeof(subtree_depth));
            dfs(s, 1, 0);
            for(ll j = 1;j<=n;j++){
                subtree_depth[j] += 1-depth[j];
            }
            for(ll j = 1;j<=n;j++){
                lst[j] = (Struct){sz[j], subtree_depth[j], j};
            }
            chosen = t;
            sort(lst+1, lst+1+n);
            bool flag = 0;
            for(ll i = 1;i<=r;i++){
                if(lst[i].id == t){
                    flag = 1; break;
                }
            }
            cout<<flag<<"\n";
        }
    }
    return 0;
}