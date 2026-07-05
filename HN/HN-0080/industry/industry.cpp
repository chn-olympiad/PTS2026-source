#include<bits/stdc++.h>
using namespace std;
int C,n,m,g[2005][2005];
vector<int> t[100005];
vector<pair<int,int>> p[100005];
vector<int> rk;
map<int,int> cnt;
map<pair<int,int>,bool> lb;
int cmp(int x,int y){
	for(int i=0;i<min(p[x].size(),p[y].size());i++){
		if(p[x][i]>p[y][i]) return 1;
		else if(p[x][i]<p[y][i]) return 0;
	}
	if(p[x].size()>p[y].size()) return 1;
	else if(p[x].size()<p[y].size()) return 0;
	else return 2;
}
bool cmp2(int x,int y){
	return g[x][y]==1;
}
void dfs2(int x,int fa,int dep){
	cnt[-dep]++;
	for(int v:t[x]){
		if(v==fa) continue;
		dfs2(v,x,dep+1);
	}
}
void dfs(int x,int fa,int dep){
	cnt.clear();
	dfs2(x,fa,dep);
	for(pair<int,int> v:cnt)
		p[x].push_back({-v.first,v.second});
	for(int v:t[x]){
		if(v==fa) continue;
		dfs(v,x,dep+1);
	}
}
int lst=0,rt=0;
int f(int x,int y){
	if(C==1){
		if(x==rt){
			if(x==y) return 1;
			else return 2;
		}
		else{
			if(x==y) return 1;
			else if(y==rt) return 2;
			else return 3;
		}
		return 0;
	}
	if(lst!=x){
		for(int i=1;i<=n;i++)
			p[i].clear();
		rk.clear();
		for(int i=1;i<=n;i++)
			rk.push_back(i);
		dfs(x,0,0);
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				g[i][j]=cmp(i,j);
				// cout<<i<<","<<j<<":"<<g[i][j]<<endl;
			}
		}
		sort(rk.begin(),rk.end(),cmp2);
	}
	lst=x;
	// for(int i=0;i<n;i++)
	// 	cout<<rk[i]<<" ";
	// cout<<endl;
	int l=0;
	for(int i=0;i<n;i++){
		while(g[rk[l]][rk[i]]!=2) l++;
		if(rk[i]==y) return l+1;
	}
	return 0;
}
int stk[100005],top;
bool get_pth(int x,int fa,int T){
	if(C==1){
		if(x==T){
			stk[++top]=x;
		}
		else if(x==rt||T==rt){
			stk[++top]=x;
			stk[++top]=T;
		}
		else{
			stk[++top]=x,stk[++top]=rt,stk[++top]=T;
		}
		return true;
	}
	stk[++top]=x;
	if(x==T) return true;
	for(int v:t[x]){
		if(v==fa) continue;
		if(get_pth(v,x,T)) return true;
	}
	top--;
	return false;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>C;
	cin>>n;
	for(int x,y,i=1;i<n;i++){
		cin>>x>>y;
		t[x].push_back(y);
		t[y].push_back(x);
		lb[{x,y}]=lb[{y,x}]=true;
	}
	for(int i=1;i<=n;i++)
		if(t[i].size()>t[rt].size())
			rt=i;
	cin>>m;
	while(m--){
		int s,t,ox,oy,r,res=0;
		cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				cout<<(f(s,t)<=r)<<endl;
			}
			if(ox==0&&oy==1){
				top=0;
				get_pth(s,0,t);
				for(int i=1;i<=top;i++)
					res+=f(s,stk[i])<=r;
				cout<<res<<endl;
			}
			if(ox==1&&oy==0){
				top=0;
				get_pth(s,0,t);
				for(int i=1;i<=top;i++)
					res+=f(stk[i],t)<=r;
				cout<<res<<endl;
			}
			if(ox==1&&oy==1){
				top=0;
				get_pth(s,0,t);
				for(int i=1;i<=top;i++)
					for(int j=1;j<=top;j++)
						res+=f(stk[i],stk[j])<=r;
				cout<<res<<endl;
			}
	}
	return 0;
}
/*
????????????????
zheme chouxiang de ma
kan budong woshi shenbing

xieyixiaba,suiranmeikandong

1h->12?pts
im shabby

zenme you gai timian
suiran wo genben meixie
lol

*/