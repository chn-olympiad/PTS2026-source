#include<bits/stdc++.h>
using namespace std;

using ll = long long;
using ull =unsigned long long;

#define mp make_pair
#define eb emplace_back
#define ep emplace
#define popc __builtin_popcount
#define ffor(i,l,r) for(int i=(l),_=(r);i<=_;i++)
#define rfor(i,r,l) for(int i=(r),_=(l);i>=_;i--)

namespace sub1{
    constexpr int N=300;
    int n,m,ans;
    deque<int>a,b;
    vector<int>op;
    void dfs(){
        if(op.size()==n-m){
            if(a!=b)return ;
            ans=1;
            cout<<"Yes\n";
            for(auto v:op)cout<<v<<' ';
            return cout<<'\n',void();
        }
        int a0=a[0],a1=a[1];
        op.eb(1),a.push_back(a0^a1),a.pop_front(),a.pop_front(),dfs();
        op.pop_back(),a.pop_back(),a.push_front(a1),a.push_front(a0);
        if(ans==1)return;
        a0=a[a.size()-1],a1=a[a.size()-2];
        op.eb(2),a.push_front(a0^a1),a.pop_back(),a.pop_back(),dfs();
        op.pop_back(),a.pop_front(),a.push_back(a1),a.push_back(a0);
        if(ans==1)return;
    }
    void solve(){
        cin>>n>>m,ans=0;
        a.resize(n);
        b.resize(m);
        ffor(i,0,n-1)cin>>a[i];
        ffor(i,0,m-1)cin>>b[i];
        dfs();
        if(!ans)cout<<"No\n";
        op.clear(),a.clear(),b.clear();
    }
    void mymain(){
        int T;
        cin>>T;
        while(T--)solve();
    }
}
namespace sub3{
    void solve(){
        int n,m;
        cin>>n>>m;
        vector<int>a(n+1);
        vector<int>b(m+1);
        ll sum=0;
        ffor(i,1,n)cin>>a[i],sum^=a[i];
        ffor(i,1,m)cin>>b[i];
        if(sum==b[1]){
            cout<<"Yes\n";
            ffor(i,1,n-m)cout<<1<<' ';
            cout<<'\n';
        }else cout<<"No\n";

    }
    void mymain(){
        int T;
        cin>>T;
        while(T--)solve();
    }
}

int main(){
    #ifndef mydebug
        freopen("night.in","r",stdin);
        freopen("night.out","w",stdout);
    #endif
    int c;
    cin>>c;
    if(c<=2)sub1::mymain();
    if(c==3)sub3::mymain();
    return 0;
}
//night
//g++ -O2 night.cpp -o night -Wall -Wextra -fsanitize=address,leak,undefined -Dmydebug -std=c++14 && time ./night < night.in > night.out
//g++ -O2 night.cpp -o night -std=c++14 && time ./night
//diff night.out night.ans -b -q