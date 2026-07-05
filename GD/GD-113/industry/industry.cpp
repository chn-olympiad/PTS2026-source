#include<cstdio>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<vector>
using namespace std;
long long execution,n;
vector<long long>graph[100010];
int main()
{
	ios::sync_with_stdio(0);
	cin>>execution>>n;
	for(long long i=1;i<n;i++)
	{
		long long u,v;
		cin>>u>>v;
		graph[u].push_back(v);
		graph[v].push_back(u);
	}
	
}
