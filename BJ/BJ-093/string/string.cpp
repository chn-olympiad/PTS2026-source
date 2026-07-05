#include<bits/stdc++.h>
using namespace std; using LL=long long; using LD=long double;
#define f(i,a,b) for(int i=(a),E##i=(b);i<=E##i;++i)
#define fr(i,a,b) for(int i=(a),E##i=(b);i>=E##i;--i)
#define fu(i,a,b) for(int i=(a),E##i=(b);i<E##i;++i)
constexpr LL LINF=0x3f3f3f3f3f3f3f3f;
constexpr int INF=0x3f3f3f3f;
void freo(string name){
    freopen((name+".in").c_str(),"r",stdin);
    freopen((name+".out").c_str(),"w",stdout);
}
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    freo("string");
    int c,t;cin>>c>>t;
    bool isA=1<=c&&c<=3;
    bool isB=4<=c&&c<=6;
    while(t--){
        int n,k;cin>>n>>k;
        string s;cin>>s;
        if(isA){
            bool flag=true;
            f(len,n+1,15){
                fu(_t,0,1<<len){
                    string t="";
                    fu(j,0,len)t+=(_t>>j&1)+'0';
                    int cnt=0;
                    fu(l,0,len)f(k,1,len-l){
                        string ts=t.substr(l,k);
                        cnt+=ts<s;
                    }
                    if(cnt==k){
                        cout<<t<<endl;
                        flag=false;
                        break;
                    }
                }
                if(!flag)break;
            }
            if(flag)cout<<"Impossible\n";
        }
        if(isB){
            if(n==1){
                cout<<"Impossible\n";
                continue;
            }
            int sum=n*(n+1)/2-1;
            if(sum>k||(k-sum)%(n-1)){
                cout<<"Impossible\n";
                continue;
            }
            assert(sum<=k);
            int len=n+(k-sum)/(n-1);
            string ans="";
            while(len--)ans+='0';
            cout<<ans<<endl;
        }
    }
}