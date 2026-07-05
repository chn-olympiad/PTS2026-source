#include <bits/stdc++.h>
using namespace std;
const int N=3010;
int c,T,n,k,a[N],flag,b[N],f[N][N],ff[N],pre[N][N],npre[N],nf[N];
void dfs(int x,int de){
    if(flag)return ;
    if(x==de+1){
        int flag2=0;
        for(int i=1;i+n-1<=de;i++){
            flag2=0;
            for(int j=i;j<=i+n-1;j++){
                if(b[j]!=a[j-i+1]){
                    flag2=1;
                    break;
                }
            }
            if(!flag2)break;
        }
        if(flag2)return ;
        int cnt=0;
        for(int i=1;i<=de;i++){
            for(int j=i;j<=de;j++){
                flag2=0;
                for(int k=i;k<=min(i+n-1,j);k++){
                    if(b[k]<a[k-i+1]){
                        flag2=1;
                        break;
                    }
                    if(b[k]>a[k-i+1]){
                        flag2=-1;
                        break;
                    }
                }
                if(flag2==0)flag2=(j<i+n-1?1:-1);
                if(flag2==1)cnt++;
                if(cnt>k)return ;
            }
        }
        if(cnt==k)flag=1;
        return ;
    }
    b[x]=0;dfs(x+1,de);
    if(flag)return ;
    b[x]=1;dfs(x+1,de);
}
bool ansA(){
    while(T--){
        flag=0;
        scanf("%d%d",&n,&k);
        for(int i=1;i<=n;i++)scanf("%1d",&a[i]);
        for(int i=n;i<=15;i++){
            dfs(1,i);
            if(flag){
                for(int j=1;j<=i;j++)printf("%d",b[j]);
                printf("\n");
                break;
            }
        }
        if(!flag)printf("Impossible\n");
    }
    return 0;
}
bool ansB(){
    while(T--){
        scanf("%d%d",&n,&k);
        for(int i=1;i<=n;i++)scanf("%1d",&a[i]);
        if(n==1){
            if(k==0)printf("1\n");
            else printf("Impossible\n");
            continue;
        }
        if(k==0){
            printf("Impossible\n");
            continue;
        }
        f[0][0]=0;nf[0]=0,npre[0]=0;
        for(int i=1;i<=k;i++)f[0][i]=nf[i]=1e9;
        int ans=1e9,id;
        for(int i=1;;i++){
            ff[i]=(i<n?i*(i+1)/2:(n-1)*(2*i-n+2)/2);
            if(ff[i]>k)break;
            for(int j=0;j<ff[i];j++)f[i][j]=1e9;
            for(int j=ff[i];j<=k;j++){
                f[i][j]=1e9;
                int t=nf[j-ff[i]]+1+i;
                if(t<f[i][j])f[i][j]=t,pre[i][j]=npre[j-ff[i]];
                if(nf[j]>f[i][j])nf[j]=f[i][j],npre[j]=i;
            }
            if(i>=n&&f[i][k]<ans)ans=f[i][k],id=i;
        }
        if(ans==1e9)printf("Impossible\n");
        else{
            int tt=k;
            while(id){
                for(int i=1;i<=id;i++)printf("0");
                int lst=id;
                id=pre[id][tt];
                tt-=ff[lst];
                if(id)printf("1");
            }
            printf("\n");
        }
    }
    return 0;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&T);
    if(1<=c&&c<=3)return ansA();
    if(c==0||4<=c&&c<=6)return ansB();
    return 0;
}