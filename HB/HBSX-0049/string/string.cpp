#include<bits/stdc++.h>
using namespace std;

int C,T,N,K,num;
string S,nw,res;

inline bool check(int lim)
{
    int cnt=0; bool flag=0;
    for(int i=0;i<lim;i++){
        for(int j=i;j<lim;j++){
            if(nw.substr(i,j-i+1)<S) cnt++;
            if(nw.substr(i,j-i+1)==S) flag=1;
            if(cnt>K) return 0;
        }
    }
    if(flag==1&&cnt==K) return 1;
    return 0;
}
inline bool DFS(int p,int lim)
{
    if(p>=lim){
        return check(lim);
    }
    nw.push_back('0');
    if(DFS(p+1,lim)) return 1;
    nw.pop_back();

    nw.push_back('1');
    if(DFS(p+1,lim)) return 1;
    nw.pop_back();

    return 0;
}

inline void solve()
{
    cin>>N>>K>>S;

    nw.clear();

    for(int i=N+1;i<=15;i++){
        if(DFS(0,i)) break;
    }
    res=nw;

    if(res.empty()) cout<<"Impossible\n";
    else cout<<res<<'\n';
}

int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>C>>T;
    while(T--) solve();
}

// g++ -std=gnu++14 -O2 -static string.cpp -o string