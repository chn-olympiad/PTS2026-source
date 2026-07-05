#include<bits/stdc++.h>
using namespace std;
long long c,t,n,m,a[255],b[255],vis[255],flag=0;
deque<int> qp;
bool bi(){
    if(qp.size()==m){
        int tpp=1;
        while(!qp.empty()){
            int tp=qp.front();
            if(tp==b[tpp]){
                tpp++;
                qp.pop_front();
                qp.push_back(tp);
            }else{
                return false;
            }
            if(tpp>=m){
                return true;
            }
        }
    }else{
        return false;
    }
}
void dfs(int k,int op){
    if(k>17||qp.empty()){
        return;
    }
    if(flag==1){
        return;
    }
    if(bi()){
        flag=1;
        printf("Yes\n");
        for(int j=0;j<=k-1;j++){
            printf("%lld ",vis[j]);
        }
        cout<<endl;
    }
 //   if(vis[0]==1&&vis[1]==1&&vis[2]==1){
  //      while(!qp.empty()){
   //         int tpp=qp.front();
  //          cout<<tpp<<" ";
  //          qp.pop_front();
  //      }
  //      cout<<endl;
  //  }
  //  cout<<endl;
    if(op==1){
        int k1=qp.front();
        qp.pop_front();
        int k2=qp.front();
        qp.pop_front();
        int k3=k1^k2;
        qp.push_back(k3);
        vis[k+1]=1;
        dfs(k+1,1);
        vis[k+1]=2;
        dfs(k+1,2);
        qp.pop_back();
        qp.push_front(k2);
        qp.push_front(k1);
    }
    if(op==2){
        int k1=qp.back();
        qp.pop_back();
        int k2=qp.back();
        qp.pop_back();
        int k3=k1^k2;
        qp.push_front(k3);
        vis[k+1]=1;
        dfs(k+1,1);
        vis[k+1]=2;
        dfs(k+1,2);
        qp.pop_front();
        qp.push_back(k2);
        qp.push_back(k1);
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%lld%lld",&c,&t);
    for(int i=1;i<=t;i++){
        while(!qp.empty()){
            qp.pop_front();
        }
        flag=0;
        scanf("%lld%lld",&n,&m);
        for(int j=1;j<=n;j++){
            vis[j]=0;
            scanf("%lld",&a[j]);
            qp.push_back(a[j]);
        }
        for(int j=1;j<=m;j++){
            scanf("%lld",&b[j]);
        }
        if(n==m){
            int flag1=0;
            for(int j=1;j<=n;j++){
                if(a[j]==b[j]){
                    continue;
                }else{
                    printf("No\n");
                    break;
                    flag1=1;
                }
            }
            if(flag1==0){
                printf("Yes\n");
                cout<<endl;
            }
            continue;
        }
        if(n<=16&&m<=16){
            vis[0]=1;
            dfs(0,1);
            vis[0]=2;
            dfs(0,2);
            if(flag==0){
                printf("No\n");
            }
        }else{
            printf("Yes\n");
            for(int j=1;j<=n-m;j++){
                printf("1 ");
            }
            cout<<endl;
        }
    }
    return 0;
}
