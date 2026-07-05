#include<bits/stdc++.h>
using namespace std;

const int maxn=205;
int c,t,n,k,a[maxn],b[maxn];
char s[maxn];

int judge(int l,int r){
    for(int i=l;i<=r;i++){
        if(a[i]!=b[i-l+1]) return a[i]<b[i-l+1];
    }
    if(r-l+1>=n) return -1;
    else return 1;
}
int check(int len){
    int cnt=0;
    bool flg=0;
    for(int i=1;i<=len;i++){
        for(int j=i;j<=len;j++){
            int ret=judge(i,j);
            if(ret==-1) flg=1;
            else cnt+=ret;
        }
    }
    if(flg==0) return -1;
    return cnt;
}

bool ok=0;
void dfs(int m,int x){
    if(m==x+1){
        if(check(x)==k) ok=1;
        return;
    }
    a[m]=0,dfs(m+1,x);
    if(ok==1) return;
    a[m]=1,dfs(m+1,x);
    if(ok==1) return;
}

void print(int a,int n){
    for(int i=1;i<=n;i++) printf("%d",a);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&t);
    while(t--){
        scanf("%d%d",&n,&k);
        scanf("%s",s+1);
        for(int i=1;i<=n;i++) b[i]=s[i]-48;
        if(c<=3){
            int len=0;
            for(int i=n;i<=15;i++){
                ok=0,dfs(1,i),len=i;
                if(ok==1) break;
            }
            if(ok==0) printf("Impossible\n");
            else{
                for(int i=1;i<=len;i++) printf("%d",a[i]);
                printf("\n");
            }
        }
        else if(c>=4 && c<=6){
            if(k<n*(n+1)/2-1){
                printf("Impossible\n");
            }
            else if(k==n*(n+1)/2-1){
                for(int i=1;i<=n;i++) printf("0");
                printf("\n");
            }
            else{
                int cnt=n*(n+1)/2-1;
                int ch=0,chs=1e9;
                for(int i=n+1;i<=k;i++){
                    cnt+=n-1;
                    if(cnt>k) break;
                    int r=k-cnt,s=i;

                    for(int j=n-1;j>=1;j--){
                        int x=j*(j+1)/2;
                        while(r>=x) s+=j+1,r-=x;
                    }
                    if(chs>s) chs=s,ch=i;
                }
                cnt=n*(n+1)/2-1;
                for(int i=n+1;i<=ch;i++) cnt+=n-1;
                int r=k-cnt;
                for(int i=1;i<=ch;i++) printf("0");
                for(int i=n-1;i>=1;i--){
                    int x=i*(i+1)/2;
                    while(r>=x){
                        printf("1");
                        for(int j=1;j<=i;j++) printf("0");
                        r-=x;
                    }
                }
                printf("\n");
            }
        }
    }
    return 0;
}
