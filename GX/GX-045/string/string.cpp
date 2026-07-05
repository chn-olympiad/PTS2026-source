#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cmath>
#include<string>
#include<cstring>
#include<queue>
using namespace std;
const int P=998244353;
int c,T;
int n,k;
string s;
string a[80001];
int rk1[80001];
int gcd(int x,int y)
{
	if(x%y==0)return y;
	else return gcd(y,x%y);
}
int add(int len)
{
	return (len+1)*len/2;
}
string ans;int f;
void dfs(int rks,string b,string s1)
{
	if(f==0)return;
	//cout<<rks<<" "<<b<<" "<<s1<<endl;
	memset(rk1,0,sizeof(rk1));
	string bx[4];
	int len=b.size();
	len=len+1;
	bx[0]='0'+b;
	bx[1]='1'+b;
	bx[2]=b+'0';
	bx[3]=b+'1';
	for(int i=0;i<=1;i++)
	{
		rk1[i]=rks;
		string c2="";
		for(int j=1;j<=len;j++)
		{
			c2=c2+bx[i][j-1];
			if(c2<s1)
				rk1[i]++;
		}
	}
	for(int i=2;i<=3;i++)
	{
		rk1[i]=rks;
		string c2="";
		for(int j=len;j>=1;j--)
		{
			c2=bx[i][j-1]+c2;
			if(c2<s1)
				rk1[i]++;
		}
	}
	//cout<<k<<endl;
	//for(int i=0;i<=3;i++)
		//cout<<bx[i]<<" "<<rk1[i]<<endl;
	for(int i=0;i<=3;i++)
	{
		//cout<<rk1[i]<<" "<<bx[i]<<endl;
		if(rk1[i]==k){ans=bx[i];cout<<bx[i]<<endl;f=0;return;}
	}
	for(int i=0;i<=3;i++)
		if(rk1[i]<k) dfs(rk1[i],bx[i],s1);
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		int m=0;
		cin>>n>>k;
		cin>>s;
		k++;
		for(int i=1;i<=n;i++)
		{
			for(int j=1;j<=n-i+1;j++)
			{
				m=m+1;
				for(int l=j;l<=j+i-1;l++)
					a[m]=a[m]+s[l-1];
			}
		}
		sort(a+1,a+m+1);
		int rk=0;
		for(int i=1;i<=m;i++)
			if(s==a[i]){rk=i;break;}
		if(rk>k){cout<<"Impossible"<<endl;continue;}
		f=1;
		dfs(rk,s,s);
		if(ans=="")cout<<"Impossible"<<endl;
		ans="";
		for(int i=1;i<=m;i++)
			a[i]="";
	}
	return 0;
}
