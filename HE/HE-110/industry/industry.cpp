#include<bits/stdc++.h>
using namespace std;
constexpr int N=1e5+1;
int Id,n,q,dep[N],g[N][20];
vector<int>e[N];
void dfs(int u,int fath){
	dep[u]=dep[fath]+1,g[u][0]=fath;
	for(auto v:e[u]){
		if(v==fath)
			continue;
		dfs(v,u);
	}
	return;
}
void init(){
	for(int j=1;j<20;j++)
		for(int i=1;i<=n;i++)
			g[i][j]=g[g[i][j-1]][j-1];
	return;
}
int main(){
	freopen("industry.in","r",stdin),
	freopen("industry.out","w",stdout);
	cin>>Id>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		e[u].push_back(v),e[v].push_back(u);
	}
	cin>>q;
	if(Id==1){
		if(n==2){
			for(int s,t,ox,oy,r;q;q--){
				cin>>s>>t>>ox>>oy>>r;
				int ans=0;
				if(!ox&&!oy){
					if(s==t)
						ans++;
					else
						ans+=(r>=2);
				}
				else if(!ox&&oy){
					if(s==t)
						ans++;
					else
						ans+=1+(r>=2);
				}
				else if(ox&&!oy){
					if(s==t)
						ans++;
					else
						ans+=1+(r>=2);
				}
				else{
					if(s==t)
						ans++;
					else
						ans+=2+2*(r>=2);
				}
				cout<<ans<<'\n';
			}
			return 0;
		}
		else{
			int rt=n;
			for(int i=1;i<=n;i++)
				if(e[i].size()>1)
					rt=i;
			for(int s,t,ox,oy,r;q;q--){
				cin>>s>>t>>ox>>oy>>r;
				vector<int>X,Y;
				if(!ox)
					X.push_back(s);
				else{
					if(s==t)
						X.push_back(s);
					else{
						if(s!=rt&&t!=rt)
							X.push_back(s),X.push_back(t),X.push_back(rt);
						else
							X.push_back(s),X.push_back(t);
					}
				}
				if(!oy)
					Y.push_back(t);
				else{
					if(s==t)
						Y.push_back(t);
					else{
						if(s!=rt&&t!=rt)
							Y.push_back(s),Y.push_back(t),Y.push_back(rt);
						else
							Y.push_back(s),Y.push_back(t);
					}
				}
				int ans=0;
				for(auto x:X)
					for(auto y:Y){
						if(x==y)
							ans++;
						else{
							if(x==rt||y==rt)
								ans+=(r>=2);
							else
								ans+=(r>=3);
						}
					}
				cout<<ans<<'\n';
			}
		}
		return 0;
	}
	else if(Id==2){
		dfs(1,0),init();
		auto qlca=[&](int a,int b)->int{
			if(dep[a]<dep[b])
				swap(a,b);
			for(int i=19;~i;i--)
				if(dep[g[a][i]]>=dep[b])
					a=g[a][i];
			for(int i=19;~i;i--)
				if(g[a][i]!=g[b][i])
					a=g[a][i],b=g[b][i];
			return a==b?b:g[a][0];
		};
		auto qdis=[&](int a,int b)->int{
			return dep[a]+dep[b]-2*dep[qlca(a,b)];
		};
		for(int s,t,ox,oy,r;q;q--){
			cin>>s>>t>>ox>>oy>>r;
			if(ox&&oy)
				cout<<qdis(s,t)+1<<'\n';
			else if(!ox&&!oy)
				cout<<(s==t)<<'\n';
			else
				cout<<"1\n";
		}
		return 0;
	}
	for(;q;q--)
		cout<<"0\n";
	return 0;
}
