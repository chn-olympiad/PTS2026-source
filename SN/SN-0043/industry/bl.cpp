#include <bits/stdc++.h>
using namespace std;
const int maxn=2e5+10;
int sid,n,x,y,m,z,st1[maxn],tp1,st2[maxn],tp2,ans[maxn],fy[maxn],op1,op2,xx,dep[maxn],sz[maxn],zgs;
int C[maxn],idd,rt,tp,st[maxn],fy1[maxn],rs[maxn],fe[maxn],fa[maxn],yy,top[maxn],son[maxn];
vector<pair<pair<int,int>,int> >han[maxn];
vector<int>tu[maxn],v1,v2;
struct edge{
	int ls;
	int rs;
	int sz;
	int fa;
	vector<int>val;
}tree[maxn];
inline int lowbit(int q){
	return q&(-q);
}
inline void add(int q,int w){
//	cerr<<q<<"Yes\n";
	for(int i=q;i<=idd;i+=lowbit(i)){
		C[i]+=w;
	}
	return;
}
inline int query(int q){
	int he=0;
	for(int i=q;i;i-=lowbit(i)){
		he+=C[i];
	}
	return he;
}
inline int rk(int id){
	int ge=1+tree[tree[id].rs].sz;
	while(tree[id].fa){
		if(tree[tree[id].fa].ls==id){
			ge+=tree[tree[tree[id].fa].rs].sz+1;
		}
		id=tree[id].fa;
	}
	return ge;
}
inline int ck(int q,int w){
	v1.clear(),v2.clear();
	for(int i=0;i<tree[q].val.size();i++){
		v1.push_back(rk(tree[q].val[i]));
	}
	for(int i=0;i<tree[w].val.size();i++){
		v2.push_back(rk(tree[w].val[i]));
	}
	sort(v1.begin(),v1.end());
	sort(v2.begin(),v2.end());
	for(int i=0;i<min(v1.size(),v2.size());i++){
		if(v1[i]>v2[i]){
			return 0;
		}
		if(v1[i]<v2[i]){
			return 1;
		}
	}
	if(v1.size()==v2.size()){
		return 2;
	}
	else if(v1.size()>v2.size()){
		return 1;
	}
	else{
		return 0;
	}
}
inline void push_up(int id){
	tree[id].sz=tree[tree[id].ls].sz+tree[tree[id].rs].sz+1;
	if(tree[id].ls){
		tree[tree[id].ls].fa=id;
	}
	if(tree[id].rs){
		tree[tree[id].rs].fa=id;
	}
	return;
}
inline void get(int id){
	if(!id){
		return;
	}
	get(tree[id].ls);
	st[++tp]=id;
	get(tree[id].rs);
	return;
}
inline void build(int &id,int l,int r){
	if(l>r){
		id=0;
		return;
	}
	int mid=(l+r)>>1;
	id=st[mid];
	build(tree[id].ls,l,mid-1);
	build(tree[id].rs,mid+1,r);
//	cerr<<id<<"->"<<tree[id].ls<<' '<<tree[id].rs<<'\n';
	push_up(id);
	return;
}
inline void chk(int &id){
	if(1.0*max(tree[tree[id].ls].sz,tree[tree[id].rs].sz)/tree[id].sz>0.75){
		tp=0;
		get(id);
		int ff=tree[id].fa;
		build(id,1,tp);
		tree[id].fa=ff;
	}
	return;
}
inline int insert(int &id,int val){
	if(!id){
		id=val;
		push_up(id);
		return val;
	}
	int nt=0,vs=ck(val,id);
	if(vs==2){
		return id;
	}
	if(vs==1){
//		cerr<<val<<">"<<id<<'\n';
		nt=insert(tree[id].rs,val);
	}
	else{
//		cerr<<val<<"<"<<id<<'\n';
		nt=insert(tree[id].ls,val);
	}
	chk(id);
	push_up(id);
	return nt;
}
inline void dfs(int q,int w){
	for(int i=0;i<tu[q].size();i++){
		if(tu[q][i]==w){
			continue;
		}
		dfs(tu[q][i],q);
	}
	idd++;
	for(int i=0;i<tu[q].size();i++){
		if(tu[q][i]==w){
			continue;
		}
		tree[idd].val.push_back(fy[tu[q][i]]);
	}
//	cerr<<q<<' '<<idd<<' '<<rk(idd)<<'\n';
	fy[q]=insert(rt,idd);
//	if(q==5){
//		cerr<<fy[q];
//		exit(0);
//	}
	return;
}
inline void dfs2(int q,int w){
	for(int i=0;i<tu[q].size();i++){
		if(tu[q][i]==w){
			continue;
		}
		idd++;
		if(w){
			tree[idd].val.push_back(fy1[q]);
		}
		for(int j=0;j<tu[q].size();j++){
			if(tu[q][j]==w||j==i){
				continue;
			}
			tree[idd].val.push_back(fy[tu[q][j]]);
		}
		fy1[tu[q][i]]=insert(rt,idd);
		dfs2(tu[q][i],q);
	}
}
inline void dfs3(int q,int w){
	if(w){
		fe[q]=fy[q];
		add(rs[fy[q]],1);
	}
	for(int i=0;i<tu[q].size();i++){
		if(tu[q][i]!=w){
			dfs3(tu[q][i],q);
		}
	}
	return;
}
inline void dfs4(int q,int w){
	for(int i=0;i<han[q].size();i++){
		int mu=han[q][i].first.first;
		if(mu==q){
			ans[han[q][i].second]++;
		}
		else if(query(rs[fe[mu]]-1)+2<=han[q][i].first.second){
			ans[han[q][i].second]++;
		}
	}
	for(int i=0;i<tu[q].size();i++){
		if(tu[q][i]==w){
			continue;
		}
		add(rs[fy[tu[q][i]]],-1);
		add(rs[fy1[tu[q][i]]],1);
		fe[q]=fy1[tu[q][i]];
		dfs4(tu[q][i],q);
		add(rs[fy1[tu[q][i]]],-1);
		add(rs[fy[tu[q][i]]],1);
		fe[tu[q][i]]=fy[tu[q][i]];
	}
	return;
}
inline void dfs1(int q,int w){
	sz[q]=1;
	fa[q]=w;
	dep[q]=dep[w]+1;
	for(int i=0;i<tu[q].size();i++){
		if(tu[q][i]!=w){
			dfs1(tu[q][i],q);
			if(sz[tu[q][i]]>sz[son[q]]){
				son[q]=tu[q][i];
			}
			sz[q]+=sz[tu[q][i]];
		}
	}
	return;
}
inline void dfs7(int q,int w){
	top[q]=w;
	if(son[q]){
		dfs7(son[q],w);
	}
	for(int i=0;i<tu[q].size();i++){
		if(tu[q][i]!=fa[q]&&tu[q][i]!=son[q]){
			dfs7(tu[q][i],tu[q][i]);
		}
	}
	return;
}
inline int lca(int q,int w){
	while(top[q]!=top[w]){
		if(dep[top[q]]<dep[top[w]]){
			swap(q,w);
		}
		q=fa[top[q]];
	}
	if(dep[q]<dep[w]){
		return q;
	}
	else{
		return w;
	}
}
inline int dis(int q,int w){
	return dep[q]+dep[w]-2*dep[lca(q,w)];
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>sid>>n;
	for(int i=1;i<n;i++){
		cin>>x>>y;
		tu[x].push_back(y);
		tu[y].push_back(x);
	}
	if(sid==1&&n>2){
		cin>>m;
		dfs1(1,0);
		dfs7(1,1);
		while(m--){
			cin>>x>>y>>op1>>op2>>z;
			tp1=0,tp2=0;
			if(!op1){
				st1[++tp1]=x;
			}
			else{
				xx=x,yy=y;
				while(xx!=yy){
					if(dep[xx]<dep[yy]){
						swap(xx,yy);
					}
					st1[++tp1]=xx;
					xx=fa[xx];
				}
				st1[++tp1]=xx;
			}
			if(!op2){
				st2[++tp2]=y;
			}
			else{
				xx=x,yy=y;
				while(xx!=yy){
					if(dep[xx]<dep[yy]){
						swap(xx,yy);
					}
					st2[++tp2]=xx;
					xx=fa[xx];
				}
				st2[++tp2]=xx;
			}
			if(z>=3){
				cout<<tp1*tp2<<'\n';
				continue;
			}
			if(z==1){
				zgs=0;
				for(int i=1;i<=tp1;i++){
					for(int j=1;j<=tp2;j++){
						if(st1[i]==st2[j]){
							zgs++;
						}
					}
				}
				cout<<zgs<<'\n';
				continue;
			}
			zgs=0;
			for(int i=1;i<=tp1;i++){
				for(int j=1;j<=tp2;j++){
					if(st1[i]==st2[j]||tu[st1[i]].size()>1||tu[st2[j]].size()>1){
						zgs++;
					}
				}
			}
			cout<<zgs<<'\n';
		}
		return 0;
	}
	if(sid==2){
		cin>>m;
		dfs1(1,0);
		dfs7(1,1);
		while(m--){
			cin>>x>>y>>op1>>op2>>z;
			if(op1&&op2){
				cout<<dis(x,y)+1<<'\n';
			}
			else if(op1||op2){
				cout<<1<<'\n';
			}
			else{
				cout<<(x==y)<<'\n';
			}
		}
		return 0;
	}
	dfs1(1,0);
	cin>>m;
	for(int k=1;k<=m;k++){
		cin>>x>>y>>op1>>op2>>z;
		tp1=0,tp2=0;
		if(!op1){
			st1[++tp1]=x;
		}
		else{
			xx=x,yy=y;
			while(xx!=yy){
				if(dep[xx]<dep[yy]){
					swap(xx,yy);
				}
				st1[++tp1]=xx;
				xx=fa[xx];
			}
			st1[++tp1]=xx;
		}
		if(!op2){
			st2[++tp2]=y;
		}
		else{
			xx=x,yy=y;
			while(xx!=yy){
				if(dep[xx]<dep[yy]){
					swap(xx,yy);
				}
				st2[++tp2]=xx;
				xx=fa[xx];
			}
			st2[++tp2]=xx;
		}
		for(int i=1;i<=tp1;i++){
			for(int j=1;j<=tp2;j++){
				han[st1[i]].push_back({{st2[j],z},k});
			}
		}
	}
	dfs(1,0);
	fy1[1]=1;
	dfs2(1,0);
	for(int i=1;i<=idd;i++){
		rs[i]=rk(i);
	}
	dfs3(1,0);
	dfs4(1,0);
	for(int i=1;i<=m;i++){
		cout<<ans[i]<<'\n';
	}
	return 0;
}
