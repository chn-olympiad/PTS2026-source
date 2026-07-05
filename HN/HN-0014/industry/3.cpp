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
    int n=8;
    cout<<"0\n";
    cout<<n<<'\n';
    for(int i=1;i<n;i++) cout<<f(1,i)<<' '<<i+1<<'\n';
    int q=10;
    cout<<q<<'\n';
    while(q--)
    {
        cout<<f(1,n)<<" "<<f(1,n)<<" 0 0 "<<f(1,n)<<'\n';
    }
    return 0;
}