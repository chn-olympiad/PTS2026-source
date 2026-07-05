#include<bits/stdc++.h>
using namespace std;
int ID,T,n,m,ok,a[255],b[255];
vector<int>op,ans,ax;
void dg(int x)
{
	if(x>=n-m)
	{
		int bx=1;
		for(int i=1;i<=m;i++)
			if(ax[i]!=b[i])
			{
				bx=0;
				break;
			}
		if(!bx)
			return;
		ok=1,ans=op;
	}
	if(ok)
		return;
	vector<int>pre=ax;
	int A=ax.back();ax.pop_back();
	int B=ax.back();ax.pop_back();
	ax.insert(ax.begin()+1,A^B);
	op.push_back(2);
	dg(x+1);
	ax=pre;
	
//	for(int i=1;i<(int)ax.size();i++)
//		cout<<ax[i]<<" ";
//	cout<<"\n";
	A=ax[1],B=ax[2];
	ax.erase(ax.begin()+1,ax.begin()+3);
	ax.push_back(A^B);
//	for(int i=1;i<(int)ax.size();i++)
//		cout<<ax[i]<<" ";
//	cout<<"\n";
	op[x-1]=1;
	dg(x+1);
	ax=pre;
}
void Main()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	for(int j=1;j<=m;j++)
		cin>>b[j];
	if(n<m)
	{
		cout<<"No\n";
		return;
	}
	if(ID<=2)
	{
		ok=0;
		ax.clear(),op.clear();
		ax.push_back(0);
		for(int i=1;i<=n;i++)
			ax.push_back(a[i]);
		dg(1);
		if(ok)
		{
			cout<<"Yes\n";
			for(auto it:ans)
				cout<<it<<" ";
			cout<<"\n";
		}
		else
			cout<<"No\n";
	}
	else
	{
		cout<<"Yes\n";
	}
}
signed main()
{
//	freopen("night.in","r",stdin);
//	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>ID>>T;
	while(T--)Main();
	return 0;
}
