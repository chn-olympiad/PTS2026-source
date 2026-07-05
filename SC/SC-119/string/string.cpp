#include<iostream>
#include<cstdio>
#include<vector>
#include<cstring>
#include<algorithm>
using std::cin;
using std::cout;
#define db(x...) fprintf(stderr,x)
struct Code {
    Code() {
        freopen("string.in","r",stdin);
        freopen("string.out","w",stdout);
        std::ios::sync_with_stdio(0);
        cin.tie(0),cout.tie(0);
        cout.flush();
    }
    ~Code() {
        cout.flush();
        fclose(stdin);
        fclose(stdout);
    }
} code;
const int N=2e2+11,K=2e3+11,INF=0x3f3f3f3f;
int n,k;
int s[N];
namespace BF {
    int b[N];
    int cmp(int *b,int len) {
        int i=1;
        for(;i<=std::min(n,len);i++) {
            if(b[i]>s[i]) return -1;
            if(b[i]<s[i]) return 1;
        }
        if(i==n+1) return 0;
        return 1;
    }
    void slv() {
        for(int l=n;l<=15;l++) {
            for(int S=0;S<(1<<l);S++) {
                for(int i=1;i<=l;i++) b[i]=(S<<1>>i&1);  
                bool fe=0;
                int ct=0;
                for(int i=1;i<=l;i++) {
                    if(i+n-1<=l) fe|=(!cmp(b+i-1,n));
                    for(int a=1;a<=l-i+1;a++)
                        if(cmp(b+i-1,a)==1) ct++;
                }
                // for(int i=1;i<=l;i++) db("%d",b[i]);
                if(fe&&ct==k) {
                    for(int i=1;i<=l;i++) cout<<b[i];
                    cout<<'\n';
                    return;
                }
            }
        }
        cout<<"Impossible\n";
    }
}
namespace A {
    int f[K][2],fr[K][2][2];
    int calc(int T) {
        int t=std::min(T,n-1);
        return (t*(t+1)>>1)+(T-t)*(n-1);
    }
    void slv() {
        if(n==1) return cout<<(k?"Impossible\n":"0\n"),void();
        for(int i=0;i<=k;i++)
            f[i][0]=f[i][1]=INF;
        f[0][0]=0;
        for(int i=0;i<=k;i++) {
            for(int o=0;o<2;o++) {
                for(int j=1;;j++) {
                    int t=calc(j);
                    if(i+t>k) break;
                    int to=o||(j>=n);
                    if(f[i][o]+j+1<f[i+t][to]) {
                        fr[i+t][to][0]=j;
                        fr[i+t][to][1]=o;
                        f[i+t][to]=f[i][o]+j+1;
                    }
                }
            }
        } 
        int x=k,y=1;
        if(f[x][y]==INF) cout<<"Impossible\n";
        else {
            while(x) {
                int f0=fr[x][y][0],f1=fr[x][y][1];
                for(int i=0;i<f0;i++) cout<<"0";
                x-=calc(f0),y=f1;
                if(x) cout<<"1";
            }
            cout<<'\n';
        }
    }
}
namespace B {
    const int M=60;
    int f[2][K][M][2];
    void slv() {
        for(int o=0;o<2;o++) 
            for(int i=0;i<=k;i++)
                for(int j=0;j<=n;j++)
                    f[o][i][j][0]=f[o][i][j][1]=-1;
        f[0][0][n][0]=0;
        int cur=0,lst=1;
        for(int l=1;l<=k+5;l++) {
            std::swap(cur,lst);
            // db("DP %d -------------------------------\n",l);
            for(int i=0;i<=k;i++)
                for(int j=0;j<=n;j++)
                    f[cur][i][j][0]=f[cur][i][j][1]=-1;
            for(int i=0;i<=k;i++)
                for(int j=0;j<=n;j++) {
                    for(int o=0;o<2;o++) {
                        if(f[lst][i][j][o]==-1) continue;
                        if(i+l<=k&&f[cur][i+l][0][o]==-1) {
                            // db("(%d %d %d) -> (%d %d %d)\n",i,j,o,i+l,0,o);
                            f[cur][i+l][0][o]=f[lst][i][j][o]<<1;
                        }
                        int tj=std::min(j+1,n);
                        int w=std::min(l,tj==n?n-1:l);
                        if(i+w<=k&&f[cur][i+w][tj][o||(l>=n&&tj==n)]==-1) {
                            // db("(%d %d %d) -> (%d %d %d)\n",i,j,o,i+w,tj,o||(l>=n&&tj==n));
                            f[cur][i+w][tj][o||(l>=n&&tj==n)]=f[lst][i][j][o]<<1|1;
                        }
                    } 
                }
            for(int j=0;j<=n;j++)
                if(f[cur][k][j][1]!=-1) {
                    for(int i=0;i<l;i++)     
                        cout<<(f[cur][k][j][1]>>i&1);
                    cout<<'\n';
                    return;
                }
            // db("\n\n");
        }
        cout<<"Impossible\n";
    }
}
int main() {
    int tid,T; cin>>tid>>T;
    while(T--) {
        cin>>n>>k;
        bool af=1,bf=1;
        for(int i=1;i<=n;i++) {
            char c; cin>>c;
            s[i]=c-'0';
            af&=(!s[i]);
            bf&=s[i];
        }
        if(af) A::slv();
        else if(tid<=3) BF::slv();
        else B::slv();
    }
    return 0;
}