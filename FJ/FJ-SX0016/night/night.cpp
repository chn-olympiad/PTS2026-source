#include <bits/stdc++.h>
#define ll long long
#define pb push_back
#define R read()
#define fi first
#define se second
#define debug(...) fprintf(stderr,__VA_ARGS__)
using namespace std;
inline int read(){
    int x=0,fl=1; char c=getchar();
    while(c<'0'||c>'9') (c=='-'?fl=-1:1),c=getchar();
    while(c>='0'&&c<='9') x=x*10+c-'0',c=getchar();
    return x*fl;
}
const int inf=0x3f3f3f3f,N=255;
const ll INF=0x3f3f3f3f3f3f3f3f;
int C,n,m,a[N],b[N],s[N];
void qwq(){
    for(int i=1;i<=n-m;i++)
        printf("1 ");
    puts("");
}
namespace solve1{
    pair<int,int> f[N][N][2];
    // bitset<N> f[N];
    void dfs(int x,int y,int z){
        if(x==3) return;
        for(int o=1;o*3<=f[x][y][z].fi;o++){
            if((o+1)*3>f[x][y][z].fi)
                printf("2 2 "),dfs(x-f[x][y][z].fi,y-1,f[x][y][z].se),printf("1 ");
            else
                printf("2 2 1 ");
        }
    }
    void Main(){
        memset(f,0,sizeof f);
        f[3][3][0].fi=114514;
        for(int i=3;i<=n;i++){
            for(int j=3;j<=m;j++){
                for(int o=0;o<2;o++){
                    if(!f[i][j][o].fi) continue;
                    // debug("! %d %d\n",i,j);
                    for(int k=i+(o?4:1);k<=n;k+=3)
                        if(b[j+1]==(s[k]^s[i]))
                            f[k][j+1][o||k-i>1]={k-i,o};
                }
            }
        }
        puts(f[n][m][0].fi||f[n][m][1].fi?"Yes":"No");
        if(f[n][m][0].fi) dfs(n,m,0),puts("");
        else if(f[n][m][1].fi) dfs(n,m,1),puts("");
    }
}
namespace solve2{
    bool f[N][N][2],g[N][N][2];
    // pair<int,int> f[N][N][2];
    void Main(){
        memset(f,0,sizeof f),memset(g,0,sizeof g);
        int p,q;
        for(int i=1;i<=n;i++) if(a[i]==1){ p=i; break; }
        for(int i=1;i<=m;i++) if(b[i]==1){ q=i; break; }
        if(a[1]==1&&a[n]==1||b[1]==1&&b[n]==1){
            bool flag=n!=m;
            for(int i=1;i<=n&&!flag;i++) if(a[i]!=b[i]){ flag=1; break; }
            puts(flag?"No":"Yes");
            if(!flag) puts("");
            return;
        }
        f[p][q][0]=1;
        for(int i=p;i;i--){
            for(int j=q;j;j--){
                for(int o=0;o<2;o++){
                    if(!f[i][j][o]) continue;
                    for(int k=i-(o?4:1);k>0;k-=3)
                        if(b[j-1]==(s[i-1]^s[k-1]))
                            f[k][j-1][o||i-k>1]=1;
                }
            }
        }
        g[p+2][q+2][0]=1;
        for(int i=p+2;i<=n;i++){
            for(int j=q+2;j<=n;j++){
                for(int o=0;o<2;o++){
                    if(!g[i][j][o]) continue;
                    for(int k=i+(o?4:1);k<=n;k+=3)
                        if(b[j+1]==(s[k]^s[i]))
                            g[k][j+1][o||k-i>1]=1;
                }
            }
        }
        // debug("%d %d %d\n",p,q,g[n][m][1]);
        for(int i=0;i<p;i++){
            for(int j=q+1;j<=n+1;j++){
                int w=(i+(n-j+1)*2)%3;
                if(w==0) continue;
                for(int ox=0;ox<2;ox++){
                    // if(i==0&&ox==1) continue;
                    for(int oy=0;oy<2;oy++){
                        // if(j==n+1&&oy==1) continue;
                        if(i==0&&j==n&&oy) continue;
                        if(i==1&&j==n+1&&ox) continue;
                        if(w==1&&(s[i]^s[n]^s[j-1])==b[1]&&f[i+1][2][ox]&&g[j-1][m][oy]){
                            puts("Yes"),qwq();
                            return;
                        }
                        if(w==2&&(s[i]^s[n]^s[j-1])==b[m]&&f[i+1][1][ox]&&g[j-1][m-1][oy]){
                            puts("Yes"),qwq();
                            return;
                        }
                    }
                }
            }
        }
        puts("No");
    }
}
namespace solve3{
    deque<int> t,c;
    void Main(){
        c.clear();
        for(int i=1;i<=n;i++) c.pb(a[i]);
        // debug("A\n");
        for(int S=0;S<(1<<n-m);S++){
            t=c;
            for(int i=0;i<n-m;i++){
                if(S>>i&1){
                    int x=t.back(); t.pop_back();
                    t.push_front(x^t.back()),t.pop_back();
                }else{
                    int x=t.front(); t.pop_front();
                    t.push_back(x^t.front()),t.pop_front();
                }
            }
            for(int i=0;i<m;i++){
                if(b[i+1]!=t[i])
                    goto nxt;
            }
            puts("Yes");
            for(int i=0;i<n-m;i++)
                printf("%d ",(S>>i&1)+1);
            puts("");
            return;
            nxt:;
        }
        puts("No");
    }
}
namespace solve4{
    void Main(){
        int w=0;
        for(int i=1;i<=n;i++) w^=a[i];
        if(w==b[1])
            puts("Yes"),qwq();
        else
            puts("No");
    }
}
namespace solve5{
    void Main(){
        if(n<=5) return solve3::Main();
        for(int i=1;i<=n;i++){
            for(int j=i;j<=n;j++){
                int w=(i-1+(n-j)*2)%3;
                if(w==0) continue;
                int sa=0,sb=0;
                for(int x=1;x<=n;x++){
                    if(i<=x&&x<=j) sa^=a[x];
                    else sb^=a[x];
                }
                if(w==1&&sb==b[1]&&sa==b[2]||
                   w==2&&sb==b[2]&&sa==b[1]){
                    puts("Yes"),qwq();
                    return;
                }
            }
        }
        puts("No");
    }
}
void solve(){
    n=R,m=R;
    for(int i=1;i<=n;i++) a[i]=R;
    for(int i=1;i<=m;i++) b[i]=R;
    for(int i=1;i<=n;i++) s[i]=s[i-1]^a[i];
    int ss=0;
    for(int i=1;i<=m;i++) ss^=b[i];
    if(s[n]!=ss){ puts("No"); return; }
    if(m==1) solve4::Main();
    else if(C<=2) solve3::Main();
    else if(C<=6) solve5::Main();
    else if(7<=C&&C<=11) solve1::Main();
    else if(12<=C&&C<=16) solve2::Main();
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    C=R;
    for(int T=R;T--;solve());
    cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
    return 0;
}