#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ul unsigned 
#define ull unsigned ll
#define db double
#define ldb long db
#define mp make_pair
#define fi first
#define se second
#define pii pair<int,int>
#define pbI push_back
#define lowbit(x) ((x)&(-(x)))
#define ppc __builtin_popcount
#define mdI int mid=(l+r)>>1
#define inf 1000000000
#define rep(a,b,c) for(signed a=b;a<=c;a++)
#define vep(a,b,c) for(signed a=b;a>=c;a--)
#define MOD 998244353
#define gint __int128
#define gc getchar
#define MAXN 5010
int FL;
void zini(){FL=clock();}
void zeit(){cerr<<(clock()-FL)*1.0/CLOCKS_PER_SEC<<endl;}
bool FLA;
ll qp(gint a,ll b,ll p=MOD){gint rs=1;while(b){if(b&1)rs=rs*a%p;a=a*a%p;b>>=1;}return rs;}
int qread(){
    char o=gc();int f=1,x=0;
    for(;!isdigit(o);o=gc())if(o=='-')f=-1;
    for(;isdigit(o);o=gc())x=x*10+o-'0';
    return f*x;
}
void chmx(int&x,int y){x=max(x,y);}
void chmi(int&x,int y){x=min(x,y);}
void chmd(int&x,int y){x+=y;if(x>=MOD)x-=MOD;}
void chmd(ll&x,ll y){x+=y;if(x>=MOD)x-=MOD;}
int c,t;
int n,m,a[MAXN],b[MAXN];
void solve(){
    cin>>n>>m;
    ll A=0;
    rep(i,1,n)A^=(a[i]=qread());
    rep(i,1,m)b[i]=qread();
    if(A==b[1]){
        puts("Yes");
        rep(i,1,n-m)printf("1 ");puts("");
    }else{puts("No");}
}
bool FLB;
signed main(){
    cerr<<((&FLB)-(&FLA))/1024.0/1024<<endl;
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--)solve();
}