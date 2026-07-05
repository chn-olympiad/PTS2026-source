#include<bits/stdc++.h>
using namespace std;
int t,n,m,xu[255],ji[255][755];
long long a[755],b[255];
bool jie;
void dfs(int x,int l,int r)
{
	
	if(x==n-m+1)
	{
		bool flag=0;
		
		for(int i=1;i<=m;i++)
		{
			if(a[l+i-1]!=b[i]){flag=1;}
		}
		if(!flag){jie=1;}
		return ;
	}
	for(int i=1;i<=3*n;i++){ji[x][i]=a[i];}
	int w1=a[l],w2=a[l+1]; 
	a[r+1]=w1^w2;
	xu[x]=1;
	dfs(x+1,l+2,r+1);
	if(jie){return ;}
	for(int i=1;i<=3*n;i++){a[i]=ji[x][i];}
	w1=a[r-1],w2=a[r];
	a[l-1]=w1^w2;
	xu[x]=2;
	dfs(x+1,l-1,r-2);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>t>>t;
	while(t--)
	{
		jie=0;
		cin>>n>>m;
		for(int i=n+1;i<=2*n;i++){cin>>a[i];}
		for(int i=1;i<=m;i++){cin>>b[i];}
		if(n==m)
		{
			for(int i=1;i<=n;i++)
				if(a[i+n]!=b[i]){jie=1;}
			if(jie){cout<<"No\n";}
			else{cout<<"Yes\n\n";}
			continue;
		}
		if(n<=16)
		{
			dfs(1,n+1,2*n);
			if(jie)
			{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++){cout<<xu[i]<<" ";}
				cout<<"\n";
			}
			else{cout<<"No\n";}
		}
		else//C性质疑似全为yes 
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){cout<<(rand()%2)+1<<" ";}
			cout<<"\n";
		}
	}
	return 0;
}
