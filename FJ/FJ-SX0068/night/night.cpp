// So this is the end, right?

#include <bits/stdc++.h>
#define fr(x)\
	freopen(#x".in","r",stdin);\
	freopen(#x".out","w",stdout);

using std::cin;
typedef long long ll;
constexpr int N=300;
int n,m;

namespace T12
{
	std::deque<int> a,b;
	std::vector<int> o;
	bool dfs()
	{
		if(a.size()==b.size())
		{
			if(a==b)
			{
				puts("Yes");
				for(int i:o)printf("%d ",i);
				puts("");
				return true;
			}
			return false;
		}
		int x=a[0],y=a[1];
		a.pop_front(),a.pop_front();
		a.push_back(x^y);
		o.push_back(1);
		if(dfs())return true;
		o.pop_back();
		a.pop_back();
		a.push_front(y),a.push_front(x);
		// 
		x=a[a.size()-2],y=a[a.size()-1];
		a.pop_back(),a.pop_back();
		a.push_front(x^y);
		o.push_back(2);
		if(dfs())return true;
		o.pop_back();
		a.pop_front();
		a.push_back(x),a.push_back(y);
		return false;
	}
	void Main()
	{
		cin>>n>>m;
		a.clear(),b.clear();
		for(int i=1,x;i<=n;i++)cin>>x,a.push_back(x);
		for(int i=1,x;i<=m;i++)cin>>x,b.push_back(x);
		o.clear();
		if(!dfs())puts("No");
	}
} // namespace T12

namespace T3
{
	void Main()
	{
		cin>>n>>m;
		int sum=0,y;
		for(int i=1,x;i<=n;i++)cin>>x,sum^=x;
		cin>>y;
		if(sum==y)
		{
			puts("Yes");
			for(int i=1;i<n;i++)printf("1 ");
			puts("");
		}
		else
		{
			puts("No");
		}
	}
} // namespace T3

namespace T711
{
	int a[N],b[N],s[N];
	void Main()
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i],s[i]=s[i-1]^a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if((n-m)%3)return puts("No"),void();
		std::vector<int> ans;
		int pre=0;
		for(int i=1;i<=m;i++)
		{
			if(a[i]!=b[i])break;
			pre=i;
		}
		for(int i=m,j=n,k;i>pre;i--)
		{
			bool ok=false;
			for(k=j;k>3;k-=3)
			{
				// xor[k,j]
				if(b[i]==(s[j]^s[k-1]))
				{
					ans.push_back((j-k)/3);
					j=k-1;
					ok=true;
					break;
				}
			}
			if(!ok)return puts("No"),void();
		}
		puts("Yes");
		for(int i:ans)
		{
			for(int j=1;j<i;j++)printf("2 2 1 ");
			printf("2 2 ");
		}
		for(int i=1;i<=int(ans.size());i++)printf("1 ");
		puts("");
	}
}

int main()
{
	fr(night)
	cin.tie(nullptr)->sync_with_stdio(false);
	int C=0,T=0;
	cin>>C>>T;
	while(T--)
	{
		if(C<=2)T12::Main();
		else if(C==3)T3::Main();
		else if(7<=C&&C<=11)T711::Main();
		else puts("No");
	}
	return 0;
}