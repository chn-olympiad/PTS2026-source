#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=1e5+6;
ll Tid,n,m,dep[N],f[N][23],lg[N],siz[N];
vector<ll>e[N];

void dfs(ll fa,ll x){
    dep[x]=dep[fa]+1;
    f[x][0]=fa;
    for (ll i=1;i<=lg[dep[x]];i++){
        f[x][i]=f[f[x][i-1]][i-1];
    }
    for (ll i=0;i<e[x].size();i++){
        ll v=e[x][i];
        if (v!=fa){
            dfs(x,v);
        }
    }
}
ll lca(ll x,ll y){
    if (dep[x]<dep[y]){
        swap(x,y);
    }
    while(dep[x]>dep[y]){
        x=f[x][lg[dep[x]-dep[y]]];
    }
    if (x==y){
        return x;
    }
    for (ll i=lg[dep[x]];i>=0;i--){
        if (f[x][i]!=f[y][i]){
            x=f[x][i];
            y=f[y][i];
        }
    }
    return f[x][0];
}
void dfs1(ll fa,ll x){
    siz[x]=1;
    for (ll i=0;i<e[x].size();i++){
        ll v=e[x][i];
        if (v!=fa){
            dfs1(x,v);
            siz[x]+=siz[v];
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    //freopen("industry12.in","r",stdin);
    //freopen("c.out","w",stdout);
    cin >> Tid >> n;
    for (int i=1;i<n;i++){
        ll x,y;
        cin >> x >> y;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    for (ll i=2;i<=n;i++){
        lg[i]=lg[i-1]+(i==(1<<lg[i-1]+1));
    }
    cin >> m;
    //Tid=1;
    if (Tid==1){
        ll rt=0;
        for (ll i=1;i<=n;i++){
            if (e[i].size()!=1){
                rt=i;
                break;
            }
        }
        while(m--){
            ll s,t,ox,oy,R;
            cin >> s >> t >> ox >> oy >> R;
            if (s==t){
                cout << 1 << "\n";
            }else if (s==rt || t==rt){
                /*if (t==rt){
                    swap(s,t);
                }*/
                if (ox){
                    if (oy){
                        cout << 1+(R>=2)+1+(R>=2) << "\n";
                    }else{
                        if (t==rt){
                            cout << 1+(R>=2) << "\n";
                        }else{
                            cout << 1+(R>=2) << "\n";
                        }
                    }
                }else{
                    if (s==rt){
                        if (oy){
                            cout << 1+(R>=2) << "\n";
                        }else{
                            cout << (R>=2) << "\n";
                        }
                    }else{
                        if (oy){
                            cout << 1+(R>=2) << "\n";
                        }else{
                            cout << (R>=2) << "\n";
                        }
                    }
                }
            }else{
                if (ox){
                    if (oy){
                        cout << 2*(R>=2)+1+(1+(R>=3)+(R>=2))*2 << "\n";
                    }else{
                        cout << 1+(R>=2)+(R>=3) << "\n";
                    }
                }else{
                    if (oy){
                        cout << 1+(R>=2)+(R>=3) << "\n";
                    }else{
                        cout << (R>=3) << "\n";
                    }
                }
            }
        }
    }else{
        dfs(0,1);
        while(m--){
            ll s,t,ox,oy,R;
            cin >> s >> t >> ox >> oy >> R;
            if (R==1){
                if (s==t){
                    cout << 1 << "\n";
                }else{
                    if (ox){
                        if (oy){
                            ll lc=lca(s,t);
                            cout << dep[s]+dep[t]-dep[lc]*2+1 << "\n";
                        }else{
                            cout << 1 << "\n";
                        }
                    }else{
                        if (oy){
                            cout << 1 << "\n";
                        }else{
                            cout << 0 << "\n";
                        }
                    }
                }
            }else{
                dfs1(0,s);
                ll rk=1;
                for (ll i=1;i<=n;i++){
                    if (siz[i]>siz[t]){
                        ++rk;
                    }
                }
                cout << (rk<=R) << "\n";
            }
        }
    }
    return 0;
}
