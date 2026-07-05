#include <iostream>
#include <cstdio>

using namespace std;

const int N = 2005;

char ans[N][N];
int n,cnt = 0,cot[N];

inline int S(int x)
{
	return x * (x + 1) / 2;
}

int Count(int k)
{
	if(k == 0) return 0;
	if(cot[k]) return cot[k];
	int co = 1;
	while(S(co) <= k&&co < n) co++;
	k-=S(co - 1);
	return co + Count(k);
}

void Solve(int k)
{
//	cout<<k<<endl;
	if(k == 0) return;
	putchar('1');
	int co = 1;
	while(S(co) <= k&&co < n)
	{
		putchar('0');
		co++;
	}
	k-=S(co - 1);
	Solve(k);
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--)
	{
		int k;
		string s;
		cin>>n>>k>>s;
		for(int i = 1;i <= S(n);i++) cot[i] = Count(i);
		if(c == 4||c == 5||c == 6)
		{
			if(S(n) - 1 > k) cout<<"Impossible"<<endl;
			else
			{
				for(int i = 1;i <= n;i++) putchar('0');
				k-=(S(n) - 1);
				while(k > S(n) + n)
				{
					putchar('0');
					k-=(n - 1);
				}
				int minn = 10000000,z = 0;
				for(int i = 0;i <= k / (n - 1);i++)
				{
					if(i + cot[k - i * (n - 1)]<= minn)
					{
						minn = i + cot[k - i * (n - 1)];
						z = i;
					}
				}
				for(int i = 0;i <= z;i++) putchar('0');
				Solve(k - z * (n - 1));
				cout<<endl;
			}
		}
	}
	return 0;
}
