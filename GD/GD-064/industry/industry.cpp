#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
int n,u,v,h[N];
vector<int>G[N];
void dfs1(int x,int y)
{
}
int main()
{
	scanf("%*d%d",&n);
	for(int i=1;i<n;i++)
		scanf("%d%d",&u,&v),G[u].push_back(v),G[v].push_back(u);
}
