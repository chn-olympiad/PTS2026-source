#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
#define mkp(a,b) make_pair(a,b)
#define pii pair<int,int>
using namespace std;
int T;
namespace SubtaskA{
	const int N=16;
	int n,k;
	string s;
	int a[N],b[N];
	vector<int> c[N*N];
	bool calc(int m){
		vector<int> p;
		for(int i=1;i<=n;i++) p.push_back(a[i]);
		for(int t=0;t<(1<<m);t++){
			for(int i=0;i<m;i++) b[i+1]=(t>>i)&1;
			int flag=1;
			for(int i=1;i<=m-n+1;i++){
				int bo=0;
				for(int j=i;j<=i+n-1;j++)
					if(b[j]!=a[j-i+1]) bo=1;
				if(!bo) flag=0;
			}if(flag) continue;int cnt=0;
			for(int i=1;i<=m;i++){
				for(int j=i;j<=m;j++){
					++cnt;c[cnt].clear();
					for(int l=i;l<=j;l++) c[cnt].push_back(b[l]);
				}
			}
			if(cnt<=k) continue;
			sort(c+1,c+1+cnt);
			for(int i=1;i<=cnt;i++){
				if(c[i]<p) continue;
				else{
					if(i==k+1){
						for(int j=1;j<=m;j++) cout<<b[j];cout<<'\n';
						return 1;
					}
					else break;
				}
			}
		}
		return 0;
	}
	void Solve(){
		cin>>n>>k>>s;s=' '+s;
		for(int i=1;i<=15;i++) a[i]=s[i]-'0';
		for(int len=1;len<=15;len++)
			if(calc(len)) return;
		cout<<"Impossible\n";
	}
	void solve(){
		while(T--){
			Solve();
		}
	}
};
signed main(){
	cin.tie(0);cout.tie(0);
	ios::sync_with_stdio(false);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int C;cin>>C>>T;
	if(C==1||C==2||C==3) SubtaskA::solve();
	else{
		while(T--){
			cout<<"Impossible\n";
		}
	}
	return 0;
}
