#include <bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
	int s=0,fl=1;
	char p=getchar();
	while(p<'0'||p>'9'){
		if(p=='-') fl=-1;
		p=getchar();
	}
	while(p>='0'&&p<='9'){
		s*=10;
		s+=p-'0';
		p=getchar();
	}
	return s*fl;
}
int n,c[205],k,minn=1e18,ans[205];
string a;
void dfs(int x){
//	for(int i=1;i<x;++i) cout<<c[i];
//	cout<<'\n';
	if(x>16) return ;
	int fl=0;
	for(int i=1;i<x;++i){
		if(i+n-1>=x) break ;
		int fl1=1;
		for(int j=i;j<=i+n-1;++j){
			if(c[j]!=a[j-i]-'0'){
				fl1=0;
				break ;	
			}
		}
		if(fl1==1){
			fl=1;
			break ;	
		}
	}
	if(fl==1){
		int s=0;
		for(int i=1;i<x;++i){
			string tmp;
			for(int j=i;j<x;++j){
				if(j>=x) break ;
				tmp[j-i]=c[j]+'0';
				int ffl=1;
				for(int k=0;k<=min(n-1,j-i);++k){
					if(tmp[k]>a[k]){
						ffl=0;
						break ;	
					}
					if(tmp[k]<a[k]){
						ffl=2;
						break ;	
					}
				}
				if(ffl==2||(ffl==1&&j-i<n-1)) ++s;
				if(s>k) break ;	
			}
			if(s>k) break ;
		}
		if(s==k){
			fl=1;
			if(x-1<minn){
				minn=min(minn,x-1);
				for(int i=1;i<x;++i) ans[i]=c[i];	
			}
			return ;
		}
	}
	c[x]=0;
	dfs(x+1);
	c[x]=1;
	dfs(x+1); 
}
inline void solve(){
	cin>>n>>k;
	cin>>a;
	minn=1e18;
	dfs(1);
	if(minn==1e18){
		cout<<"Impossible"<<'\n';
		return ;	
	}
	for(int i=1;i<=minn;++i) cout<<ans[i];
	cout<<'\n';
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int C,t=1;
	cin>>C>>t;
	while(t--){
		solve();
	}
}

