#include <bits/stdc++.h>
using namespace std;
const int N = 2000;

int n,m,len;
int a[N],b[N];
int la,ra,lb,rb;
int t[N],c[N];
bool flag;
void dfs(int step) {
    if(flag) return;
    if(step==len+1) {
        la=500,ra=500+n-1;
        for(int i=la;i<=ra;i++) c[i]=a[i];
        for(int i=1;i<=len;i++) {
            if(t[i]==1) {
                c[++ra]=c[la]^c[la+1];
                la++;
                la++;
            }
            else {
                c[--la]=c[ra]^c[ra-1];
                --ra;
                --ra;
            }
        }
        flag=true;
        for(int i=0;i<m;i++) {
            if(c[i+la]!=b[i+lb]) {
                flag=false;
                break;
            }
        }
        return;
    }
    if(flag) return;
    t[step]=1;
    dfs(step+1);
    if(flag) return;
    t[step]=2;
    dfs(step+1);
}
void solve() {
    scanf("%d%d",&n,&m);
    len=n-m;
    for(la=500,ra=la-1;ra-la+1<n;ra++) scanf("%d",&a[ra+1]);
    for(lb=500,rb=lb-1;rb-lb+1<m;rb++) scanf("%d",&b[rb+1]);
    flag=false;
    dfs(1);
    if(flag) {
        printf("Yes\n");
        for(int i=1;i<=len;i++) printf("%d ",t[i]);
        printf("\n");
    }
    else printf("No\n");
}
int main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int C,T;
    scanf("%d%d",&C,&T);
    for(int i=1;i<=T;i++) {
        solve();
    }
    return 0;
}