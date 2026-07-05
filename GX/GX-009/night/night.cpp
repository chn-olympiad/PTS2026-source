#include<cstdio>
#include<algorithm>
#include<vector>
#include<queue>
using namespace std;
#define qwq Ff472130
#define ll long long
#define f(i,l,r) for (int i=l;i<=r;i++)
#define F(i,r,l) for (int i=r;i>=l;i--)
const int N=300+10;
const int inf=1e9+10;

inline void read(int &x) {
    x=0;
    char ch=getchar();
    while (ch<48) ch=getchar();
    while (ch>=48) x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
}

int n,m;
int a[N],b[N];

struct Code1 {
    inline void solve() {
        read(n);read(m);
        int sum=0;
        f(i,1,n) {
            int x;read(x);
            sum^=x;
        }
        read(m);
        if (sum==m) {
            puts("Yes");
            f(i,1,n-1) printf("1 ");
            putchar(10);
        }
        else puts("No");
    }
}tmp1;

struct Code2 {
    int p[N],flag;
    inline void calc() {
        deque<int> q;
        f(i,1,n) q.push_back(a[i]);
        f(i,1,n-m) {
            if (p[i]==1) {
                int x=q.front();q.pop_front();
                int y=q.front();q.pop_front();
                q.push_back(x^y);
            }
            else {
                int x=q.back();q.pop_back();
                int y=q.back();q.pop_back();
                q.push_front(x^y);
            }
        }
        f(i,1,m) {
            int now=q.front();q.pop_front();
            if (now!=b[i]) return;
        }
        flag=1;
        puts("Yes");
        f(i,1,n-m) printf("%d ",p[i]);
        putchar(10);
    }

    inline void dfs(int now) {
        if (flag) return;
        if (now==n-m+1) return calc(),void();
        p[now]=1;dfs(now+1);
        p[now]=2;dfs(now+1);
    }

    inline void solve() {
        read(n);read(m);flag=0;
        f(i,1,n) read(a[i]);
        f(i,1,m) read(b[i]);
        dfs(1);
        if (!flag) puts("No");
    }
}tmp2;

struct Code3 {
    struct Node{int l,r;};
    vector<Node> vec;

    inline void write() {
        puts("Yes");
        reverse(vec.begin(),vec.end());
        int tim=0;
        for (Node x:vec) {
            int len=x.r-x.l+1;
            while (len>4) {
                printf("2 2 1 ");
                len-=3;
                tim+=3;
            }
            printf("2 2 ");
            tim+=2;
        }
        while (tim<n-m) {
            printf("1 ");
            tim++;
        }
        putchar(10);
    }

    inline void solve() {
        vec.clear();
        read(n);read(m);
        f(i,1,n) read(a[i]);
        f(i,1,m) read(b[i]);
        if (n==m) {
            int flag=1;
            f(i,1,n) flag&=(a[i]==b[i]);
            if (flag) {
                puts("Yes");
                putchar(10);
            }
            else puts("No");
            return;
        }
        int now=4,len=0,res=0;
        while (now!=m&&a[now]==b[now]) now++;
        int lst=now;
        f(i,now,n) {
            len++;
            res^=a[i];
            if (now==m&&i==n) {
                if (res==b[now]&&len%3==1) {
                    now++;
                    vec.push_back({lst,i});
                }
                continue;
            }
            if (res==b[now]&&len%3==1&&len!=1) {
                vec.push_back({lst,i});
                lst=i+1;len=0;res=0;now++;
            }
        }
        if (now!=m+1) puts("No");
        else write();
    }
}tmp3;

struct Code4 {
    inline void solve() {
        read(n);read(m);
        f(i,1,n) read(a[i]);
        f(i,1,m) read(b[i]);
        if (n==m) {
            int flag=1;
            f(i,1,n) flag&=(a[i]==b[i]);
            if (flag) {
                puts("Yes");
                putchar(10);
            }
            else puts("No");
            return;
        }
        int r1=0,r2=0;
        f(i,1,n) r1^=a[i];
        f(i,1,n) f(j,i,n) {
            f(o,i,j) r2^=a[o];
            int l1=i-1,l2=n-j+1;
            if ((l2/2+l1-(l2&1))%3!=1) continue;
            if (r2!=b[2]||(r1^r2)!=b[1]) continue;
            puts("Yes");
            f(k,1,n-m) printf("1 ");
            return;
        }
        f(i,1,n) f(j,i,n) {
            f(o,i,j) r2^=a[o];
            int l2=i-1,l1=n-j+1;
            if ((l2/2+l1-(l2&1))%3!=1) continue;
            if (r2!=b[1]||(r1^r2)!=b[2]) continue;
            puts("Yes");
            f(k,1,n-m) printf("1 ");
            return;
        }
        puts("No");
    }
}tmp4;

int main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int C,T;
    read(C);read(T);
    while (T--) {
        if (C==3) tmp1.solve();
        if (C==1||C==2) tmp2.solve();
        if (7<=C&&C<=11) tmp3.solve();
        if (4<=C&&C<=6) tmp4.solve();
    }
    return 0;
}

/*
dabuwanle qwq
*/
