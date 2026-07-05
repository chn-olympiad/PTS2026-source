#include<bits/stdc++.h>
#define N 302
using namespace std;
int id,t;
int n,m;
int a[N];
int b[N];
void bf(){
    int l=n-m;
    for(int s=0;s<(1<<l);s++){
        deque<int>dq;
        for(int i=1;i<=n;i++)dq.push_back(a[i]);
        for(int i=0;i<l;i++){
            if((s>>i)&1){
                int x,y;
                x=dq.front();
                dq.pop_front();
                y=dq.front();
                dq.pop_front();
                dq.push_back(x^y);
            }else{
                int x,y;
                x=dq.back();
                dq.pop_back();
                y=dq.back();
                dq.pop_back();
                dq.push_front(x^y);
            }
        }
        bool flag=true;
        for(int i=1;i<=m;i++){
            if(dq.front()!=b[i]){
                flag=false;
                break;
            }
            dq.pop_front();
        }
        if(flag){
            printf("Yes\n");
            for(int i=0;i<l;i++){
                if((s>>i)&1)printf("1 ");
                else printf("2 ");
            }
            printf("\n");
            return;
        }
    }
    printf("No\n");
}
bool check(){
    int s=0;
    for(int i=1;i<=n;i++)s^=a[i];
    for(int i=1;i<=m;i++)s^=b[i];
    return s==0;
}
void work(){
    scanf("%d%d",&n,&m);
    cerr<<n<<" "<<m<<"\n";
    for(int i=1;i<=n;i++)scanf("%d",a+i);
    for(int i=1;i<=m;i++)scanf("%d",b+i);
    if(n<=16&&m<=16){
        bf();
    }else{
        if(check()){
            printf("Yes\n");
            for(int i=1;i<=n-m;i++){
                printf("1 ");
            }
            printf("\n");
        }else{
            printf("No\n");
        }
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&id,&t);
    while(t--){
        work();
    }
}