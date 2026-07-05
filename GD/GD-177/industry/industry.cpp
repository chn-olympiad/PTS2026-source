#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1e5+10;
int c,n,m,fa[N],s[N],zs[N],tp[N],dp[N];
vector<int> e[N];
int A;
void dfs(int x,int f){
	fa[x]=f;
	s[x]=1;
	dp[x]=dp[f]+1;
	for(auto y:e[x]){
		if(y==f) continue;
		dfs(y,x);
		s[x]+=s[y];
		if(s[y]>s[zs[x]]) zs[x]=y;
	}
}
void dfs1(int x,int t){
	tp[x]=t;
	if(zs[x]) dfs1(zs[x],t);
	for(auto y:e[x]){
		if(y==fa[x]||y==zs[x]) continue;
		dfs1(y,y);
	}
}
int G(int x,int y){
	while(tp[x]!=tp[y]){
		if(dp[tp[x]]>dp[tp[y]]) swap(x,y);
		y=tp[y];
		y=fa[y];
	}
	if(dp[x]>dp[y]) return y;
	return x;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		e[x].push_back(y);
		e[y].push_back(x);
	}
	dfs(1,0);
	dfs1(1,1);
	for(int i=1;i<=n;i++){
		if((int)e[i].size()==n-1) A=i;
	}
	cin>>m;
	while(m--){
		int s,t,x,y,r;
		cin>>s>>t>>x>>y>>r;
		if(A){
			if(x==0){
				if(s!=A){
					if(y==0){
						if(t==s) cout<<1<<"\n";
						else if(t==A){
							if(r>=2) cout<<1<<"\n";
							else cout<<0<<"\n";
						}
						else{
							if(r>=3) cout<<1<<"\n";
							else cout<<0<<"\n";
						}
					}
					else{
						if(t==s) cout<<1<<"\n";
						else if(t==A){
							if(r>=2) cout<<2<<"\n";
							else cout<<1<<"\n";
						}
						else{
							if(r>=3) cout<<3<<"\n";
							else if(r>=2) cout<<2<<"\n";
							else cout<<1<<"\n";
						}
					}
				}
				else{
					if(y==0){
						if(t==A){
							cout<<1<<"\n";
						}
						else{
							if(r>=2) cout<<1<<"\n";
							else cout<<0<<"\n";
						}
					}
					else{
						if(t==A){
							cout<<1<<"\n";
						}
						else{
							if(r>=2) cout<<2<<"\n";
							else cout<<1<<"\n";
						}
					}
				}
			}
			else{
				if(s==A){
					if(y==0){
						if(t==A){
							cout<<1<<"\n";
						}
						else{
							if(r>=2) cout<<2<<"\n";
							else cout<<1<<"\n";
						}
					}
					else{
						if(t==A){
							cout<<1<<"\n";
						}
						else{
							if(r>=2) cout<<4<<"\n";
							else cout<<2<<"\n";
						}
					}
				}
				else{
					if(y==0){
						if(t==s){
							cout<<1<<"\n";
						}
						else if(t==A){
							if(r>=2) cout<<2<<"\n";
							else cout<<1<<"\n";
						}
						else{
							if(r>=3) cout<<3<<"\n";
							else if(r>=2) cout<<2<<"\n";
							else cout<<1<<"\n";
						}
					}
					else{
						if(t==s){
							cout<<1<<"\n";
						}
						else if(t==A){
							if(r>=2) cout<<4<<"\n";
							else cout<<2<<"\n";
						}
						else{
							if(r>=3) cout<<9<<"\n";
							else if(r>=2) cout<<7<<"\n";
							else cout<<3<<"\n";
						}
					}
				}
			}
			continue;
		}
		if(r==1){
			int f=G(s,t);
			f=dp[s]+dp[t]-dp[f]*2+1;
			if(x==0){
				if(y==0){
					if(s!=t) cout<<0<<"\n";
					else cout<<1<<"\n";
				}
				else{
					cout<<1<<"\n";
				}
			}
			else{
				if(y==0) cout<<1<<"\n";
				else cout<<f<<"\n";
			}
			continue;
		}
	}
	return 0;
}
