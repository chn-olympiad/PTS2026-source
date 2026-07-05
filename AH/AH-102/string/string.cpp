#include<bits/stdc++.h>
#define ll long long
using namespace std;
int tid,t,n,k,f[2505],a[55];
char s[205],s2[205];
bool cmp(int l1,int r1,int l2,int r2){
    for(int i=l1,j=l2;i<=r1&&j<=r2;i++,j++){
        if(s[i]>s2[j]) return 1;
        if(s[i]<s2[j]) return 0;
        if(j==r2&&i<r1) return 1;
    }
    return 0;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>tid>>t;
    for(int i=1;i<=50;i++){
        a[i]=a[i-1]+i;
    }
    while(t--){
        scanf("%d%d%s",&n,&k,s+1);
        if(tid<=3){
            int ans=0;
            for(int i=16;i<=n+15;i++){
                s2[i]=s[i-15];
            }
            for(int i=1;i<=n;i++){
                for(int j=i;j<=n;j++){
                    ans+=cmp(1,n,i+15,j+15);
                }
            }
            if(ans>k){
                puts("Impossible");
                continue;
            }
            if(ans==k){
                printf("%s\n",s+1);
                continue;
            }
            bool ok=0;
            for(int len=1;len<=15&&!ok;len++){
                for(int i=0;i<=len&&!ok;i++){
                    for(int j=0;j<(1<<len);j++){
                        int cnt=0;
                        for(int k=16;k<=n+15;k++){
                            s2[k]=s[k-15];
                        }
                        int w=16-i;
                        for(int k=len-1;k>=0;k--){
                            if(w==16) w+=n;
                            if((j>>k)&1){
                                s2[w]='1';
                            }
                            else s2[w]='0';
                            w++;
                        }
                        if(w==16) w+=n;
                        for(int k1=16-i;k1<w;k1++){
                            for(int k2=k1;k2<w;k2++){
                                cnt+=cmp(1,n,k1,k2);
                            }
                        }
                        if(cnt==k){
                            ok=1;
                            for(int k=16-i;k<w;k++){
                                putchar(s2[k]);
                            }
                            putchar('\n');
                            break;
                        }
                    }
                }
            }
            if(!ok) puts("Impossible");
        }
        else if(tid<=6){
            int ans=0;
            for(int i=1;i<=n;i++){
                s2[i]=s[i];
            }
            for(int i=1;i<=n;i++){
                for(int j=i;j<=n;j++){
                    ans+=cmp(1,n,i,j);
                }
            }
            if(ans>k){
                puts("Impossible");
                continue;
            }
            if(ans==k){
                printf("%s\n",s+1);
                continue;
            }
            k-=ans;
            printf("%s",s+1);
            memset(f,0x3f,sizeof(f));
            f[0]=0;
            for(int i=1;i<=n*(n-1)/2;i++){
                for(int j=1;j<n;j++){
                    if(i>=a[j]) f[i]=min(f[i],f[i-a[j]]+j+1);
                }
                if(i>=n-1) f[i]=min(f[i],f[i-(n-1)]+1);
            }
            while(k>=n*(n-1)/2){
                putchar('0');
                k-=n-1;
            }
            while(k){
                if(k>=n-1&&f[k]==f[k-(n-1)]+1){
                    putchar('0');
                    k-=n-1;
                }
                for(int i=1;i<n;i++){
                    if(k>=a[i]&&f[k]==f[k-a[i]]+i+1){
                        putchar('1');
                        for(int j=1;j<=i;j++){
                            putchar('0');
                        }
                        k-=a[i];
                        break;
                    }
                }
            }
            putchar('\n');
        }
    }
    return 0;
}
/*
F[i][j]表示第i个节点下重链总和为j且都不选的概率

f[x][i]=seg y f[y][i]*F[x][sum]

f[i][j][k]表示
*/