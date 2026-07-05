#include<bits/stdc++.h>
using namespace std;
long long c,n,m,s,t,ox,oy,r,o,fa[100050][20],depth[100050],w[100050][20],ans;
vector<int>q[100050];
vector<int>a,b;
void solve1(){
	cin>>m;
	for(int i=1;i<=n;i++) if((int)q[i].size()==n-1) o=i;
	for(int i=1;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		a.clear(); b.clear(); int cnt=0;
		if(ox==0) a.push_back(s); 
		if(oy==0) b.push_back(t); 
		if(ox==1){
			if(s==o||t==o){
				if(s==t) a.push_back(o);
				else{
					a.push_back(s); a.push_back(t);
				}
			}
			else{
				a.push_back(o); a.push_back(s); a.push_back(t);
			}
		}
		if(oy==1){
			if(s==o||t==o){
				if(s==t) b.push_back(o);
				else{
					b.push_back(s); b.push_back(t);
				}
			}
			else{
				b.push_back(s); b.push_back(t); b.push_back(o);
			}
		}
		for(int j=0;j<(int)a.size();j++){
			for(int s=0;s<(int)b.size();s++){
				int aa=a[j]; int bb=b[s];
				if(a[j]==o){
					if(b[s]==o){
						if(r>=1) cnt++;
					}
					else{
						if(r>=2) cnt++;
					}
				}
				else{
					if(b[s]==o){
						if(r>=2) cnt++;
					}
					else{
						if(aa==bb) cnt++;
						else{
							if(r>=3) cnt++;
						}
					}
				}
			}
		}
		cout<<cnt<<endl;
	}
}
void build(int hao,int fu){
	fa[hao][0]=fu; depth[hao]=depth[fu]+1;
	for(int i=1;i<=18;i++) fa[hao][i]=fa[fa[hao][i-1]][i-1];
	w[hao][0]=1; 
	for(int i=1;i<=18;i++) w[hao][i]=w[hao][i-1]+w[fa[hao][i-1]][i-1];
	for(int i=0;i<(int)q[hao].size();i++){
		if(q[hao][i]==fu) continue;
		build(q[hao][i],hao);
	}
	return;
}
void lca(int x,int y){
	if(depth[x]<depth[y]) swap(x,y);
	for(int i=18;i>=0;i--){
		if(depth[fa[x][i]]>=depth[y]){
			ans+=w[x][i];  x=fa[x][i];
		}
	}
	if(x==y) return;
	for(int i=18;i>=0;i--){
		if(fa[x][i]!=fa[y][i]){
			ans+=w[x][i]; ans+=w[y][i]; 
			x=fa[x][i]; y=fa[y][i];
		}
	}
	ans+=2; return;
}
void solve2(){
	build(1,0); cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0||oy==0){
			if(ox==0&&oy==0){
				if(s==t) cout<<1<<endl;
				else cout<<0<<endl;
			}
			else cout<<1<<endl;
			continue;
		}
		ans=0; lca(s,t); 
		ans++; cout<<ans<<endl;
	}
	return;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<=n-1;i++){
		int u,v; cin>>u>>v;
		q[u].push_back(v); q[v].push_back(u);
	}
	if(c==1) solve1();
	if(c==2) solve2();
	return 0;
}
