#include <bits/stdc++.h>
using namespace std;
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define REP(i,x,y) for(int i=(x);i>=(y);i--)
#define fastIO ios::sync_with_stdio(0),cin.tie(0),cout.tie(0)
const int N=100003;
int cid,n,Q;
int ind[N],dep[N],f[N][17];
vector<int> v[N];
void dfs(int x,int fa){ dep[x]=dep[fa]+1;
	f[x][0]=fa; rep(i,1,16) f[x][i]=f[f[x][i-1]][i-1];
	for(int y:v[x]){ if(y==fa) continue;
		dfs(y,x);
	}
}
int LCA(int x,int y){ if(x==y) return x;
	if(dep[x]<dep[y]) swap(x,y);
	REP(i,16,0){
		if(dep[f[x][i]]>=dep[y]) x=f[x][i];
	}
	if(x==y) return x;
	REP(i,16,0){
		if(f[x][i]^f[y][i]) x=f[x][i],y=f[y][i];
	}
	return f[x][0];
}
signed main(){ fastIO;
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>cid>>n; int x,y;
	rep(i,1,n-1){ cin>>x>>y;
		v[x].push_back(y); v[y].push_back(x);
		ind[x]++; ind[y]++;
	}
	if(cid==1){ int rt=0;
		rep(i,1,n){
			if(ind[i]==n-1){ rt=i; break; }
		}
		cin>>Q; int st,ed,op1,op2,k;
		while(Q--){ cin>>st>>ed>>op1>>op2>>k; 
			if(op1==0){
				if(op2==0){
					if(st==ed) cout<<"1\n";
					else if(st==rt) cout<<(k>=2)<<'\n';
					else if(ed==rt) cout<<(k>=2)<<'\n';
					else cout<<(k>=3)<<'\n';
				}
				else{
					if(st==ed) cout<<"1\n";
					else if(st==rt) cout<<1+(k>=2)<<'\n';
					else if(ed==rt) cout<<1+(k>=2)<<'\n';
					else cout<<1+(k>=2)+(k>=3)<<'\n';
				}
			}
			else{
				if(op2==0){
					if(st==ed) cout<<"1\n";
					else if(st==rt) cout<<1+(k>=2)<<'\n';
					else if(ed==rt) cout<<1+(k>=2)<<'\n';
					else cout<<1+(k>=2)+(k>=3)<<'\n';
				}
				else{
					if(st==ed) cout<<"1\n";
					else if(st==rt) cout<<2+2*(k>=2)<<'\n';
					else if(ed==rt) cout<<2+2*(k>=2)<<'\n';
					else cout<<3+2*(k>=3)+4*(k>=2)<<'\n';
				}
			}
		}
		return 0;
	}
	if(cid==2){
		dfs(1,0);
		cin>>Q; int st,ed,op1,op2,k;
		while(Q--){ cin>>st>>ed>>op1>>op2>>k; 
			if(op1==0){
				if(op2==0) cout<<(st==ed)<<'\n';
				else cout<<"1\n";
			}
			else{
				if(op2==0) cout<<"1\n";
				else cout<<dep[st]+dep[ed]-2*dep[LCA(st,ed)]+1<<'\n';
			}
		}
		return 0;
	}
}
