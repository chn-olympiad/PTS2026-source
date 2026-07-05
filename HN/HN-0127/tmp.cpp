#include<bits/stdc++.h>
#define int long long
using namespace std;
#define fi first
#define sc second
#define pii pair<int,int>
#define pdd pair<double,double>
#define pb push_back
#define umap unordered_map
#define mset multiset
#define pq priority_queue
#define ull unsigned long long
#define i128 __int128
#define ld long double
#define fixs fixed<<setprecision
#define FileIn(x) freopen(x".in","r",stdin)
#define FileOut(x) freopen(x".out","w",stdout)
#define FileIO(x) FileIn(x),FileOut(x)
const int maxn=(1<<20)+10;
const int mod=998244353;
struct BIT{
    int N,c[maxn];
    int lb(int x){
        return x&(-x);
    }
    void init(int n){
        N=n;
        for(int i=1;i<=N;i++) c[i]=0;
    }
    void upd(int x,int k){
        for(;x<=N;x+=lb(x)) c[x]+=k;
    }
    int query(int x){
        int s=0;
        for(;x;x-=lb(x)) s+=c[x];
        return s;
    }
}tr;
struct STtable{
    int st[maxn][20];
    int f(int x,int y){
        return max(x,y);
    }
    void init(int n,int *a){
        for(int i=1;i<=n;i++) st[i][0]=a[i];
        for(int i=1;(1<<i)<=n;i++){
            for(int j=1;j+(1<<i)-1<=n;j++) st[j][i]=f(st[j][i-1],st[j+(1<<(i-1))][i-1]);
        }
    }
    int query(int l,int r){
        int k=__lg(r-l+1);
        return f(st[l][k],st[r-(1<<k)+1][k]);
    }
}t;
struct ACAM{
    int ch[maxn][26],fail[maxn],cnt;
    int insert(string s){
        int now=0;
        for(char c:s){
            if(!ch[now][c-'a']) ch[now][c-'a']=++cnt;
            now=ch[now][c-'a'];
        }
        return now;
    }
    void build(){
        queue<int> q;
        for(int i=0;i<26;i++) if(ch[0][i]) q.push(ch[0][i]);
        while(q.size()){
            int u=q.front();
            q.pop();
            for(int i=0;i<26;i++){
                if(ch[u][i]) fail[ch[u][i]]=ch[fail[u]][i],q.push(ch[u][i]);
                else ch[u][i]=ch[fail[u]][i];
            }
        }
    }
}acam;
int n,a[maxn],b[maxn],c[maxn];
void fwt(int *a,int n,int p){
    for(int i=2;i<=n;i<<=1){
        for(int j=0;j<n;j+=i){
            for(int k=0;k<(i>>1);k++){
                int u=p*a[j+k]%mod,t=p*a[j+k+(i>>1)]%mod;
                a[j+k]=(u+t)%mod,a[j+k+(i>>1)]=(u-t+mod)%mod;
            }
        }
    }
}
void solve(){
    cin>>n;
    for(int i=0;i<(1<<n);i++) cin>>a[i];
    for(int i=0;i<(1<<n);i++) cin>>b[i];
    fwt(a,1<<n,1),fwt(b,1<<n,1);
    for(int i=0;i<(1<<n);i++) c[i]=a[i]*b[i]%mod;
    fwt(c,1<<n,(mod+1)/2);
    for(int i=0;i<(1<<n);i++) cout<<c[i]<<" ";
    cout<<endl;
}
signed main(){
    FileIO("tmp");
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int t=1;
    // cin>>t;
    while(t--) solve();
    return 0;
}