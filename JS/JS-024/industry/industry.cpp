#include<bits/stdc++.h>
using namespace std;
int c,n,m,fa[100005][21],dep[100005],val[100005];
vector<int> son[100005],va,vb,vdep[100005],v[100005];
inline void dfs(int p,int q){
	dep[p]=dep[q]+1;
	fa[p][0]=q;
	for(int i=1;i<=19;i++) fa[p][i]=fa[fa[p][i-1]][i-1];
	for(int i=0;i<(int)son[p].size();i++){
		if(son[p][i]==q) continue;
		dfs(son[p][i],p);
	}
}
inline int lca(int p,int q){
	if(p==q) return p;
	if(dep[p]<dep[q]) swap(p,q);
	for(int i=19;i>=0;i--){
		if((dep[p]-dep[q])>>i) p=fa[p][i];
	}
	if(p==q) return p;
	for(int i=19;i>=0;i--){
		if(fa[p][i]!=fa[q][i]){
			p=fa[p][i],q=fa[q][i];
		}
	}
	return fa[p][0];
}
inline int dis(int p,int q){
	return dep[p]+dep[q]-2*dep[lca(p,q)]+1;
}
inline void ddfs(int p,int q){
	fa[p][0]=q;
	dep[p]=0;
	for(int i=0;i<(int)son[p].size();i++){
		if(son[p][i]==q) continue;
		v[p].push_back(son[p][i]);
		ddfs(son[p][i],p);
		dep[p]=max(dep[p],dep[son[p][i]]+1);
	}
	vdep[dep[p]].push_back(p);
}
inline int pk(int p,int q){
//	return v[p] > v[q];
	for(int i=0;i<(int)min(v[p].size(),v[q].size());i++){
		if(v[p][i]>v[q][i]) return 1;
		else if(v[q][i]>v[p][i]) return 2;
	}
	if(v[p].size()>v[q].size()) return 1;
	else if(v[p].size()<v[q].size()) return 2;
	return 3;
}
inline bool cmpss(int p,int q){
	return p > q;
}
inline bool cmpsss(int p,int q){
	int op=pk(p,q);
	if(op==1) return true;
	return false;
}
inline void init(int p){
	for(int i=0;i<=n;i++) v[i].clear(),val[i]=0,vdep[i].clear();
	ddfs(p,0);
	int ccnt=1;
	for(int i=0;i<(int)vdep[0].size();i++){
		val[vdep[0][i]]=1;
//		cout<<vdep[0][i]<<"**\n";
	}
	for(int i=1;i<=dep[p];i++){
		for(int j=0;j<(int)vdep[i].size();j++){
			for(int k=0;k<(int)v[vdep[i][j]].size();k++){
				v[vdep[i][j]][k]=val[v[vdep[i][j]][k]];
			}
			sort(v[vdep[i][j]].begin(),v[vdep[i][j]].end(),cmpss);
		}
		sort(vdep[i].begin(),vdep[i].end(),cmpsss);
		int lst=0;
		for(int j=(int)vdep[i].size()-1;j>=0;j--){
			if(lst){
				if(pk(vdep[i][j],lst)==3){
					val[vdep[i][j]]=ccnt;
				}
			}
			if(!val[vdep[i][j]]) val[vdep[i][j]]=++ccnt;
			lst=vdep[i][j];
		}
	}
}
inline int getrk(int p){
	int ans=1;
//	cout<<"||";
//	for(int i=1;i<=n;i++) cout<<val[i]<<" ";
//	cout<<"\n";
	for(int i=1;i<=n;i++) ans+=(val[i]>val[p]);
	return ans;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d %d",&c,&n);
	int p,q;
	for(int i=1;i<n;i++){
		scanf("%d %d",&p,&q);
		son[p].push_back(q);
		son[q].push_back(p);
	};
	scanf("%d",&m);
	int s,t,o,oo,r;
	if(c==1){
		int x;
		for(int i=1;i<=n;i++){
			if(son[i].size()>500) x=i;
		}
		for(int i=1;i<=m;i++){
			scanf("%d %d %d %d %d",&s,&t,&o,&oo,&r);
			va.clear(),vb.clear();
			if(o==0 || s==t) va.push_back(s);
			else{
				if(s==x && t==x) va.push_back(x);
				else if(s==x || t==x) va.push_back(s),va.push_back(t);
				else va.push_back(s),va.push_back(t),va.push_back(x);
			}
			if(oo==0 || s==t) vb.push_back(t);
			else{
				if(s==x && t==x) vb.push_back(x);
				else if(s==x || t==x) vb.push_back(s),vb.push_back(t);
				else vb.push_back(s),vb.push_back(t),vb.push_back(x);
			}
			int ans=0,cnt;
			for(int u=0;u<(int)va.size();u++){
				p=va[u];
				for(int v=0;v<(int)vb.size();v++){
					q=vb[v];
//					cout<<p<<' '<<q<<"$\n";
					if(p==q) cnt=1;
					else if(p==x){
						cnt=2;
					}else{
						if(q==x) cnt=2;
						else cnt=3;
					}
					ans+=(cnt<=r);
				}
			}
			printf("%d\n",ans);
//			if(i==17){
//				cout<<s<<' '<<t<<" "<<o<<" "<<oo<<' '<<x<<" "<<r<<' '<<"\n";
//				return 0;
//			}
		}
		return 0;
	}else if(c==2){
		dfs(1,0);
		for(int i=1;i<=m;i++){
			scanf("%d %d %d %d %d",&s,&t,&o,&oo,&r);
			if(o==0 && oo==0){
				cout<<(s==t)<<"\n";
			}else if(o==0 || oo==0){
				cout<<1<<"\n";
			}else{
				cout<<dis(s,t)<<"\n";
			}
		}
		return 0;
	}else if(c>=5 && c<=8){
		for(int i=1;i<=m;i++){
			scanf("%d %d %d %d %d",&s,&t,&o,&oo,&r);
			init(s);
			cout<<(getrk(t)<=r)<<"\n";
		}
	}
	return 0;
}
