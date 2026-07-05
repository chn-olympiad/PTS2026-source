#include<iostream>
#include<algorithm>
#include<random>
using namespace std;
const int N=3e4+5;
mt19937 rd(random_device{}());
int p[N];
int main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int t=10;cout<<0<<" "<<t<<"\n";
	while(t--)
	{
		int n=500;cout<<n<<"\n";
		for(int i=1;i<=n;++i)p[i]=i;
		shuffle(p+1,p+n+1,rd);
		for(int i=1;i<=n;++i)cout<<p[i]-1<<" \n"[i==n];
	}
	return 0;
}