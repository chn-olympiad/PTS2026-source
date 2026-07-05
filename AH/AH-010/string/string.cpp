#include <bits/extc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

const int N=205,K=3e3+5;
int n,k; char s[N];
int b[N],d[N],to[N][2],g[N];
const int S=1e5+5;
char ans[S]; int cc;

struct node { 
    int x,y,z,w; 
    bool operator < (const node e) const {
        if(x!=e.x) return x<e.x;
        if(y!=e.y) return y<e.y;
        if(z!=e.z) return z<e.z;
        return w<e.w;
    }
};
const ull B1=1e4,B2=1e8,B3=1e12;
struct nc { int x,y,z,w,c; };
ull hsh(node x) { return B1*x.x+B2*x.y+B3*x.z+x.w; }
ull hc(nc x) { return (B1*x.x+B2*x.y+B3*x.z+x.w)*2+x.c; }
__gnu_pbds::gp_hash_table<ull,ull> la;
queue<ull> q;

void wk() {
    scanf("%d%d%s",&n,&k,s+1);
    for(int i=2;i<=n;++i) {
        int x=b[i-1]; b[i]=0;
        for(;;) {
            if(s[x+1]==s[i]) { b[i]=x+1; break; }
            if(!x) break; x=b[x];
        }
    }
    for(int i=0;i<=n;++i) {
        for(int j=0;j<=1;++j) {
            int x=i; to[i][j]=0;
            for(;;) {
                if(s[x+1]==j+'0') { to[i][j]=x+1; break; }
                if(!x) break; x=b[x];
            }
        }
    }
    memset(g,0,sizeof g);
    g[0]=(s[1]=='1');
    for(int i=1;i<=n;++i) g[i]=g[b[i]]+(s[i+1]=='1');
    memset(d,0,sizeof d);
    for(int i=1;i<=n;++i) d[i]=d[b[i]]+1;
    la.clear();
    for(;!q.empty();q.pop());
    int x,y,z,w,xx,yy,zz,ww;
    la[hsh((node){0,0,0,0})]=0;
    q.push(hsh((node){0,0,0,0}));
    for(ull pp;!q.empty();) {
        pp=q.front(); q.pop();
        w=pp&1; z=(pp/B3)%B1; y=(pp/B2)%B1; x=(pp/B1)%B1;
        for(int i=0;i<=1;++i) {
            xx=to[x][i]; yy=y+(!i?g[x]:0); zz=z+yy+d[xx]-(xx==n); ww=(w|(xx==n));
            node to=(node){xx,yy,zz,ww};
            if(zz>k) continue; 
            if(la.find(hsh(to))==la.end()) {
                q.push(hsh(to));
                la[hsh(to)]=hc((nc){x,y,z,w,i});
                if(zz==k && ww) { 
                    ans[cc=1]='0'+i;
                    for(ull qwq;x || y || z || w;) {
                        qwq=la[hsh((node){x,y,z,w})];
                        xx=(qwq/2/B1)%B1;
                        yy=(qwq/2/B2)%B1;
                        zz=(qwq/2/B3)%B1;
                        ww=(qwq/2)%B1;
                        ans[++cc]='0'+(qwq&1);
                        x=xx,y=yy,z=zz,w=ww;
                    }
                    ans[cc+1]=0;
                    reverse(ans+1,ans+cc+1);
                    printf("%s\n",ans+1);
                    return ;
                }
            }
        }
    }
    printf("Impossible\n");
}

signed main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    int c,t; scanf("%d%d",&c,&t);

    for(;t--;) wk();

    return 0;
}