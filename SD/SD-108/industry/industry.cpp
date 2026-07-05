#include<bits/stdc++.h>
using namespace std;
const int N = 1e5+5;
vector<int> edg[N],npe[N],ah[N];
int dep[N],hcnt[N],siz[N],tp[N],fa[N],sn[N],h[N],p[N];
struct prd{
	vector<prd> sn;
	int id;
	bool operator==(const prd& other) const{
		return sn==other.sn;
	}
	bool operator!=(const prd& other) const{
		return sn!=other.sn;
	}
	bool operator<(const prd& other) const{
		int mns = min(sn.size(),other.sn.size());
		for(int i=0;i<mns;i++){
			if(sn[i]!=other.sn[i]){
				return sn[i]<other.sn[i];
			}
		}
		return sn.size()<other.sn.size();
	}
} pd;
void dfs(int now,int fa,int rt){
	for(auto& i : edg[now]){
		if(i==fa) continue;
		dfs(i,now,rt);
	}
	pd.sn[rt-1].sn.push_back(pd.sn[now-1]);
}
void repd(int now,int fa){
	for(auto& i : edg[now]){
		if(i==fa) continue;
		repd(i,now);
	}
	for(auto& i : edg[now]){
		dfs(i,now,now);
	}
	pd.sn[now-1].id = now;
	sort(pd.sn[now-1].sn.begin(),pd.sn[now-1].sn.end());
}
void dfs2(int now,int f,int d){
	dep[now] = d;
	fa[now] = f;
	siz[now] = 1;
	h[now] = 1;
	int mxsz = 0;
	for(auto& i : edg[now]){
		if(i==f) continue;
		dfs2(i,now,d+1);
		siz[now]+=siz[i];
		if(siz[i]>mxsz){
			sn[now] = i;
			mxsz = siz[i];
		}
		h[now] = max(h[now],h[i]+1);
	}
	hcnt[h[now]]++;
	ah[h[now]].push_back(now);
}
void dfs3(int now,int nowtp){
	tp[now] = nowtp;
	if(sn[now]!=0) dfs3(sn[now],nowtp);
	for(auto& i : edg[now]){
		if(i==fa[now]||i==sn[now]) continue;
		dfs3(i,i);
	}
}
int mlcm(int a,int b){
	while(tp[a]!=tp[b]){
		if(dep[fa[tp[a]]]<dep[fa[tp[b]]]) swap(a,b);
		a = fa[tp[a]];
	}
	return dep[a]>dep[b]?b:a;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	int c,n;
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		edg[u].push_back(v);
		edg[v].push_back(u);
	}
	int m;
	cin>>m;
	if(c==1){
		int rt = 0;
		for(int i=1;i<=n;i++){
			if(edg[i].size()!=1){
				rt = i;
				break;
			}
		}
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				if(s==rt) cout<<(r>=(t==rt?1:2)?"1\n":"0\n");
				else cout<<(r>=(t==rt?2:(t==s?1:3))?"1\n":"0\n");
			}
			else if(ox==0||oy==0){
				if(s==rt){
					if(t==rt) cout<<"1\n";
					else cout<<min(r,2)<<'\n';
				}
				else{
					if(t==rt) cout<<min(r,2)<<'\n';
					else if(t==s) cout<<"1\n";
					else cout<<min(r,3)<<'\n';
				}
			}
			else{
				if(s==t) cout<<"1\n";
				else if(s==rt||t==rt) cout<<min(r*2,4)<<'\n';
				else cout<<(r==1?"3\n":(r==2?"7\n":"9\n"));
			}
		}
		return 0;
	}
	dfs2(1,0,1);
	dfs3(1,1);
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(c==2){
			if(ox==0&&oy==0) cout<<(s==t?"1\n":"0\n");
			else if(ox==0||oy==0) cout<<"1\n";
			else cout<<dep[s]+dep[t]-dep[mlcm(s,t)]*2+1<<'\n';
			continue;
		}
		if(ox==0&&oy==0){
			if(n<=10&&m<=10){
				if(s==t){
					cout<<"1\n";
					continue;
				}
				else if(r==1){
					cout<<"0\n";
					continue;
				}
				pd.sn.clear();
				pd.sn.resize(n);
				repd(s,0);
				sort(pd.sn.rbegin(),pd.sn.rend());
				int p = 2;
				for(int i=1;i<=n;i++){
					if(pd.sn[i-1].id==t){
						break;
					}
					if(pd.sn[i]!=pd.sn[i-1]){
						p++;
					}
				}
				cout<<(r>=p?"1\n":"0\n");
				continue;
			}
			for(int i=1;i<=n;i++){
				hcnt[i] = 0;
				npe[i].clear();
				ah[i].clear();
			}
			dfs2(s,0,1);
			for(int i=n;i>=1;i--) hcnt[i]+=hcnt[i+1];
			if(r>=hcnt[h[t]]) cout<<"1\n";
			else if(r<=hcnt[h[t]+1]) cout<<"0\n";
			else{
				for(auto& i : ah[1]) p[i] = hcnt[2]+1;
				for(int i=2;i<=h[t];i++){
					for(auto& j : ah[i]){
						for(auto& l : edg[j]){
							if(l==fa[j]) continue;
							npe[j].push_back(l);
						}
						sort(npe[j].begin(),npe[j].end(),[](int a,int b)->bool{
							return p[a]>p[b];
						});
					}
					sort(ah[i].begin(),ah[i].end(),[&](int a,int b)->bool{
						int mnsz = min(npe[a].size(),npe[b].size());
						for(int i=0;i<mnsz;i++){
							if(p[npe[a][i]]!=p[npe[b][i]]) return p[npe[a][i]]>p[npe[b][i]];
						}
						return npe[a].size()>npe[b].size();
					});
					int np = hcnt[i+1]+1;
					p[ah[i][0]] = np;
					for(int j=1;j<ah[i].size();j++){
						if(npe[ah[i][j]].size()!=npe[ah[i][j-1]].size()){
							p[ah[i][j]] = ++np;
							continue;
						}
						bool flag = false;
						for(int l=0;l<npe[ah[i][j]].size();l++){
							if(p[npe[ah[i][j]][l]]!=p[npe[ah[i][j-1]][l]]){
								flag = true;
								break;
							}
						}
						if(flag) p[ah[i][j]] = ++np;
						else p[ah[i][j]] = np;
					}
				}
				cout<<(r>=p[t]?"1\n":"0\n");
			}
			
			continue;
		}
	}
	
	return 0;
}
