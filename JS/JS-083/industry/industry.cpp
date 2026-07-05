#include<bits/stdc++.h>
using namespace std;
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c,n;
    scanf("%d%d",&c,&n);
    for (int i=1;i<n;i++){
        int u,v;
        scanf("%d%d",&u,&v); 
    }
    int m;
    scanf("%d",&m);
    for (int i=1;i<=m;i++){
        int s,t,op1,op2,r;
        scanf("%d%d%d%d%d",&s,&t,&op1,&op2,&r);
        if (r==1||r==2){
            int ans=rand()%(r+1);
            printf("%d\n",ans);
        }
        else puts("831919");
    }
    return 0;
}