#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pa pair<int,int>
#define fi first
#define sc second
#define mk make_pair
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define REP(i,x,y) for(int i=(x);i>=(y);i--)
#define fastIO ios::sync_with_stdio(0),cin.tie(0),cout.tie(0)
const int N=203;
const int M=3003;
int cid,T,n,m;
int a[N<<1],b[N<<1];
int pre[N],suf[N];
namespace Brute{ bool Sol=0;
	int p[20];
	bool Check(){
		deque<int> A; int x,y;
		rep(i,1,n) A.push_back(a[i]);
		rep(i,1,n-m){
			if(p[i]==1){
				x=A.front(); A.pop_front();
				y=A.front(); A.pop_front();
				A.push_back(x^y); 
			}
			else{
				x=A.back(); A.pop_back();
				y=A.back(); A.pop_back();
				A.push_front(x^y);
			}
		}
		rep(i,1,m){
			if(A.front()^b[i]) return 0;
			A.pop_front();
		}
		return 1;
	}
	void dfs(int x){
		if(x==n-m+1){
			if(Check()){
				cout<<"Yes\n";
				rep(i,1,n-m) cout<<p[i]<<" ";
				cout<<'\n'; Sol=1;
			}
			return;
		}
		p[x]=1; dfs(x+1); if(Sol) return;
		p[x]=2; dfs(x+1);
	}
	void Main(){ Sol=0;
		dfs(1);
		if(!Sol) cout<<"No\n";
	}
}
int tt,lst[203][203],gp[203];
bool Solve(){
	queue<pa> q; int x,y,z; tt=0;
	while(tt<n&&tt<m&&a[tt+1]==b[tt+1]) ++tt;
	q.push({tt,tt});
	while(!q.empty()){ x=q.front().fi,y=q.front().sc; q.pop(); z=0;
		if(x==n&&y==m) return 1;
		rep(i,x+1,n){ z^=a[i];
			if(z==b[y+1]){
				if((i-x)%3==1&&i-1>x){
					q.push({i,y+1});
					lst[i][y+1]=x;
				}
			}
		}
	}
	return 0;
}
void Main(){ cin>>n>>m;
	rep(i,1,n) cin>>a[i];
	rep(i,1,m) cin>>b[i];
	if(cid<=2){
		Brute::Main(); return;
	}
	else if(cid==3){ int xorA=0;
		rep(i,1,n) xorA^=a[i];
		if(xorA^b[1]) cout<<"No\n";
		else{
			cout<<"Yes\n";
			rep(i,1,n-m) cout<<"1 "; cout<<'\n';
		}
		return;
	}
	memset(lst,0,sizeof(lst));
	if(!Solve()) cout<<"No\n";
	else{ cout<<"Yes\n"; int Nw=m+1;
		for(int i=n;i!=tt;i=lst[i][Nw]){ --Nw;
			rep(j,1,(i-lst[i][Nw]-4)/3) cout<<"2 2 1 ";
		}Nw=m+1;
		for(int i=n;i!=tt;i=lst[i][Nw]){ --Nw;
			 cout<<"1 ";
		} cout<<'\n';
	}
	return;
}
signed main(){ 
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>cid>>T;
    while(T--) Main();
    return 0;
}
