#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e4,P=998244353;
int C,T;
int n,k;
string s;
int f[N],tp[N],wt[N];
int A;
int ck(int len,int x) {
	int cnt;
	for(int il=1;il<=len;il++) {
		for(int ir=il;ir<=len;ir++) {
			int L=ir-il+1,X=x;
			X-=((X>>(len-il+1))<<(len-il+1));
			X>>=len-ir;
			if(L<n) {
				X<<=n-L;
				if(X<=A) cnt++;
			}
			if(L>=n) {
				X>>=L-n;
				if(X<A) cnt++;
			}
		}
	}
	return cnt;
}
void pr(int len,int x) {
	for(int i=len-1;i>=0;i--) {
		if((x&(1<<i))==0) cout << '0';
		else cout << '1';
	}
	cout << '\n';
}
signed main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio();
	cin.tie(0);
	cout.tie(0);
	cin >> C >> T;
	while(T--) {
		memset(f,-1,sizeof(f));
		cin >> n >> k;
		cin >> s;
		if(C>=4&&C<=6) {
			k-=n*(n+1)/2-1;
			if(k<0||n==1) cout << "Impossible\n";
			else {
				for(int i=0;i<=k;i+=n-1) {
					f[i]=i/(n-1);
					tp[i]=0;
					wt[i]=n-1;
				}
				for(int i=1;i<=n-2;i++) {
					int w=i*(i+1)/2,v=i+1;
					for(int j=w;j<=k;j++) {
						if(f[j-w]!=-1&&(f[j]==-1||f[j]>f[j-w]+v)) {
							f[j]=f[j-w]+v;
							tp[j]=i;
							wt[j]=w;
						}
					}
				}
				int cnt=0;
				while(k>0) {
					if(tp[k]==0) cnt++;
					else {
						for(int i=1;i<=tp[k];i++) {
							cout << '0';
						}
						cout << '1';
					}
					k-=wt[k];
				}
				for(int i=1;i<=n+cnt;i++) {
					cout << '0';
				}
				cout << '\n';
			}
		}
		else if(C>=1&&C<=3) {
			A=0;
			for(int i=0;i<s.size();i++) {
				A=A*2+s[i]-48;
			}
			int flag=0;
			for(int l=n;l<=15;l++) {
				if(flag) break;
				for(int ps=0;n+ps<=l;ps++) {
					if(flag) break;
					int ll=ps,lr=l-n-ps;
					for(int i1=0;i1<(1<<ll);i1++) {
						if(flag) break;
						for(int i2=0;i2<(1<<lr);i2++) {
							if(flag) break;
							if(ck(l,(((i1<<n)+A)<<lr)+i2)==k) {
								pr(l,(((i1<<n)+A)<<lr)+i2);
								flag=1;
							}
						}
					}
				}
			}
			if(flag==0) cout << "Impossible\n";
		}
		else {
			cout << "Impossible\n";
		}
	}
	return 0;
}