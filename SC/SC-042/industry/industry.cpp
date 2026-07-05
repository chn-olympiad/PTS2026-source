#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=1e5;
int test_id,n,x,y,q,lim,opx,opy;
vector <int> rood[maxn+5];
int fa[maxn+5],dept[maxn+5],size[maxn+5],son[maxn+5],top[maxn+5];
void dfs1(int now,int fat){
	fa[now]=fat;
	size[now]=1;
	dept[now]=dept[fat]+1;
	for(int to:rood[now]){
		if(to==fat)continue;
		dfs1(to,now);
		size[now]+=size[to];
		son[now]=size[son[now]]>size[to]?son[now]:to;
	}
}
void dfs2(int now,int topf){
	top[now]=topf;
	if(!son[now])return;
	dfs2(son[now],topf);
	for(int to:rood[now]){
		if(top[to])continue;
		dfs2(to,to);
	}
}
int LCA(int x,int y){
	while(top[x]!=top[y]){
		if(dept[top[x]]<dept[top[y]])swap(x,y);
		x=fa[top[x]];
	}
	if(dept[x]>dept[y])swap(x,y);
	return x;
}
vector <int> key[15][15];
int dfn[maxn+5],tot,siz[maxn+5],leaf[maxn+5],dep[maxn+5];
void dfs(int now,int fat){
	dfn[now]=++tot;siz[now]=1;dep[now]=dep[fat]+1;
	leaf[now]=1;
	for(int to:rood[now]){
		if(to==fat)continue;
		leaf[now]=0;
		dfs(to,now);siz[now]+=siz[to];
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>test_id;
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>x>>y;
		rood[x].emplace_back(y);
		rood[y].emplace_back(x);
	}
	if(test_id==1){
		int rt=1;for(int i=1;i<=n;i++)if(rood[i].size()!=1)rt=i;
		cin>>q;
		while(q--){
			cin>>x>>y>>opx>>opy>>lim;lim--;
			vector <int> A,B,road;
			if(x==y)road.emplace_back(x);
			else if(rt==x||rt==y)road.emplace_back(x),road.emplace_back(y);
			else road.emplace_back(x),road.emplace_back(rt),road.emplace_back(y);
			if(!opx)A.emplace_back(x);
			else A=road;
			if(!opy)B.emplace_back(y);
			else B=road;
			int ans=0;
			for(int x:A)for(int y:B){
				int num=0;
				if(x==y)num=0;
				else if(x==rt)num=1;
				else if(y==rt)num=1;
				else num=2;
				ans+=(num<=lim);
			}
			cout<<ans<<"\n";
		}
	}else if(test_id==2){//查询
		dfs1(1,0);dfs2(1,1);
		cin>>q;
		while(q--){
			cin>>x>>y>>opx>>opy>>lim;lim--;
			if(!opx&&!opy)cout<<(x==y)<<"\n";
			else if(!opx&&opy)cout<<1<<"\n";
			else if(opx&&!opy)cout<<1<<"\n";
			else{
				int f=LCA(x,y);
				cout<<dept[x]+dept[y]-dept[f]-dept[fa[f]]<<"\n";
			}
		}
	}else if(test_id==3||test_id==4){//r=2
//		dfs1(1,0);dfs2(1,0);
//		cin>>q;
//		int res=0;
//		while(q--){
//			cin>>x>>y>>opx>>opy>>lim;lim--;
//			int f=LCA(x,y);
//			res=max(res,dept[x]+dept[y]-dept[f]-dept[fa[f]]);
//		}
//		cout<<res<<"\n";
	}else if(test_id==5||test_id==6){//n<=10
		for(int rt=1;rt<=n;rt++){
			tot=0;
			dfs(rt,0);
			for(int i=1;i<=n;i++){
				for(int j=1;j<=n;j++)if(leaf[j]&&dfn[i]<=dfn[j]&&dfn[j]<dfn[i]+siz[i]){
					key[rt][i].emplace_back(dep[j]-dep[i]);
				}
				sort(key[rt][i].begin(),key[rt][i].end(),greater<int>());
			}
		}
		cin>>q;
		while(q--){
			cin>>x>>y>>opx>>opy>>lim;lim--;
			int num=0;
			for(int i=1;i<=n;i++)num+=(key[x][i]>key[x][y]);
			cout<<(num<=lim)<<"\n";
		}
	}
	return 0;
}
//转化下来就是,一个点,其key为子树内所有叶子的dis距离集合,从小到大排序
//f(x,y)就是key[x][y]在key[x][1~n]中字典序排名(从大到小)
//给定x,y所属集合,问多少个f(x,y)<=r,即字典序比其大的<r个
//菊花图等价f(x,y)=1/2/3
//r=1,等价询问多少个字典序最大的,树根字典序最大,也就是x集合大小和y交集大小 4pts
//若记录字典序肯定吃不消
//n=10,此时记录key[x][y]即可 8pts
//n=1e5时,期望距离在1000左右
//r=2,那么只有根满足或者根的儿子可能满足,并且其>=其他儿子
//n<=2e3时B性质,期望深度在200左右,那么换根计算每个深度叶子个数即可
//离线对每个x做一遍
//得到n个长度leaf_cnt串,放trie上建树,求
//nmd,这难写完了