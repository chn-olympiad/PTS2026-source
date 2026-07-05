#include<bits/stdc++.h>
using namespace std;
int n,k;
string s;
int c,t;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    //cout<<5*(1ll<<15)*15*15;
    while(t--){
        cin>>n>>k;
        cin>>s;
        bitset<20>b;
        long long ans1=100,ans2=0;
        for(int l=s.size();l<=15;l++){
            int N=1<<l;
            for(int n=0;n<N;n++){
                int t1=n,dq=0;
                b=0;
                while(t1){
                    b[dq]=t1&1;
                    dq++;
                    t1=t1>>1;
                }
                bool bt=0;
                for(int i=0;i<l;i++)
                {bool xx=0;
                    for(int j=0;j<s.size();j++){
                        if(i+j>=l){
                            xx=1;
                            break;
                        }
                        if(bool(s[j]=='1')!=b[i+j]){
                            xx=1;
                            break;
                        }
                    }if(xx==0){
                        bt=1;
                        break;
                    }
                }
                int sum=0;
                for(int i=0;i<l;i++){
                    int j=i;
                    bool lx=1;
                    for(;j<l;j++){
                        if(j-i>=s.size())break;
                        if(lx&&s[j-i]=='0'&&b[j]==1)break;
                        if(bool(s[j-i]=='1')!=b[j])lx=0;
                        if(j-i+1==s.size()&&lx==1){break;}
                    }if(j-i>=s.size()){
                        sum+=l-i;
                    }else{
                        sum+=j-i;
                    }
                }if(sum==k&&bt){
                    ans1=l;
                    ans2=n;
                    for(int i=0;i<l;i++){
                        cout<<b[i];
                    }cout<<endl;
                    break;
                }
            }if(ans1<=l)break;
        }if(ans1<=15){
            //cout<<ans2<<'\n';
        }else cout<<"Impossible\n";
    }
    return 0;
}
//Win@2026SX_Day1#AK!