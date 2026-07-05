#include<bits/stdc++.h>
using namespace std;
const int N=2009;
int n,c,T,k;
string s;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>k>>s;
        if(c>=1&&c<=3){
            int flag=0;
            for(int i=0;i<(1<<15);i++){
                string ans(16,0),t(16,0);
                for(int j=1;j<=15;j++) ans[j]=((i>>(15-j))&1)+'0';
                int t1=1;
                while(ans[t1]=='0') t1++;
                string c=ans;
                t1--;
                for(int p=t1;p>=1;p--){
                    for(int j=p+1;j<=15;j++) t[j]=ans[j];
                    for(int j=1;j<=15-p;j++) ans[j]=t[j+p];
                    for(int j=15-p+1;j<=15;j++) ans[j]=0;
                    int cnt=0,k1=0;
                    for(int j=1;j<=15-p;j++){
                        string t;
                        for(int l=j;l<=15-p;l++){
                            t+=ans[l];
                            //cout<<t<<endl;
                            if(t<s) cnt++;
                            if(t==s) k1=1;
                        }
                    }
                    if(cnt==k&&k1){
                        cout<<ans<<endl;
                        flag=1;
                        break;
                    }
                    ans=c;
                }
                if(flag==1) break;
            }
            if(flag==0) cout<<"Impossible"<<endl;
        }
    }
    return 0;
}
