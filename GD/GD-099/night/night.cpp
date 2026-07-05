#include<bits/stdc++.h>
#define N 100007

using namespace std;

int n,m,a[N],b[N];

namespace s0{
	int c[N],l,r;
	void solve(){
		for(int w=0;w<1<<n-m;w++){
			l=101,r=100+n;
			for(int i=1;i<=n;i++) c[i+100]=a[i];
			for(int i=1;i<=n-m;i++){
				int x=w>>i-1&1;
				if(!x) c[++r]=c[l]^c[l+1],l+=2;
				else c[--l]=c[r]^c[r-1],r-=2;
			}
			bool flg=1;
			for(int i=1;i<=m;i++) flg&=b[i]==c[l+i-1];
			if(flg){
				puts("Yes");
				for(int i=1;i<=n-m;i++) printf("%d ",(w>>i-1&1)+1);puts("");
				return;
			}
		}
		puts("No");
	}
}

namespace s1{
	int c[N],d[N],l,r;
	bool chk(int x,int y){
		l=50001,r=50000+n;
		for(int i=1;i<=n;i++) c[i+50000]=a[i],d[i+50000]=(i>=x&&i<=y);
		vector<int> ans;
		while(r-l+1>m){
			if(d[l]==d[l+1]) {r++,c[r]=c[l]^c[l+1],d[r]=d[l],l+=2,ans.push_back(1);continue;}
			if(d[r]==d[r-1]) {l--,c[l]=c[r]^c[r-1],d[l]=d[r],r-=2,ans.push_back(2);continue;}
			return 0;
		}
		if(c[l]!=b[1]) return 0;
		puts("Yes");
		for(int i:ans) printf("%d ",i);puts("");
		return 1;
	}
	void solve(){
		for(int i=1;i<=n;i++){
			int s=0;
			for(int j=i;j<=n;j++){
				s^=a[j];
				if((s==b[1]||s==b[2])&&chk(i,j)) return;
			}
		}
		puts("No");
	}
}

int main()
{
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	int c,T;scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&m);int s=0;
		for(int i=1;i<=n;i++) scanf("%d",&a[i]),s^=a[i];
		for(int i=1;i<=m;i++) scanf("%d",&b[i]),s^=b[i];
		if(s) {puts("No");continue;}
		if(n<=16&&m<=16) s0::solve();
		else if(m==1){
			puts("Yes");
			for(int i=1;i<n;i++) printf("1 ");puts("");
		}
		else if(m==2) s1::solve();
		else puts("No");
	}
	return 0;
}
