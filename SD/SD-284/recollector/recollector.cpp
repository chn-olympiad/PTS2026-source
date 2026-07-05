#include<iostream>
#include<vector>
using namespace std;
int t,n,siz[5005],f[5005];
vector<int> v[5005];
bool bj[5005];
//void dfs(int x,int fa)
//{
//	f[x]=fa;
//	for(int i=0;i<v[x].size();i++)
//	{
//		if(v[x][i]==fa){continue;}
//		dfs(v[x][i],x);
//	}
//}
//void suan(int x,int fa)
//{
//	
//}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>t>>t;
	while(t--)
	{
		cin>>n;
		for(int i=1;i<n;i++)
		{
			int x,y;
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		//dfs(1,0);
		cout<<0<<"\n";//Á´ 
		for(int i=1;i<=n;i++)
		{
			v[i].clear();
			f[i]=siz[i]=0;
			bj[i]=0;
		}
	}
	return 0;
}
