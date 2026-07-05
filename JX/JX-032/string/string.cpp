#include <bits/stdc++.h>
using namespace std;
#define ll long long
int c,t;
int n,s[205],k;
string ss;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin >> c >> t;
    while(t--){
        cin >> n >> k;
        cin >> ss;
        for(int i=1;i<=n;i++) s[i]=(int)(ss[i-1]-'0');
        int sum=0;
        for(int i=1;i<=n;i++) sum+=s[i];
        if(sum==0){
            if(n==1){
                cout << "Impossible" << endl;
                continue;
            }
            int t=n*(n+1)/2-1;
            if(t>k){
                cout << "Impossible" << endl;
                continue;
            }
            t=(k-t);
            int dp[2005];
            memset(dp,0x3f3f3f3f,sizeof(dp));
            dp[0]=0;
            int x[205];
            for(int i=0;i<=200;i++) x[i]=i*(i+1)/2;
            for(int i=1;i<=k;i++){
                for(int j=1;j<n;j++){
                    if(x[j]>i) break;
                    dp[i]=min(dp[i],dp[i-x[j]]+(j+1));
                }
            }
            int qian=t/(n-1),hou=t%(n-1);
            int flag=0x3f3f3f3f,flaghou=0;
            for(int i=hou;i<=t;i+=(n-1)){
                if(flag>dp[i]-(i-hou)/(n-1)){
                    flaghou=i;
                    flag=dp[i]-(i-hou)/(n-1);
                }
            }
            for(int i=1;i<=n+(t-flaghou)/(n-1);i++) cout << "0";
            while(flaghou){
                for(int i=1;i<n;i++){
                    if(dp[flaghou]==dp[flaghou-x[i]]+(i+1)){
                        cout << "1";
                        for(int j=1;j<=i;j++) cout << "0";
                        flaghou-=x[i];
                        break;
                    }
                }
            }
            cout << endl;
        }
        else{
            int flagch=0x3f3f3f3f;
            int ggb[20],flaganss[20];
            for(int i=0;i<=15-n;i++)
            for(int j=0;j<=15-n-i;j++)
            for(int qi=0;qi<(1<<i);qi++)
            for(int hj=0;hj<(1<<j);hj++){
                    int ttyi=qi,tter=hj;
                for(int kk=1;kk<=i;kk++){
                    ggb[kk]=ttyi%2;
                    ttyi/=2;
                }
                for(int kk=i+1;kk<=i+n;kk++){
                    ggb[kk]=s[kk-i];
                }
                for(int kk=i+n+1;kk<=i+n+j;kk++){
                    ggb[kk]=tter%2;
                    tter/=2;
                }
                int summ=0;
                for(int xx=1;xx<=n+i+j;xx++)
                    for(int yy=xx;yy<=n+i+j;yy++){
                    int tttt=1;
                    for(int jb=1;jb<=yy-xx+1;jb++){
                        if(s[jb]<ggb[jb+xx-1]){
                            tttt=0;
                            break;
                        }
                        if(s[jb]>ggb[jb+xx-1]){
                            tttt=2;
                            break;
                        }
                    }
                    if(yy-xx+1>=n&&tttt==1) tttt=0;
                    if(tttt==2||(tttt==1&&yy-xx+1<n)) summ++;
                }
                if(summ==k&&n+i+j<=flagch){
                    flagch=n+i+j;
                    memset(flaganss,-1,sizeof(flaganss));
                    for(int l=1;l<=n+i+j;l++) flaganss[l]=ggb[l];
                }
            }
            for(int i=1;i<=19;i++){
                if(flaganss[i]!=-1) cout << flaganss[i];
            }
            if(flagch==0x3f3f3f3f) cout << "Impossible";
            cout << endl;
        }
    }
    return 0;
}
