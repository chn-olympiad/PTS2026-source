#include <bits/stdc++.h>
using namespace std;
const int N=255;
int n,m;
int a[N],sa[N],b[N*2];
int * const aa=a+150; int l,r;
int stk[N];
bool dfs(int stp){
	// for(int i=l;i<=r;i++){
	// 	printf("%d ",aa[i]);
	// }
	// puts("");
	if(r-l+1==m){
		bool ok=true;
		for(int i=1;i<=m;i++) if(aa[l-1+i]!=b[i]){ ok=false; break; }
		if(ok) {
			// for(int i=1;i<=m;i++) printf("%d ",aa[l-1+i]);
			puts("Yes");
			for(int i=1;i<=n-m;i++) printf("%d ",stk[i]);
			puts("");
			return true;
		}
		return false;
	}
	int tmp=aa[r+1];
	aa[r+1]=aa[l]^aa[l+1];
	l+=2; r++; stk[stp]=1;
	if(dfs(stp+1)) return true;
	aa[r]=tmp; r--; l-=2;
	// for(int i=l;i<=r;i++){
	// 	printf("%d ",aa[i]);
	// }
	// puts("");
	tmp=aa[l-1];
	aa[l-1]=aa[r]^aa[r-1];
	l--; r-=2; stk[stp]=2;
	if(dfs(stp+1)) return true;
	aa[l]=tmp; r+=2; l++;
	// for(int i=l;i<=r;i++){
	// 	printf("%d ",aa[i]);
	// }
	// puts("");
	return false;
}
void brute_force_solve(){
	for(int i=-100;i<=100;i++) aa[i]=0;
	for(int i=1;i<=n;i++) aa[i]=a[i];
	l=1,r=n;
	if(dfs(1)) return;
	puts("No");
}

bool check(int st,int fir){
	static bool f[N][N];
	memset(f,false,sizeof(f));
	f[st-1][0]=true;
	for(int i=st-1;i<=n;i++){
		for(int j=0;j<m-1;j++) if(f[i][j]) {
			for(int k=i+(fir+j<=m?1:2);k<=n;k+=3) if((sa[k]^sa[i])==b[fir+j+1]) {
				f[k][j+1]=true;
			}
		}
		if(f[i][m-1]&&(n-i+2*(st-1))%3==2&&(sa[st-1]^sa[n]^sa[i])==b[fir]){
			puts("Yes");
			for(int i=1;i<=n-m;i++) printf("1 ");
			puts("");
			// printf("%d %d a, ed %d\n",st,fir,i);
			return true;
		} 
	}
	memset(f,false,sizeof(f));
	f[st-1][0]=true;
	for(int i=st-1;i<=n-2;i++){
		for(int j=0;j<m-1;j++) if(f[i][j]) {
			// printf("%d %d: %d\n",i,j,i+(fir+j+1<=m?2:1));
			for(int k=i+(fir+j+1<=m?2:1);k<=n;k+=3) {
				// printf("chk %d %d %d\n",i,j,k);
				// printf("%d %d %d\n",sa[k],sa[i],b[fir+j+1]);
				if((sa[k]^sa[i])==b[fir+j+1]) {
					f[k][j+1]=true;
					// printf("to %d %d\n",k,j+1);
				}
			}
		}
		// printf("%d: %d %d %d\n",i,f[i][0],f[i][1],f[i][2]);
		if(f[i][m-1]&&(n-i+2*(st-1))%3==1&&(sa[st-1]^sa[n]^sa[i])==b[fir]){
			puts("Yes");
			for(int i=1;i<=n-m;i++) printf("1 ");
			puts("");
			// printf("%d %d b, ed %d\n",st,fir,i);
			return true;
		}
	}
	return false;
}
void solve(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++) scanf("%d",&a[i]),sa[i]=sa[i-1]^a[i];
	for(int i=1;i<=m;i++) scanf("%d",&b[i]);
	if(n<=16) return brute_force_solve();
	int sum=0;
	for(int i=1;i<=n;i++) sum^=a[i];
	for(int i=1;i<=m;i++) sum^=b[i];
	if(sum){ puts("No"); return; }
	auto op=[&](vector<int> o,int c=1){ while(c--) for(int i:o) printf("%d ",i); };
	if(m==1){
		puts("Yes");
		op({1},n-1);
		puts("");
		return;
	}
	if(m==2){
		for(int i=1;i<=n;i++) {
			if(i%3==1&&(n-i)%3==1){
				if(sa[i]==b[1]&&(sa[n]^sa[i])==b[2]) {
					puts("Yes");
					op({1},n-m);
					puts("");
					// op({1,1,2},i/3);
					// op({2,2,1},(n-i)/3);
					// puts("");
					return;
				}
			}
			if(i%3==2&&(n-i)%3==2){
				if(sa[i]==b[2]&&(sa[n]^sa[i])==b[1]) {
					puts("Yes");
					op({1},n-m);
					puts("");
					// op({1,1,2},i/3);
					// op({1,1,2},(n-i)/3);
					// op({1,2},1);
					// puts("");
					return;
				}
			}
		}
		for(int i=1;i<=n;i++) for(int j=i+1;j<n;j++){
			int x=i,y=j-i,z=n-j;
			int sy=sa[j]^sa[i],sxz=sa[n]^sy;
			if(y%3==0) continue;
			if(y%3==1){
				if((x+2*z)%3==1&&sy==b[2]&&sxz==b[1]){
					puts("Yes");
					op({1},n-m);
					puts("");
					// op({1},z/2); x+=z/2;
					// if(z&1) op({2,1},1), z--, x--;
					// op({1,1,2},x/3);
					// op({2,2,1},y/3);
					return;
				}
				if((2*x+z)%3==1&&sy==b[1]&&sxz==b[2]){
					puts("Yes");
					op({1},n-m);
					puts("");
					// op({2},x/2); z+=x/2;
					// if(x&1) op({1,2},1), z--, x--;
					// op({2,2,1},z/3);
					// op({1,1,2},y/3);
					return;
				}
			}else{
				if((x+2*z)%3==1&&sy==b[1]&&sxz==b[2]){
					puts("Yes");
					op({1},n-m);
					puts("");
					return;
				}
				if((2*x+z)%3==1&&sy==b[2]&&sxz==b[1]){
					puts("Yes");
					op({1},n-m);
					puts("");
					return;
				}
			}
		}
		puts("No");
		return;
	}
	for(int i=m+1;i<=2*m;i++) b[i]=b[i-m];
	if(n<=50&&m<=50) for(int i=1;i<=n;i++) for(int j=1;j<=m+1;j++) if(check(i,j)) return;
	if(check(1,1)) return;
	if(check(1,2)) return;
	if(check(2,1)) return;
	puts("No"); return;
}
int main(){
#ifndef LCH
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
#endif
	int tc;
	scanf("%*d%d",&tc);
	while(tc--){
		solve();
	}
}