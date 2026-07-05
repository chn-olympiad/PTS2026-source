#include<bits/stdc++.h>
using namespace std;

int C,T;

int n,k;
string s;

int c2getv(int w,int z){
    if(w-z+2>=1){
        return (w+w-z+2)*(z-1)/2;
    }
    else{
        return (w+1)*(w)/2;
    }
}

void clear(){

}

void solve(){
    cin>>n>>k>>s;
    if(C<=3){
        for(int t=0;t<=15;++t){
            for(int i=0;i<=t;++i){
                int j=t-i;
                for(int a=0;a<=i;++a){
                    for(int b=0;b<=j;++b){
                        int cnt=0;
                        string t=string(a,'0')+string(i-a,'1')+s+string(b,'1')+string(j-b,'0');
                        for(int b=0;b<t.size();++b){
                            for(int len=1;len<=t.size()-b;++len){
                                if(t.substr(b,len)<s){
                                    cnt++;
                                    if(cnt>k){
                                        break;
                                    }
                                }
                            }
                            if(cnt>k){
                                break;
                            }
                        }
                        if(cnt==k){
                            cout<<t<<"\n";
                            return ;
                        }
                    }
                }
            }
        }
        cout<<"Impossible\n";
        return ;
    }
    if(C<=6){
        string ans,ans2;
        int z=s.size(),cnt=0;
        int w=z,offset=1;
        if(z==1||c2getv(z,z)>k){
            cout<<"Impossible\n";
            return ;
        }
        while(cnt<k){
            while(c2getv(w,z)<=k-cnt){
                w++;
            }
            w--;
            //cout<<"*"<<w<<endl;
            ans+=string(w,'0');
            cnt+=c2getv(w,z);
            if(cnt==k){
                break;
            }
            ans+="1";
            w=1;
        }
        cnt=0,w=z;
        while(cnt<k){
            while(c2getv(w,z)<=k-cnt){
                w++;
            }
            w--;
            w-=offset,offset=0;
            ans2+=string(w,'0');
            cnt+=c2getv(w,z);
            if(cnt==k){
                break;
            }
            ans2+="1";
            w=1;
        }
        if(ans.size()<ans2.size())cout<<ans<<"\n";
        else cout<<ans2<<"\n";
        return ;
    }
    if(C<=9){

    }
}

signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>C>>T;
    while(T--){
        clear();
        solve();
    }
}