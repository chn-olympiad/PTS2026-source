#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
bool Fr0[105][55][55][2005],fr2[105][55][55][2005];
char fr1[105][55][55][2005],fr3[105][55][55][2005];
bool dp[105][55][55][2005];
bitset<2005>bs[105][55][55];
char s[2005],ans[2005];
bool DP1(int m){
    bs[0][0][0][0]=1;
    for(int i=0;i<m;i++){
        for(int j=0;j<=i+1;j++)for(int mx=j;mx<=i+1;mx++)bs[i+1][j][mx].reset();
        for(int j=0;j<=i;j++)for(int mx=j;mx<=i;mx++)
            bs[i+1][0][mx]|=bs[i][j][mx],
            bs[i+1][min(n,j+1)][min(n,max(mx,j+1))]|=bs[i][j][mx]<<(j+1>=n)*(m-i);
    }
    for(int j=0;j<=n;j++)if(bs[m][j][n][(m+1)*m/2-k])return 1;
    return 0;
}
char DP2(int m){
    dp[0][0][0][0]=1;
    int nk=(m+1)*m/2-k;
    for(int i=0;i<m;i++){
        for(int j=0;j<=i+1;j++)for(int mx=j;mx<=i+1;mx++)
            memset(dp[i+1][j][mx],0,sizeof(dp[i+1][j][mx]));
        for(int j=0;j<=i;j++)for(int mx=j;mx<=i;mx++)for(int kk=0;kk<=nk;kk++)if(dp[i][j][mx][kk]){
            dp[i+1][0][mx][kk]=1,Fr0[i+1][0][mx][kk]=0,
            fr1[i+1][0][mx][kk]=j,fr2[i+1][0][mx][kk]=0,fr3[i+1][0][mx][kk]=0;
            int ad=(j+1>=n)*(m-i);
            if(kk+ad>nk)continue;
            dp[i+1][min(n,j+1)][min(n,max(mx,j+1))][kk+ad]=1,
            Fr0[i+1][min(n,j+1)][min(n,max(mx,j+1))][kk+ad]=1;
            fr1[i+1][min(n,j+1)][min(n,max(mx,j+1))][kk+ad]=j,
            fr2[i+1][min(n,j+1)][min(n,max(mx,j+1))][kk+ad]=min(n,max(mx,j+1))-mx;
            fr3[i+1][min(n,j+1)][min(n,max(mx,j+1))][kk+ad]=ad;
        }
    }
    for(int j=0;j<=n;j++)if(bs[m][j][n][(m+1)*m/2-k])return j;
    return 0;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&t);
    while(t--){
        scanf("%d%d%s",&n,&k,s+1);
        bool flag=1;
        if(n<=15){
            flag=0;
            for(int i=n;i<=15;i++)for(int j=0;j<(1<<i);j++){
                bool f2=0;
                for(int l=0;l+n-1<i;l++){
                    bool flag=1;
                    for(int g=l;g<l+n;g++)if((j>>g&1)!=(s[g-l+1]^48)){flag=0;break;}
                    if(flag){f2=1;break;}
                }
                if(!f2)continue;
                int cnt=0;
                for(int l=0;l<i;l++)for(int g=l;g<i && g-l+1<=n;g++){
                    if((j>>g&1)<(s[g-l+1]^48)){cnt+=i-g;break;}
                    if((j>>g&1)>(s[g-l+1]^48))break;
                    if(g-l+1<n)cnt++;
                }
                //cerr<<j<<' '<<cnt<<endl;
                if(cnt==k){
                    for(int l=0;l<i;l++)printf("%d",j>>l&1);
                    puts("");
                    flag=1;
                    goto END;
                }
            }
            END:;
            if(!flag)puts("Impossible");
            continue;
        }
        for(int i=1;i<=n;i++)if(s[i]!='0'){flag=0;break;}
        if(flag){
            flag=0;
            for(int i=n;;i++){
                int res=(i-n+1)*(n-1)+n*(n-1)/2;
                if(res==k){
                    for(int j=1;j<=i;j++)putchar('0');
                    puts("");
                    flag=1;
                    break;
                }
                if(res>k)break;
            }
            if(!flag)puts("Impossible");
            continue;
        }
        flag=0;
        for(int i=n;i<=100;i++)if(DP1(i)){
            int cj1=DP2(i),cj2=n,ck=(1+i)*i/2-k;
            for(int j=i;j;j--){
                ans[j]=Fr0[j][cj1][cj2][ck]^48;
                int f1=fr1[j][cj1][cj2][ck],f2=cj2-fr2[j][cj1][cj2][ck],f3=ck-fr3[j][cj1][cj2][ck];
                cj1=f1,cj2=f2,ck=f3;
            }
            ans[i+1]=0;
            printf("%s\n",ans+1);
            flag=1;break;
        }
        if(!flag)puts("Impossible");
    }
}
