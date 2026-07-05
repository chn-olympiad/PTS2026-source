#include <bits/stdc++.h>
using namespace std;
const int N=255;

int T;
int n,m;
int a[N],b[N];
set<vector<int> > vis[N];
int stk[N];

void dfs(vector<int> now) {
    // printf("dfs:");
    // for(int i:now) printf("%d ",i);printf("\n");
    // for(int i=1;i<=n-now.size();i++) printf("%d ",stk[i]);printf("\n");
    if(vis[now.size()].find(now)!=vis[now.size()].end()) return ;
    vis[now.size()].insert(now);
    if(now.size()==1) return ;
    vector<int> now1=now,now2=now;
    now1.push_back(now1[0]^now1[1]);
    reverse(now1.begin(),now1.end());
    now1.pop_back(),now1.pop_back();
    reverse(now1.begin(),now1.end());
    stk[n-now1.size()]=1;
    dfs(now1);
    reverse(now2.begin(),now2.end());
    now2.push_back(now2[0]^now2[1]);
    reverse(now2.begin(),now2.end());
    now2.pop_back(),now2.pop_back();
    stk[n-now1.size()]=2;
    dfs(now2);
}

int main() {
    freopen("data.in","r",stdin);
    freopen("bf.out","w",stdout);
    scanf("%*d%d",&T);
    while(T--) {
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++) scanf("%d",&a[i]);
        for(int i=1;i<=m;i++) scanf("%d",&b[i]);
        vector<int> arra,arrb;
        for(int i=1;i<=n;i++) arra.push_back(a[i]);
        for(int i=1;i<=m;i++) arrb.push_back(b[i]);
        for(int i=1;i<=n;i++) vis[i].clear();
        dfs(arra);
        if(vis[m].find(arrb)==vis[m].end()) printf("No\n");
        else printf("Yes\n");
    }
    return 0;
}
