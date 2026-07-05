#include<bits/stdc++.h>
using namespace std;
int n,k,f[25];
string a;
void poi1()
{
	int p,x,s=0;
	scanf("%d%d",&n,&k);
	cin>>a,a=' '+a;
	for(int i=a.size();i<=15;i++)
	{
		p=(1<<i);
		for(int j=0;j<p;j++)
		{
			x=j,s=0;
			for(int u=1;u<=i;u++)f[u]=(x&1),x>>=1;
			for(int u=1;u<=i;u++)
				for(int q=u;q<=u+n-1&&q<=i;q++)
				{
					if(f[q]<a[q-u+1]-'0'){s+=i-q+1;break;}
					else if(f[q]>a[q-u+1]-'0'){break;}
					else if(!(q==u+n-1))s++;
				}
			if(s==k)
			{
				for(int u=1;u<=i;u++)cout<<f[u];
				cout<<'\n';
				return;
			}
		}
	}
	cout<<"Impossible\n";
	return;
}
void poi2()
{
	scanf("%d%d",&n,&k);
	cin>>a;
	for(int i=n;i<=1000;i++)
	{
		if((2*i+2-n)*(n-1)/2==k)
		{
			for(int j=1;j<=i;j++)printf("0");
			printf("\n");
			return; 
		}
		if((2*i+2-n)*(n-1)/2>k)
		{
			break;
		} 
	}
	cout<<"Impossible\n";
	return;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int qw,qwe;
	scanf("%d%d",&qw,&qwe);
	if(qw<=3)
	{
		for(int i=1;i<=qwe;i++)poi1();
	}
	else if(qw<=6)
	{
		for(int i=1;i<=qwe;i++)poi2(); 
	}








  return 0;
}

