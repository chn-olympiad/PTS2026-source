#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
string s;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>k>>s;
        int S=0,f=0,s1;
        for(int i=0;i<n;i++)if(s[i]=='1')S+=(1<<(n-i-1));
        s1=S;
        for(int i=n;i<=15;i++){
            for(int str=0;str<(1<<i);str++){
                int y=0;
                for(int l=0;l<i-n+1;l++){
                    int r=l+n-1,mask=(1<<(r+1))-1,s0=str&mask;
                    s0>>=l;if(s0==s1)y=1;
                    //if(str==5)cout<<s0<<"deb"<<' '<<l<<' '<<r<<' '<<mask<<endl;
                }if(!y)continue;
                int cnt=0;
                for(int l=0;l<i;l++)
                for(int r=l;r<i;r++){
                    int mask=(1<<(r+1))-1,s0=str&mask;
                    s0>>=l;
                    s0<<=(i-r+l-1);
                    if(s0<S)cnt++;
                    else if(s0==S){
                        if(r-l+1<n)cnt++;
                    }
                }
                //if(str==5)cout<<cnt<<endl;
                if(cnt==k){
                    f=1;
                    for(int j=i-1;~j;j--)cout<<((str>>j)&1);
                    cout<<endl;
                    break;
                }
            }if(f)break;
            S<<=1;
        }
        if(!f)cout<<"Impossible\n";
    }
    return 0;
}
