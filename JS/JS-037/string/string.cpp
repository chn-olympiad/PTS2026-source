#include<bits/stdc++.h>
#define N 205
#define M 3005
using namespace std;
char s[N],t[N];
int f[M],g[M];
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    scanf("%d %d\n",&c,&T);
    if(c<=3){
        while(T--){
            int n,k;
            scanf("%d %d\n",&n,&k);
            scanf("%s",s+1);
            int flag=0;
            for(int l=n;l<=15;l++){
                for(int i=0;i<(1<<l);i++){
                    for(int j=1;j<=l;j++){
                        if(i&(1<<(j-1)))t[j]='1';
                        else t[j]='0';
                    }
                    int flaga=0;
                    for(int j=1;j<=l-n+1;j++){
                        int chk=1;
                        for(int k=1;k<=n;k++)if(s[k]!=t[j+k-1]){
                            chk=0;
                            break;
                        }
                        if(chk){
                            flaga=1;
                            break;
                        }
                    }
                    if(!flaga)continue;
                    int cnt=0;
                    for(int j=1;j<=l;j++){
                        for(int k=1;k<=min(n,l-j+1);k++){
                            if(t[j+k-1]<s[k]){
                                cnt+=l-(j+k-1)+1;
                                break;
                            }
                            if(t[j+k-1]>s[k])break;
                            if(k<n)cnt++;
                        }
                    }
                    if(cnt==k){
                        flag=1;
                        for(int j=1;j<=l;j++)printf("%c",t[j]);
                        printf("\n");
                        break;
                    }
                }
                if(flag)break;
            }
            if(!flag){
                printf("Impossible\n");
                continue;
            }
        }
        return 0;
    }
    if(c>=4&&c<=6){
        while(T--){
            int n,k;
            scanf("%d%d",&n,&k);
            scanf("%s",s+1);
            int m=0;
            while(g[m]<=k){
                m++;
                g[m]=g[m-1]+min(m,n-1);
            }
            m--;
            for(int i=0;i<=k;i++)f[i]=1e8;
            f[0]=0;
            for(int i=1;i<=m;i++)for(int j=g[i];j<=k;j++)f[j]=min(f[j],f[j-g[i]]+i+(j==g[i]?0:1));
            int flag=0;
            for(int i=m;i>=n;i--)if(g[i]<=k&&f[k-g[i]]+i+(k==g[i]?0:1)==f[k])flag=1;
            if(f[k]>=1e8||!flag){
                printf("Impossible\n");
                continue;
            }
            else{
                while(k){
                    for(int i=m;i>=1;i--)if(g[i]<=k&&f[k-g[i]]+i+(k==g[i]?0:1)==f[k]){
                        for(int j=1;j<=i;j++)printf("0");
                        if(k!=g[i])printf("1");
                        k-=g[i];
                        break;
                    }
                }
                printf("\n");
            }
        }
    }
    return 0;
}