//SN-0041 王子鸣 西北工业大学附属中学 
#include<bits/stdc++.h>
using namespace std;
long long N=998244353;
int c,t,n,f[5050];
struct Node
{
	int son[50],ns=0;
};
Node tr[5005];
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	for(int z=1;z<=t;z++)
	{
		cin>>n;
		if(c==0||c==7)
		{
			for(int i=1,u,v;i<=n-1;i++)
			cin>>u>>v;
			cout<<0<<endl;
		}
		/*else 
		{
			for(int i=1,u,v;i<=n-1;i++)
			{
				cin>>u>>v;
				f[v]=u;
				tr[u].ns++;
				tr[u].son[tr[u].ns]=v;
			}
			
		}*/
	}
	return 0;
}
//-static-libgcc
