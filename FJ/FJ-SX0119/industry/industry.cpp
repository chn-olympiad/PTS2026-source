#include<bits/stdc++.h>
#define int long long
using namespace std;
vector<int>e[111111];
int c,n,m;
int s,t,ox,oy,r;
struct sb{
	int id;
}zro;
vector<int>view[1111111];
vector<int>al_view[1111111];
int look(int a,int b){
	int as=al_view[a].size(),bs=al_view[b].size();
	for(int i=0;i<as&&i<bs;i++){
		int x=al_view[a][i],y=al_view[b][i];
		if(x==0&&y!=0)return 0;
		if(x!=0&&y==0)return 1;
		if(x!=0&&y!=0){
			int rs=look(x,y);
			if(rs!=2){
				return rs;
			}
		}
	}
	if(al_view[a].size()==al_view[b].size()){
		return 2;
	}
	if(al_view[a].size()<al_view[b].size()){
		return 0;
	}
	return 1;
}
		
bool cmp(int a,int b){
	if(look(a,b)==1)return 1;
	return 0;
}
sb ly;
void shuchu(int x){//
	if(al_view[x].size()==0){cout<<"O";}
	cout<<"{";
	for(auto y:al_view[x]){
		shuchu(y);
	}
	cout<<"}";
	return ;
}
int fat[111111][21];
int dep[111111];
void build(int x,int fa){
	fat[x][0]=fa;
	dep[x]=dep[fa]+1;
	for(int i=1;i<=20;i++){
		fat[x][i]=fat[fat[x][i-1]][i-1];
	}
	for(auto y:e[x]){
		if(y==fa)continue;
		build(y,x);
		for(auto z:al_view[y]){
			al_view[x].push_back(z);
		}
		view[x].push_back(y);
		al_view[x].push_back(y);
	}
	//al_view[x].push_back(x);
	sort(view[x].begin(),view[x].end(),cmp);
	sort(al_view[x].begin(),al_view[x].end(),cmp);
	return ;
}
int lca(int x,int y){
	if(x==y)return x;
	if(dep[x]>dep[y]){
		swap(x,y);
	}
	for(int i=21;i>=0;i--){
		if(0!=fat[y][i]&&dep[fat[y][i]]>dep[x]){
			y=fat[y][i];
		}
	}
	if(dep[x]!=dep[y])y=fat[y][0];
	if(x==y)return x;
	for(int i=17;i>=0;i--){
		if(fat[x][i]!=fat[y][i]){
			x=fat[x][i];
			y=fat[y][i];
		}
	}
	return fat[x][0];
}
	
vector<int>qus[1111111];
struct wen{
	int s,t,r;
	int id;
}ask[1111111];
int ned_sort[1111111];
int ans[1111111];
void exchange(int x,int y){
	view[x].clear();
	al_view[x].clear();
	for(auto v:e[x]){
		if(v==y)continue;
		view[x].push_back(v);
		for(auto z:al_view[v]){
			al_view[x].push_back(z);
		}
		al_view[x].push_back(v);
	}
	//al_view[x].push_back(x);
	view[y].push_back(x);
	al_view[y].push_back(x);
		for(auto z:al_view[x]){
			al_view[y].push_back(z);
		}
	
	sort(view[x].begin(),view[x].end(),cmp);
	sort(al_view[x].begin(),al_view[x].end(),cmp);
	sort(view[y].begin(),view[y].end(),cmp);
	sort(al_view[y].begin(),al_view[y].end(),cmp);
	return ;
}
void dfs(int x,int fa){
	for(auto wt:qus[x]){
		int l=-1,r=al_view[x].size()+1,mid;
		while(l+1<r){
			mid=(l+r)/2;
			if(look(al_view[x][mid],ask[wt].t)!=1)r=mid;
			else l=mid;
		}
		ask[wt].r-=l+1;
		if(look(x,ask[wt].t)==1)ask[wt].r--;
	}
	for(auto y:e[x]){
		if(y==fa)continue;
		exchange(x,y);
		dfs(y,x);
		exchange(y,x);
	}
	return ;
}
int cnt;
void cun(int s,int t,int r,int id){
	cnt++;
	ask[cnt].s=s;
	ask[cnt].t=t;
	ask[cnt].id=id;
	ask[cnt].r=r;
	qus[s].push_back(cnt);
	return ;
}
vector<int>qq;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	zro.id=0;
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int x,y;cin>>x>>y;
		e[x].push_back(y);
		e[y].push_back(x);
	}
	build(1,0);
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0&&oy==0){
			cun(s,t,r,i);
		}
		if(ox==0&&oy!=0){
			int z=lca(s,t);
			int ss=s;
			while(ss!=z){
				cun(s,ss,r,i);
				ss=fat[ss][0];
			}
			ss=t;
			while(ss!=z){
				cun(s,ss,r,i);
				ss=fat[ss][0];
			}
			cun(s,z,r,i);
		}
		if(ox!=0&&oy==0){
			int z=lca(s,t);
			int ss=s;
			while(ss!=z){
				cun(ss,t,r,i);
				ss=fat[ss][0];
			}
			ss=t;
			while(ss!=z){
				cun(ss,t,r,i);
				ss=fat[ss][0];
			}
			cun(z,t,r,i);
		}
		if(ox!=0&&oy!=0){
			qq.clear();
			int z=lca(s,t);
			int ss=s;
			while(ss!=z){
				ss=fat[ss][0];
				qq.push_back(ss);
			}
			ss=t;
			while(ss!=z){
				ss=fat[ss][0];
				qq.push_back(ss);
			}
			qq.push_back(z);
			for(auto aa:qq){
				for(auto bb:qq){
					cun(aa,bb,r,i);
				}
			}
		}
			
	}
	/*for(int i=1;i<=n;i++){
		for(auto y:al_view[i]){
			shuchu(y);cout<<".";
		}
		cout<<"\n";
	}
		*/
	dfs(1,0);
	for(int i=1;i<=n;i++){
		for(auto y:qus[i]){
			if(ask[y].r>0){
				ans[ask[y].id]++;
			}
		}
	}
	for(int i=1;i<=m;i++){
		cout<<ans[i]<<"\n";
	}
	return 0;
}
