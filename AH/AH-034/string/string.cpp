#include<iostream>
#include<cstdio>
#include<cstring>
#define ll long long
#define N 205
#define M 8005
using namespace std;
int c,T;
char s[M];
int len;
int n,k;
int dp[M],pa[M];
int dir[M];
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>k;
        for(int i=1;i<=n;i++) cin>>s[i];
        if(c>=4&&c<=6){//B
            for(int i=1;i<n;i++) dir[i]=i*(i+1)/2;
            for(int i=n;i<=3000;i++) dir[i]=dir[i-1]+n-1;
            memset(dp,0x3f,sizeof(dp));
            for(int i=n;dir[i]<=k&&i<=3000;i++){
                dp[dir[i]]=i+1,pa[dir[i]]=0;
            }
            for(int j=1;dir[j]<=k&&j<=3000;j++){
                for(int i=dir[n];i<=k;i++){
                    if(dp[i+dir[j]]>dp[i]+j+1){
                        dp[i+dir[j]]=dp[i]+j+1;
                        pa[i+dir[j]]=j;
                    }
                }
            }
            if(dp[k]==0x3f3f3f3f){
                cout<<"Impossible\n";
            }else{
                int p=k;
                while(pa[p]!=0){
                //    cout<<p<<endl;
                    int y=pa[p];
                    for(int i=1;i<=y;i++){
                        cout<<"0";
                    }
                    cout<<"1";
                    p=p-dir[y];
                //    cout<<p<<" "<<y<<endl;
                }
                for(int i=1;i<dp[p];i++) cout<<"0";
                cout<<endl;
            }
        }else if(c>=7&&c<=9){//C
            k=k-n*(n+1)/2+1;
            bool fl=false;
            for(int i=1;i<=100;i++){
                if((k-(i*(i-1)/2))%n==0){
                    int t=k-i*(i-1)/2;
                    int a=t/n;
                    if(a>=0&&a<=i){
                        //cout<<k<<" "<<t<<" "<<n<<" "<<a<<" "<<i-a<<endl;
                        fl=true;
                        for(int j=1;j<=a;j++) cout<<"0";
                        for(int j=1;j<=n;j++) cout<<"1";
                        for(int j=1;j<=i-a;j++) cout<<"0";
                        cout<<endl;
                        break;
                    }
                }
            }
            if(!fl) cout<<"Impossible\n";
        }else{
            cout<<"Impossible\n";
        }
    }
    return 0;
}
//15pts
