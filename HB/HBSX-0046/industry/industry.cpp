//~ #include<bits/stdc++.h>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<iomanip>
#include<cstdio>
#include<string>
#include<vector>
#include<cmath>
#include<ctime>
#include<deque>
#include<queue>
#include<stack>
#include<list>
#include<set>
#include<unordered_set>
#include<random>
using namespace std;
mt19937 Rand(time(0));
constexpr const int N=1e5;
int n;
vector<int>g[N+1];
namespace Subtask1{
	int main(){
		int root;
		for(int i=1;i<=n;i++){
			if(g[i].size()==n-1){
				root=i;
				break;
			}
		}
		int m;
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			set<int>X{s},Y{t};
			if(ox){
				X.insert(root);
				X.insert(t);
			}
			if(oy){
				Y.insert(root);
				Y.insert(s);
			}
			int ans=0;
			for(int x:X){
				for(int y:Y){
					if(x==root){
						if(y==root){
							ans+=(1<=r);
						}else{
							ans+=(2<=r);
						}
					}else{
						if(y==x){
							ans+=(1<=r);
						}else if(y==root){
							ans+=(2<=r);
						}else{
							ans+=(3<=r);
						}
					}
				}
			}
			cout<<ans<<'\n';
		}
		return 0;
	}
/*
1
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

1
0
1
1
0
1
*/
}
namespace Subtask2{
	int father[N+1],depth[N+1];
	void dfs(int x,int fx){
		father[x]=fx;
		depth[x]=depth[fx]+1;
		for(int i:g[x]){
			if(i==fx){
				continue;
			}
			dfs(i,x);
		}
	}
	int main(){
		dfs(1,0);
		int m;
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(!ox&&!oy){
				cout<<(s==t)<<'\n';
			}else if(!ox&&oy||ox&&!oy){
				cout<<1<<'\n';
			}else{
				int ans=0;
				int p=s,q=t;
				while(p!=q){
					if(depth[p]<depth[q]){
						swap(p,q);
					}
					ans++;
					p=father[p];
				}
				ans++;
				cout<<ans<<'\n';
			}
		}
		return 0;
	}
}
namespace Subtask3{
	constexpr const int N=2000;
	set<set<int>>a[N+1];
	void dfs(int x,int fx){
		a[x].clear();
		for(int i:g[x]){
			if(i==fx){
				continue;
			}
			dfs(i,x);
			//~ for(auto j:a[i]){
				//~ a[x]
			//~ }
		}
	}
	int main(){
		int m;
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			dfs(s,0);
			
		}
		return 0;
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	
	int c;
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	if(c==1){
		Subtask1::main();
	}else if(c==2){
		Subtask2::main();
	}/*else if(5<=c&&c<=8){
		Subtask3::main();
	}*/else{
		int m;
		cin>>m;
		while(m--){
			cout<<Rand()<<'\n';
		}
	}
	
	cout.flush();
	
	//~ fclose(stdin);
	//~ fclose(stdout);
	return 0;
}
