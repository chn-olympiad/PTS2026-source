#include<cstdio>
#include<iostream>
#include<bitset>
namespace bf{
    int n,k;
    char s[15],t[15];
    void Main(){
        scanf("%d%d%s",&n,&k,s);
        for(int len=n;len<=15;len++)for(int i=0;i<1<<len;i++){
            int nowans=0;
            for(int j=0;j<len;j++)if((1<<j)&i)t[j]='1';else t[j]='0';
            bool b=0;
            for(int ll=0;ll<len;ll++)for(int rr=ll;rr<len&&rr-ll<n;rr++){
                if(s[rr-ll]<t[rr])break;
                if(s[rr-ll]>t[rr]){
                    nowans+=len-rr;
                    break;
                }
                if(rr-ll+1<n)nowans++;
                if(rr-ll+1==n)b=1;
            }
            // if(b&&(nowans==k))puts("*");
            if(b&&(nowans==k)){
                for(int j=0;j<len;j++)putchar(t[j]);
                puts("");
                return;
            }
        }
        puts("Impossible");
    }
}
namespace solve0{
    std::bitset<2005>dp[4005][2];
    int n,k;
    char s[2005];
    int calc(int len){
        if(len<n)return len*(len+1)/2;
        return (2*len-n+2)*(n-1)/2;
    }
    void Main(){
        scanf("%d%d%s",&n,&k,s+1);
        if(k<(n*(n+1)/2-1)||n==1){
            puts("Impossible");
            return;
        }
        dp[0][0][0]=1;
        for(int i=2;i<=4001;i++){
            dp[i][0].reset();
            dp[i][1].reset();
            for(int j=i-2;~j;j--){
                int len=i-j-1;
                if(calc(len)>k)break;
                // if(len==4)printf("%d %d\n",len,calc(len));
                if(len>=n)dp[i][1]|=(dp[j][0]<<(calc(len)));
                dp[i][1]|=(dp[j][1]<<(calc(len)));
                dp[i][0]|=(dp[j][0]<<(calc(len)));
            }
            // if(dp[i][0][1])printf("(%d)",i);
            if(dp[i][1][k]){//puts("*");return;
                for(int kk=k,bb=1;i;){
                    // printf("[%d]",(int)dp[i][bb][kk]);
                        bool fl=1;
                    for(int j=0;j<i-1;j++){
                        int len=i-j-1;
                        if((len>=n||!bb)&&(dp[j][0]<<calc(len))[kk]){
                            for(int iii=1;iii<i-j;iii++)putchar('0');
                            i=j,bb=0,kk-=calc(len);
                            if(j)putchar('1');
                            fl=0;
                            break;
                        }
                        else if(bb&&(dp[j][1]<<calc(len))[kk]){
                            
                            for(int iii=1;iii<i-j;iii++)putchar('0');
                            i=j,kk-=calc(len);
                            if(j)putchar('1');
                            fl=0;
                            break;
                        }
                    }
                }
                puts("");
                return;
            }
        }
        puts("Impossible");
    }
}
namespace  solve1{
    int n,k;
    char s[10005];
    void Main(){
        scanf("%d%d%s",&n,&k,s+1);
        if(k<n*(n+1)/2-1){
            puts("Impossible");
            return;
        }
        for(int len=n;len<=10*k;len++)if((len*(len+1)/2-1)>=k){
            for(int l=1;l<=len;l++)for(int r=l+n-1;r<=len;r++){
                int tot=len*(len+1)/2;
                int nows=tot-(2*len-l-r-n+3)*(r-l-n+2)/2;
                if(nows==k){
                    for(int i=1;i<l;i++)putchar('0');
                    for(int i=l;i<=r;i++)putchar('1');
                    for(int i=r+1;i<=len;i++)putchar('0');
                    puts("");
                    return;
                }
            }
            puts("Impossible");
            return;
        }
        puts("Impossible");
    }
}
int main(){
    int c,t;
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&t);
    if(1<=c&&c<=3)while(t--)bf::Main();
    if(4<=c&&c<=6)while(t--)solve0::Main();
    if(7<=c&&c<=9)while(t--)solve1::Main();
}