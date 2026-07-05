#include<bits/stdc++.h>
using namespace std;
const int N=205,M=3005;
int C,T,n,k,a[N],c[N],f[M],g[M];
bool cmp(int l,int r){
    for(int i=l,j=1;i<=r&&j<=n;++i,++j)
        if(a[i]!=c[j])return a[i]<c[j];
    return r-l+1<n;
}bool ck(int l,int r){
    if(r-l+1!=n)return 0;
    for(int i=l,j=1;i<=r&&j<=n;++i,++j)
        if(a[i]!=c[j])return 0;
    return 1;
}void solve1(){
    cin>>n>>k;
    for(int i=1;i<=n;++i){
        char ch;cin>>ch;c[i]=ch-'0';
    }for(int i=n;i<=15;++i){
        int o=0;
        for(int t=0;t<(1<<i);++t){
            for(int j=1;j<=i;++j)
                a[j]=(t>>j-1)&1;
            int res=0,ser=0;
            for(int l=1;l<=i;++l)
                for(int r=l;r<=i;++r){
                    if(cmp(l,r))++res;
                    if(ck(l,r))ser=1;
                }
            if(res==k&&ser){
                o=1;
                for(int j=1;j<=i;++j)
                    cout<<a[j];cout<<'\n';
                break;
            }
        }if(o)break;
        if(i==15)cout<<"Impossible\n";
    }
}void print(int x){
    if(g[x]){
        print(x-(g[x]*(g[x]+1)/2));
        cout<<1;
        for(int i=1;i<=g[x];++i)
            cout<<0;
    }else{
        for(int i=1;i<=f[x];++i)
            cout<<0;
    }
}
void solve2(){
    cin>>n>>k;
    for(int i=1;i<=n;++i){
        char ch;cin>>ch;c[i]=ch-'0';
    }
    memset(f,0x3f,sizeof(f));
    memset(g,0,sizeof(g));
    for(int i=0;n*(n+1)/2-1+i*(n-1)<=k;++i)
        f[n*(n+1)/2-1+i*(n-1)]=n+i,
        g[n*(n+1)/2-1+i*(n-1)]=0;
    for(int i=0;i<=k;++i){
        for(int j=1;j*(j+1)/2<=i&&j<n;++j){
            if(f[i-j*(j+1)/2]+j+1<f[i])
                f[i]=f[i-j*(j+1)/2]+j+1,g[i]=j;
        }
    }if(f[k]==0x3f3f3f3f)cout<<"Impossible\n";
    else print(k),cout<<'\n';
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>C>>T;
    if(1<=C&&C<=3){while(T--)solve1();}
    if(4<=C&&C<=6){while(T--)solve2();}
    return 0;
}