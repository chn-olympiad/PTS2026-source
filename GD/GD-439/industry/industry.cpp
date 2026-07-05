#include<bits/stdc++.h>
using namespace std;
int n;
vector<int>e[100001];
int fa[100001],dep[100001],sz[100001],hson[100001],dfn[100001],top[100001],tot;
void dfs(int u,int f){
	dep[u]=dep[f]+1;
	fa[u]=f;
	sz[u]=1;
	for(auto v:e[u]){
		if(v==f)continue;
		dfs(v,u);
		sz[u]+=sz[v];
		if(sz[v]>sz[hson[u]])hson[u]=v;
	}
}
void dfs2(int u,int f){
	dfn[u]=++tot;
	top[u]=f;
	if(!hson[u])return;
	dfs2(hson[u],f);
	for(auto v:e[u]){
		if(v==fa[u]||v==hson[u])continue;
		dfs2(v,v);
	}
}
int lca(int x,int y){
	while(top[x]!=top[y]){
		if(dep[top[x]]<dep[top[y]])swap(x,y);
		x=fa[top[x]];
	}
	if(dfn[x]>dfn[y])swap(x,y);
	return x;
}
void mian(){
	int mid=0;
	for(int i=1;i<=n;i++){
		if(e[i].size()>1)mid=i;
	}
	dfs(mid,0);
	dfs2(mid,mid);
	int t;
	cin>>t;
	while(t--){
		int s,t,x,y,r;
		cin>>s>>t>>x>>y>>r;
		vector<int>pa,pb;
		if(x==0)pa.push_back(s);
		else{
			int lc=lca(s,t);
			pa.push_back(s);
			pa.push_back(t);
			if(lc!=s&&lc!=t){
				pa.push_back(lc);
			}
		}
		if(y==0)pb.push_back(t);
		else{
			int lc=lca(s,t);
			pb.push_back(s);
			pb.push_back(t);
			if(lc!=s&&lc!=t){
				pb.push_back(lc);
			}
		}
		int sum=0;
		for(auto va:pa){
			for(auto vb:pb){
				if(va==mid){
					if(vb==mid)sum++;
					else if(r>=2)sum++;
				}else{
					if(vb==va)sum++;
					else if(vb==mid&&r>=2)sum++;
					else if(r>=3)sum++;
				}
			}
		}
		cout<<sum<<endl;
	}
}
vector<pair<int,int> >divide(int s,int t){
	vector<pair<int,int> >vec;
	while(top[s]!=top[t]){
		if(dep[top[s]]<dep[top[t]])swap(s,t);
		vec.push_back({dfn[top[s]],dfn[s]});
		s=fa[top[s]];
	}
	if(dfn[s]>dfn[t])swap(s,t);
	vec.push_back({dfn[s],dfn[t]});
	sort(vec.begin(),vec.end());
	return vec;
}
void mian2(){
	dfs(1,0);
	dfs2(1,1);
	int t;
	cin>>t;
	while(t--){
		int sa,ta,sb,tb,s,t,x,y,r;
		cin>>s>>t>>x>>y>>r;
		if(x==0)sa=ta=s;
		else sa=s,ta=t;
		if(y==0)sb=tb=t;
		else sb=s,tb=t;
		vector<pair<int,int> >p=divide(sa,ta),q=divide(sb,tb);
		int h=0,fl=0;
		for(auto v:p){
			while(h<q.size()&&q[h].second<v.first)h++;
			if(h>=q.size())break;
			while(h<q.size()&&q[h].second>=v.first&&q[h].second<=v.second){
				if(q[h].first>=v.first)fl+=q[h].second-q[h].first+1;
				else fl+=q[h].second-v.first+1;
				h++;
			}
			while(h<q.size()&&q[h].first>=v.first&&q[h].first<=v.second){
				if(q[h].second<=v.second)fl+=q[h].second-q[h].first+1;
				else fl+=v.second-q[h].first+1;
				h++;
			}
		}
		cout<<fl<<endl;
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0); 
	int testid;
	cin>>testid>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		e[x].push_back(y);
		e[y].push_back(x);
	}
	if(testid==1){
		mian();
		return 0;
	}
	if(testid==2){
		mian2();
		return 0;
	}
	return 0;
}
