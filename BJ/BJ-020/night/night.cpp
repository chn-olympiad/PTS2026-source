#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
typedef pair<int,ll> pil;
typedef pair<ll,int> pli;
typedef pair<ll,ll> pll;
template<typename T>
void chkmin(T &x,const T &y){x=min(x,y);}
template<typename T>
void chkmax(T &x,const T &y){x=max(x,y);}
const int inf=0x3f3f3f3f;
const ll infll=0x3f3f3f3f3f3f3f3f;
const int MOD=998244353;
void add(int &x,int y){
    x+=y;
    if(x>=MOD) x-=MOD;
}
int qpow(int a,ll b){
    int mul=1;
    while(b){
        if(b&1) mul=(ll)mul*a%MOD;
        a=(ll)a*a%MOD;
        b>>=1;
    }
    return mul;
}
const int N=255;
int n,m,a[N*3],b[N];
vector<int> op;
bool dfs(int l,int r){
    if(r-l+1==m){
        for(int i=l;i<=r;i++) if(a[i]!=b[i-l+1]) return false;
        printf("Yes\n");
        for(auto i:op) printf("%d ",i);printf("\n");
        return true;
    }
    // op 1
    int tmp=a[r+1];
    a[r+1]=a[l]^a[l+1];
    op.push_back(1);
    if(dfs(l+2,r+1)) return true;
    op.pop_back();
    a[r+1]=tmp;
    // op 2
    tmp=a[l-1];
    a[l-1]=a[r]^a[r-1];
    op.push_back(2);
    if(dfs(l-1,r-2)) return true;
    op.pop_back();
    a[l-1]=tmp;
    return false;
}
void __INIT__(){}
void __SOLVE__(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    for(int i=1;i<=m;i++) scanf("%d",&b[i]);
    if(m==1){
        int s=0;
        for(int i=1;i<=n;i++) s^=a[i];
        if(s==b[1]){
            printf("Yes\n");
            for(int i=1;i<=n-m;i++) printf("1 ");
            printf("\n");
        }
        else printf("No\n");
        return;
    }
    for(int i=1;i<=n;i++) a[i+n]=a[i];
    op.clear();
    if(!dfs(n+1,n<<1)) printf("No\n");
}
int main(){
    #ifndef JZQ
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    #endif
    int T=1;
    scanf("%*d%d",&T);
    __INIT__();
    while(T--) __SOLVE__();
    return 0;
}