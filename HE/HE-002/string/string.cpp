#include<bits/stdc++.h>
#define ll long long 
//#define int long long
#define lep(a,b,c) for(int a=(b);a<=(c);a++)
using namespace std;
const int N=5050;
const ll P=998244353;
ll read() {
	ll x=0;short f=1;char c=getchar();
	while(c<'0'||c>'9') { if(c=='-')f=-1;c=getchar(); }
	while(c>='0'&&c<='9') { x=x*10+c-'0';c=getchar(); }
	return x*f; 
}
bool MB_1;

int cid,T,n,k,nosol,ale;
string s,t,t2,ans;

void dfs(int nw) {
	if(nw>n) {
		int len=nw-1,fg=0,ct=0;
		lep(i,0,len-1) {
			t2.clear();
			lep(j,i,len-1) {
				t2.push_back(t[j]);
				if(t2<s) ct++;
				else if(t2==s) fg=1;
			}
		}
		if(fg&&ct==k) {
			nosol=1;
			if(len<ale) ans=t,ale=len;
		}
	}
	if(nw>15) return ;
	t.push_back('0');dfs(nw+1),t.pop_back();
	t.push_back('1');dfs(nw+1),t.pop_back();
}

int f[N];

int zz[N][N],pr[N][N];
int g[N][N];
 

bool MB_2;

signed main() {
//	cerr<<fabs(&MB_1-&MB_2)/1024/1024<<"MB\n";
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>cid>>T;
	while(T--) {
		s.clear(),t.clear(),ans.clear();
		cin>>n>>k>>s;
		if(cid<=3) {
			nosol=0;ale=30;
			dfs(1);
			if(nosol) cout<<ans<<'\n';
			else cout<<"Impossible\n";
		}
		else { 
			if(n==1||n>k) { cout<<"Impossible\n";continue; }
			f[0]=0;
			lep(i,1,k) {
				f[i]=f[i-1]+1+min(n-2,i-1);
			}
			lep(i,1,k) lep(j,0,k) g[i][j]=k*k;
			lep(i,n,k) if(f[i]<=k) {
				g[1][k-f[i]]=i;
				zz[1][k-f[i]]=i;
			}
			lep(i,1,k) lep(j,1,k) if(g[i][j]!=k*k) {
				lep(z,1,k) 
					if(f[z]<=j&&z<=zz[i][j]) {
						if(g[i+1][j-f[z]]>=z+1+g[i][j]) 
							zz[i+1][j-f[z]]=z,g[i+1][j-f[z]]=z+1+g[i][j],pr[i+1][j-f[z]]=j;
					}
					else break;
			}
			int u=0,v=0,len=k*k;
			lep(i,1,k) {
				if(g[i][0]<len) len=g[i][0],u=i,v=0;
			}
			if(u==0&&v==0) {
				cout<<"Impossible\n";
			}
			else {
				while(u) {
					for(int i=1;i<=zz[u][v];i++) cout<<'0';
					if(u!=1)cout<<'1';
					v=pr[u][v],u--;
				}
				cout<<'\n';
			}
		}
	}
	return 0;
}
