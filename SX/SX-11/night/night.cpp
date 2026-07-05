#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int,int> pii;
typedef pair<ll,int> pli;
typedef double dou;
const int N=1e6+10;
const ll mod=998244353;
#define ul u<<1
#define ur u<<1|1
ll read(){
    ll x=0,f=1;
    char ch=getchar();
    while(ch>'9'||ch<'0'){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        x=x*10+ch-'0';
        ch=getchar();
    }
    return x*f;
}
int n,m;
int a[N],b[N],c[N];
int pu[N];
bool f;
bool cmp(int l){
    for(int i=1;i<=m;i++) if(b[i]!=c[l+i-1]) return 0;
    return 1;
}
void dfs1(int u,int lim,int l,int r){
    if(f) return ;
    if(u==lim){
        /*printf("com\n");
        for(int i=1;i<=n-m;i++) cout<<pu[i]<<" ";
        printf("\nnum\n");
        for(int i=l;i<=r;i++) cout<<c[i]<<" ";
        cout<<"\n";*/
        if(cmp(l)) f=1;
        return ;
    }
    int tmp1=c[l],tmp2=c[l+1];
    c[r+1]=tmp1^tmp2;
    pu[u+1]=1;
    dfs1(u+1,lim,l+2,r+1);
    if(f) return ;
    c[l]=tmp1,c[l+1]=tmp2;
    tmp1=c[r],tmp2=c[r-1];
    pu[u+1]=2;
    c[l-1]=tmp1^tmp2;
    dfs1(u+1,lim,l-1,r-2);
    c[r]=tmp1,c[r-1]=tmp2;
}
void solve1(){
    f=0;
    for(int i=1;i<=n;i++) a[i]=read();
    for(int i=1;i<=m;i++) b[i]=read();
    for(int i=32;i<=n+31;i++) c[i]=a[i-31];
    dfs1(0,n-m,32,31+n);
    if(f){
        printf("Yes\n");
        for(int i=1;i<=n-m;i++) printf("%d ",pu[i]);
        printf("\n");
    }else{
        printf("No\n");
    }
}
void solve2(){
    for(int i=1;i<=n;i++) a[i]=read();
    for(int i=1;i<=m;i++) b[i]=read();
    int ans=a[1];
    for(int i=2;i<=n;i++){
        ans^=a[i];
    }
    if(ans==b[1]){
        printf("Yes\n");
        for(int i=1;i<=n-m;i++) printf("1");
        printf("\n");
    }else{
        printf("No\n");
    }
}
ll po[64];
int cw1[64],cw2[54];
bool cmp2(){
    for(int i=0;i<=31;i++) if(cw1[i]!=cw2[i]) return 0;
    return 1; 
}
void cw11(int num){
    for(int i=0;i<=31;i++){
        if(num&(1<<i)) cw1[i]++;
    }
}
void cw22(int num){
    for(int i=0;i<=31;i++){
        if(num&(1<<i)) cw2[i]++;
    }  
}
void solve3(){
    po[0]=1;
    for(int i=0;i<=40;i++) cw1[i]=cw2[i]=0;
    for(int i=1;i<=32;i++) po[i]=po[i-1]*2;
    for(int i=1;i<=n;i++) a[i]=read();
    for(int i=1;i<=m;i++) b[i]=read();
    for(int i=n,j=1;i>=1&&j<=n-m;i--,j++){
        a[i]^=a[i-1];
    }
    for(int i=1;i<=m;i++) cw11(a[i]);
    for(int i=1;i<=m;i++) cw22(b[i]);
    if(cmp2()){
        printf("Yes");
        for(int i=1;i<=(n-m);i++) printf("2");
        cout<<"\n";
    }else{
        printf("No\n");
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    c=read();T=read();
    while(T--){
        n=read();m=read();
        if(n<=30&&m<=30) solve1();
        else if(m==1) solve2();
        else solve3();
    }
    return 0;
}