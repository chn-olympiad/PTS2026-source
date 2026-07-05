#include<bits/stdc++.h>
using namespace std;
const int N=20;
int n,m,c,T;
int a[N],b[N],op[N];
bool flag,ok;
deque<int>q;
void dfs(int x){
    if(x==n-m+1){
        q.clear();
        for(int i=1;i<=n;i++){
            q.push_back(a[i]);
        }
        for(int i=1;i<=n-m;i++){
            if(op[i]==1){
                int x=q.front();
                q.pop_front();
                int y=q.front();
                q.pop_front();
                q.push_back(x^y);
            }else{
                int x=q.back();
                q.pop_back();
                int y=q.back();
                q.pop_back();
                q.push_front(x^y);    
            }
        }
        bool flag=0;
        for(int i=0;i<(int)q.size();i++){
            if(b[i+1]!=q[i])flag=1;
        }
        if(!flag){
            ok=1;
            puts("Yes");
            for(int i=1;i<=n-m;i++)printf("%d ",op[i]);
            puts("");
        }
        return;
    }
    op[x]=1;
    dfs(x+1);
    if(ok)return;
    op[x]=2;
    dfs(x+1);
    if(ok)return;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++){
            scanf("%d",&a[i]);
        }
        for(int i=1;i<=m;i++){
            scanf("%d",&b[i]);
        }
        dfs(1);
        if(!ok){
            puts("No");
        }
        ok=0;
    }
    return 0;
}