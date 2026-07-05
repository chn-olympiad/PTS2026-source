#include<bits/stdc++.h>
using namespace std;
const int N=255;
int ct,T;
int n,m;
int a[N],b[N],q[N<<2],l,r;
inline void solve(){
	cin>>n>>m;
	for (int i=1;i<=n;i++) cin>>a[i];
	for (int i=1;i<=m;i++) cin>>b[i];
	if (m==1){
		int sum=0;
		for (int i=1;i<=n;i++) sum^=a[i];
		if (sum==b[1]){
			puts("Yes");
			for (int i=1;i<n;i++)
				putchar('1'),putchar(' ');
			putchar('\n');
		}else puts("No");
	}else{
		for (int i=0;i<(1<<(n-m));i++){
			l=(N<<1);r=(N<<1)+n-1;
			for (int j=l;j<=r;j++)
				q[j]=a[j-l+1];
			for (int j=1,x,y;j<=n-m;j++)
				if (i>>(j-1)&1){
					x=q[r--];y=q[r--];
					q[--l]=(x^y);
				}else{
					x=q[l++];y=q[l++];
					q[++r]=(x^y);
				}
			for (int j=l;j<=r;j++)
				if (q[j]!=b[j-l+1]) goto wa;
			puts("Yes");
			for (int j=1;j<=n-m;j++)
				cout<<(i>>(j-1)&1)+1<<' ';
			putchar('\n');
			return;
			wa:;
		}
		puts("No");
		return;
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>ct>>T;
	while (T--) solve();
	return 0;
}
