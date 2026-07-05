#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define ir(i,a,b) for(int i=b;i>=a;i--)
#define re return
using namespace std;
const int maxn=1e5+114;
int c,t;
int a[maxn],s[maxn];
void solveA()
{
	int n,k;
	cin>>n>>k;
	rep(i,1,n)
	{
		char c;
		cin>>c;
		s[i]=c!='0';
	}
	rep(m,1,15)
	{
		rep(T,0,(1<<m)-1)
		{
			rep(j,1,m) a[j]=(T&(1<<(j-1)))!=0;
			int cnt=0;
			string p,q;
			rep(i,1,m) p+=a[i]+'0';
			rep(j,1,n) q+=s[j]+'0';
			if(p.find(q)==-1)
			{
				continue;
			}
			bool flag=0;
			rep(i,1,m)
			{
				rep(j,i,m)
				{
					p="";
					rep(r,i,j)
					{
						p+=a[r]+'0';
					}
					cnt+=p<q;
				}
			}
			if(cnt==k) 
			{
				rep(i,1,m) cout<<char(a[i]+'0');cout<<endl;
				re;
			}
		}
	}
	cout<<"Impossible\n";
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	cin>>c>>t;
	while(t--)
	{
		solveA();
	}
}
