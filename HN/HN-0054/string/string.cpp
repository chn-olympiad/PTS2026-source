#include<bits/stdc++.h>
using namespace std;

using ll = long long;
using pii =pair<int,int>;
using ull =unsigned long long;

#define mp make_pair
#define fi first
#define se second
#define eb emplace_back
#define ep emplace
#define popc __builtin_popcount
#define ffor(i,l,r) for(int i=(l),_=(r);i<=_;i++)
#define rfor(i,r,l) for(int i=(r),_=(l);i>=_;i--)

namespace sub1{
    void solve(){
        int n,k;
        string S;
        cin>>n>>k>>S;
        constexpr int lim = 15;
        ffor(len,1,lim){
            const int U=(1<<len)-1;
            ffor(s,0,U){
                int flag=0,cnt=0;
                ffor(i,0,len-1)ffor(j,i,len-1){
                    string tmp;
                    ffor(k,i,j)tmp.push_back(s>>k&1?'1':'0');
                    if(tmp==S)flag=1;
                    if(tmp<S)cnt++;
                }
                if(flag&&cnt==k){
                    ffor(i,0,len-1)cout<<(s>>i&1);
                    return cout<<'\n',void();
                }
            }
        }
        cout<<"Impossible\n";
    }
    void mymain(){
        int T;
        cin>>T;
        while(T--)solve();
    }
}
namespace sub2{
    void solve(){
        int n,k;
        string S;
        cin>>n>>k>>S;
        constexpr int inf =1e9;
        map<int,int>buc;
        vector<int>f0(k+1,inf),f1(k+1,inf);
        vector<pii>g0(k+1),g1(k+1);
        f0[0]=0;
        for(int i=0,cur=0;cur<=k;i++,cur+=min(i,n-1),buc[cur]=i){
            ffor(j,cur,k){
                if(f0[j]>f0[j-cur]+2)f0[j]=f0[j-cur]+2,g0[j]=mp(j-cur,0);
                if(f1[j]>f1[j-cur]+2)f1[j]=f1[j-cur]+2,g1[j]=mp(j-cur,1);
                if(i>=n&&f1[j]>f0[j-cur]+2)f1[j]=f0[j-cur]+2,g1[j]=mp(j-cur,0);
                // if(f0[j]!=inf)cerr<<"i:"<<i<<" j:"<<j<<" f0:"<<f0[j]<<" f1:"<<f1[j]<<'\n';
            }
        }
        if(f1[k]==inf)cout<<"Impossible\n";
        else{
            pii cur=mp(k,1);
            while(cur!=mp(0,0)){
                pii tmp =cur.se?g1[cur.fi]:g0[cur.fi];
                ffor(i,1,buc[cur.fi-tmp.fi])cout<<0;
                if(tmp.fi!=0)cout<<1;
                cur=tmp;
            }
            cout<<'\n';
        }
    }
    void mymain(){
        int T;
        cin>>T;
        while(T--)solve();
    }
}
int main(){
    #ifndef mydebug
        freopen("string.in","r",stdin);
        freopen("string.out","w",stdout);
    #endif
    int c;
    cin>>c;
    if((c>=1&&c<=3))sub1::mymain();
    if((c>=4&&c<=6))sub2::mymain();
    return 0;
}
//string
//g++ -O2 string.cpp -o string -Wall -Wextra -fsanitize=address,leak,undefined -Dmydebug -std=c++14 && time ./string < string.in > string.out
//g++ -O2 string.cpp -o string -std=c++14 && time ./string
//diff string.out string.ans -b -q