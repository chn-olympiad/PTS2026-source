#include<bits/stdc++.h>
using namespace std;
deque<int> a;
int b[20],ans[20],n,m,c;
bool dfs(int x){
    if(x>n-m){
        int ook=1;
        for(int i=1;i<=m;i++){
            ook&=(b[i]==a.front());
            a.push_back(a.front());
            a.pop_front();
        }
        return ook;
    }
    int xx=a.front();
    a.pop_front();
    int yy=a.front();
    a.pop_front();
    a.push_back(xx^yy);
    ans[x]=1;
    int ook=dfs(x+1);
    a.pop_back();
    a.push_front(yy);
    a.push_front(xx);
    if(ook)return 1;
    xx=a.back();
    a.pop_back();
    yy=a.back();
    a.pop_back();
    a.push_front(xx^yy);
    ans[x]=2;
    ook=dfs(x+1);
    a.pop_front();
    a.push_back(yy);
    a.push_back(xx);
    if(ook)return 1;
    return 0;
}
void solve(){
    scanf("%d%d",&n,&m);
    if(c>3){
        int as=0,bs=0;
        for(int i=1,x;i<=n;i++){
            scanf("%d",&x);
            as^=x;
        }
        for(int i=1,x;i<=m;i++){
            scanf("%d",&x);
            bs^=x;
        }
        if(as!=bs)puts("No");
        else{
            puts("Yes");
            for(int i=1;i<=n-m;i++)printf("1 ");
            printf("\n");
        }
        return ;
    }
    if(c>2){
        int res=0;
        for(int i=1,x;i<=n;i++){
            scanf("%d",&x);
            res^=x;
        }
        int y;
        scanf("%d",&y);
        if(res!=y)puts("No");
        else{
            puts("Yes");
            for(int i=1;i<n;i++)printf("1 ");
            printf("\n");
        }
        return ;
    }
    while(a.size())a.pop_back();
    for(int i=1,x;i<=n;i++){
        scanf("%d",&x);
        a.push_back(x);
    }
    for(int i=1;i<=m;i++)scanf("%d",&b[i]);
    if(dfs(1)){
        puts("Yes");
        for(int i=1;i<=n-m;i++)printf("%d ",ans[i]);
        printf("\n");
    }else puts("No");
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int T;
    scanf("%d%d",&c,&T);
    while(T--)solve();
    return 0;
}