#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2555;
int a[N],b[N];
int op=0;
void CL(int n,int m)
{
	for(int i=1;i<=n;i++)
	a[i]=0;
	for(int i=1;i<=m;i++)
	b[i]=0;
}
int che1(int n)
{
	for(int i=1;i<=n;i++)
	{
		if(a[i]!=b[i])
		return 0;
	}
	return 1;
}
void OT1()
{
	cout<<"Yes"<<'\n';
	cout<<'\n';
}
void OT0()
{
	cout<<"No"<<'\n';
}
void I(int n,int m)
{
	if(op==1)
	{
		cout<<"_____________________"<<n<<" "<<m<<'\n';
	}
	for(int i=1;i<=n;i++)
	a[i]=0;
	for(int i=1;i<=m;i++)
	b[i]=0;
	for(int i=1;i<=n;i++)
	cin>>a[i];
	for(int i=1;i<=m;i++)
	cin>>b[i];
	if(n==m)
	{
		int ans0=che1(n);
		if(ans0)
		{
			OT1();
			return;
		}
		else
		{
			OT0();
			return;
		}
	}
	if(m==1)
	{
		if(0)
		{
			OT0();
			return;
		}
		else
		{
			int d=0;
			for(int i=1;i<=n;i++)
			d=d^a[i];
			if(d==b[1])
			{
				cout<<"Yes"<<'\n';
				for(int i=1;i<=(n-1)/2;i++)
				cout<<1<<" ";
				cout<<'\n';
				return;
			}
			else
			{
				OT0();
				return;
			}
		}
	}
	else
	{
		OT0();
		return;
	}
	if(op==1)
	cout<<"???"<<'\n';
		
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
	int n,m;
	cin>>n>>m;
	I(n,m);	
	if(op==1)
	cout<<t<<" "<<"_____________________"<<'\n';
	}
	
	return 0;
}
/*
233 4
5 5 
1 2 3 4 5
1 2 3 4 5
3 3
1 3 2
1 2 3
5 1
5 3 17 4 6 
21
5 2
4 5 6 5 8
8 5
#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,m;
const int N=2555;
int a[N],b[N];
int flag=0;
int op=1;
void OT(vector<int> s)
{
	int sz=s.size();
	for(int i=0;i<sz;i++)
	cout<<s[i]<<" ";
	cout<<'\n';
}
void calc(vector<int> s)
{
	int tot=0;
	for(int i=0;i<m;i++)
	{
		if(s[i]==b[i+1])
		tot++;
	}
	if(tot==m)
	{
		flag=1;
		if(op)
		cout<<"!!!";
		exit(0);
	}
}
int h[N];
int l=0;
void dfs(vector<int> s1)
{
	if(flag)
	return;
	int sz=s1.size();
	if(sz==m)
	{
		calc(s1);
		return;
	}
	vector<int> s2,s3;
	for(int i=0;i<sz-1;i++)
	s2.push_back(0);
	for(int i=0;i<sz-1;i++)
	s3.push_back(0);
	
	for(int i=0;i<sz-2;i++)
	s2[i]=s1[i+2];
	s2[sz-2]=s1[0]^s1[1];
	
	for(int i=1;i<sz-1;i++)
	s3[i]=s1[i-2];
	s3[0]=s1[sz-1]^s1[sz-2];
	
	if(op)
	{
	cout<<sz<<" "<<"s2:";
	OT(s2);
	cout<<'\n';
	}
	else
	{
	cout<<"s3:";
	OT(s3);
	cout<<'\n';	
	}
	
	l++;
	h[l]=1;
	dfs(s2);
	h[l]=0;
	l--;
	
	l++;
	h[l]=2;
	dfs(s3);
	h[l]=0;
	l--;	
}
void I()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++)
	cin>>a[i];
	for(int i=1;i<=m;i++)
	cin>>b[i];
	vector<int> s1;
	for(int i=1;i<=n;i++)
	s1.push_back(a[i]);
	dfs(s1);
}
signed main()
{
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		I();
	}
	return 0;
}
*/
