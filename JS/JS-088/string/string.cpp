#include<bits/stdc++.h>
using namespace std;
#define int long long
int _,number,n,k;
string s;
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%lld",&number);
    if(1<=number&&number<=3){
        scanf("%lld",&_);
        while(_--){
            scanf("%lld%lld",&n,&k);
            cin>>s;
            bool flag=0;
            for(int l=1;l<=15;l++){
                for(int i=0;i<(1<<l);i++){
                    int sum=0,f=0;
                    for(int j=0;j<l;j++){
                        for(int kk=j;kk<l;kk++){
                            string t="";
                            for(int ii=j;ii<=kk;ii++)t.push_back('0'+(i>>ii&1));
                            if(s>t)sum++;
                            if(s==t)f=1;
                        }
                    }
                    if(sum==k&&f){
                        string t="";
                        for(int ii=0;ii<l;ii++)t.push_back('0'+(i>>ii&1));
                        cout<<t<<endl;
                        flag=1;
                        break;
                    }
                }
                if(flag)break;
            }
            if(flag)continue;
            cout<<"Impossible"<<endl;
        }
    }
    return 0;
}
