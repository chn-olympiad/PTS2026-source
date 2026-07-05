#include<cstdio>
#include<iostream>
#include<algorithm>
#include<cmath>
#define int long long
using namespace std;
const int N=1e5+5;
int n,k;
int a[N],b[N]; 
string s;
int sj;
int d=0,dd=0,k1=k;
void zj()
{
	while((n-1)*(2*sj-n+2)/2<=k1)
	{
		sj++;
		if(sj<n&&sj*(sj+1)/2>k1)
		{
			break;
		}
	}
	if(sj>n)
	{
		sj--;
		k1-=(n-1)*(2*sj-n+2)/2;
	}
	else
	{
		sj--;
		k1-=sj*(sj+1)/2;
	}
	d++;
	b[d]=sj;
	if(k1!=0)
	{
		sj=1;
		zj();
	}
}
int aa;
void jd()
{
	for(int i=n;i<=aa;i++)
	{
		d=0,k1=k;
		d++;
		b[d]=i;
		k1-=(n-1)*(2*i-n+2)/2;
		zj();
		if(d<dd)
		{
			dd=d;
			for(int i=1;i<=d;i++)
			{
				a[i]=b[i];
			}
		}
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin >> c >> T;
	while(T--)
	{
		cin >> n >> k;
		cin >> s;
		if(n*(n+1)/2-1>k)
		{
			cout << "Impossible" << endl;
		}
		else
		{
			sj=n;
			k1=k;
			d=0;
			zj();
			for(int i=1;i<=d;i++)
			{
				a[i]=b[i];
			}
			aa=a[1];
			dd=d;
			if(d!=1)
			{
				jd();
			}
			for(int i=1;i<=dd;i++)
			{
				for(int j=1;j<=a[i];j++)
				{
					cout << 0;
				}
				if(i==dd)
				{
					break;
				}
				cout << 1;
			}
			cout << endl;
		}
	}
	return 0;
}
