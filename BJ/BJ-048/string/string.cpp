// Will I win?
/*
May All the beauties to be blessed
*/
#include <bits/stdc++.h>
#define int long long
#define i64 long long
#define ui64 unsigned long long
#define pb push_back
#define pii pair<int,int>
#define _2 second
#define _1 first
#define vint vector<int>
#define vpii vector<pii>
#define rep(i,a,b,c)    for(int i=(a);i<=(b);i+=(c))
#define per(i,a,b,c)    for(int i=(a);i>=(b);i-=(c))
using namespace std;
bool Mbe;

const int maxn=202;
const int inf=(sizeof(int)==4?0x3f3f3f3f:0x3f3f3f3f3f3f3f3f);
const int mod=998244353;
const int maxs=2.2e5;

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

int n,k;
const int B=131;
using bst=bitset<202>;
bst ch[maxn][2];    string s;
bst i2n[maxs];

bst zy(bst c,int z){
    bst ret;ret[0]=1;
    if(s[1]==z+'0') ret[1]=1;
    rep(i,1,n,1)    if(c[i])    ret|=ch[i][z];
    ret[n]=0;
    return ret;
}
int pw[maxn],ha[maxn],tmp1[maxs],ssz[maxs];
int zz[maxs][2],hbi[maxs];
struct Stat{
    int rk,d,s,ok;
    ui64 gid(){
        return ((s<<26)+(rk<<13)+d)*2+ok;
    }
};
Stat recover(ui64 id){
    Stat ret;
    ret.ok=id&1;id>>=1;
    ret.d=id&((1ll<<13)-1);id>>=13;
    ret.rk=id&((1ll<<13)-1);id>>=13;
    ret.s=id;
    // cerr<<ret.ok<<""<<ret.d<<""<<ret.rk<<""<<ret.s<<endl;
    // assert(ret.gid()==oid);
    return ret;
}
// REMEBER TO TEST n=1!!!!!!!
void solve(){
    cin>>n>>k>>s;s=" "+s;
    bst msk;
    if(s==" 0"){  cout<<"Impossible\n";return ;}
    rep(i,1,n-1,1)  if(s[i+1]=='1') msk[i]=1;if(s[1]=='1')  msk[0]=1;
    rep(i,1,n,1)    ha[i]=ha[i-1]*B+s[i],ha[i]%=mod;
    auto gha=[&](int l,int r)->i64{
        if(l>r) return 0;
        return (ha[r]+mod-ha[l-1]*pw[r-l+1]%mod)%mod;
    };
    // map<int,int> mp;
    // rep(i,1,n,1)    mp[ha[i]]=i;
    rep(i,1,n,1)    rep(j,0,1,1)    ch[i][j].reset();
    rep(i,1,n-1,1)    rep(j,0,1,1)    rep(k,1,i+1,1){
        int r=gha(i-k+2,i)*B+j+'0';r%=mod;
        if(r==ha[k])    ch[i][j][k]=1;//cerr<<"QWQ"<<i<<" "<<j<<" "<<k<<endl;
    }
    queue<bst> q;
    unordered_set<bst> se;
    unordered_map<bst,int> mmp;
    bst ini;ini[0]=1;
    q.push(ini);se.insert(ini);
    int cc=0;
    while(!q.empty()){
        auto r=q.front();q.pop();
        cc++;i2n[cc]=r;mmp[r]=cc;ssz[cc]=r.count();
        rep(j,0,1,1){
            auto t=zy(r,j);
            if(!se.count(t)){
                se.insert(t);q.push(t);
            }
        }
    }
    rep(i,1,cc,1)   tmp1[i]=(msk&i2n[i]).count();
    rep(i,1,cc,1)   rep(j,0,n-1,1)  if(i2n[i][j]){    hbi[i]=n-j;}
    rep(i,1,cc,1)   rep(j,0,1,1)    zz[i][j]=mmp[zy(i2n[i],j)];
    auto chi=[&](int rk,int d,int i,bool ok,int ch)->Stat{
        if(!ch)    d+=tmp1[i];
        rk-=d;rk-=ssz[zz[i][ch]]-1;
        return {rk,d,zz[i][ch],ok|(i2n[i][n-1] && (ch==s[n]-'0'))};
    };
    Stat be={k,0,1,0};queue<Stat> q2;
    unordered_map<ui64,ui64> pre;q2.push(be);
    int ooo=0;
    while(!q2.empty()){
        Stat u=q2.front();q2.pop();
        rep(ch,0,1,1){
            Stat v=chi(u.rk,u.d,u.s,u.ok,ch);
            if(v.rk<0 || (!v.ok && v.rk-v.d*hbi[v.s]<0))  continue ;
            if(pre.count(v.gid()))  continue ;
            pre[v.gid()]=(u.gid()<<1)|ch;
            if(v.rk==0 && v.ok){
                string r;
                while(v.gid()!=be.gid()){
                    r+=(pre[v.gid()]&1)+'0';
                    v=recover(pre[v.gid()]>>1);
                }
                reverse(r.begin(),r.end());
                cout<<r<<'\n';
                return ;
            }
            q2.push(v);
        }
    }
    cout<<"Impossible\n";
}   

bool Med;
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cerr<<"Used:"<<fixed<<setprecision(2)<<(&Mbe-&Med)/1048576.0<<'\n';
    pw[0]=1;rep(i,1,maxn-1,1)       pw[i]=pw[i-1]*B%mod;
    int c,T;cin>>c>>T;
    while(T--)  solve();
    return 0;
}