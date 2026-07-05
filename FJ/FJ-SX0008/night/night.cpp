#include<cstdio>
#include<deque>
#define N 255
using namespace std;

int cxk,T,n,m,a[N],b[N];
namespace sub1 {
    deque<int> A,B;
    bool dfs(int d,int state,deque<int> q) {
        if(d>n-m) {
            if(q!=B) {
                return 0;
            }
            puts("Yes");
            for(int i=0;i<n-m;i++) putchar('1'+(state>>i&1)),putchar(' ');
            puts(""); return 1;
        }
        deque<int> temp=q;
        int x=temp.front(); temp.pop_front();
        int y=temp.front(); temp.pop_front(),temp.push_back(x^y);
        if(dfs(d+1,state,temp)) return 1;
        temp=q;
        x=temp.back(),temp.pop_back();
        y=temp.back(),temp.pop_back(),temp.push_front(x^y);
        if(dfs(d+1,state|1<<d-1,temp)) return 1;
        return 0;
    }
    void solve() {
        A.clear(),B.clear();
        for(int i=1;i<=n;i++) A.push_back(a[i]);
        for(int i=1;i<=m;i++) B.push_back(b[i]);
        if(!dfs(1,0,A)) puts("No");
    }
}
namespace sub2 {
    void solve() {
        int xsum=0;
        for(int i=1;i<=n;i++) xsum^=a[i];
        if(xsum!=b[1]) {
            puts("No"); return;
        }
        puts("Yes");
        for(int i=1;i<=n-m;i++) printf("1 ");
        puts("");
    }
}
int main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&cxk,&T);
    XJX:while(T--) {
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++) scanf("%d",&a[i]);
        for(int i=1;i<=m;i++) scanf("%d",&b[i]);
        if(cxk<=2) sub1::solve();
        else sub2::solve();
    }
    return 0;
}