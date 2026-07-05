#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
template<typename T>
void read(T &x){
    x=0;
    char c=getchar();bool f=0;
    while(c>'9'||c<'0'){if(c=='-'){f=1;}c=getchar();}
    while(c<='9'&&c>='0'){x=(x<<3)+(x<<1)+c-48;c=getchar();}
    if(f){x=-x;}return ;
}
const int N = 5e3+10;
const ll mod = 998244353;
#define pb push_back
vector<int>to[N];
ll l[N][N],inv[N];
ll d[N][N],d1[N][N];
int dep[N],siz[N],Mx[N];
int num=0;
ll a[N][N],a1[N][N],ans,s[N],s1[N];
void add(int x,int y){
    to[x].pb(y);
}
bool cmp(int x,int y){
    return Mx[x]<Mx[y];
}
void dfs(int x,int fa){
    siz[x]=1;dep[x]=dep[fa]+1;
    Mx[x]=dep[x];
    int cnt=0,c1=0;
    for(auto y:to[x]){
        if(y==fa){continue;}
        dfs(y,x);Mx[x]=max(Mx[x],Mx[y]);
        siz[x]+=siz[y];Mx[y]=Mx[y]-dep[y]+1;
        // c1+=Mx[y];
    }
    int tmpx=Mx[x];
    Mx[x]=Mx[x]-dep[x]+1;
    if(to[x].size()==1&&fa!=0){
        l[x][1]=1;Mx[x]=tmpx;return;
    }
    sort(to[x].begin(),to[x].end(),cmp);
    for(int i=0;i<=siz[x];i++){
        for(int j=0;j<=Mx[x];j++){
            d[i][j]=0;a[i][j]=0;
        }
        s[i]=0;
    }d[0][0]=1;s[0]=1;
    for(auto y:to[x]){
        if(y==fa){continue;}
        for(int j=0;j<=cnt+Mx[y];j++){
            for(int k=0;k<=Mx[x];k++){
                d1[j][k]=0;a1[j][k]=0;
            }
            s1[j]=0;
        }
        for(int i=1;i<=Mx[y];i++){
            for(int j=0;j<=cnt;j++){
                for(int k=0;k<=min(j,Mx[x]);k++){
                    d1[j+i][k]+=d[j][k]*l[y][i]%mod;
                    a1[j+i][k]+=a[j][k]*l[y][i]%mod;
                    d1[j+i][k]%=mod;a1[j+i][k]%=mod;
                }
                s1[j+i]+=s[j]*l[y][i]%mod;
                d1[j+i][i]+=s[j]*l[y][i]%mod;
                a1[j+i][i]+=s[j]*l[y][i]%mod*siz[y]%mod;
                d1[j+i][i]%=mod;a1[j+i][i]%=mod;
                s1[j+i]%=mod;
            }
        }
        cnt+=Mx[y];
        for(int j=0;j<=cnt;j++){
            for(int k=0;k<=cnt;k++){
                d[j][k]=d1[j][k];
                a[j][k]=a1[j][k];
            }
            s[j]=s1[j];
        }
    }
    for(int i=0;i<=Mx[x];i++){
        for(int j=i;j<=siz[x];j++){
            ans-=a[j][i]*i%mod*inv[j]%mod;
            ans=(ans+mod)%mod;
        }
    }
    for(int i=0;i<Mx[x];i++){
        for(int j=i;j<siz[x];j++){
            l[x][i+1]+=d[j][i]*i%mod*inv[j]%mod;
            l[x][i+1]%=mod;
        }
    }
    Mx[x]=tmpx;
}
void init(int n){
    for(int i=1;i<=n;i++){
        to[i].clear();
        for(int j=0;j<=n;j++){
            l[i][j]=0;
        }
    }ans=0;
}
ll qpow(ll a,ll b){
    ll ans=1;
    while(b){
        if(b&1){ans=(ans*a)%mod;}
        a=(a*a)%mod;
        b>>=1;
    }return ans;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    // freopen("input.txt","r",stdin);
    // freopen("1.out","w",stdout);
    // cout<<"E"<<endl;
    int c,t,n;
    int u,v;
    read(c);read(t);
    for(int i=1;i<=N-10;i++){inv[i]=qpow(i,mod-2);}
    while(t--){
        read(n);
        init(n);
        for(int i=1;i<n;i++){
            read(u);read(v);add(u,v);add(v,u);
        }
        dfs(1,0);
        for(int i=1;i<=n;i++){
            ans+=(dep[i]-1);
            ans%=mod;
        }
        printf("%lld\n",ans);
    }
    return 0;
}