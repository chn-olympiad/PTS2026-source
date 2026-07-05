// SN-0052
#include <bits/stdc++.h>
#define int long long
#define pi pair<int,int>
#define fi first
#define se second
#define pb push_back
#define siz(x) (int)(x.size())
#define mem(a,b) memset(a,b,sizeof a)
using namespace std;
const int N=100,mo=998244353;
int ID,T=1;
struct no{
	int x[N],l,r;
};
int n,m,a[N],b[N],s,fl;
void dfs(no f,string ans){
	if(fl) return;
	if(f.r-f.l+1==m){
		for(int i=f.l;i<=f.r;i++) if(f.x[i]!=b[i-f.l+1]) return;
		fl=1;
		cout<<"Yes\n"<<ans<<endl;
		return;
	}
	no g=f;
	f.x[--f.l]=f.x[f.r]^f.x[f.r-1],f.r-=2;
	dfs(f,ans+"2 ");
	if(fl) return;
	g.x[++g.r]=g.x[g.l]^g.x[g.l+1],g.l+=2;
	dfs(g,ans+"1 ");
	if(fl) return;
}
void sol(){
	cin>>n>>m;
	fl=s=0;
	for(int i=1;i<=n;i++) cin>>a[i],s^=a[i];
	for(int i=1;i<=m;i++) cin>>b[i],s^=b[i];
	if(s){cout<<"No\n";return;}
	if(m==1){cout<<"Yes\n";while(--n) cout<<"1 ";cout<<endl;}
	no f;
	f.l=40,f.r=40+n-1;
	for(int i=f.l;i<=f.r;i++) f.x[i]=a[i-f.l+1];
	dfs(f,"");
	if(!fl){
		cout<<"No\n";
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>ID>>T;
	while(T--) sol();
}
