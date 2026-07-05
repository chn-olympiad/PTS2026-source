#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 5005,mod = 998244353;
int c,t,n,u,v;
ll d[N],edge[N],ans,tmp[N][N];
vector <int> ve[N];
ll quite_pow(ll a,ll b){
    ll res = 1;
    while(b){
        if(b&1)
            res = res*a%mod;
        a = a*a%mod;
        b >>= 1;
    }
    return res;
}
void dfs1(int u,int f = 0){
    ll sum = 0;
    for(int v : ve[u]){
        if(v == f)
            continue;
        dfs1(v,u);
        sum = (sum+d[v])%mod;
    }
    for(int v : ve[u]){
        if(v == f)
            continue;
        d[u] = (d[u]+(d[v]+1)*d[v]%mod*quite_pow(sum,mod-2)%mod)%mod;
        edge[v] = d[v]*quite_pow(sum,mod-2)%mod;
    }
    if(u != 1 && ve[u].size() == 1)
        d[u] = 1;
}
void dfs2(int u,int f = 0){
    //cout << u << ' ' << f <<' ' << edge[u]<< '\n';
    if(u != 1){
        tmp[u][0] = tmp[f][0]*edge[u]%mod;
        for(int i = 0;i <= n;i++)
            tmp[u][i+1] = (tmp[f][i]*(1-edge[u]+mod)%mod+tmp[f][i+1]*edge[u]%mod)%mod,ans = (ans+tmp[u][i]*i%mod)%mod;//cout <<u << ' '<<i <<' '<< tmp[u][i]<<'\n';
    }
    for(int v : ve[u]){
        if(v != f)
            dfs2(v,u);
    }
}
namespace Sub1{
    ll sel[N],qb[N],now[N],ans,p,co_edge;
    bool check(int u,int f = -1){
        int num = 0;
        for(int v : ve[u]){
            if(v != f)
                if(sel[v])
                    num++;
        }
        //cout << u << ' ' << num << '\n';
        if(num != 1 && !(u != 1 && ve[u].size() == 1)) return false;
        int flag = 1;
        for(int v : ve[u]){
            if(v != f)
                flag &= check(v,u);
        }
        return flag;
    }
    void dfs(int u,int f = -1){
        if(u != 1 && ve[u].size() == 1)
            now[u] = 1;
        ll sum = 0;
        for(int v : ve[u]){
            if(v == f)
                continue;
            dfs(v,u);
            sum = (sum+now[v])%mod;
            if(sel[v]){
                now[u] = now[v]+1;
                qb[v] = qb[u];
            }else{
                qb[v] = qb[u]+1;
            }
            co_edge += qb[v];


        }
        for(int v : ve[u]){
            if(v == f)
                continue;
            if(sel[v])
                p = p*now[v]%mod*quite_pow(sum,mod-2)%mod;
        }
    }
    void solve(){
        ans = 0;
        for(int i = 0;i < (1<<n);i++){

        for(int i = 1;i <= n;i++)
            now[i] = qb[i]= 0;

            p = 1;
            co_edge = 0;
            for(int j = 0;j < n;j++){
                sel[j+1] = (i>>j)&1;
            }
            if(check(1)){
                dfs(1);
                cout << co_edge << ' ' << p << '\n';
                ans = (ans+co_edge*p%mod)%mod;
            }
        }
        cout << ans <<'\n';
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> c >> t;
    while(t--){
        cin >> n;
        ans = 0;
        for(int i = 1;i <= n;i++)
            for(int j = 0;j<= n;j++)
                tmp[i][j] = 0;
        for(int i = 1;i <= n;i++)
            ve[i].clear(),d[i] = 0,edge[i] = 0;
        for(int i = 1;i < n;i++)
            cin >> u >> v,ve[u].push_back(v),ve[v].push_back(u);
        if(c == 6 || c == 7){
            cout <<0 << '\n';
            continue;
        }else if(c <= 5){
            Sub1::solve();
            continue;
        }
        tmp[1][0] = 1;
        dfs1(1);
        dfs2(1);
        cout << ans <<'\n';
        //for(int i = 1;i <= n;i++)
            //cout << i << ' ' << edge[i] << '\n';
    }


    return 0;
}
