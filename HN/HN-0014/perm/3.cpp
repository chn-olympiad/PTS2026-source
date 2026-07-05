#include<bits/stdc++.h>
#include<sys/time.h>
using namespace std;
int a[30010];
int main()
{
    freopen("1.in","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    timeval T;
    gettimeofday(&T,NULL);
    mt19937 rd(T.tv_sec*1000000+T.tv_usec);
    auto f=[&](int l,int r){return rd()%(r-l+1)+l;};
    cout<<"0 10"<<'\n';
    for(int i=1;i<=10;i++)
    {
        int n=3e4;
        for(int i=0;i<n;i++) a[i]=i;
        shuffle(a,a+n,rd);
        cout<<n<<'\n';
        for(int i=0;i<n;i++) cout<<a[i]<<" ";
        cout<<'\n';
    }
    return 0;
}