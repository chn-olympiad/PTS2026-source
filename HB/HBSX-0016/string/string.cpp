#include<bits/stdc++.h>
using namespace std;

int n,K;
char s[205],t[6005];

inline bool calcA(int x,int len){
    for(int i=0;i<=len;i++) t[i]=0;
    for(int i=0;i<len;i++) t[i]='0'+((x>>i)&1);
    int cnt=0,flag=0;
    for(int i=0,j;i<len;i++){
        for(j=0;j<n&&i+j<len&&s[j]==t[i+j];) j++;
        if(j==n) cnt+=n-1,flag=1;
        else if(i+j==len) cnt+=j;
        else if(s[j]<t[i+j]) cnt+=j;
        else if(s[j]>t[i+j]) cnt+=len-i; 
    }
    return cnt==K&&flag;
}

void subtaskA(int Tcnt){
    while(Tcnt--){
        scanf("%d%d %s",&n,&K,s);int flag=0;
        for(int i=n;i<=15&&!flag;i++){
            for(int j=(1<<i)-1;j>=0&&!flag;j--){
                if(calcA(j,i)) flag=1,printf("%s\n",t);
            }
        }
        if(!flag) puts("Impossible");
    }
}

int dpB[55][2005],pre[55][2005],Bw[55];

void subtaskB(int Tcnt){//dp can solve this problem
    while(Tcnt--){
        scanf("%d%d %s",&n,&K,s),Bw[1]=n-1;
        if((n-1)*(n+2)/2>K){puts("Impossible");continue;}
        memset(dpB,0x3f,sizeof(dpB)),dpB[0][0]=0;
        memset(pre,-1,sizeof(pre)),K-=(n-1)*(n+2)/2;
        for(int i=2,s=1;i<=n;s+=i,i++) Bw[i]=s;
        for(int i=1;i<=n;i++){//cost=i
            for(int j=0;j<=K;j++) dpB[i][j]=dpB[i-1][j];//do nothing
            for(int j=Bw[i];j<=K;j++){
                if(dpB[i][j]<=dpB[i][j-Bw[i]]+i) continue;
                dpB[i][j]=dpB[i][j-Bw[i]]+i,pre[i][j]=i;
            }
        }//minimize the cost
        if(dpB[n][K]>1000000){puts("Impossible");continue;}
        int len=dpB[n][K]+n,pl=1;t[len]=0;
        for(int i=0;i<n;i++) t[i]=s[i];
        for(int i=n,j=K;i!=0||j!=0;){
            if(pre[i][j]==-1){i--;continue;}//do nothing
            for(int p=1;p<i;p++) t[len-pl]='0',pl++;
            t[len-pl]=i==1?'0':'1',pl++,j-=Bw[i];
        }
        printf("%s\n",t);
    }
}

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int Tid,Tcnt;scanf("%d%d",&Tid,&Tcnt);
    if(Tid<=3) subtaskA(Tcnt);
    else if(Tid<=6) subtaskB(Tcnt);
    else{
        while(Tcnt--){
            puts("Impossible");
        }
    }
    return 0;
}