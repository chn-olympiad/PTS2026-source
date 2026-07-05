#include<bits/stdc++.h>
#define int long long
using namespace std;
char a[100010];
int g[100010];
int pzq[100010];
int pzq1[100010];
signed main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int cjx,T;
	cin>>cjx>>T;
	for (int i=1;i<=100;i++) {
		g[i]=g[i-1]+i;
	}
	while (T--) {
		int n,k;
		cin>>n>>k;
		memset(pzq,0,sizeof(pzq));
		memset(pzq1,0,sizeof(pzq1));
		cin>>a+1;
		if (n*(n+1)/2-1>k||n==1&&a[1]=='0') {
			cout<<"Impossible"<<endl;
		}
		else if (n*(n+1)/2-1==k){
			cout<<a+1<<endl;
		}
		else {
			int y=(n-1)*(n-2)/2;
			k-=y;
			int num1=k/(n-1)+n-2;
			int num2=k/(n-1)-1+n-2;
			int cnt1=num1;
			int cnt2=num2;
			int lx1=k%(n-1);
			int lx2=k%(n-1)+n-1;
			while (lx1!=0) {
				for (int i=100;i>0;i--) {
					if (g[i]<=lx1) {
						pzq[i]+=lx1/g[i];
						lx1%=g[i];
						//cnt+=pzq[i]*i;
					}
				}
			}
			for (int i=1;i<=100;i++) {
				if (pzq[i]!=0) {
					num1+=pzq[i]*(i+1);
				}
			}
			//cout<<cnt;
			while (lx2!=0) {
				for (int i=100;i>0;i--) {
					if (g[i]<=lx2) {
						pzq1[i]+=lx2/g[i];
						lx2%=g[i];
						//cnt+=pzq[i]*i;
					}
				}
			}
			for (int i=1;i<=100;i++) {
				if (pzq1[i]!=0) {
					num2+=pzq1[i]*(i+1);
				}
			}
			if (num1>num2) {
				for (int i=1;i<=cnt2;i++) {
					cout<<"0";
				}
				for (int i=1;i<=100;i++) {
					for (int j=1;j<=pzq1[i];j++) {
						cout<<"1";
						for (int k=1;k<=i;k++) {
							cout<<"0";
						}
					}
				}
			}
			else {
				for (int i=1;i<=cnt1;i++) {
					cout<<"0";
				}
				for (int i=1;i<=100;i++) {
					for (int j=1;j<=pzq[i];j++) {
						cout<<"1";
						for (int k=1;k<=i;k++) {
							cout<<"0";
						}
					}
				}
			}
		}
	} 
	return 0;
} 

