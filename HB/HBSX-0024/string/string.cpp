#include<cstdio>
using namespace std;
#define N 202
int C,T;
int n,k,l;
char s[N],f[N<<4];
bool check(int x,int y){
    for(int c=0;c<y;c++){
        if(f[x+c]>s[c]) return 0;
        else if(f[x+c]<s[c]) return 1;
    }
    // printf("check:%d %d\n",y,n);
    return y<n;
}
int dp[N*10][2];
void out(int x){
    if(x==0) return;
    f[l++]='1';
    for(int c=0;c<dp[x][1];c++) f[l++]='0';
    if(dp[x][1]<n) out(x-dp[x][1]*(dp[x][1]+1)/2);
    else out(x-(n-1)*(dp[x][1]*2-n+2)/2);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&C,&T);
            dp[1][0]=2;
            dp[1][1]=1;
            for(int c=2;c<N*10;c++){
                dp[c][0]=1145141919;
                for(int i=1;i*(i+1)/2<=c/*&&i<=n-1*/;i++){
                    if(i+1+dp[c-i*(i+1)/2][0]<=dp[c][0]) dp[c][1]=i,dp[c][0]=i+1+dp[c-i*(i+1)/2][0];
                }
                // for(int i=n;(n-1)*(i*2-n+2)/2<=c;i++){
                    // if(i+1+dp[c-(n-1)*(i*2-n+2)/2][0]<=dp[c][0]) dp[c][1]=i,dp[c][0]=i+1+dp[c-(n-1)*(i*2-n+2)/2][0];
                // }
                // printf("dp:%d %d\n",dp[c][0],dp[c][1]);
            }
    while(T--){
        scanf("%d%d",&n,&k);
        scanf("%s",s);
        if(C==4||C==5||C==6){
            if(n==1) goto impossible;
            l=n;
            k-=(n-1)*(n+2)/2;
            int ans1=1145141919,ans2=0;
            for(int c=0;k>=0;c++,k-=n-1){
            // printf("  %d\n",k);
                // if(k>=N) continue;
                if(dp[k][1]>n-1) continue;
            // return 0;
                if(dp[k][0]+c<ans1) ans1=dp[k][0]+c,ans2=k,l=n+c;
            }
            if(ans1==1145141919) goto impossible;
            for(int c=0;c<l;c++) f[c]='0';
            out(ans2);
            // puts("Yes");
            for(int c=0;c<l;c++) putchar(f[c]);
            putchar('\n');
            goto next;
        }
        // if(C==7||C==8||C==9){
        //     k-=(n-1)*(n+2)/2;
        //     if(k<0) goto impossible;
        //     l=0;
        //     int ans1=1145141919,ans2=0;
        //     while(l*(2*n+l+1)/2<=k){
        //         if((k-l*(2*n+l+1)/2)%(n-1+l)==0){
        //             if((k-l*(2*n+l+1)/2)/(n-1+l)+l<ans1) ans1=(k-l*(2*n+l+1)/2)/(n-1+l)+l,ans2=l;
        //         }
        //         l++;
        //     }
        //     // if(ans1==1145141919) goto impossible;
        //     for(int c=0;c<l;c++) putchar('0');
        //     for(int c=0;c<n;c++) putchar('1');
        //     for(int c=(k-l*(2*n+l+1)/2)/(n-1+l);c>0;c--) putchar('0');
        //     putchar('\n');
        //     goto next;
        // }
        for(int l=n;l<=15;l++){
            for(int c=0;c<(1<<(l-n));c++){
                for(int w=0;w<=l-n;w++){
                    for(int i=w;i<w+n;i++) f[i]=s[i-w];
                    for(int i=0;i<w;i++) f[i]=('0'+bool(c&(1<<i)));
                    for(int i=w+n;i<l;i++) f[i]=('0'+bool(c&(1<<(i-n))));
                    int tmp=0;
                    for(int i=1;i<=l;i++){
                        for(int j=0;j+i<=l;j++){
                            tmp+=check(j,i);
                            if(tmp>k) goto no;
                        }
                    }
                    no:;
                    if(tmp==k){
                        for(int i=0;i<l;i++) putchar(f[i]);
                        putchar('\n');
                        goto next;
                    }
                }
            }
        }
        impossible:;
        puts("Impossible");
        next:;
    }
    return 0;
}
/*
09:32 这个特殊性质A在逗我吗。
09:33 是不是我读错题了怎么感觉暴力这么高分。
09:43 读错题了，s是t子串。
10:54 回来写T2 30分暴力。
11:27 30分暴力太困难了，只写了15分的。
12:49 30分暴力done。
*/