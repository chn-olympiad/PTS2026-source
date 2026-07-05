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
    for(int t=1;t<=5;t++)
    {
        int n=f(2,5),m=f(1,30);
        cout<<n<<' '<<m<<'\n';
        for(int i=1;i<=n;i++) cout<<f(0,0);
        cout<<'\n';
    }
    return 0;
}