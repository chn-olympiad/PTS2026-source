#include<bits/stdc++.h>
#define int long long
#define mem(a) memset(a,0,sizeof(a))

using namespace std;

const int N=255;

long long n,m,a[N],b[N],fl;
map<vector<int>,bool> s;
vector<int> h;

void dfs(vector<int> h,vector<int> ans){
	if(fl) return;
	if(s[h]) return;
	s[h]=1;
	if(h.size()<m) return;
	if(h.size()==m){
		int f=1;
		for(int i=0;i<m;i++) f&=(h[i]==b[i]);
		if(f&&!fl){
			fl=1;
			cout<<"Yes\n";
			for(auto u:ans) cout<<u<<" ";
			cout<<"\n";
		}
		return;
	}
	vector<int> s;
	for(int i=2;i<h.size();i++) s.push_back(h[i]);
	s.push_back(h[0]^h[1]);
	ans.push_back(1);
	dfs(s,ans);
	ans.pop_back();
	ans.push_back(2); 
	s.clear();
	s.push_back(h.back()^h[h.size()-2]);
	for(int i=0;i<h.size()-2;i++) s.push_back(h[i]);
	dfs(s,ans);
}

void solve1(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i],h.push_back(a[i]);
	for(int i=0;i<m;i++) cin>>b[i];
	dfs(h,{});
	if(!fl) cout<<"No\n";
}

void solve2(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	cin>>b[1];
	for(int i=1;i<=n;i++) b[1]^=a[i];
	if(b[1]) cout<<"No\n";
	else{
		cout<<"Yes\n";
		for(int i=1;i<n;i++) cout<<"1 ";
		cout<<"\n";
	}
}

bool g[N][N];
int d[N][N];

void clean(){
	h.clear();
	s.clear();
	fl=0;
	n=m=0;
	mem(a),mem(b);
	mem(g),mem(d);
}

void solve3(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	//=b[2]
	g[0][1]=1;
	for(int s=0;s<=n;s++) for(int j=0;j<=s;j++){
		int i=s-j;
		if(i>=2){
			if(g[i-2][j+1]) d[i][j]=1,g[i][j]=1;
		} 
		if(j>=2){
			if(g[i+1][j-2]) d[i][j]=2,g[i][j]=1;
		}
	}
	int rr=0; 
	for(int i=0;i<=n;i++){
		rr^=a[i];
		int s=rr;
		for(int j=0;i+j<=n;j++){
			s^=a[n-j+1];
			if(s==b[2]&&g[i][j]){
				cout<<i<<" "<<j<<"hhh\n";
				vector<int> ans;
				cout<<"Yes\n";
				while(d[i][j]){
					ans.push_back(d[i][j]);
					if(d[i][j]==1) i-=2,j++;
					else i++,j-=2;
				}
				cout<<i<<" "<<j<<"hhh\n";
				reverse(ans.begin(),ans.end());
				for(auto u:ans) cout<<u<<" ";
				cout<<"\n";
				return;
			}
		}
	}
	//=b[1]
	mem(g),mem(d);
	g[1][0]=1;
	for(int s=0;s<=n;s++) for(int j=0;j<=s;j++){
		int i=s-j;
		if(i>=2){
			if(g[i-2][j+1]) d[i][j]=1,g[i][j]=1;
		} 
		if(j>=2){
			if(g[i+1][j-2]) d[i][j]=2,g[i][j]=1;
		}
	}
	rr=0;
	for(int i=0;i<=n;i++){
		rr^=a[i];
		int s=rr;
		for(int j=0;i+j<=n;j++){
			s^=a[n-j+1];
			if(s==b[1]&&g[i][j]){
				vector<int> ans;
				cout<<"Yes\n";
				while(d[i][j]){
					ans.push_back(d[i][j]);
					if(d[i][j]==1) i-=2,j++;
					else i++,j-=2;
				}
				reverse(ans.begin(),ans.end());
				for(auto u:ans) cout<<u<<" ";
				cout<<"\n";
				return;
			}
		}
	}
	cout<<"No\n";
}

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--){
		if(c<=2) solve1();
		else if(c==3) solve2();
//		else if(c<=6) solve3();
		clean();
	}
} 



