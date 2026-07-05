#include<bits/stdc++.h>
using namespace std;
const int maxn=260;
int c,t,n,m,a[maxn],b[maxn],ans[maxn];
bool vis[maxn],f;
void dfs(int x){
    if(x==n-m+1){
        deque<int>dq;
        for(int i=1;i<=n;i++)
            dq.push_back(a[i]);
        for(int i=1;i<=n-m;i++)
            if(!vis[i]){
                int x=dq.front();
                dq.pop_front();
                int y=dq.front();
                dq.pop_front();
                dq.push_back(x^y);
            }
            else{
                int x=dq.back();
                dq.pop_back();
                int y=dq.back();
                dq.pop_back();
                dq.push_front(x^y);
            }
        bool flag=true;
        for(int i=1;i<=m;i++){
            flag&=(b[i]==dq.front());
            dq.pop_front();
        }
        if(flag){
            f=true;
            for(int i=1;i<=n-m;i++)
                ans[i]=vis[i]+1;
        }
        return;
    }
    vis[x]=true;
    dfs(x+1);
    vis[x]=false;
    dfs(x+1);
}
void solve2(){
    while(t--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++)
            scanf("%d",&a[i]);
        for(int i=1;i<=m;i++)
            scanf("%d",&b[i]);
        if(m==1){
            int res=0;
            for(int i=1;i<=n;i++)
                res^=a[i];
            if(res==b[1]){
                printf("Yes\n");
                for(int i=1;i<=n-m;i++)
                    printf("1 ");
                printf("\n");
            }
            else printf("No\n");
        }
        if(m==2){
            int res=0;
            for(int i=1;i<=n;i++)
                res^=a[i];
            if(res==b[1]||res==b[2]){
                printf("Yes\n");
                for(int i=1;i<=n-m;i++)
                    printf("1 ");
                printf("\n");
            }
            else printf("No\n");
        }
    }
}
void solveB(){
    while(t--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++)
            scanf("%d",&a[i]);
        for(int i=1;i<=m;i++)
            scanf("%d",&b[i]);
        int ida=4,idb=m;
        bool flag=true;
        for(idb=m;idb>=4&&ida<=n;idb--){
            int res=0;
            while(ida<=n&&res!=b[idb])
                res^=a[ida++];
            //cout<<res<<" "<<b[idb]<<"\n";
            if(res!=b[idb]){
                flag=false;
                break;
            }
        }
        if(flag){
            printf("Yes\n");
            for(int i=1;i<=n-m;i++)
                printf("1 ");
            printf("\n");
        }
        else printf("No\n");
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&c,&t);
    if(c>=4&&c<=6){
        solve2();
        return 0;
    }
    if(c>=7&&c<=11){
        solveB();
        return 0;
    }
    while(t--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++)
            scanf("%d",&a[i]);
        for(int i=1;i<=m;i++)
            scanf("%d",&b[i]);
        if(m==1){
            int res=0;
            for(int i=1;i<=n;i++)
                res^=a[i];
            if(res==b[1]){
                printf("Yes\n");
                for(int i=1;i<=n-m;i++)
                    printf("1 ");
                printf("\n");
            }
            else printf("No\n");
        }
        else{
            f=false;
            dfs(1);
            if(f){
                printf("Yes\n");
                for(int i=1;i<=n-m;i++)
                    printf("%d ",ans[i]);
                printf("\n");
            }
            else printf("No\n");
        }
    }
    return 0;
}
//12+6
//lian he sheng xuan hao nan
//wo hai shi tai cai le
//hai shi xu yao hao hao xue xi OI
//ming nian zai zhan
//QwQ from peas(wandou)
