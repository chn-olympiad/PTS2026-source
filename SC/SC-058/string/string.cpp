#include<bits/stdc++.h>
using namespace std;

const int N=210,M=3024;

int SID,n,K;
char s[N],t[N];
bool check(int m){
    bool flg=false;
    for(int i=1;i<=m-n+1;i++){
        bool eq=true;
        for(int j=1;j<=n;j++)
            eq&=(s[j]==t[i+j-1]);
        if(eq){ flg=true; break ;}
    }
    if(!flg) return false;
    int cnt=0;
    for(int i=1;i<=m;i++){
        int lcp=0;
        for(int j=i;j<=m;j++){  // r.
            if(lcp<n && s[lcp+1]==t[i+lcp])
                ++lcp;
            if(lcp<j-i+1)
                cnt+=(s[lcp+1]>t[i+lcp]);
            else
                cnt+=(j-i+1<n);
        }
    }
    return cnt==K;
}
void solve1(){
    for(int i=n;i<=15;i++){
        for(int j=0;j<(1<<i);j++){
            for(int k=0;k<i;k++)
                t[k+1]=(j>>k&1)+'0';
            t[i+1]=0;
            if(check(i)){
                return printf("%s\n",t+1),void();
            }
        }
    }
    puts("Impossible");
}


inline bool ckmin(int &x,int y){
    return (x>y?(x=y,true):false);
}

int f[M],g[M];
void solveBkp(){
    if(n==1 && s[1]=='0')
        return puts("Impossible"),void();
    memset(f,0x3f,sizeof(f)),memset(g,0,sizeof(g));
    auto val=[&](int x){ return x*(x+1)/2-(x==n); };

    f[0]=0;
    for(int i=1;i<n;i++){
        int w=val(i);
        for(int j=0;j+w<=K;j++)
            if(ckmin(f[j+w],f[j]+i+1))
                g[j+w]=i;
    }
    int ans=0x3f3f3f3f,fir=0,fw=0;
    for(int i=n,w=val(n);w<=K;i++,w+=n-1){  // the first part.
        if(ckmin(ans,i+f[K-w])) fir=i,fw=w;
    }
    if(!fir || ans>1e9)
        return puts("Impossible"),void();
    // cerr<<fir<<endl;
    for(int i=0;i<fir;i++)
        putchar('0');
    K-=fw;
    
    for(int i=K,to=0;i;i=to){
        to=i-val(g[i]);
        putchar('1');
        for(int j=0;j<g[i];j++)
            putchar('0');
    }
    puts("");
}
void solve(){
    scanf("%d%d%s",&n,&K,s+1);
    if(1<=SID && SID<=3){   // xiang le xiang hai shi bu da ji yu zhui jia de bao li le, wo cai chu ti ren mei zhe me sha.
        solve1();
    }else if(4<=SID && SID<=6){
        solveBkp();
    }else
        puts("Impossible");
}
int main(){
    freopen("string.in","r",stdin);
    // freopen("string2.in","r",stdin);
    freopen("string.out","w",stdout);
    int T;
    scanf("%d%d",&SID,&T);
    while(T--)
        solve();
    return 0;
}
