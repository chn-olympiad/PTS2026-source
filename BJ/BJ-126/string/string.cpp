#include<iostream>
#include<cstring>
#include<bitset>
using namespace std;
const int maxn=2020;
int c,T,n,k;string s;
struct node{
    int num0,num1,xg;
}a[maxn*20];int cnt;
int dp[maxn][maxn];string ans;int answ[maxn],cnt2;
//bitset<maxn*maxn/2>dp2[maxn];
bool pend(int len,string tt){
    int flag=0;
    for(int i=0;i<=len-n;i++){
        int flag2=1;
        for(int j=i;j<i+n;j++)if(tt[j]!=s[j-i])flag2=0;
        flag|=flag2;
    }
    if(!flag)return 0;
    int tot=0;
    for(int i=0;i<len;i++)for(int j=1;j<=len-i;j++)if(tt.substr(i,j)<s)++tot;
    return tot==k;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>k>>s;
        if(c<=3&&c!=0){
            ans="";
            for(int i=n;i<=15&&ans.length()<n;i++)for(int j=0;j<(1<<i);j++){
                string tt="";
                for(int d=0;d<i;d++)tt+=(char)(48+(bool)(j&1<<d));
                if(pend(i,tt))ans=tt;
            }
            cout<<(ans.length()<n?"Impossible":ans)<<"\n";
        }
        else if(7<=c&&c<=9){
            int dd=max(n,k)+5-n+1;
            //for(int i=n;i<=max(n,k)+5;i++)a[i-n+1]={1,i,};
        }
        else if(c<=12){
            cnt=0;int p=1,answ=0;
            while(p<n&&s[p]=='0')++p;
            memset(dp,0,sizeof(dp));dp[0][0]=1;
            for(int i=1;i<=k*3;i++){
                dp[i][i<p?0:i*(i+1)/2-(i-p+1)*(i-p+2)/2]=1;
                if(p>1)for(int j=0;j<=k;j++)dp[i][j]|=(i>=2?dp[i-2][j]:0)+(i>=3?dp[i-3][j]:0);
                for(int j=p;j<=i&&j<=150&&(i==1?1:(j-p)<=k/(i-1));j++)for(int kk=1;j+kk<=i;kk++){
                    long long xg=(p==n?i*(i+1)/2-(i-p+1)*(i-p+2)/2:((kk>=n-p?n-p:i+1-j)+(long long)(j-p)*(i+1-j)+(j-p)*(j-p+1)/2));
                    for(int t=xg;t<=k;t++)dp[i][t]|=dp[i-j-kk][t-xg];
                }
                if(dp[i][k]){answ=i;break;}
            }
            if(!answ){cout<<"Impossible\n";}
            else{
                //cout<<answ<<"\n";
                int i=answ,pl=k;
                while(i){
                    if(pl==(i<p?0:i*(i+1)/2-(i-p+1)*(i-p+2)/2)){
                        for(int u=1;u<=i;u++)putchar('0');
                        break;
                    }
                    if(p>1&&i>=2&&dp[i-2][pl]){putchar('0'),putchar('1'),i-=2;continue;}
                    if(p>1&&i>=3&&dp[i-3][pl]){putchar('0'),putchar('1'),i-=3;continue;}
                    int flag=0;
                    for(int j=p;!flag&&j<=i&&j<=150&&(i==1?1:(j-p)<=k/(i-1));j++)for(int kk=1;!flag&&j+kk<=i;kk++){
                        long long xg=(p==n?i*(i+1)/2-(i-p+1)*(i-p+2)/2:((kk>=n-p?n-p:i+1-j)+(long long)(j-p)*(i+1-j)+(j-p)*(j-p+1)/2));
                        if(xg<=pl&&dp[i-j-kk][pl-xg]){
                            for(int u=1;u<=j;u++)putchar('0');
                            for(int u=1;u<=kk;u++)putchar('1');
                            flag=1,i=i-j-kk,pl=pl-xg;
                        }
                    }
                }
                putchar('\n');
            }
            // for(int i=1;i*(i+1)/2<=k+1;i++)for(int j=1;(i<p?j==1:1);j++){
            //     int tmp=i*(i+1)/2+(i<p?0:(j*(i-p+1)-(j>=n-p?j+p-n+1:0)));
            //     if(tmp>k)break;
            //     a[++cnt]={i,j,tmp};
            //     for(int t=0;t<=k;t++)dp[cnt][t]=min(dp[cnt-1][t],t>=tmp?dp[cnt-1][t-tmp]+i+j:dp[cnt][t+1]);
            // }
            // int m1=dp[cnt][k],m2=0;
            // for(int i=1;i*(i-1)/2<=k;i++)if(dp[cnt][k-i*(i-1)/2]+i<m1)m1=dp[cnt][k-i*(i-1)/2]+i,m2=i;
            // cnt2=1,answ[1]=m2;int now=k-m2*(m2-1)/2;
            // for(int i=cnt;i;i--){
            //     if(dp[i-1][now]==dp[i][now])continue;
            //     answ[++cnt2]=i,now=now-a[i].xg;
            // }
            // for(int i=cnt2;i>=2;i--){
            //     for(int j=1;j<=a[answ[i]].num0;j++)putchar('0');
            //     for(int j=1;j<=a[answ[i]].num1;j++)putchar('1');
            // }
            // for(int i=1;i<=m2;i++)putchar('0');
            // putchar('\n');
        }
    }
    return 0;
}