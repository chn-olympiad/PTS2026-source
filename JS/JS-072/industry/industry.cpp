#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN=1e5+5,MAXM=19;
int n,q,o;
vector<int> a[MAXN];
int fa[MAXN][MAXM],depth[MAXN];
int num[MAXM][MAXM];
int nownode;
struct node{
	bool ok;
	int id;
	vector<node> vec;
}b[MAXM];
bool ok(node x,node y);
bool cmp(node x,node y){
	if(x.ok&&!y.ok){
		return 1;
	}
	if(!x.ok&&y.ok){
		return 0;
	}
	sort(x.vec.begin(),x.vec.end(),cmp);
	sort(y.vec.begin(),y.vec.end(),cmp);
	reverse(x.vec.begin(),x.vec.end());
	reverse(y.vec.begin(),y.vec.end());
	for(int i=0;i<x.vec.size()&&i<y.vec.size();i++){
		if(ok(x.vec[i],y.vec[i])){
			continue;
		}
		if(cmp(x.vec[i],y.vec[i])){
			return 1;
		}else{
			return 0;
		}
	}
	return x.vec.size()<y.vec.size();
}
bool ok(node x,node y){
	if(x.ok&&!y.ok||!x.ok&&y.ok){
		return 0;
	}
	if(x.ok&&y.ok){
		return 1;
	}
	if(x.vec.size()!=y.vec.size()){
		return 0;
	}
	sort(x.vec.begin(),x.vec.end(),cmp);
	sort(y.vec.begin(),y.vec.end(),cmp);
	for(int i=0;i<x.vec.size();i++){
		if(!ok(x.vec[i],y.vec[i])){
			return 0;
		}
	}
	return 1;
}
void dfs(int x,int p){
	fa[x][0]=p;
	for(int i=1;i<MAXM;i++){
		fa[x][i]=fa[fa[x][i-1]][i-1];
	}
	depth[x]=depth[p]+1;
	for(int i=0;i<a[x].size();i++){
		int to=a[x][i];
		if(to==p){
			continue;
		}
		dfs(to,x);
	}
}
void dfs1(int x,int p){
	b[x].ok=0;
	b[x].id=x;
	b[x].vec.clear();
	if(x!=nownode&&a[x].size()==1){
		b[x].ok=1;
		return ;
	}
	for(int i=0;i<a[x].size();i++){
		int to=a[x][i];
		if(to==p){
			continue;
		}
		dfs1(to,x);
		b[x].vec.push_back(b[to]);
	}
}
int LCA(int l,int r){
	if(depth[l]<depth[r]){
		swap(l,r);
	}
	for(int i=18;i>=0;i--){
		if(depth[fa[l][i]]>=depth[r]){
			l=fa[l][i];
		}
	}
	if(l==r){
		return l;
	}
	for(int i=18;i>=0;i--){
		if(fa[l][i]!=fa[r][i]){
			l=fa[l][i];
			r=fa[r][i];
		}
	}
	return fa[l][0];
}
void solve1(){
	int rt=1;
	for(int i=1;i<=n;i++){
		if(a[i].size()>1){
			rt=i;
			break;
		}
	}
	cin>>q;
	while(q--){
		int x,y,o1,o2,z;
		cin>>x>>y>>o1>>o2>>z;
		if(x==rt){
			swap(x,y);
		}
		vector<int> l,r,vec;
		if(x==y){
			vec.push_back(x);
		}else if(x!=rt&&y==rt){
			vec.push_back(x);
			vec.push_back(y);
		}else if(x!=rt&&y!=rt){
			vec.push_back(x);
			vec.push_back(rt);
			vec.push_back(y);
		}
		if(o1==0){
			l.push_back(x);
		}else{
			l=vec;
		}
		if(o2==0){
			r.push_back(y);
		}else{
			r=vec;
		}
		int ans=0;
		for(int i=0;i<l.size();i++){
			for(int j=0;j<r.size();j++){
				int ll=l[i],rr=r[j];
				int rk=0;
				if(ll==rt){
					if(rr==rt){
						rk=1;
					}else{
						rk=2;
					}
				}else{
					if(ll==rr){
						rk=1;
					}else if(rr==rt){
						rk=2;
					}else{
						rk=3;
					}
				}
				if(rk<=z){
					// cout<<ll<<" "<<rr<<" "<<rk<<"\n";
					ans++;
				}
			}
		}
		cout<<ans<<"\n";
	}
}
void solve2(){
	dfs(1,0);
	cin>>q;
	while(q--){
		int x,y,o1,o2,z;
		cin>>x>>y>>o1>>o2>>z;
		if(o1&&o2){
			cout<<depth[x]+depth[y]-2*depth[LCA(x,y)]+1<<"\n";
		}else if(!o1&&!o2){
			cout<<(x==y)<<"\n";
		}else{
			cout<<1<<"\n";
		}
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>o>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		a[x].push_back(y);
		a[y].push_back(x);
	}
	if(o==1){
		solve1();
		return 0;
	}else if(o==2){
		solve2();
		return 0;
	}
	for(int i=1;i<=n;i++){
		nownode=i;
		dfs1(i,0);
		sort(b+1,b+n+1,cmp);
		reverse(b+1,b+n+1);
		int cnt=0;
		for(int j=1;j<=n;j++){
			if(j==1){
				cnt++;
			}else if(!ok(b[j],b[j-1])){
				cnt++;
			}
			num[i][b[j].id]=cnt;
			// if(i==8){
			// 	cout<<b[j].id<<" "<<b[j].ok<<"\n";
			// }
		}
		// for(int j=1;j<=n;j++){
		// 	cout<<num[i][j]<<" "<<i<<" "<<j<<"\n";
		// }
	}
	cin>>q;
	while(q--){
		int x,y,o1,o2,z;
		cin>>x>>y>>o1>>o2>>z;
		int ans=0;
		if(num[x][y]<=z){
			ans++;
		}
		cout<<ans<<"\n";
	}
	return 0;
}