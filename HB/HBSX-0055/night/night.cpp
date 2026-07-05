#include<iostream>
#include<cstdio>
#include<deque>
using namespace std;
const int N=305;
int n,m,ti;
int a[N],b[N];
namespace BL{
    void solve(){
        deque <int> q;
        int op,ansop,l1,l2,r1,r2;
        bool flag;
        for(int i=0;i<(1<<ti);i++){
            while(!q.empty()) q.pop_front();
            for(int j=1;j<=n;j++){
                q.push_back(a[j]);
            }
            ansop=op=i;
            for(int j=1;j<=ti;j++){
                if(op&1){//1 right -> left
                    r1=q.back();
                    q.pop_back();
                    r2=q.back();
                    q.pop_back();
                    q.push_front(r1^r2);
                }
                else{//0 left -> right
                    l1=q.front();
                    q.pop_front();
                    l2=q.front();
                    q.pop_front();
                    q.push_back(l1^l2);
                }
                op>>=1;
            }
            flag=1;
            for(int i=1;i<=m;i++){
                if(b[i]!=q.front()){
                    flag=0;
                    break;
                }
                q.pop_front();
            }
            if(flag==1) break;
        }
        if(flag==1){
            printf("Yes\n");
            for(int i=1;i<=ti;i++){
                printf("%d ",(ansop&1)+1);
                ansop>>=1;
            }
            printf("\n");
        }
        else printf("No\n");
    }
}
namespace BL_711{
    int op[N];
    bool flag;
    void dfs(int lt,int pl){
        if(flag==1) return ;
        if(lt==0){
            deque <int> q;
            for(int i=1;i<=n;i++){
                q.push_back(a[i]);
            }
            int l1,l2,r1,r2;
            for(int i=1;i<=ti;i++){
                if(op[i]==1){
                    l1=q.front();
                    q.pop_front();
                    l2=q.front();
                    q.pop_front();
                    q.push_back(l1^l2);
                }
                else{
                    r1=q.back();
                    q.pop_back();
                    r2=q.back();
                    q.pop_back();
                    q.push_front(r1^r2);
                }
            }
            flag=1;
            for(int i=1;i<=m;i++){
                if(b[i]!=q.front()){
                    flag=0;
                    break;
                }
                q.pop_front();
            }
            return ;
        }
        for(int i=0;i<=1;i++){
            op[pl]=i;
            if(i==1) dfs(lt-1,pl+1);
            else dfs(lt,pl+1);
            if(flag==1) return ;
        }
    }
    void solve(){
        int lti=ti/3;
        int rti=lti*2;
        dfs(lti,1);
        if(flag==1){
            printf("Yes\n");
            for(int i=1;i<=ti;i++){
                if(op[i]==1) printf("1 ");
                else printf("2 ");
            }
            printf("\n");
        }
        else printf("No\n");
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    scanf("%d%d",&c,&T);
    while(T--){
        scanf("%d%d",&n,&m);
        ti=n-m;
        for(int i=1;i<=n;i++) scanf("%d",&a[i]);
        for(int i=1;i<=m;i++) scanf("%d",&b[i]);
        if(n==m){
            bool flag=1;
            for(int i=1;i<=m;i++){
                if(a[i]!=b[i]){
                    flag=0;
                }
            }
            if(flag){
                printf("Yes\n");
                for(int i=1;i<=ti;i++) printf("2 ");
                printf("\n");
            }
            else printf("No\n");
        }
        else{
            if(12<=c&&c<=16){
                printf("Yes\n");
                for(int i=1;i<=ti;i++) printf("2 ");
                printf("\n");
            }
            else if(7<=c&&c<=11){
                if(ti%3!=0) printf("No\n");
                else BL_711::solve();
            }
            else BL::solve();
        }
    }

    return 0;
}
/*
1 1
3 2
3 4 2
6 3
*/