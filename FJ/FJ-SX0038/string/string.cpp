#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=52,M=2010;
inline ll read(){
    ll x=0,y=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-') y=-y;
        c=getchar();
    }
    while('0'<=c&&c<='9'){
        x=(x<<1)+(x<<3)+(c^48);
        c=getchar();
    }
    return x*y;
}
void write(ll x){
    if(x<0) putchar('-'),x=-x;
    if(x>9) write(x/10);
    putchar('0'+x%10);
}

namespace case1{

ll n,K;
ll w[M];
ll f[M][2];
ll pre[M][2];
bool pres[M][N];

void update(ll i,ll j,ll x,ll y,ll s){
    if(x<f[i][j]) f[i][j]=x,pre[i][j]=y,pres[i][j]=s;
}

void print(ll i,ll s){
    if(i<=0) return ;
    print(i-w[pre[i][s]],pres[i][s]);
    if(i-w[pre[i][s]]) putchar('1');
    for(int j=1;j<=pre[i][s];j++) putchar('0');
}

void solve(){
    n=read(),K=read();
    for(int i=1;i<=n;i++){
        char c;cin>>c;
    }
    for(int i=1;i<=K;i++){
        w[i]=0;
        for(int j=1;j<min(n,i+1ll);j++) w[i]+=i-j+1;
    }
    memset(f,0x3f,sizeof(f));
    f[0][0]=0;
    for(int i=0;i<K;i++){
        for(int j=1;j<=K;j++){
            if(i+w[j]<=K){
                update(i+w[j],j>=n,j+(i!=0)+f[i][0],j,0);
                update(i+w[j],1,j+(i!=0)+f[i][1],j,1);
            }
        }
    }
    if(f[K][1]>K) puts("Impossible");
    else{
        print(K,1);putchar('\n');
    }
}

}

namespace case2{

ll n,K;
ll a[M];

bool check(ll c,ll l){
    for(int j=l;j<l+n;j++){
        if((c>>j&1)!=a[j-l+1]) return 0;
    }
    return 1;
}

bool check2(ll c,ll l,ll r){
    for(int j=l;j<=min(l+n-1,r);j++){
        if((c>>j&1)<a[j-l+1]) return 1;
        if((c>>j&1)>a[j-l+1]) return 0;
    }
    if(r<l+n-1) return 1;
    return 0;
}

void solve(){
    n=read(),K=read();
    for(int i=1;i<=n;i++){
        char c;cin>>c;
        a[i]=c-'0';
    }
    for(int i=n;i<=15;i++){
        for(int j=0;j<(1<<i);j++){
            ll flag=0;
            for(int k=0;k+n-1<i;k++){
                if(check(j,k)) flag=1;
            }
            if(!flag) continue;
            flag=0;
            for(int k=0;k<i;k++){
                for(int l=k;l<i;l++){
                    if(check2(j,k,l)) flag++;
                }
            }
            if(flag==K){
                for(int k=0;k<i;k++) cout<<(j>>k&1);cout<<endl;
                goto D;
            }
        }
    }
    puts("Impossible");
    D:;
}

}

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ll c=read(),T=read();
    while(T--){
        if(4<=c&&c<=6) case1::solve();
        else if(c<=3) case2::solve();
    }
    // read();ll T=read();
    // while(T--) solve();
    return 0;
}