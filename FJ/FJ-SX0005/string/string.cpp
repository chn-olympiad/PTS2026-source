#include <bits/stdc++.h>
using namespace std;
#define ll long long
inline ll read(){
    ll x=0; char ch; bool f=0;
    while(((ch=getchar())<'0'||ch>'9')&&ch!='-') ;
    if(ch=='-') f=1;
    else x=(ch^48);
    while((ch=getchar())>='0'&&ch<='9') x=(x<<1)+(x<<3)+(ch^48);
    return f?-x:x;
}
bool st1;
const int N=1e4+55+55,inf=1e8;
int n,k;
char s[N];
struct node{
    int le;
    char s[N];
    void re(){
        le=-1;
    }
}ans,nw;
int ck(node &nw){
    int c=0,ok=0;
    for(int i=1;i<=nw.le;i++){
        int j=0;
        while(i+j<=nw.le&&1+j<=n&&nw.s[i+j]==s[1+j]) j++;
        ok|=(j==n);
        if(1+j<=n&&i+j<=nw.le&&nw.s[i+j]<s[1+j]){
            c=c+nw.le-i+1;
        }
        else{
            c=c+min(n-1,j);
        }
    }
    return ok&&c==k;
}
void dfs(int x){
    nw.le=x-1;
    if(ck(nw)&&(ans.le==-1||ans.le>nw.le)){
        ans.le=nw.le;
        for(int i=1;i<=ans.le;i++) ans.s[i]=nw.s[i];
        return;
    }
    if(x>15) return;
    nw.s[x]='0';
    dfs(x+1);
    nw.s[x]='1';
    dfs(x+1);
}
void pr(){
    for(int i=1;i<=ans.le;i++) putchar(ans.s[i]); putchar('\n');
    // cout<<ck(ans)<<"!!"<<ans.le<<"!!\n";
}
struct nd{
    int le,s1,i,bz,co;
    void re(){
        le=inf,s1=-1,i=-1,bz=-1,co=-1;
    }
}f[3005][205][2];
void up(nd &x,nd y){
    if(y.le<x.le){
        x=y;
    }
}
namespace solve2{
    void solve(){
        for(int i=0;i<=k;i++){
            for(int j=0;j<=n;j++) f[i][j][0].re(),f[i][j][1].re();
        }
        f[0][0][0].le=0;
        for(int s1=0;s1<=k;s1++){
            for(int i=n;i>=0;i--){
                for(int bz=0;bz<2;bz++){
                    nd nw=f[s1][i][bz];
                    nw.s1=s1,nw.i=i,nw.bz=bz,nw.le++;
                    nw.co=0;
                    if(s1+min(n-1,i+1)<=k) up(f[s1+min(n-1,i+1)][min(n,i+1)][bz|(min(n,i+1)==n)],nw);
                    nw.co=1;
                    if(s1+0<=k) up(f[s1+0][0][bz],nw);
                }
            }
        }
        for(int i=1;i<=n;i++){
            up(f[k][0][1],f[k][i][1]);
        }
        if(f[k][0][1].le<=inf/2){
            int s1=k,i=0,bz=1;
            ans.le=0;
            nd nw; nw.re();
            while(1){
                if(s1==-1) break;
                if(f[s1][i][bz].co==-1) break;
                ans.s[++ans.le]=f[s1][i][bz].co+'0';
                nw=f[s1][i][bz];
                s1=nw.s1,i=nw.i,bz=nw.bz;
            }
            pr();
        }
        else{
            printf("Impossible\n");
        }
    }
}
namespace solve3{
    bitset<2005> f[2055][55][2];
    void solve(){
        for(int i=0;i<=k+n;i++){
            for(int j=0;j<=n;j++){
                for(int bz=0;bz<2;bz++){
                    f[i][j][bz]=0;
                }
            }
        }
        f[0][0][0][0]=1;
        for(int le=0;le<=k+n;le++){
            for(int i=0;i<=n;i++){
                for(int bz=0;bz<2;bz++){
                    f[le+1][0][bz]|=f[le][i][bz]<<le+1;
                    f[le+1][min(n,i+1)][bz|(min(n,i+1)==n)]|=f[le][i][bz]<<(min(n,i+1)<n?le+1:n-1);
                }
            }
        }
        for(int L=0;L<=k+n;L++){
            for(int I=0;I<=n;I++){
                if(f[L][I][1][k]){
                    ans.le=0;
                    // cerr<<L<<"!!"<<I<<","<<1<<","<<k<<"!!\n";
                    // for(int i=1;i<=L;i++) cout<<"0"; puts("");
                    // exit(0);
                    int s1=k,le=L,i=I,bz=1;
                    while(le>0){
                        int co=0,ok=0;
                        for(int j=0;!ok&&j<=n;j++){
                            if(!i&&s1>=le&&f[le-1][j][bz][s1-le]){
                                ok=1;
                                ans.s[++ans.le]='0';
                                s1=s1-le;
                                le--;
                                i=j; 
                                break;
                            }
                        }
                        for(int j=0;!ok&&j<=n;j++){
                            if(min(n,j+1)!=i) continue;
                            for(int b=0;!ok&&b<2;b++){
                                if((b|(i==n))!=bz) continue;
                                int va=(i<n?le:n-1);
                                if(s1>=va&&f[le-1][j][b][s1-va]){
                                    ok=1;
                                    ans.s[++ans.le]='1';
                                    s1=s1-va;
                                    le--;
                                    i=j;
                                    bz=b;
                                    break;
                                }
                            }
                        }
                        // cerr<<ans.le<<": "<<ok<<" "<<ans.s[ans.le]<<"!!"<<le<<","<<i<<","<<bz<<","<<s1<<"\n";
                        // assert(ok);
                    }
                    pr();
                    return;
                }
            }
        }
        printf("Impossible\n");
    }
}
void solve(){
    n=read(),k=read();
    scanf("%s",s+1);
    ans.re();
    dfs(1);
    if(ans.le!=-1){
        pr(); return;
    }
    int bz=1;
    for(int i=1;i<=n;i++) bz&=(s[i]=='0');
    if(bz){
        // cout<<"??\n";
        solve2::solve(); return;
    }
    bz=1;
    for(int i=1;i<=n;i++) bz&=(s[i]=='1');
    if(bz){
        solve3::solve(); return;
    }
    printf("Impossible\n");
}
bool st2;
int main(){
    // cout<<50*2e3*2e3*50/64; return 0;
    // cerr<<(&st1-&st2)/1024/1024; return 0;
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c=read(),T=read();
    while(T--) solve();
    return 0;
}
/*
jian tu
1.m<=15: bao sou
2.s[i]=0:
nex[i] biao shi i wang hou 0 de ji chang duan
1.cun zai i,nex[i]=n
2.nex[i]=(t[i]=='0'?nex[i+1]+1:0)
\sum min(n-1,nex[i])
f[s1][i] biao shi 
\sum =s1
dang qian nex = i,zui xiao chang du
f[s1][i]+1->f[s1+min(n-1,i+1)][min(n,i+1)] (0)
          ->f[s1+0][0] (1)


3.s[i]==1:
f[i][j][0/1][s1]biao shi 
le =i
nex =j
shi fou s chu xian
\sum =s1
shi fou ke xing

0: f[le+1][0][bz][s1+le]|=f[le][i][bz][s1]
1: f[le+1][min(n,i+1)][bz|(min(n,i+1)==n)][s1+(i<n?le:0)]|=f[le][i][s1]
*/