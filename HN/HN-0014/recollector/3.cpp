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
    cout<<"0 5\n";
    for(int i=1;i<=5;i++)
    {
        int n=5000;
        cout<<n<<'\n';
        for(int i=2;i<=n-10;i++) cout<<i-1<<' '<<i<<'\n';
        for(int i=n-9;i<=n;i++) cout<<f(1,i-1)<<' '<<i<<'\n';
    }
    return 0;
}