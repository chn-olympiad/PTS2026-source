#include<iostream>
#include<random>
using namespace std;
const int N=505;
int a[N][N];
mt19937 rd(random_device{}());
int main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int t=10;cout<<0<<" "<<t<<"\n";
	while(t--)
	{
		// int n=rd()%500+4,m=0,k=rd()%(n-3),p=n*n+10*n;
		int n=rd()%5+5,m=0,k=3,p=n*(n-1)/2;
		for(int i=1;i<=n;++i)for(int j=i+1;j<=n;++j)m+=a[i][j]=rd()%100<101;
		cout<<n<<" "<<m<<" "<<k<<" "<<p<<"\n";
		for(int i=1;i<=n;++i)for(int j=i+1;j<=n;++j)if(a[i][j])cout<<i<<" "<<j<<"\n";
		
	}
	return 0;
}