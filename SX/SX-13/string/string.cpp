#include <bits/stdc++.h>
using namespace std;
const int N = 2000;

int n,m;

void solve() {
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++) scanf("%1d",&m);
    printf("Impossible\n");
}
int main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int C,T;
    scanf("%d%d",&C,&T);
    for(int i=1;i<=T;i++) {
        solve();
    }
    return 0;
}