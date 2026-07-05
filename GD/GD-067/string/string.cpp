#include <bits/stdc++.h>
#define ull unsigned long long
using namespace std;
const int N=3003;
struct BITSET{
	ull f[47];
	bool test(int p) const { return (f[p>>6]>>(p&63))&1; }
	void set(int p){ f[p>>6]|=(1ull<<(p&63)); }
	void reset(int p){ f[p>>6]&=~(1ull<<(p&63)); }
	void reset(){ memset(f,0,sizeof(f)); }
	void chk_shift(const BITSET& oth,int k){
		int kd=k>>6,kex=k&63,kov=64-kex;
		for(int i=0;i<46-kd;i++){
			f[i+kd]|=(oth.f[i]<<kex);
			if(kex) f[i+kd+1]|=(oth.f[i]>>kov);
		}
		if(kd<=46) f[46]|=(oth.f[46-kd]<<kex);
		// for(int i=0;i<N-k;i++) if(oth.test(i)) set(i+k);
	}
};
int n,k;
char a[N];
int fail[N];
int nxt[N][2],cls[N][2];
bool isful[N][2];
int fin[N];
bool rough_check(int len){
	// printf("check %d\n",len);
	static int f[N][202][2][2];
	for(int i=0;i<=len;i++) for(int j=0;j<n;j++) for(int x:{0,1}) f[i][j][x][0]=1e9,f[i][j][x][1]=-1e9;
	f[0][0][0][0]=f[0][0][0][1]=0;
	for(int i=1;i<=len;i++){
		for(int j=0;j<n&&j<i;j++) for(int x:{0,1}) {
			for(int c:{0,1}){
				int val=cls[j][c]*(len-i+1)+fin[nxt[j][c]];
				int *pre=f[i-1][j][x],*cur=f[i][nxt[j][c]][x|isful[j][c]];
				cur[0]=min(cur[0],pre[0]+val);
				cur[1]=max(cur[1],pre[1]+val);
			}
		}
	}
	for(int j=0;j<n;j++) if(f[len][j][1][0]<=k&&k<=f[len][j][1][1]) return true;
	// puts("hai");
	return false;
}
bool check(int len){
	// printf("check %d\n",len);
	static BITSET f[N][202][2];
	memset(f,0,sizeof(f));
	f[0][0][0].set(0);
	for(int i=1;i<=len;i++){
		for(int j=0;j<n&&j<i;j++) for(int x:{0,1}) {
			for(int c:{0,1}){
				f[i][nxt[j][c]][x|isful[j][c]]
					.chk_shift(f[i-1][j][x],cls[j][c]*(len-i+1)+fin[nxt[j][c]]);
			}
			// for(int y=0;y<=k;y++){
			// 	if(f[i-1][j][x].test(y)){
			// 		printf("%d %d %d %d\n",i-1,j,x,y);
			// 	}
			// }
		}
	}
	int oj=-1,ox=0,oc;
	for(int j=0;j<n;j++) if(fin[j]<=k&&f[len][j][1].test(k)){
		oj=j; ox=1; oc=k;
		// printf("%d %d\n",len,j);
	}
	if(!ox) return false;
	static char ans[N];
	for(int i=len;i>=1;i--){
		// printf("%d: %d %d %d\n",i,oj,ox,oc);
		for(int j=0;j<n&&j<i;j++) for(int x:{0,1}) {
			for(int c:{0,1}){
				int val=cls[j][c]*(len-i+1)+fin[nxt[j][c]];
				if(nxt[j][c]==oj&&(x|isful[j][c])==ox&&val<=oc&&f[i-1][j][x].test(oc-val)){
					oj=j; ox=x; oc-=val; ans[i]=c+'0'; goto label_nxt;
				}
			}
		}
		assert(false);
		label_nxt:;
	}
	for(int i=1;i<=len;i++) putchar(ans[i]); puts("");
	return true;
}
void solve(){
	scanf("%d%d%s",&n,&k,a+1);
	for(int i=2,j=0;i<=n;i++){
		while(j&&a[j+1]!=a[i]) j=fail[j];
		if(a[j+1]==a[i]) j++;
		fail[i]=j;
	}
	for(int i=0;i<n;i++) for(int c:{0,1}){
		int j=i;
		while(j&&a[j+1]!=c+'0') j=fail[j];
		if(a[j+1]==c+'0') j++;
		isful[i][c]=false;
		if(j==n) isful[i][c]=true, j=fail[j];
		nxt[i][c]=j;
		int cnt=0;
		if(a[1]=='1'&&c==0) cnt++;
		for(int s=1;s<=i;s++) {
			bool ok=(c==0&&a[i-s+2]=='1');
			for(int t=0;t<=i-s&&ok;t++) if(a[1+t]!=a[s+t]) ok=false;
			if(ok) cnt++;
		}
		cls[i][c]=cnt;
		// printf("%d to %d: nxt=%d cnt=%d ful=%d\n",i,c,j,cnt,isful[i][c]);
	}
	for(int i=0;i<=n;i++){
		fin[i]=0;
		for(int s=1;s<=i;s++){
			bool ok=true;
			for(int t=0;ok&&t<=i-s;t++) if(a[1+t]!=a[s+t]) ok=false;
			if(ok) fin[i]++;
		}
		// printf("fin %d = %d\n",i,fin[i]);
	}
	if(accumulate(fin+1,fin+n,0)>k) {
		puts("Impossible");
		return;
	}
	// assert(check(6));
	for(int i=n;i<=k+n;i++){
		if(rough_check(i)&&check(i)){
			// printf("success %d\n",i);
			return;
		}
		// printf("fail %d\n",i);
	}
	puts("Impossible");
}
int main(){
#ifndef LCH
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
#endif
	int tc;
	scanf("%*d%d",&tc);
	while(tc--) solve();
}