// Will I win?
/*
*/
#include <bits/stdc++.h>
#define int long long
#define i64 long long
#define pb push_back
#define pii pair<int,int>
#define vint vector<int>
#define vpii vector<pii>
#define rep(i,a,b,c)    for(int i=(a);i<=(b);i+=(c))
#define per(i,a,b,c)    for(int i=(a);i>=(b);i-=(c))
using namespace std;
bool Mbe;

const int maxn=300;
const int inf=(sizeof(int)==4?0x3f3f3f3f:0x3f3f3f3f3f3f3f3f);
const int mod=998244353;
const int maxs=2002;

struct BIT{
    int a[maxn],n;
    inline int lb(int x){   return x&(-x);}
    inline void padd(int p,int x){   p++;while(p<=n){    a[p]+=x;p+=lb(p);}}
    inline int qsum(int p){         int ans=0;p++;while(p){ ans+=a[p];p-=lb(p);}return ans;}
};
inline int fpow(int x,int y){
    int rt=1;
    for(;y;y>>=1,x=1ll*x*x%mod) if(y&1) rt=1ll*rt*x%mod;
    return rt;
}inline int inv(int x){ return fpow(x,mod-2);}

vint operator+(const vint &x,const vint &y){
    vint ret=x;
    for(auto u:y)   ret.pb(u);
    return ret;
}
int a[maxn],b[maxn],tid,m;
bool f[252][252];
vint ans;
deque<int> dq;

bool dfs(int p){
    if(p==m){
        rep(i,0,m-1,1)  if(dq[i]!=b[i+1]) return 0;
        return 1;
    }
    int t=dq[0]^dq[1],d0=dq[0];
    dq.pop_front();dq.pop_front();
    dq.pb(t);
    if(dfs(p-1)){
        ans.pb(1);return 1;
    }
    dq.pop_back();
    dq.push_front(t^d0);dq.push_front(d0);

    d0=t=dq.back();dq.pop_back();t^=dq.back();dq.pop_back();
    dq.push_front(t);
    if(dfs(p-1)){
        ans.pb(2);return 1;
    }
    dq.pop_front();
    dq.pb(t^d0);dq.pb(d0);
    return 0;
}

void solve(){
    int n;cin>>n>>m;
    rep(i,1,n,1)    cin>>a[i];
    rep(i,1,m,1)    cin>>b[i];
    int sa=0,sb=0;
    rep(i,1,n,1)    sa^=a[i];
    rep(i,1,m,1)    sb^=b[i];
    if(sa!=sb)  return cout<<"No\n",void(0);
    auto mv2b=[&](int k){
        vint ret;
        assert(k>=4 && k%3==1);
        while(k>4){
            ret.pb(2);ret.pb(2);ret.pb(1);k-=3;
        }
        ret.pb(2);ret.pb(2);
        return ret;
    };
    if(m==1){
        cout<<"Yes\n";
        rep(i,1,m-n,1)  cout<<"2 ";
        cout<<'\n';
        return ;
    }
    if(n-m<=14){
        ans.clear();dq.clear();
        rep(i,1,n,1)  dq.pb(a[i]);
        if(!dfs(n))  return cout<<"No\n",void(0);
        reverse(ans.begin(),ans.end());
        cout<<"Yes\n";
        for(auto x:ans) cout<<x<<" ";
        cout<<'\n';return ;
    }
    if((4<=tid && tid<=6) || (7<=tid && tid<=11)){
        // cerr<<"???\n";
        // memset(f,0,sizeof(f));
        // DO IT REVERS
        
        auto dodo=[&](int tag)->bool{
            // memset(f,0,sizeof(f));
            rep(i,0,n+1,1)  rep(j,0,n+1,1)  f[i][j]=0;
            rep(i,1,n,1)    a[i]^=a[i-1];
            int it=4;
            rep(i,1,m,1){
                if((a[i]^a[i-1])!=b[i]) break ;
                f[i][i]=1;
            }
            f[0][0]=1;
            rep(i,0,m-1,1)    rep(j,i,n,1)    if(f[i][j]){
                rep(k,j+4,n,3)  if((a[k]^a[j])==b[i+1]){
                    f[i+1][k]=1;
                }
            }
            if(f[m][n]){
                cout<<"Yes\n";
                vint out;
                int j=n,i=m-1;int ct=0;
                while(1){
                    rep(k,i,j-4,1)  if(f[i][k] && (a[k]^a[j])==b[i+1]){
                        // cerr<<"QWQ"<<j-k<<endl;
                        out=out+mv2b(j-k);ct++;
                        // cerr<<"O.o"<<endl;
                        j=k;
                        if(i==j){
                            rep(_,1,ct,1)   out.pb(1);
                            assert(out.size()==n-m);
                            for(auto x:out) cout<<(x^tag)<<" ";
                            cout<<'\n';
                            return 1;
                        }
                        break ;
                    }
                    i--;
                }
            }
            else    return 0;
        };
        cerr<<"QWQ"<<endl;
        if(dodo(0))  return ;
        per(i,n,1,1)    a[i]^=a[i-1];
        reverse(a+1,a+1+n);
        reverse(b+1,b+1+m);
        if(dodo(3)) return ;
        else{
            cout<<"No\n";
        }
        return ;
    }
    if((n-m)%3){
        cout<<"No\n";return ;
    }else{
        cout<<"Yes\n";
        rep(i,1,n-m,1)  cout<<"1 ";
        cout<<'\n';        return ;
    }
}


bool Med;
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cerr<<"Used:"<<fixed<<setprecision(2)<<(&Mbe-&Med)/1048576.0<<'\n';
    int T;cin>>tid>>T;
    while(T--)  solve();
    return 0;
}