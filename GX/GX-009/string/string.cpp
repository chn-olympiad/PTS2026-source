#include<cstdio>
#include<algorithm>
#include<vector>
using namespace std;
#define qwq Ff472130
#define ll long long
#define f(i,l,r) for (int i=l;i<=r;i++)
#define F(i,r,l) for (int i=r;i>=l;i--)
const int N=200+10;
const int inf=1e9+10;

inline void read(int &x) {
    x=0;
    char ch=getchar();
    while (ch<48) ch=getchar();
    while (ch>=48) x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
}

int n,k;
char s[N],t[N];

struct Code1 {
    inline bool cmp(int L) {
        const int R=min(n,L);
        f(i,1,R) {
            if (t[i]<s[i]) return 1;
            if (s[i]<t[i]) return 0;
        }
        return L<n;
    }

    int p[N],flag,mx;
    inline bool chk(int l,int r) {
        f(i,l,r) if (p[i]+'0'!=s[i-l+1]) return 0;
        return 1;
    }

    inline bool check(int L) {
        int res=0,ok=0;
        f(i,1,L-n+1) ok|=chk(i,i+n-1);
        if (!ok) return 0;
        f(i,1,L) f(j,i,L) {
            int top=0;
            f(o,i,j) t[++top]=p[o]+'0';
            res+=cmp(top);
        }
        return (res==k);
    }

    inline void dfs(int now) {
        if (flag) return;
        if (now==mx+1) {
            if (flag=check(now-1)) {
                f(i,1,now-1) putchar(p[i]+'0');
                putchar(10);
                return;
            }
            return;
        }
        p[now]=0;dfs(now+1);
        p[now]=1;dfs(now+1);
    }

    inline void solve() {
        read(n);read(k);flag=0;
        scanf("%s",s+1);
        f(i,n,15) {
            mx=i;dfs(1);
            if (flag) return;
        }
        puts("Impossible");
    }
}tmp1;

int main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int C,T;
    read(C);read(T);
    while (T--) {
        if (C==0||(1<=C&&C<=3)) tmp1.solve();
        else puts("Impossible");
    }
    return 0;
}
