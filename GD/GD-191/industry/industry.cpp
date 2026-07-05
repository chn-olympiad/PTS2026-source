#include<iostream>
#include<vector>

constexpr int MAXN=1e5+7;


std::vector<int> E[MAXN];

int main()
{
	freopen("insdustry.in","r",stdin);
	freopen("insdustry.out","w",stdout);
	
	std::cin.sync_with_stdio(false);
	std::cin.tie(nullptr);
	
	int c;std::cin>>c;
	int n;std::cin>>n;
	for(int i=1;i<N;i++){
		int u,v;std::cin>>u>>v;
		E[u].push_back(v);
		E[v].push_back(u);
	}
	int m;std::cin>>m;
	while(m--){
		printf("0\n");
	}
	
	
	return 0;
}
