#include <bits/stdc++.h>
using namespace std;
const int N=310;
int c,T,n,m,a[N],b[N],xj[31],is0;
void insert(int x){
    for(int i=30;i>=0;i--){
        if((x>>i)&1){
            if(!xj[i]){
                xj[i]=x;
                break;
            }
            else x^=xj[i];
        }
    }
    if(!x)is0=1;
}
bool query(int x){
    if(!x)return is0;
    for(int i=30;i>=0;i--){
        if((x>>i)&1){
            if(!xj[i])return 0;
            x^=xj[i];
            if(!x)return 1;
        }
    }
    return 1;
}
bool ans3(){
    while(T--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++)scanf("%d",a+i);
        for(int i=1;i<=m;i++)scanf("%d",b+i);
        int sum=0;
        for(int i=1;i<=n;i++)sum^=a[i];
        if(sum==b[1]){
            printf("Yes\n");
            for(int i=1;i<=n;i++)printf("1 ");
            printf("\n");
        }
        else{
            printf("No\n");
        }
    }
    return 0;
}
bool ansA(){
    while(T--){
        scanf("%d%d",&n,&m);
        int sum1=0,sum2=0;
        for(int i=1;i<=n;i++)scanf("%d",a+i),sum1^=a[i];
        for(int i=1;i<=m;i++)scanf("%d",b+i),sum2^=b[i];
        if(sum1!=sum2){
            printf("No\n");
            continue;
        }
        int flag=0;
        for(int i=1;i<=n/3;i++){
            int t1=b[1]^a[(i-1)*3+1],t2=b[1]^a[i*3];
            int t3=b[2]^a[(i-1)*3+1],t4=b[2]^a[i*3];
            for(int j=0;j<=30;j++)xj[j]=0;is0=0;
            for(int j=1;j<=n/3;j++){
                if(i==j)continue;
                insert(b[(j-1)*3+1]^b[3*j-1]^b[3*j]);
            }
            if(query(t1)||query(t2)||query(t3)||query(t4)){
                flag=1;
                break;
            }
        }
        if(!flag)printf("No\n");
        else{
            printf("Yes\n");
            for(int i=1;i<=n-m;i++)printf("1 ");
            printf("\n");
        }
    }
    return 0;
}
bool ans12(){
    while(T--){
        scanf("%d%d",&n,&m);
        int sum1=0,sum2=0;
        for(int i=1;i<=n;i++)scanf("%d",a+i),sum1^=a[i];
        for(int i=1;i<=m;i++)scanf("%d",b+i),sum2^=b[i];
        if(sum1!=sum2){
            printf("No\n");
            continue;
        }
        if(n==m){
            int flag=0;
            for(int i=1;i<=n;i++)if(a[i]!=b[i])flag=1;
            if(flag)printf("No\n");
            else printf("Yes\n\n");
            continue;
        }
        int id=-1;
        for(int i=0;i<(1<<(n-m));i++){
            deque<int>d;
            for(int j=1;j<=n;j++)d.push_back(a[j]);
            for(int j=1;j<=n-m;j++){
                if((i>>j-1)&1){
                    int t1=d.back();d.pop_back();
                    int t2=d.back();d.pop_back();
                    d.push_front(t1^t2);
                }
                else{
                    int t1=d.front();d.pop_front();
                    int t2=d.front();d.pop_front();
                    d.push_back(t1^t2);
                }
            }
            id=i;
            for(int j=1;j<=m;j++)if(d[j-1]!=b[j]){id=-1;break;}
            if(id!=-1)break;
        }
        if(id==-1)printf("No\n");
        else{
            printf("Yes\n");
            for(int i=1;i<=n-m;i++){printf("%d ",((id>>i-1)&1)+1);}
            printf("\n");
        }
    }
    return 0;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&c,&T);
    if(c==3)return ans3();
    if(c==1||c==2)return ans12();
    if(c==5||c==6)return ansA();
    while(T--){
        scanf("%d%d",&n,&m);
        int sum1=0,sum2=0;
        for(int i=1;i<=n;i++)scanf("%d",a+i),sum1^=a[i];
        for(int i=1;i<=m;i++)scanf("%d",b+i),sum2^=b[i];
        if(sum1!=sum2){
            printf("No\n");
            continue;
        }
        for(int i=0;i<=30;i++)xj[i]=0;is0=0;
        for(int i=1;i<=n;i++)insert(a[i]);
        int flag=0;
        for(int i=1;i<=m;i++)flag|=(!query(b[i]));
        if(flag){
            printf("No\n");
            continue;
        }
        printf("Yes\n");
        for(int i=1;i<=n-m;i++)printf("1 ");
        printf("\n");
    }
    return 0;
}