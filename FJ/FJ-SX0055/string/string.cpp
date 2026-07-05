#include<bits/stdc++.h>
using namespace std;
#define maxn 205
#define maxm 3005
#define ll long long 
#define frp freopen
#define fio(in,out) frp(in,"r",stdin),frp(out,"w",stdout)
void bug(){cout<<endl;}
template<typename T,typename ... Ts>
void bug(T x,Ts ... y){cout<<x<<" ",bug(y...);}
template<typename T=int>
T read(){
    T res=0,f=1;char c;
    for(;(c=getchar())<'0'||c>'9';c=='-'?f=-f:0);
    while(c>='0'&&c<='9')res=(res<<3)+(res<<1)+c-'0',c=getchar();
    return res*f;
}
int n,k,m,nw,ans,f[maxn][maxm];
string s,t;
bool fl=0;
int cmp(int l,int r){
    int i;
    
    for(i=0;i<min(r-l+1,n);++i)if(s[i]!=t[i+l])
        return s[i]>t[i+l];
    if(r-l+1==n)return -1;
    return r-l+1<n;
}
bool chk(){
    int i,j,ret=0,p=0;
    for(i=0;i<m;++i)for(j=i;j<m;++j){
        int x=cmp(i,j);
        if(x==1)++ret;
        if(x==-1)p=1;

    }
    return ret==k&&p;
}
void dfs(int x){
    if(x>=m){//bug("!",t);
        if(chk()){
            fl=1;
            printf("%s\n",t.c_str());
        }
        return;
    }
    t[x]='0',dfs(x+1);
    if(fl)return;
    t[x]='1',dfs(x+1);
}
void solve1(){
    int i;
    for(m=n;m<=15;++m){
        t.resize(m);
        dfs(0);
        if(fl)break;
    }
    if(!fl)puts("Impossible");
}
const int inf=0x3f3f3f3f;
void solve2(){
    int i,j,L=n-1;
    if(n==1||k<n*(n+1)/2-1){
        puts("Impossible");
        return;
    }
    k-=n*(n+1)/2-1;
    memset(f,63,sizeof(f));
    f[0][0]=0;
    for(i=1;i<n;++i)for(j=0;j<=k;++j){
        f[i][j]=f[i-1][j];
        if(j>=i*(i+1)/2)f[i][j]=min(f[i][j],f[i][j-i*(i+1)/2]+1+i);
    }
    // bug("!",f[n-1][1847]);
    ans=0x3f3f3f3f,nw=0;
    for(i=0,j=0;i<=k;i+=L,++j){
        if(ans>j+f[n-1][k-i])ans=j+f[n-1][k-i],nw=j;
    }
    if(nw==0){
        puts("Impossible");
        return;
    }
    printf("%s",s.c_str());
    for(i=1;i<=nw;++i)printf("0");
    nw=k-nw*L;
    for(i=n-1;i;--i){
        int w=i*(i+1)/2;
        for(j=0;j<=nw/w;++j){
            if(f[i][nw]==f[i-1][nw-w*j]+(1+i)*j){
                nw-=w*j;//bug("!",i,j,nw,f[i-1][nw]);
                while(j){
                    printf("1");
                    for(int k=1;k<=i;++k)printf("0");
                    --j;
                }
                break;
            }
        }
    }
    puts("");
}
void solve3(){
    int i,j;
    if(k<n*(n+1)/2-1){
        puts("Impossible");
        return;
    }
    
}
int main(){
    fio("string.in","string.out");
    read();
    int i,T=read();
    while(T--)
    {
        n=read(),k=read();
        cin>>s;fl=0;
        bool ck1=1,ck2=1;
        for(i=0;i<n;++i)if(s[i]!='0')ck1=0;
        if(ck1){
            solve2();
            continue;
        }
        for(i=0;i<n;++i)if(s[i]!='1')ck2=0;
        if(ck2){
            solve3();
            continue;
        }
        if(n<=15){
            solve1();
            continue;
        }
        puts("Impossible");
    }
    return 0;
}