#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using PII=pair<int,int>;
using VI=vector<int>;
#define PB emplace_back
#define PPB pop_back
#define ALL(x) x.begin(),x.end()
#define MP make_pair
#define fi first
#define se second
#define endl '\n'

const int N=255;
int n,m,a[N],b[N];

namespace SUB_B
{
void solve()
{
	deque<int> ans;
	bool ok1=1;
	for(int i=4,j=4;;i++)
	{
		if(i>m)
		{
			int cr=0;
			while(j<=n)
			{
				if(j>n+1)return cout<<"No\n",void();
				for(int k=0;k<3;k++)cr^=a[j++];
				ans.push_front(2),ans.push_front(1),ans.push_front(2);
			}
			if(cr)return cout<<"No\n",void();
			break;
		}
		int cur=a[j++]; int c3=0;
		while(cur!=b[i]||!ok1&&!c3)
		{
			if(j+2>n)return cout<<"No\n",void();
			ok1=0,c3++;
			for(int k=0;k<3;k++)cur^=a[j++];
		}
		if(c3)
		{
			ans.PB(1);
			while(c3--)
			{
				ans.push_front(2),ans.push_front(2);
				if(c3)ans.push_front(1);
			}
		}
	}
	cout<<"Yes\n";
	for(int i:ans)cout<<i<<" ";
	cout<<endl;
}
}
namespace M1
{
void solve()
{
	if(accumulate(a+1,a+n+1,0,[](int x,int y){return x^y;})!=b[1])cout<<"No\n";
	else for(int i=1;i<n;i++)cout<<1<<" \n"[i==n-1];
}
}
namespace M2
{
void solve()
{
	for(int i=1;i<=n;i++)a[i]^=a[i-1];
	for(int i=0;i<n;i++)
		for(int j=i+1;j<=n;j++)
		{
			if((a[i]^a[j])==b[2]&&(a[n]^a[j]^a[i])==b[1])
			{
				if(i+j<n)
				{
					int ra=(n-j-i)%3,rb=(j-i)%3;
					if(ra==1&&rb==2||ra==2&&rb==1)
					{
						cout<<"Yes\n";
						for(int k=1;k<i;k++)cout<<"1 2 ";
						for(int k=1;k<=(n-j-i)/3;k++)cout<<"2 2 1 ";
						for(int k=1;k<=(j-i)/3;k++)cout<<"1 1 2 ";
						cout<<ra<<endl;
						return;
					}
					else continue;
				}
				if(i+j>n)
				{
					int ra=(i+j-n)%3,rb=(j-i)%3;
					if(ra==1&&rb==1||ra==2&&rb==2)
					{
						cout<<"Yes\n";
						for(int k=1;k<i;k++)cout<<"1 2 ";
						for(int k=1;k<=(n-j-i)/3;k++)cout<<"2 2 1 ";
						for(int k=1;k<=(j-i)/3;k++)cout<<"1 1 2 ";
						if(ra==2)cout<<"1 1";
						cout<<endl;
						return;
					}
					else continue;
				}
			}
			if((a[i]^a[j])==b[1]&&(a[n]^a[j]^a[i])==b[2])
			{
				if(i+j>n)
				{
					int ra=(j-i)%3,rb=(i+j-n)%3;
					if(ra==1&&rb==2||ra==2&&rb==1)
					{
						cout<<"Yes\n";
						for(int k=1;k<i;k++)cout<<"1 2 ";
						for(int k=1;k<=(n-j-i)/3;k++)cout<<"2 2 1 ";
						for(int k=1;k<=(j-i)/3;k++)cout<<"1 1 2 ";
						cout<<ra<<endl;
						return;
					}
					else continue;
				}
				if(i+j<n)
				{
					int ra=(j-i)%3,rb=(n-j+i)%3;
					if(ra==1&&rb==1||ra==2&&rb==2)
					{
						cout<<"Yes\n";
						for(int k=1;k<i;k++)cout<<"1 2 ";
						for(int k=1;k<=(n-j-i)/3;k++)cout<<"2 2 1 ";
						for(int k=1;k<=(j-i)/3;k++)cout<<"1 1 2 ";
						if(ra==2)cout<<"1 1";
						cout<<endl;
						return;
					}
					else continue;
				}
			}
		}
	cout<<"No\n";
}
}
namespace BF
{
VI ans;

int f[100];
bool dfs(int L,int R)
{
	if(R-L+1==m)
	{
		for(int i=L;i<=R;i++)
			if(f[i]!=b[i-L+1])return 0;
		return 1;
	}
	int tf=f[R+1];
	f[R+1]=f[L]^f[L+1];
	ans.PB(1);
	if(dfs(L+2,R+1))return 1;
	f[R+1]=tf;

	tf=f[L-1];
	f[L-1]=f[R]^f[R-1];
	ans.back()=2;
	if(dfs(L-1,R-2))return 1;
	ans.PPB();
	f[L-1]=tf;
	return 0;
}
void solve()
{
	for(int i=1;i<=n;i++)f[i+40]=a[i];
	ans.clear();
	if(dfs(41,40+n))
	{
		cout<<"Yes\n";
		for(int i:ans)cout<<i<<" ";
		cout<<endl;
	}
	else cout<<"No\n";
}
}

int main()
{
#ifndef LOCAL
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
#endif
	ios::sync_with_stdio(0),cin.tie(0);

	int SUB,_;cin>>SUB>>_; while(_--)
{
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];

	if(SUB<=2)BF::solve();
	if(SUB==3)M1::solve();
	if(SUB>=4&&SUB<=6)M2::solve();
	if(SUB>=7&&SUB<=11)SUB_B::solve();
}

	return 0;
}