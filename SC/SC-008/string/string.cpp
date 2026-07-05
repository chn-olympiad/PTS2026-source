#include<bits/stdc++.h>
using namespace std;
int id,T;

const int maxn=2e2+10;
const int maxk=2e3+10;
char s[maxn];
int arr[maxn],brr[maxn];
int n,k;
bool chk(int n,int m){
    int res=0;
    bool qwq=false;
    for(int i=1;i<=m;i++){
        int lim=i-1;

        for(int j=i;j<=m&&(j-i+1<=n);j++){
            //fprintf(stderr,"%d %d",j,i);
            if(brr[j]<arr[j-i+1]){
                lim=m;
                break;
            }else if(brr[j]>arr[j-i+1]){
                break;
            }else{
                if(j-i+1!=n) lim=j;
                else qwq=true;
            }
        }
        res+=lim-i+1;
        //fprintf(stderr,"%d ",res);
    }
  //  fprintf(stderr,"%d\n",qwq);
    if(res==k) return true&&qwq;
    else return false;
}

int dp[maxk],pre[maxk];
void solve(){
    
    scanf("%d%d",&n,&k);
    scanf("%s",s+1);
    for(int i=1;i<=n;i++) arr[i]=s[i]-'0';
    if(id<=3){
        for(int j=n;j<=15;j++){
            for(int i=0;i<(1<<j);i++){
                for(int f=0;f<j;f++) brr[f+1]=((i>>f)&1);
                //fprintf(stderr,"%d ",i);
                if(chk(n,j)){
                    for(int f=1;f<=j;f++) printf("%d",brr[f]);
                    printf("\n");
                    return;
                }
            }
        }
        printf("Impossible\n");
    }else if(4<=id&&id<=6){
        
        int res=(n*(n-1))/2+(n-1);
        if(k<res){
            printf("Impossible\n");
           // fprintf(stderr,"qwq %d\n",n);
            return;
        }
        k=k-res;
        printf("0");
        n--;
        memset(dp,0x3f,sizeof(dp));
        memset(pre,-1,sizeof(pre));
        dp[0]=0;
        for(int i=1;i<=n;i++){
            int bons=i*(i+1)/2;
            for(int f=bons;f<=k;f++){
                if(dp[f-bons]+i+1<dp[f]){
                    dp[f]=dp[f-bons]+(i+1);
                    pre[f]=i;
                }
            }
        }
        int mn=0x3f3f3f3f;
        for(int i=0;i*n<=k;i++){
            mn=min(mn,i+dp[k-i*n]);
        }
       // fprintf(stderr,"%d %d\n",k,mn);
        for(int i=0;i*n<=k;i++){
            if(mn==i+dp[k-i*n]){
                for(int j=1;j<=n+i;j++) printf("0");
                k-=n*i;
                while(k){
                    printf("1");
                    for(int f=1;f<=pre[k];f++){
                        printf("0");
                    }
                    k-=pre[k]*(pre[k]+1)/2;
                }
                printf("\n");
                return;
            }
        }
    }else{
        printf("Impossible\n");
    }
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    
    scanf("%d%d",&id,&T);
    while(T--){
        solve();
    }
}