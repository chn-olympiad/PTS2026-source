#include<iostream>
using namespace std;
int cm[3005];
int dp[3005];
int f[3005];
int main(){
    ios::sync_with_stdio(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    cin>>c>>T;
    while(T--){
        int n,k;
        cin>>n>>k;
        string s;
        cin>>s;
        if(c<=3){
            int minn=1e9;
            string ans;
            for(int t=1;t<=15;t++){
                int tar=(1<<t)-1;
                int suc=0;
                for(int i=0;i<=tar;i++){
                    string w="";
                    for(int j=0;j<t;j++){
                        w+=((i>>j)&1)+'0';
                    }
                    int sum=0;
                    int f=0;
                    for(int l=0;l<t;l++){
                        string c="";
                        for(int r=l;r<t;r++){
                            c+=w[r];
                            if(c==s){
                                f=1;
                            }
                            if(c<s){
                                sum++;
                            }
                        }
                    }
                    if(f&&sum==k){
                        ans=w;
                        suc=1;
                        break;
                    }
                }
                if(suc==1){
                    minn=t;
                    break;
                }
            }
            if(minn==1e9){
                cout<<"Impossible"<<'\n';
            }
            else{
                cout<<ans<<'\n';
            }
        }
        if(4<=c&&c<=6){
            for(int i=1;i<=2002;i++){
                cm[i]=(i+1)*i/2;
                if(i>=n){
                    cm[i]-=(i-n+2)*(i-n+1)/2;
                }
            }
            for(int i=1;i<=k;i++){
                dp[i]=2e9;
                f[i]=-1;
            }
            for(int i=1;i<=k;i++){
                for(int j=1;j<=2001;j++){
                    if(i<cm[j]){
                        break;
                    }
                    if(dp[i]>dp[i-cm[j]]+j+1){
                        dp[i]=dp[i-cm[j]]+j+1;
                        f[i]=j;
                    }
                }
            }
            int minn=2e9;
            int mini;
            int tt;
            for(int i=n;i<=2001;i++){
                int tar=k-cm[i];
                if(tar<0){
                    break;
                }
                int len=i+dp[tar];
                if(len<minn){
                    minn=len,mini=i,tt=tar;
                }
            }
            if(minn==2e9){
                cout<<"Impossible\n";
                continue;
            }
            //cout<<tt<<'\n';
            int cur=tt;
            while(cur>0){
                for(int j=1;j<=f[cur];j++){
                    cout<<0;
                }
                cur-=cm[f[cur]];
                cout<<1;
            }
            for(int j=1;j<=mini;j++){
                cout<<0;
            }
            cout<<'\n';
        }
    }
    return 0;
}
