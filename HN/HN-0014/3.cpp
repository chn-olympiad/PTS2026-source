#include<bits/stdc++.h>
#include<sys/time.h>
using namespace std;
int main()
{
    freopen("1.in","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    timeval T;
    gettimeofday(&T,NULL);
    mt19937 rd(T.tv_sec*1000000+T.tv_usec);
    auto f=[&](int l,int r){return rd()%(r-l+1)+l;};
    int n=1<<15,m=1<<15,mod=998244353;
    cout<<n<<' '<<m<<'\n';
    for(int i=0;i<=n;i++) cout<<f(0,mod-1)<<' ';
    cout<<'\n';
    for(int i=0;i<=m;i++) cout<<f(0,mod-1)<<' ';
    cout<<'\n';
    return 0;
}