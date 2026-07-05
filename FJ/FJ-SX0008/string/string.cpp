#include<cstdio>
#include<cstring>
#include<algorithm>
#include<string>
#define N 2005
using namespace std;

constexpr int inf=0x3f3f3f3f;
int T,cxk,n,k;
char s[N];
namespace sub1 {
    int f[N],g[N],pre[N];
    void solve() {
        if(n==1) {
            puts(k==0?s+1:"Impossible");
            return;
        }
        memset(f,0x3f,sizeof(f));
        memset(g,0x3f,sizeof(g));
        for(int i=1;;i++) {
            int s=i*(i+1)/2-max(i-n+1,0)*(max(i-n+1,0)+1)/2;
            if(s>k) break;
            f[s]=min(f[s],i);
            if(i>=n) g[s]=min(g[s],i),pre[s]=0;
        }
        for(int i=0;i<=k;i++) {
            for(int j=0;j<=k-i;j++) {
                if(g[i]+f[j]+1<g[i+j]) {
                    g[i+j]=g[i]+f[j]+1,pre[i+j]=i;
                }
            }
        }
        if(g[k]==inf) {
            puts("Impossible"); return;
        }
        int p=k;
        while(p!=0) {
            int q=pre[p];
            if(q==p) break;
            for(int i=1;i<=f[p-q];i++) putchar('0');
            if(q!=0) putchar('1');
            p=q;
        }
        puts("");
    }
}
namespace sub2 {
    string ss;
    bool check(string t) {
        int l=t.size(),cnt=0; bool flag=0;
        for(int i=0;i<l;i++) {
            string u;
            for(int j=i;j<l;j++) {
                u+=t[j];
                if(u==ss) flag=1;
                if(u<ss) cnt++;
            }
        }
        return flag&&cnt==k;
    }
    bool dfs(int d,string t) {
        if(check(t)) {
            for(auto c:t) putchar(c);
            puts(""); return 1;
        }
        if(d>15) return 0;
        if(dfs(d+1,t+'0')) return 1;
        if(dfs(d+1,t+'1')) return 1;
        return 0;
    }
    void solve() {
        ss="";
        for(int i=1;i<=n;i++) ss+=s[i];
        if(!dfs(1,"")) puts("Impossible");
    }
}
int main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&cxk,&T);
    XJX:while(T--) {
        scanf("%d%d%s",&n,&k,s+1);
        if(cxk>=4&&cxk<=6) sub1::solve();
        else sub2::solve();
    }
    return 0;
}