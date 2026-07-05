#include <bits/stdc++.h>
#define int long long
#define PII pair<int,int>
#define upp(a,x,y) for(int a=x;a<=y;a++)
#define dww(a,x,y) for(int a=x;a>=y;a--)
#define pb push_back
#define endl '\n'
#define x first
#define y second
using namespace std;
int n,k,cid;
string str,ss,ans;
bool check() {
	int cnt=0,flag=0;
	upp(i,0,(int)ss.size()-1) {
		upp(j,1,ss.size()-i) {
			string y=ss.substr(i,j);
			if(y==str) flag=1;
			if(y<str) cnt++;
			if(cnt>k) return 0;
		}
	} 
	return (cnt==k&&flag);
}
void dfs(int u) {
	if(u>16) return;
	if(ans!="-1"&&ss.size()>=ans.size()) return;
	if(check()) {
		ans=ss;
		return;
	}
	ss+='1';
	dfs(u+1);
	ss.pop_back();
	ss+='0';
	dfs(u+1);
	ss.pop_back();
}
namespace subA {
	const int N=3010,INF=0x3f3f3f3f3f3f3f3f;
	int f[100][N],dt[N];
	vector<PII> vec;
	void dfs(int x,int y) {
		
		
		if(x==0&&y==0) return;
		
		if(x-1>=0&&f[x][y]==f[x-1][y]) {
			dfs(x-1,y);
			return;
		}
		if(y-vec[x-1].x>=0&&f[x][y-vec[x-1].x]+vec[x-1].y==f[x][y]) {
			dt[x-1]++;
			dfs(x,y-vec[x-1].x);
			return;
		}
	}
	void solve() {
		int all=n-1+n*(n-1)/2;
		if(k<all) {
			cout<<"Impossible"<<endl;
			return;
		}
		k-=all;
		string ans=str;
		memset(f,0x3f,sizeof f);
		f[0][0]=0;
		vec.clear();
		vec.pb({n-1,1});
		upp(i,1,n-1) {
			vec.pb({(i+1)*i/2,i+1});
		}
		upp(i,0,vec.size()-1) {
			dww(j,N-1,0) f[i+1][j]=min(f[i+1][j],f[i][j]);
			upp(j,vec[i].x,N-1) {
				f[i+1][j]=min(f[i+1][j],f[i+1][j-vec[i].x]+vec[i].y);
			}
		}
		if(f[vec.size()-1][k]>=INF/2) {
			cout<<"Impossible"<<endl;
			return;
		}
		else {
			dfs(vec.size()-1,k);
			while(dt[0]>0) ans+='0',dt[0]--;
			upp(i,1,(int)vec.size()-1) {
				while(dt[i]>0) {
					ans+='1';
					upp(j,1,i) ans+='0';
					dt[i]--;
				}
			}
			cout<<ans<<endl;
		}
		upp(i,0,vec.size()+1) dt[i]=0;
	}
}
void solve() {
	cin>>n>>k;
	cin>>str;
	if(cid>=4&&cid<=6) {
		subA::solve();
		return;
	}
	ans="-1";
	dfs(1);
	if(ans=="-1") cout<<"Impossible"<<endl;
	else cout<<ans<<endl;
}
signed main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int tt;cin>>cid>>tt;
	while(tt--) solve();
	return 0;
}
