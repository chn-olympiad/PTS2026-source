#include<bits/stdc++.h>
#define fi first
#define se second
using namespace std;
using ll=long long;
using pii=pair<int,int>;
inline void read(int &a){
	a=0;register char c=getchar();bool ff=0;
	while(c<'0'||'9'<c){if(c=='-') ff=1;c=getchar();}
	while('0'<=c&&c<='9'){a=(a<<3)+(a<<1)+(c^48);c=getchar();}
	if(ff) a=-a;
}
const int N=1e5+5;
int n,q;vector<int> e[N];
vector<int> pp1;
void solve1(){
	read(n);
	for(int i=1,u,v;i<n;i++){
		read(u);read(v);
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	int x=-1;for(int i=1;i<=n;i++) if(e[i].size()==n-1) x=i;
	read(q);int s,t,ox,oy,r;
	while(q--){
		pp1.clear();
		read(s);read(t);read(ox);read(oy);read(r);
		pp1.emplace_back(s);
		if(s!=t){
			pp1.emplace_back(t);
			if(s!=x&&t!=x) pp1.emplace_back(x);
		}
		int ans=0,w;
		if(ox) for(auto i:pp1){
			if(oy) for(auto j:pp1){
				if(i==j) w=1;
				else if(i==x||j==x) w=2;
				else w=3;
				ans+=(w<=r);
			}
			else{
				if(i==t) w=1;
				else if(i==x||t==x) w=2;
				else w=3;
				ans+=(w<=r);
			}
		}
		else{
			if(oy) for(auto j:pp1){
				if(s==j) w=1;
				else if(s==x||j==x) w=2;
				else w=3;
				ans+=(w<=r);
			}
			else{
				if(s==t) w=1;
				else if(s==x||t==x) w=2;
				else w=3;
				ans+=(w<=r);
			}
		}
		printf("%d\n",ans);
	}
}
int d2[N],st2[N][20];
void dfs2(int u,int fa){
	d2[u]=d2[fa]+1;st2[u][0]=fa;
	for(int i=1;i<20;i++) st2[u][i]=st2[st2[u][i-1]][i-1];
	for(auto v:e[u]) if(v!=fa) dfs2(v,u);
}
int lca2(int x,int y){
	if(d2[x]<d2[y]) swap(x,y);
	for(int i=19;i>=0;i--) if(d2[st2[x][i]]>=d2[y]) x=st2[x][i];
	if(x==y) return x;
	for(int i=19;i>=0;i--) if(st2[x][i]!=st2[y][i]) x=st2[x][i],y=st2[y][i];
	return st2[x][0];
}
int get_d2(int x,int y){
	return d2[x]+d2[y]-2*d2[lca2(x,y)]+1;
}
void solve2(){
	read(n);
	for(int i=1,u,v;i<n;i++){
		read(u);read(v);
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	dfs2(1,0);
	read(q);int s,t,ox,oy,r;
	while(q--){
		read(s);read(t);read(ox);read(oy);read(r);
		if(ox+oy==0) printf("%d\n",(int)(s==t));
		if(ox+oy==1) printf("1\n");
		if(ox+oy==2) printf("%d\n",get_d2(s,t));
	}
}
using ull=unsigned long long;
const int NN=2005;
ull w3[NN][NN],ww3[NN*NN];
int id3[NN][NN],ans3[NN][NN];
vector<int> e3[NN*10],pe3[NN*10];
int vis3[N*10],din3[N*10],prk3[NN*10];
ull swp3(ull x){
	x^=(x<<17);
	x^=(x>>13);
	x^=(x<<21);
	x^=(x>>11);
	x^=(x>>7);
	x^=(x<<19);
	return x;
}
void dfs31(int u,int fa,int tpf){
	w3[tpf][u]=1;
	for(auto v:e[u]) if(v!=fa){
		dfs31(v,u,tpf);
		w3[tpf][u]+=swp3(w3[tpf][v]);
	}
}
void dfs32(int u,int fa,int tpf){
	if(!vis3[id3[tpf][u]]) {
		for(auto v:e[u]) if(v!=fa){
			e3[id3[tpf][u]].emplace_back(id3[tpf][v]);
			pe3[id3[tpf][v]].emplace_back(id3[tpf][u]);
			din3[id3[tpf][u]]++;
		}
		vis3[id3[tpf][u]]=1;
	}
	for(auto v:e[u]) if(v!=fa) dfs32(v,u,tpf);
}
queue<int> q3;
vector<int> tp3;
int rk3[NN*10];
int cnt3[NN*10];
bool chk3(int x,int y){
	int p=e3[x].size(),q=e3[y].size(),pq;pq=min(p,q);
	for(int i=0;i<pq;i++){
		if(prk3[e3[x][i]]!=prk3[e3[y][i]]){
			return prk3[e3[x][i]]>prk3[e3[y][i]];
		}
	}
	return p<q;
}
bool cmp(int x,int y){
	return prk3[x]<prk3[y];
} 
void solve3(){
	read(n);
	for(int i=1,u,v;i<n;i++){
		read(u);read(v);
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	for(int i=1;i<=n;i++) dfs31(i,0,i);int mm=0;
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) ww3[++mm]=w3[i][j];
	sort(ww3+1,ww3+mm+1);mm=unique(ww3+1,ww3+mm+1)-ww3-1;
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) id3[i][j]=lower_bound(ww3+1,ww3+mm+1,w3[i][j])-ww3;
	for(int i=1;i<=n;i++) dfs32(i,0,i);
	for(int i=1;i<=mm;i++) if(din3[i]==0) q3.push(i);
	while(!q3.empty()){
		int u=q3.front();q3.pop();tp3.emplace_back(u);
		for(auto v:pe3[u]){
			din3[v]--;
			if(din3[v]==0) q3.push(v);
		}
	}
	int p=0,xx;
	for(auto i:tp3){
		sort(e3[i].begin(),e3[i].end(),cmp);
		xx=p;rk3[++p]=i;prk3[i]=p;
		while(xx){
			if(chk3(rk3[xx],rk3[xx+1])){
				prk3[i]--;prk3[rk3[xx]]++;
				swap(rk3[xx],rk3[xx+1]);
				xx--;
			}
			else break;
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=mm;j++) cnt3[j]=0;
		for(int j=1;j<=n;j++) cnt3[prk3[id3[i][j]]]++;
		for(int j=1;j<=mm;j++) cnt3[j]+=cnt3[j-1];
		for(int j=1;j<=n;j++) ans3[i][j]=cnt3[prk3[id3[i][j]]-1]+1;
	}
//	for(int i=1;i<=mm;i++){
//		printf("%d(%d):",i,prk3[i]);
//		for(auto j:e3[i]) printf("%d ",j);
//		printf("\n");
//	}
//	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) printf("%d %d:%d %d\n",i,j,id3[i][j],prk3[id3[i][j]]);
	read(q);int s,t,ox,oy,r;
	while(q--){
		read(s);read(t);read(ox);read(oy);read(r);
		if(ans3[s][t]<=r) printf("1\n");
		else printf("0\n");
	}
}
int main(){
//	int _=clock();
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	read(c);
	if(c==1) solve1();
	if(c==2) solve2();
	if(5<=c&&c<=8) solve3();
//	cerr<<clock()-_<<endl;
	return 0;
}
