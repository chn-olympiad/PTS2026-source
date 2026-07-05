#include <bits/stdc++.h> 
using namespace std;
#define endl '\n'
char s[205];
char p[205];int n,k;
string q[50005];
string ll;
int minn=2147483647;
char pp[205];
bool cmp(string x,string y)
{
	int siz=min(x.size(),y.size());
	for(int i = 0; i < siz; i++ )
	{
		if(x[i]!=y[i])
		{
			return x[i]<y[i];
		}
	
	}
	return x.size()<y.size();
}
bool dfs1(int now)
{
	if(now>minn)return 0;
	if(now==16)
	{
		bool flag=1;
		for(int i = 1; i + n - 1 <= 15; i++ )
		{
			flag=1;
			for(int j = 0; j < n; j++ )
			{
				if(s[j+1]!=p[i+j])
				{
					flag=0;
					break;
				}
			}
			if(!flag)
			{
				return 0;
			}
		}
		int tot=0;
		for(int i = 1; i <= 15; i++ )
		{
			string sum="";
			for(int j = i; j <= 15; j++ )
			{
				sum+=p[j];
				tot++;
				q[tot]=sum;
			}
		}
		sort(q+1,q+tot+1,cmp);
		if(q[k+1]==ll&&q[k]!=ll)
		{
			return now;
		}
		return 0;
	}
	if(now>n)
	{
		bool flag=1;
		for(int i = 1; i + n - 1 < now; i++ )
		{
			flag=1;
			for(int j = 0; j < n; j++ )
			{
				if(s[j+1]!=p[i+j])
				{
					flag=0;
					break;
				}
			}
			if(flag) break;
		}
		if(flag)
		{
			int tot=0;
			for(int i = 1; i < now; i++ )
			{
				string sum="";
				for(int j = i; j < now; j++ )
				{
					sum+=p[j];
					tot++;
					q[tot]=sum;
				}
			}
			sort(q+1,q+tot+1,cmp);
			if(q[k+1]==ll&&q[k]!=ll)
			{
//				cout<<"aaa "<<now<<" "<<p[1]<<" "<<p[2]<<endl;
				
				minn=now;
				for(int i= 1; i < minn; i++ )pp[i]=p[i];
				return now;
			}
		}
			
	}
	p[now]='1';
	int nnn=dfs1(now+1);
	
	p[now]='0';
	nnn=dfs1(now+1);

	return 0;
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		if(c<=3)
		{
			
			ll="";
			cin>>n>>k;
			for(int i =1; i <= n; i++ )
			{
				cin>>s[i];
				ll+=s[i];
			}
			dfs1(1);
			if(minn!=2147483647)
			{
				for(int i =1; i < minn; i++ )
				{
					cout<<pp[i];
				}
				cout<<endl;
			}
			else
			{
				cout<<"Impossible"<<endl;
			}
			minn=2147483647;
		}
		else if(c<=6)
		{
			cin>>n>>k;
			for(int i = 1; i <= n; i++)cin>>s[i];
			int num=n*(n+1)/2;
			if(k<num)
			{
				cout<<"Impossible"<<endl;
				continue;
			}
//			for(int i =n+1; i <= 200; i++ )
//			{
//				if(i*(i+1)/2-1==k)
//				{
//					cout<<
//				}
//			}
		}
	}
}
