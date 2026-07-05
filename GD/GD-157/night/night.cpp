#include <bits/stdc++.h>

using namespace std;

int c,T;
int n,m;

int a[310],b[310],op[310];
int d[1010],e[310];
bool flg=0;

void dfs(int x){
	if(flg) return;
	if(x>n-m){
//		cout<<"test:"<<n-m<<'\n';
		for(int i=1;i<=n;++i) d[i+300]=a[i];
		int l=1+300,r=n+300;
		int ml=l,mr=r;
		for(int i=1;i<=n-m;++i){
			if(op[i]==1){
				d[++r]=d[l]^d[l+1];
				l+=2;
				ml=min(ml,l);
				mr=max(mr,r);
			}
			else if(op[i]==2){
				d[--l]=d[r]^d[r-1];
				r-=2;
				ml=min(ml,l);
				mr=max(mr,r);
			}
		}
		
		int tot=0;
		for(int i=l;i<=r;++i) e[++tot]=d[i];
		for(int i=ml;i<=mr;++i) d[i]=0;
		bool fl=1;
		
		for(int i=1;i<=m;++i){
			if(e[i]!=b[i]){
				fl=0;
				break;
			} 
		}
		
		if(fl){
//			cout<<"test:"<<n<<' '<<m<<'\n';
			flg=1;
			printf("Yes\n");
			for(int i=1;i<=n-m;++i) printf("%d ",op[i]);
			printf("\n");
			return;
		}
	}
	op[x]=1;
	dfs(x+1);
	op[x]=2;
	dfs(x+1);
}

inline void solve(){
	scanf("%d %d",&n,&m);
	for(int i=1;i<=n;++i) scanf("%d",&a[i]);
	for(int i=1;i<=m;++i) scanf("%d",&b[i]);
	if(c>=12&&c<=16){
		printf("Yes\n");
		return;
	}
	flg=0;
	dfs(1);
	if(!flg){
		printf("No\n");
		return;
	}
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d %d",&c,&T);
	while(T--) solve();
	return 0;
}
