#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i, a, b) for(ll i=a;i<=b;i++)
#define rrep(i, a, b) for(ll i=a;i>=b;i--)
const ll N=1e5+9;
ll c, n;
vector <ll> to[N];  
ll grt[N];//grt[i]表示i超过了多少个节点
ll h[N];//表示子树i的高度
ll pa[N];
bool cmp(const ll &a, const ll &b){
    return a>b;
}
vector <ll> havH[N];//havH[h]存储所有子树高度为h的节点
void dfs_precalc(ll u, ll fa){
    h[u]=0;
    pa[u]=fa;
    for(ll v:to[u])if(v!=fa){
        dfs_precalc(v, u);
        h[u]=max(h[u], h[v]);
    }
    h[u]++;
    havH[h[u]].emplace_back(u);
}
ll trie[2009][2009], nN=1;
vector <ll> sonTri[N];
vector <ll> Poi[N];
ll cntG=0;
void clearTrie(){
    rep(i, 1, nN){
        Poi[i].clear();
        for(ll v:sonTri[i]){
            trie[i][v]=0;
        }
        sonTri[i].clear();
    }
}
void dfsTrie(ll u){
    sort(sonTri[u].begin(), sonTri[u].end(), cmp);
    for(ll i:sonTri[u]){
        ll v=trie[u][i];
        dfsTrie(v);
    }
    for(ll tmp:Poi[u]){
        grt[tmp]=cntG;
    }
    cntG-=Poi[u].size();
}
void insertTrie(ll u, vector <ll> &a){
    ll cur=1;
    for(ll x:a){
        if(trie[cur][x]==0){trie[cur][x]=++nN;sonTri[cur].emplace_back(x);}
        cur=trie[cur][x];
    }
    Poi[cur].emplace_back(u);
}

ll f[2009][2009];
struct Node{
    ll u, grt;
    bool operator<(const Node &b)const{
        return grt>b.grt;
    }
}nodes[N];

int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c >> n;
    rep(i, 1, n-1){
        ll u, v;cin >> u >> v;
        to[u].emplace_back(v);
        to[v].emplace_back(u);
    }

    rep(root, 1, n){
        fill(grt, grt+n+5, 0);
        dfs_precalc(root, 0);
        ll cnt=havH[1].size();
        rep(curh, 2, h[root]){
            nN=1;
            cntG=havH[curh].size()-1;
            for(ll u:havH[curh]){
                vector <ll> tmp;tmp.clear();
                for(ll v:to[u])if(v!=pa[u]){
                    tmp.emplace_back(grt[v]);
                }
                sort(tmp.begin(), tmp.end(), cmp);
                insertTrie(u, tmp);
            }
            dfsTrie(1);
            for(ll u:havH[curh]){
                grt[u]+=cnt;
            }
            cnt+=havH[curh].size();
            clearTrie();
        }
        rep(i, 1, h[root]){
            havH[i].clear();
        }
        rep(i, 1, n){
            nodes[i]=(Node){i, grt[i]};
        }
        sort(nodes+1, nodes+n+1);
        rep(i, 1, n){
            if(i==1||nodes[i].grt!=nodes[i-1].grt){
                f[root][nodes[i].u]=i;
            }else{
                f[root][nodes[i].u]=f[root][nodes[i-1].u];
            }
        }
    }
    ll m;
    cin >> m;
    rep(i, 1, m){
        ll s, t, ox, oy, r;cin >> s >> t >> ox >> oy >> r;
        if(f[s][t]<=r){
            cout << 1 << '\n';
        }else{
            cout << 0 << '\n';
        }
    }
    return 0;
}
//这个题反而良心地送了很多分（送得分没那么少）
