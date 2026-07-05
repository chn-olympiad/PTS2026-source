//GZ-037 毕节七星关东辰实验学校 张碧昊 
#include<bits/stdc++.h>
#include<iostream>
#include<queue>
#include<algorithm>
using namespace std;
typedef long long ll;
ll cha;
ll qwe;
bool cp(ll a[9000],ll b[9000],ll f,ll e)
{
	ll k=3000;
	for(int i=f;i<=e;i++)
	{
		if(a[i]==b[k])
		{
			k++;
		}
		else
		{
			return false;
		}
	}
	return true;
}
void dfs(ll a[9000],ll b[9000],ll f,ll e,ll qq,ll step[4000])
{
	if(qq==cha)
	{
		if(cp(a,b,f,e)==true&&qwe==0)
		{
			
			cout<<"Yes"<<endl;
			for(int i=1;i<=cha;i++)
			{
				cout<<step[i]<<" ";
			}
			cout<<endl; 
			qwe=1;
		}
		return ;
	}
	if(qwe==1)return;
	qq++;
	ll c[9000];
	for(int i=f;i<=e;i++)
	{
		c[i]=a[i];
	}
	ll new1=c[f]^c[f+1];

	c[e+1]=new1;

	step[qq]=1;
	dfs(c,b,f+2,e+1,qq,step);
	ll d[9000];
	for(int i=f;i<=e;i++)
	{
		d[i]=a[i];
	}
	ll new2=d[e]^d[e-1];

	d[f-1]=new2;

	step[qq]=2;
	dfs(d,b,f-1,e-2,qq,step);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ll op,t;
	cin>>op>>t;
	for(int r=1;r<=t;r++)
	{
		ll a[9000],b[9000],step[4000];
		ll n,m;
		cin>>n>>m;
		cha=n-m;
		ll oi1=0;
		ll oi2=0;
		for(int i=3000;i<=n+3000-1;i++)
		{
			cin>>a[i];
			oi1=oi1^a[i];
		}
		
		for(int i=3000;i<=m+3000-1;i++)
		{
			cin>>b[i];
			oi2=oi2^b[i];
		}
		if(oi1!=oi2)
		{
			cout<<"No"<<endl;
			continue;
		}
		qwe=0;
		dfs(a,b,3000,n+3000-1,0,step);
		if(qwe==0)
		{
			cout<<"No"<<endl; 
		}
	 } 
	return 0;
}

