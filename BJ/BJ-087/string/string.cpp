#include <bits/stdc++.h>
using namespace std;
int c,T,n,k;
int s[205],m[20];
int f[9005],pre[3005];
int dp[505][505][55][2],fail[55],cnt[505];
pair<pair<int,int>,pair<pair<int,int>,int>> pree[505][505][55][2];
int main(){
freopen("string.in","r",stdin);
freopen("string.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--){
        scanf("%d%d",&n,&k);
        for(int i=1;i<=n;i++) scanf("%1d",&s[i]);
       if(c<=3){
            bool f=0;
            for(int l=n;l<=15;l++){
                for(int i=0;i<(1<<l);i++){
                    for(int j=1;j<=l;j++) m[j]=(i>>j-1)&1;
                    long long cnt=0; bool P=0;
                    for(int j=1;j<=l;j++){
                        bool f=0;
                        for(int k=j;k<=l;k++) if(f||m[k]<=s[k-j+1]&&k-j+1<=n){
                            if(m[k]<s[k-j+1]) f=1;
                            if(k-j+1<n||f) cnt++;
                            else {P=1;break;}
                        }else{
                            break;
                        }
                    }
                    if(cnt==k&&P){
                        for(int i=1;i<=l;i++) printf("%d",m[i]);
                printf("\n");f=1; break;
                    }
                }
            if(f) break;
            }
            if(!f) printf("Impossible\n");
        }else if(c<=6){
            for(int i=0;i<=k;i++) f[i]=0x3f3f3f3f;
            for(int i=n;i<=k;i++) if((n-1)*n/2+(i-n+1)*(n-1)<=k) f[(n-1)*n/2+(i-n+1)*(n-1)]=i,pre[(n-1)*n/2+(i-n+1)*(n-1)]=i;
            for(int i=1;i<=k;i++) for(int j=i>=n?(n-1)*n/2+(i-n+1)*(n-1):i*(i+1)/2;j<=k;j++) if(f[j]>f[j-(i>=n?(n-1)*n/2+(i-n+1)*(n-1):i*(i+1)/2)]+i+1) pre[j]=i,f[j]=f[j-(i>=n?(n-1)*n/2+(i-n+1)*(n-1):i*(i+1)/2)]+i+1;
            if(f[k]!=0x3f3f3f3f){
                while(k){
                    for(int i=1;i<=pre[k];i++) printf("0");
                    k-=pre[k]>=n?(n-1)*n/2+(pre[k]-n+1)*(n-1):pre[k]*(pre[k]+1)/2;
                    if(k) printf("1");
                }printf("\n");
            }else printf("Impossible\n");
        }else if(c<=15){
        //printf("%d %d\n",n,k);
            for(int i=1;i<=n;i++){
                fail[i]=fail[i-1];
                while(s[fail[i]+1]!=s[i]&&fail[i]) fail[i]=fail[fail[i]];
                if(s[fail[i]+1]==s[i]&&fail[i]!=i-1) fail[i]++;
            }
            cnt[0]=(s[1]==0);
            for(int i=1;i<=n;i++) cnt[i]=cnt[fail[i]]+(s[i+1]==0);
            for(int i=0;i<=k;i++) for(int j=0;j<=k;j++) for(int o=0;o<=n;o++) dp[i][j][o][0]=dp[i][j][o][1]=0x3f3f3f3f;
            dp[0][0][0][0]=0;
            for(int i=0;i<=k;i++) for(int j=0;j<=k;j++) for(int o=0;o<=n;o++) for(int f=0;f<2;f++){
                int N1=i,N2=j,N3=o,N4=f;
                    while(s[N3+1]&&N3||N3==n) N3=fail[N3];
                    if(s[N3+1]==0) N3++;
                if(N3==n) N4=1;
                else N2++;
             //   printf("%d %d %d %d %d->%d %d %d %d\n",i,j,o,f,0,i+N2,N2,N3,N4);
                if(i+N2<=k&&dp[i+N2][N2][N3][N4]>dp[i][j][o][f]+1)dp[i+N2][N2][N3][N4]=dp[i][j][o][f]+1,
                    pree[i+N2][N2][N3][N4]={{i,j},{{o,f},0}};

                N1=i,N2=j,N3=o,N4=f; int p=N3;
                    while(!s[N3+1]&&N3||N3==n) N3=fail[N3];
                    if(s[N3+1]==1) N3++;//printf("%d %d\n",N3,n);
                if(N3==n) N2--,N4=1;
                N2++;
                N2-=cnt[p];
             //  printf("%d %d %d %d %d->%d %d %d %d\n",i,j,o,f,1,i+N2,N2,N3,N4);
                if(i+N2<=k&&N2>=0&&dp[i+N2][N2][N3][N4]>dp[i][j][o][f]+1)dp[i+N2][N2][N3][N4]=dp[i][j][o][f]+1
                    ,pree[i+N2][N2][N3][N4]={{i,j},{{o,f},1}};

            }

        int minn=0,minn2=0,minn3=0;
        for(int i=0;i<=k;i++) for(int o=0;o<=n;o++) if(dp[k][i][o][1]<dp[minn][minn2][minn3][1]) minn=k,minn2=i,minn3=o;
        int minn4=1;
        if(!minn) printf("Impossible\n");
        else{vector<int> v;
            while(minn||minn2||minn3||minn4){
                v.push_back(pree[minn][minn2][minn3][minn4].second.second);int A,B,C,D;
                A=pree[minn][minn2][minn3][minn4].first.first;
                B=pree[minn][minn2][minn3][minn4].first.second;
                C=pree[minn][minn2][minn3][minn4].second.first.first;
                D=pree[minn][minn2][minn3][minn4].second.first.second;
                minn=A; minn2=B; minn3=C; minn4=D;
            }
        for(int i=v.size()-1;i>=0;i--) printf("%d",v[i]);
            printf("\n");
        }}
    }
    return 0;
}
