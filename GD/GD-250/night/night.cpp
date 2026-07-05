#include<bits/stdc++.h>
using namespace std;
int C,n,m,op[100005],a[100005],c[100005],b[100005],flag;
void check(){
    if(flag) return;
    deque<int> l;
    l.clear();
    for(int i=1;i<=n;i++) l.push_back(a[i]);
    for(int i=1;i<=n-m;i++){
        if(op[i]==1){
            int xo=l.front();
            l.pop_front();
            xo^=l.front(),l.pop_front();
            l.push_back(xo);
        }else{
            int xo=l.back();
            l.pop_back();
            xo^=l.back(),l.pop_back();
            l.push_front(xo);
        }
    }
    for(int i=1;i<=m;i++) c[i]=l.front(),l.pop_front();
    for(int i=1;i<=m;i++) if(c[i]!=b[i]) return;
    flag=1;
    return;
}
void dfs(int u){
    if(flag) return;
    if(u>n-m){
        check();
        return;
    }
    if(flag) return;
    op[u]=1,dfs(u+1);
    if(flag) return;
    op[u]=2,dfs(u+1);
}
void work(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    for(int i=1;i<=m;i++) scanf("%d",&b[i]);
    if(m==1){
        int xo=0;
        for(int i=1;i<=n;i++) xo^=a[i];
        if(xo==b[1]){
            printf("Yes\n");
            for(int i=1;i<=n-m;i++) printf("1 ");
            printf("\n");
        }else{
            printf("No\n");
        }
        return;
    }
    if(C<=2){
        flag=0;
        dfs(1);
        if(flag){
            printf("Yes\n");
            for(int i=1;i<=n-m;i++) printf("%d ",op[i]);
            printf("\n");
        }else{
            printf("No\n");
        }
        return;
    }
    printf("No\n");
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int _;
    scanf("%d%d",&C,&_);
    while(_--) work();
}