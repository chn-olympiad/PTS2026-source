#include<bits/stdc++.h>
using namespace std;
int C,T,n,k;
string s,t;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>C>>T;
    while(T--){
        cin>>n>>k>>s;
        bool flag=0;
        for(int i=n;i<=15;i++){
            for(int j=0;j<=(1<<i)-1;j++){
                t="";
                for(int k=1;k<=i;k++){
                    t+=char(bool(j&(1<<(k-1)))+'0');
                }
                bool f=0;
                for(int k=0;k<i-n+1;k++){
                    for(int l=0;l<n;l++){
                        if(s[l]!=t[k+l])break;
                        if(l==n-1)f=1;
                    }
                    if(f)break;
                }
                if(!f)continue;
                int cnt=0;
                for(int k=0;k<i;k++){
                    for(int l=k;l<i;l++){
                        if(l-k+1>n)break;
                        if(s[l-k]>t[l]){
                            cnt+=i-l;
                            break;
                        }else if(s[l-k]<t[l])break;
                        if(l-k+1<n)cnt++;
                    }
                }
                if(cnt==k){
                    flag=1;
                    s=t;
                    break;
                }
            }
            if(flag)break;
        }
        if(!flag){
            cout<<"Impossible\n";
        }else{
            cout<<s<<endl;
        }
    }
    return 0;
}
