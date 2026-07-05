#include<bits/stdc++.h>
// #define int long long
// #define mod 998244353
using namespace std;
inline int read(){
    int x=0,fl=1;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')fl=-1;ch=getchar();}
    while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
    return x*fl;
}
const int maxn=255;
const int inf=1e9;
bool mbe;

int op;
int n,m,a[maxn],b[maxn];
bool in(int l,int r){return l<=op&&op<=r;}
namespace sub1{
    int c[maxn];
    void sovle(){
        for(int s=0;s<(1<<n-m);s++){
            for(int i=1;i<=n;i++)c[i]=a[i];int nn=n;
            for(int i=0;i<n-m;i++){
                if(s&(1<<i)){
                    int v=c[nn-1]^c[nn];
                    for(int i=nn-2;i;i--)c[i+1]=c[i];
                    c[1]=v;
                }
                else{
                    int v=c[1]^c[2];
                    for(int i=3;i<=nn;i++)c[i-2]=c[i];
                    c[nn-1]=v;
                }
                nn--;
            }

            bool fl=1;for(int i=1;i<=m;i++)fl&=b[i]==c[i];
            if(fl){
                puts("Yes");
                for(int i=0;i<n-m;i++)printf("%d ",1+((s>>i)&1));puts("");
                return ;
            }
        }
        puts("No");
    }
}
void work(){
    n=read();m=read();
    for(int i=1;i<=n;i++)a[i]=read();
    for(int i=1;i<=m;i++)b[i]=read();
    if(in(1,2))return sub1::sovle();
}

bool med;
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    // cerr<<(&mbe-&med)/1024.0/1024.0<<"\n";
    // time_t st=clock();

    op=read();int T=read();
    while(T--)work();

    // time_t ed=clock();
    // cerr<<(ed-st)<<" ms\n";
}