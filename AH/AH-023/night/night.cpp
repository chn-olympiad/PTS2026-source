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
const int N=250;
int cc,Te,n,m,a[N*3+5],b[N+5];
bool ok; int l,r,ans[N+5];
void dfs(int x){
    if(x==n-m+1){
        bool fl=1;
        for(int i=1;i<=m;++i){
            if(a[l+i-1]!=b[i]){
                fl=0;
                break;
            }
        }
        if(fl){
            ok=1;
            puts("Yes");
            for(int i=1;i<=n-m;++i){
                write(ans[i]);
                putchar(' ');
            }
            putchar('\n');
        }
        return;
    }
    int tmp=0;

    ans[x]=1;
    ++r;
    tmp=a[r];
    a[r]=a[l]^a[l+1];
    l+=2;
    dfs(x+1);
    l-=2;
    a[r]=tmp;
    --r;
    if(ok) return;

    ans[x]=2;
    --l;
    tmp=a[l];
    a[l]=a[r]^a[r-1];
    r-=2;
    dfs(x+1);
    r+=2;
    a[l]=tmp;
    ++l;
}
void solve(){
    n=read(); m=read();
    for(int i=1;i<=n;++i) a[i]=read();
    for(int i=1;i<=m;++i) b[i]=read();
    if(n<=16 && m<=16){ // c<=2
        for(int i=n+1;i<=2*n;++i) a[i]=a[i-n];
        l=n+1; r=2*n;
        ok=0;
        dfs(1);
        if(!ok) puts("No");
        return;
    }
    if(m==1){ // c==3
        int x=0;
        for(int i=1;i<=n;++i) x^=a[i];
        if(x==b[1]){
            puts("Yes");
            for(int i=1;i<=n-m;++i){
                write(1); putchar(' ');
            }
            putchar('\n');
        }
        else puts("No");
        return;
    }
    if(n==m){
        bool fl=1;
        for(int i=1;i<=n;++i){
            if(a[i]!=b[i]){
                fl=0;
                break;
            }
        }
        if(fl){
            puts("Yes");
            putchar('\n');
        }
        else puts("No");
        return;
    }
    
    int sa=0,sb=0;
    for(int i=1;i<=n;++i) sa^=a[i];
    for(int i=1;i<=m;++i) sb^=b[i];
    if(sa!=sb) puts("No");
    else{
        puts("Yes");
        for(int i=1;i<=n-m;++i){
            write(1);
            putchar(' ');
        }
        putchar('\n');
    }
}
int main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cc=read(); Te=read();
    while(Te--){
        solve();
    }
    return 0;
}