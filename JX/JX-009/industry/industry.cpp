#include<bits/stdc++.h>
#define SX2026 using
#define RP namespace
#define PLUSPLUS std
SX2026 RP PLUSPLUS;
#define debug(x) cout<<"clock="<<clock()<<' '<<#x<<'='<<(x)<<'\n';
inline int rd(){int x=0,f=1;char ch=getchar();for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;for(;isdigit(ch);ch=getchar())x=(x<<3)+(x<<1)+(ch^48);return x*f;}
constexpr int N=1e5+5;
int du[N];
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    rd();int n=rd(),h=0;
    for(int i=1,u,v;i<n;++i)u=rd(),v=rd(),++du[u],++du[v];
    for(int i=1;i<=n;++i)if(du[i]>1){h=i;break;}
    int m=rd();
    while(m--){
        int s=rd(),t=rd(),ox=rd(),oy=rd(),r=rd(),cnt=0;
        vector<int>X,Y;
        if(s==t||ox==0)X.push_back(s);
        else if(s==h||t==h)X.push_back(s),X.push_back(t);
        else X.push_back(s),X.push_back(h),X.push_back(t);
        if(s==t||oy==0)Y.push_back(t);
        else if(s==h||t==h)Y.push_back(s),Y.push_back(t);
        else Y.push_back(s),Y.push_back(h),Y.push_back(t);
        for(auto x:X)for(auto y:Y){
            int f=0;
            if(x==y)f=1;
            else if(x==h||y==h)f=2;
            else f=3;
            if(f<=r)++cnt;
        }cout<<cnt<<'\n';
    }
}

