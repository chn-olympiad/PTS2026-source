#include<bits/stdc++.h>
using namespace std;
char s[205];
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int c,T;
    cin>>c>>T;
    while(T--){
        int n,k;
        cin>>n>>k>>(s+1);
        bool tmp0=0,tmp1=0;
        for(int i=1;i<=n;i++){
            if(s[i]=='0')tmp1=0;
            else tmp0=0;
        }
        if(tmp1){

        }else if(tmp0){

        }else{
            int vals=0;
            for(int i=1;i<=n;i++){
                vals=(vals<<1)+(s[i]-'0');
            }
            bool hv=0;
            for(int len=n;len<=15;len++){
                for(int val=0;val<(1<<len);val++){
                    bool tmp=0;
                    for(int l=1;l<=len-n+1;l++){
                        int r=l+n-1;
                        if(((val>>(len-r))&((1<<n)-1))==vals){
                           tmp=1;
                           break;
                        }
                    }
                    if(tmp){
                        int sum=0;
                        for(int l=1;l<=len;l++){
                            for(int sz=1;l+sz-1<=len;sz++){
                                int r=l+sz-1;
                                if(sz<n){
                                    if((((val>>(len-r))<<(n-sz))&((1<<n)-1))<=vals)sum++;
                                }else if(sz>=n){
                                    if(((val>>(len-l-n+1))&((1<<n)-1))<vals)sum++;
                                }
                            }
                        }
                        if(sum==k){
                            for(int i=1;i<=len;i++){
                                cout<<((val>>(len-i))&1);
                            }
                            hv=1;
                            break;
                        }
                    }
                }
                if(hv)break;
            }
            if(!hv)cout<<"Impossible";
        }
        cout<<"\n";
    }
    return 0;
}
