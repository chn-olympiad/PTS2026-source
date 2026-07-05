#include <bits/stdc++.h>
// #define int long long
#define mid ((l+r)>>1)
#define lowbit(i) (i&(-i))
using namespace std;
mt19937 rng(20240720);
namespace Sol1{
	vector<int> vc[100005],son[100005];
	int n;
	pair<int,int> maxv;
	int ff[100005],dep[100005],udep[100005];
	int ind[100005],outd[100005],cnt,up[19][100005];
	int id[100005];
	vector<int> bdep[100005];
	int dr1,dr2;
	void getmaxd(int now,int fa,int d){
		ff[now]=fa;
		maxv=max(maxv,make_pair(d,now));
		for(auto v:vc[now]){
			if(v==fa) continue;
			getmaxd(v,now,d+1);
		}
	}
	void initt(int now,int fa){
		ind[now]=++cnt;
		ff[now]=fa; dep[now]=1; udep[now]=udep[fa]+1;
		up[0][now]=fa; for(int i=1;i<=17;i++) up[i][now]=up[i-1][up[i-1][now]];
		for(auto v:vc[now]){
			if(v==fa) continue;
			initt(v,now);
			dep[now]=max(dep[now],dep[v]+1);
			son[now].push_back(v);
		}
		bdep[dep[now]].push_back(now);
		outd[now]=cnt;
	}
	int lca(int u,int v){
		if(udep[u]>udep[v]) swap(u,v);
		for(int i=17;i>=0;i--) if(udep[up[i][v]]>=udep[u]) v=up[i][v];
		if(u==v) return u;
		for(int i=17;i>=0;i--) if(up[i][u]!=up[i][v]) u=up[i][u],v=up[i][v];
		return up[0][u];
	}
	int kthfa(int u,int k){
		for(int i=17;i>=0;i--) if(k>=(1<<i)) u=up[i][u],k-=(1<<i);
		return u;
	}
	bool cmp1(int x,int y){
		return id[x]<id[y];
	}
	bool cmp2(int x,int y){
		for(int i=0;i<min(son[x].size(),son[y].size());i++){
			if(id[son[x][i]]<id[son[y][i]]) return 0;
			if(id[son[x][i]]>id[son[y][i]]) return 1;
		}
		if(son[x].size()>son[y].size()) return 0;
		if(son[x].size()<son[y].size()) return 1;
		return 0;
	}
	bool iseq(int x,int y){
		for(int i=0;i<min(son[x].size(),son[y].size());i++){
			if(id[son[x][i]]<id[son[y][i]]) return 0;
			if(id[son[x][i]]>id[son[y][i]]) return 0;
		}
		if(son[x].size()>son[y].size()) return 0;
		if(son[x].size()<son[y].size()) return 0;
		return 1;
	}
	int q,S[100005],T[100005],OX[100005],OY[100005],R[100005];
	vector<pair<int,int>> qry[100005];
	int ret[100005];
	struct bit{
		int f[100005];
		void change(int i,int cg){
			if(!i) return ;
			while(i<=100000){
				f[i]+=cg;
				i+=lowbit(i);
			}
		}
		int qry(int i){
			int ans=0;
			while(i){
				ans+=f[i];
				i-=lowbit(i);
			}
			return ans;
		}
	}tree;
	void dcalc(int now,int fa){
		tree.change(id[now],-1);
		for(auto v:qry[now]){
			int i=v.first,to=v.second;
			if(OY[i]==0){
				if(ind[to]<=ind[now]&&outd[now]<=outd[to]){
					ret[i]+=((udep[now]-udep[to]+1)<=R[i]);
					// cout<<now<<" "<<v<<" "<<(udep[now]-udep[T[v]]+1)<<" "<<R[v]<<"\n";
				}
				else{
					ret[i]+=((udep[now]-1+tree.qry(id[to]-1)+1)<=R[i]);
					// cout<<now<<" "<<v<<" "<<udep[now]<<" "<<(udep[now]-1+tree.qry(id[T[v]]-1)+1)<<" "<<R[v]<<"\n";
				}
			}
			else{
				int L=lca(now,to);
				int len=udep[now]-max(udep[L],2)+1;
				if(len>R[i]){
					ret[i]+=R[i];
				}
				else{
					ret[i]+=len;
					if(L!=to){
						int bL=0,bR=udep[to]-udep[L];
						while(bL<bR){
							int M=(bL+bR)>>1,pos=kthfa(to,M);
							if((udep[now]-1+tree.qry(id[pos]-1)+1)<=R[i]) bR=M;
							else bL=M+1;
						}
						ret[i]+=(udep[to]-udep[L]-bR);
					}
				}
				// cout<<now<<" "<<ret[i]<<"\n";
			}
		}
		for(auto v:vc[now]){
			if(v==fa) continue;
			dcalc(v,now);
		}
		tree.change(id[now],1);
	}
	void solve(){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v; cin>>u>>v;
			vc[u].push_back(v);
			vc[v].push_back(u);
		}
		maxv=make_pair(0,0); getmaxd(1,0,0); dr1=maxv.second;
		maxv=make_pair(0,0); getmaxd(dr1,0,0); dr2=maxv.second;
		vector<int> ch;
		{
			int now=dr2;
			while(now!=dr1){
				ch.push_back(now);
				now=ff[now];
			}
			ch.push_back(now);
		}
		if(ch.size()&1){
			vc[n+1].push_back(ch[ch.size()>>1]);
			vc[ch[ch.size()>>1]].push_back(n+1);
		}
		else{
			int c1=ch[ch.size()>>1],c2=ch[(ch.size()>>1)-1];
			for(int j=0;j<vc[c1].size()-1;j++){
				if(vc[c1][j]==c2){
					swap(vc[c1][j],vc[c1][vc[c1].size()-1]);
					break;
				}
			}
			vc[c1].pop_back();
			for(int j=0;j<vc[c2].size()-1;j++){
				if(vc[c2][j]==c1){
					swap(vc[c2][j],vc[c2][vc[c2].size()-1]);
					break;
				}
			}
			vc[c2].pop_back();
			vc[n+1].push_back(c1); vc[c1].push_back(n+1);
			vc[n+1].push_back(c2); vc[c2].push_back(n+1);
		}
		initt(n+1,0);
		// for(int i=1;i<=n+1;i++) cout<<dep[i]<<","<<udep[i]<<" "; cout<<"\n";
		int nid=n+1;
		for(int i=1;i<=dep[n+1];i++){
			for(auto v:bdep[i]) if(son[v].size()) sort(son[v].begin(),son[v].end(),cmp1);
			for(int j=1;j<bdep[i].size();j++){
				int sw=rng()%(j+1);
				if(sw!=j) swap(bdep[i][j],bdep[i][sw]);
			}
			stable_sort(bdep[i].begin(),bdep[i].end(),cmp2);
			for(int j=0;j<bdep[i].size();j++){
				int k=j;
				while(k+1!=bdep[i].size()&&iseq(bdep[i][j],bdep[i][k+1])) k++;
				nid-=(k-j+1);
				for(int l=j;l<=k;l++) id[bdep[i][l]]=nid;
				j=k;
			}
		}
		// for(int i=1;i<=n+1;i++) cout<<id[i]<<" \n"[i==(n+1)];
		// return ;
		cin>>q;
		for(int i=1;i<=q;i++){
			cin>>S[i]>>T[i]>>OX[i]>>OY[i]>>R[i];
			if(R[i]==1){
				if(OX[i]==0&&OY[i]==0) ret[i]=(S[i]==T[i]);
				if(OX[i]==0&&OY[i]==1) ret[i]=1;
				if(OX[i]==1&&OY[i]==0) ret[i]=1;
				if(OX[i]==1&&OY[i]==1) ret[i]=udep[S[i]]+udep[T[i]]-2*udep[lca(S[i],T[i])]+1-(lca(S[i],T[i])==(n+1));
				continue;
			}
			if(OX[i]==0){
				qry[S[i]].push_back({i,T[i]});
			}
			else{
				if(OY[i]!=0){
					int L=lca(S[i],T[i]);
					int tmp; if(L!=n+1) qry[L].push_back({i,T[i]}),qry[L].push_back({i,S[i]}),ret[i]--;
					tmp=S[i]; while(tmp!=L) qry[tmp].push_back({i,T[i]}),qry[tmp].push_back({i,S[i]}),tmp=ff[tmp],ret[i]--;
					tmp=T[i]; while(tmp!=L) qry[tmp].push_back({i,T[i]}),qry[tmp].push_back({i,S[i]}),tmp=ff[tmp],ret[i]--;
				}
				else{
					int L=lca(S[i],T[i]);
					int tmp; if(L!=n+1) qry[L].push_back({i,T[i]});
					tmp=S[i]; while(tmp!=L) qry[tmp].push_back({i,T[i]}),tmp=ff[tmp];
					tmp=T[i]; while(tmp!=L) qry[tmp].push_back({i,T[i]}),tmp=ff[tmp];
				}
			}
		}
		for(int i=1;i<=n;i++) tree.change(id[i],1);
		dcalc(n+1,0);
		// for(int i=1;i<=q;i++) cout<<ret[i]<<" \n"[i==q];
		for(int i=1;i<=q;i++) cout<<ret[i]<<"\n";
	}
}
namespace Sol2{
	vector<int> vc[100005],son[100005];
	int n;
	pair<int,int> maxv;
	int ff[100005],dep[100005],udep[100005];
	int ind[100005],outd[100005],cnt,up[19][100005];
	int id[100005];
	vector<int> bdep[100005];
	int dr1,dr2;
	void getmaxd(int now,int fa,int d){
		ff[now]=fa;
		maxv=max(maxv,make_pair(d,now));
		for(auto v:vc[now]){
			if(v==fa) continue;
			getmaxd(v,now,d+1);
		}
	}
	void initt(int now,int fa){
		ind[now]=++cnt;
		ff[now]=fa; dep[now]=1; udep[now]=udep[fa]+1;
		up[0][now]=fa; for(int i=1;i<=17;i++) up[i][now]=up[i-1][up[i-1][now]];
		for(auto v:vc[now]){
			if(v==fa) continue;
			initt(v,now);
			dep[now]=max(dep[now],dep[v]+1);
			son[now].push_back(v);
		}
		bdep[dep[now]].push_back(now);
		outd[now]=cnt;
	}
	int lca(int u,int v){
		if(udep[u]>udep[v]) swap(u,v);
		for(int i=17;i>=0;i--) if(udep[up[i][v]]>=udep[u]) v=up[i][v];
		if(u==v) return u;
		for(int i=17;i>=0;i--) if(up[i][u]!=up[i][v]) u=up[i][u],v=up[i][v];
		return up[0][u];
	}
	int kthfa(int u,int k){
		for(int i=17;i>=0;i--) if(k>=(1<<i)) u=up[i][u],k-=(1<<i);
		return u;
	}
	bool cmp1(int x,int y){
		return id[x]<id[y];
	}
	bool cmp2(int x,int y){
		for(int i=0;i<min(son[x].size(),son[y].size());i++){
			if(id[son[x][i]]<id[son[y][i]]) return 0;
			if(id[son[x][i]]>id[son[y][i]]) return 1;
		}
		if(son[x].size()>son[y].size()) return 0;
		if(son[x].size()<son[y].size()) return 1;
		return 0;
	}
	bool iseq(int x,int y){
		for(int i=0;i<min(son[x].size(),son[y].size());i++){
			if(id[son[x][i]]<id[son[y][i]]) return 0;
			if(id[son[x][i]]>id[son[y][i]]) return 0;
		}
		if(son[x].size()>son[y].size()) return 0;
		if(son[x].size()<son[y].size()) return 0;
		return 1;
	}
	int q,S[100005],T[100005],OX[100005],OY[100005],R[100005];
	vector<pair<int,int>> qry[100005];
	int ret[100005];
	struct bit{
		int f[100005];
		void change(int i,int cg){
			if(!i) return ;
			while(i<=100000){
				f[i]+=cg;
				i+=lowbit(i);
			}
		}
		int qry(int i){
			int ans=0;
			while(i){
				ans+=f[i];
				i-=lowbit(i);
			}
			return ans;
		}
	}tree;
	int edv[100005];
	void dcalc(int now,int fa){
		tree.change(id[now],-1);
		for(auto v:qry[now]){
			int i=v.first,to=v.second;
			if(ind[to]<=ind[now]&&outd[now]<=outd[to]){
				ret[i]+=min(R[i],udep[now]-udep[to]+1);
				// cout<<now<<" "<<v<<" "<<(udep[now]-udep[T[v]]+1)<<" "<<R[v]<<"\n";
			}
			else{
				int L=lca(now,to); ret[i]=1;
				if(edv[i]<=R[i]){
					int stv=udep[now]-1+tree.qry(id[to]-1)+1,len=udep[now]+udep[to]-2*udep[L]+1-(L==(n+1))-1;
					if(stv<=R[i]) ret[i]+=len;
					else ret[i]+=len-(stv-R[i]);
				}
			}
		}
		for(auto v:vc[now]){
			if(v==fa) continue;
			dcalc(v,now);
		}
		tree.change(id[now],1);
	}
	void solve(){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v; cin>>u>>v;
			vc[u].push_back(v);
			vc[v].push_back(u);
		}
		maxv=make_pair(0,0); getmaxd(1,0,0); dr1=maxv.second;
		maxv=make_pair(0,0); getmaxd(dr1,0,0); dr2=maxv.second;
		vector<int> ch;
		{
			int now=dr2;
			while(now!=dr1){
				ch.push_back(now);
				now=ff[now];
			}
			ch.push_back(now);
		}
		if(ch.size()&1){
			vc[n+1].push_back(ch[ch.size()>>1]);
			vc[ch[ch.size()>>1]].push_back(n+1);
		}
		else{
			int c1=ch[ch.size()>>1],c2=ch[(ch.size()>>1)-1];
			for(int j=0;j<vc[c1].size()-1;j++){
				if(vc[c1][j]==c2){
					swap(vc[c1][j],vc[c1][vc[c1].size()-1]);
					break;
				}
			}
			vc[c1].pop_back();
			for(int j=0;j<vc[c2].size()-1;j++){
				if(vc[c2][j]==c1){
					swap(vc[c2][j],vc[c2][vc[c2].size()-1]);
					break;
				}
			}
			vc[c2].pop_back();
			vc[n+1].push_back(c1); vc[c1].push_back(n+1);
			vc[n+1].push_back(c2); vc[c2].push_back(n+1);
		}
		initt(n+1,0);
		// for(int i=1;i<=n+1;i++) cout<<dep[i]<<","<<udep[i]<<" "; cout<<"\n";
		int nid=n+1;
		for(int i=1;i<=dep[n+1];i++){
			for(auto v:bdep[i]) if(son[v].size()) sort(son[v].begin(),son[v].end(),cmp1);
			for(int j=1;j<bdep[i].size();j++){
				int sw=rng()%(j+1);
				if(sw!=j) swap(bdep[i][j],bdep[i][sw]);
			}
			stable_sort(bdep[i].begin(),bdep[i].end(),cmp2);
			for(int j=0;j<bdep[i].size();j++){
				int k=j;
				while(k+1!=bdep[i].size()&&iseq(bdep[i][j],bdep[i][k+1])) k++;
				nid-=(k-j+1);
				for(int l=j;l<=k;l++) id[bdep[i][l]]=nid;
				j=k;
			}
		}
		// for(int i=1;i<=n+1;i++) cout<<id[i]<<" \n"[i==(n+1)];
		// return ;
		cin>>q;
		for(int i=1;i<=n;i++) tree.change(id[i],1);
		for(int i=1;i<=q;i++){
			cin>>S[i]>>T[i]>>OX[i]>>OY[i]>>R[i];
			qry[S[i]].push_back({i,T[i]});
			edv[i]=tree.qry(id[T[i]]-1)+1;
		}
		dcalc(n+1,0);
		// for(int i=1;i<=q;i++) cout<<ret[i]<<" \n"[i==q];
		for(int i=1;i<=q;i++) cout<<ret[i]<<"\n";
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int cid; cin>>cid;
	if(cid>=15&&cid<=17) Sol2::solve();
	else Sol1::solve();
	return 0;
}
/*
1. multitest random order
2. multitest endl before return
3. long long/binary search upper bound
4. test corner cases
5. st.lower_bound
6. stl iterators
7. test all samples before the end

Hope that this is not the end of my journey.
*/