#include<bits/stdc++.h>
using namespace std;
int o,t,n,k;
#define int long long
int qpow(int a,int b){
    int res=1;
    while(b){
        if(b&1)res=(res*a);
        a=(a*a);
        b>>=1;
    }
    return res;
}
int d[550];
signed main(){ 
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>o>>t;
    d[1]=1;
    for(int i=2;i<=500;i++){
        d[i]=i+d[i-1];
    }
    while(t--){
        cin>>n>>k;
        string s;
        cin>>s;
        if(o>=4&&o<=9){
            if(d[n]>k){
                cout<<"Impossible"<<endl;
                continue;
            }
        }
        if(o>=0&&o<=3){
            bool flag=0;
            for(int i=0;i<(1<<15);i++){
                string t;
                for(int j=0;j<=14;j++){
                    if(i&(1<<j))t+='1';
                    else t+='0';
                }
                if(!t.find(s))continue;
                cout<<t<<endl;
                break;
            }
        }
    }
    return 0;
}