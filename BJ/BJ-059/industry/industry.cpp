#include<bits/stdc++.h>
using namespace std;
#define fr(i,a,b) for(int i=(a);i<=(b);i++)
#define rf(i,a,b) for(int i=(a);i>=(b);i--)
#define pii pair<int,int>
#define LL long long
#define all(a) (a).begin(),(a).end()
#define FRE(f) freopen(f".in","r",stdin),freopen(f".out","w",stdout)
#ifdef DBD
void db(auto&&x,auto&&...y){cout<<x<<",";if constexpr(sizeof...(y))db(y...);}
#define Z(x...) cout<<"#"<<__LINE__<<" "<<#x<<" = ";db(x);cout<<"\n";
#define ZZ(x,l,r) cout<<"#"<<__LINE__<<" "<<#x<<" = ";fr(IT,l,r)cout<<x[IT]<<",";cout<<"\n";
#else
#define Z(...)
#define ZZ(...)
#endif
#define eb emplace_back
typedef vector<string> vstr;
const int N=1e4+33;
mt19937 gen(random_device{}());
int n,Q,C;
string a[N];
vector<int>eg[N];
vstr vc[N];
void dfs(int u,int p){
    a[u]=string();
    vc[u]={};
    for(int v:eg[u])if(v!=p){
        dfs(v,u);
        for(auto x:vc[v])vc[u].eb(x);
    }
    if(vc[u].size()){
        sort(all(vc[u]));
        a[u]+='(';
        for(string s:vc[u]){
            a[u]+=s;
        }
        a[u]+=')';
    }else{
        a[u]="()";
    }
    Z(u,a[u]);
    vc[u].eb(a[u]);
    ZZ(vc[u],0,(int)vc[u].size()-1);
}

signed main(){
    FRE("industry");
    cin>>C;
    cin>>n;
    fr(i,1,n-1){
        int u,v;
        cin>>u>>v;
        eg[u].eb(v);
        eg[v].eb(u);
    }
    cin>>Q;
    fr(_,1,Q){
        int s,t,r,x,y;
        cin>>s>>t>>x>>y>>r;
        if(!(x==0&&y==0)){
            cout<<0<<"\n";
            continue;
        }
        dfs(s,0);
        int rk=1;
        fr(i,1,n){
            rk+=(a[i]<a[t]);
        }
        Z(rk);
        cout<<(rk<=r)<<"\n";
    }

    return 0;
}