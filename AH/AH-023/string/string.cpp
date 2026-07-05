#include <bits/stdc++.h>
using namespace std;
int read(){
    int xx=0,ff=1;
    char ch=getchar();
    while(ch<'0' || ch>'9'){
        if(ch=='-') ff=-1;
        ch=getchar();
    }
    while(ch>='0' && ch<='9'){
        xx=xx*10+(ch-'0');
        ch=getchar();
    }
    return xx*ff;
}
void write(int xx){
    if(xx<0){
        putchar('-');
        xx=-xx;
    }
    if(xx>=10) write(xx/10);
    putchar(xx%10+'0');
}
const int N=200,K=3000,oo=1e9,M=1e5;
int cc,Te,n,k,s[N+5],t[M+5],res,ans[M+5];
char str[N+5];
int calc(int m){
    if(m<=n) return oo;
    bool hv=0;
    for(int i=1;i<=m-n+1;++i){
        bool fl=1;
        for(int j=1;j<=n;++j){
            if(t[i+j-1]!=s[j]){
                fl=0;
                break;
            }
        }
        if(fl){
            hv=1;
            break;
        }
    }
    if(!hv) return oo;
    int ss=0;
    for(int i=1;i<=m;++i){
        int zt=0; // 0: =    1: <      2: >
        for(int j=1;j<=m-i+1;++j){
            if(!zt){
                if(j<=n){
                    if(t[i+j-1]<s[j]) zt=1;
                    else if(t[i+j-1]>s[j]) zt=2;
                }
                else zt=2;
            }
            if((j<n && zt!=2) || (j>=n && zt==1)){
                ++ss;
                if(ss>k) return oo;
            }
        }
    }
    if(ss==k) return m;
    else return oo;
}
void chk(int m){
    if(res>m){
        res=m;
        for(int i=1;i<=m;++i) ans[i]=t[i];
    }
}
void dfs(int m){
    if(m==16) return;
    t[m]=0;
    chk(calc(m));
    t[m]=1;
    chk(calc(m));
    if(res>m+1){
        t[m]=0;
        dfs(m+1);
        t[m]=1;
        dfs(m+1);
    }
}
void solve(){
    n=read(); k=read();
    scanf("%s",str);
    for(int i=1;i<=n;++i) s[i]=(str[i-1]=='1');
    if(n==1 && s[1]==0){
        puts("Impossible");
        return;
    }
    if(cc<=3){
        res=oo;
        dfs(1);
        if(res==oo) puts("Impossible");
        else{
            for(int i=1;i<=res;++i) putchar(ans[i]+'0');
            putchar('\n');
        }
        return;
    }
    else if(cc>=4 && cc<=6){
        if(n*(n+1)/2-1>k) puts("Impossible");
        else{
            for(int i=1;i<=n;++i) ans[i]=0;
            k-=(n*(n+1)/2-1);
            vector<int> w(n+5,0),c(n+5,0),f(k+5,oo);
            vector<vector<int> > s(n+5,vector<int>(k+5,0));
            for(int i=1;i<=n;++i) w[i]=i*(i+1)/2-(i==n), c[i]=i+1;
            w[n+1]=n-1; c[n+1]=1;
            f[0]=0;
            for(int i=1;i<=n+1;++i){
                for(int j=w[i];j<=k;++j){
                    int z=f[j-w[i]]+c[i];
                    if(f[j]>z){
                        f[j]=z;
                        s[i][j]=s[i][j-w[i]]+1;
                    }
                }
            }
            int m=n;
            for(int i=n+1;i>=1 && k;--i){
                if(s[i][k]){
                    if(i==n+1){
                        for(int o=1;o<=s[i][k];++o) ans[++m]=0;
                    }
                    else{
                        for(int o=1;o<=s[i][k];++o){
                            ans[m+1]=1;
                            for(int j=m+2;j<=m+i+1;++j) ans[j]=0;
                            m+=i+1;
                        }
                    }
                    k-=s[i][k]*w[i];
                }
            }
            for(int i=1;i<=m;++i) putchar(ans[i]+'0');
            putchar('\n');
        }
        return;
    }
    puts("Impossible");
}
int main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cc=read(); Te=read();
    while(Te--){
        solve();
    }
    return 0;
}