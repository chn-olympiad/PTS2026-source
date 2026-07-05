#include<bits/stdc++.h>
#define SX2026 using
#define RP namespace
#define PLUSPLUS std
SX2026 RP PLUSPLUS;
#define debug(x) cout<<"clock="<<clock()<<" "<<#x<<"="<<(x)<<'\n'
inline int rd(){int x=0,f=1;char ch=getchar();for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;for(;isdigit(ch);ch=getchar())x=(x<<3)+(x<<1)+(ch^48);return x*f;}
constexpr int N=255;
int a[N],b[N],c[N],seq[N],C,n,m,flag=0,seqbak[N];
void dfs(int lyr){
    if(flag==1)return;
    if(lyr>n-m){
        list<int>l;
        for(int i=1;i<=n-m;++i)cout<<seq[i]<<" \n"[i==n-m];
        for(int i=1;i<=n;++i)l.push_back(a[i]);
        for(int i=1;i<=n-m;++i){
            if(seq[i]==1){
                int a=l.front();l.pop_front();
                int b=l.front();l.pop_front();
                l.push_back(a^b);
            }else{
                int a=l.back();l.pop_back();
                int b=l.back();l.pop_back();
                l.push_front(a^b);
            }
        }int cnt=0,t=1;
        while(!l.empty())c[++cnt]=l.front(),l.pop_front();
        for(int i=1;i<=m;++i)cout<<c[i]<<" \n"[i==m];
        for(int i=1;i<=m;++i)if(c[i]!=b[i]){t=0;break;}
        if(t==1){
            flag=1;
            for(int i=1;i<=n-m;++i)seqbak[i]=seq[i];
        }return;
    }else{
        seq[lyr]=1;dfs(lyr+1);
        seq[lyr]=2;dfs(lyr+1);
    }
}void solve(){
    n=rd(),m=rd();flag=0;
    for(int i=1;i<=n;++i)a[i]=rd();
    for(int i=1;i<=m;++i)b[i]=rd();
    if(C<=2){
        dfs(1);
        if(flag){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;++i)cout<<seqbak[i]<<' ';
            putchar(10);
        }else cout<<"No\n";
    }else{
        int t=0;
        for(int i=1;i<=n;++i)t^=a[i];
        if(t==b[1]){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;++i)cout<<"1 ";
            cout<<'\n';
        }else cout<<"No\n";
    }
}signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    C=rd();int T=rd();
    while(T--)solve();
}/*
0 5
7 2
3 3 5 6 1 2 8
11 3

3 1
2 1
1 2
0
*/
