#include<bits/stdc++.h>
#define int long long
using namespace std;
int a[100010];
int b[100010];
int yu[100010];
int ss[1000010];
int k[1000010];
int ans[1000010];
int head,tail;
int n,m;
int tag;
int hh;
void dfs(int u) {
	if (hh==1) {
		return;
	}
	if (u>n-m) {
		tag=0;
		for (int i=1;i<=n;i++) {
			k[i]=ss[i];
			//cout<<k[i]<<" ";
		}
		tail=n;
		for (int i=1;i<u;i++) {
			//cout<<yu[i]<<" ";
			if (yu[i]==1) {
				int h=k[1],g=k[2];
				for (int j=1;j<=tail-2;j++) {
					k[j]=k[j+2];
				}
				tail--;
				k[tail]=h^g;
			}
			else {
				int h=k[tail],g=k[tail-1];
				tail--;
				for (int j=tail;j>1;j--) {
					k[j]=k[j-1];
				}
				k[1]=h^g;
			}
		}
		for (int i=1;i<=m;i++) {
			//cout<<k[i]<<" ";
			if (k[i]!=b[i]) {
				tag=1;
			}
		}
		if (tag==1) {
			//cout<<"No"<<endl;
			return;
		}
		else {
			//cout<<"Yes"<<endl;
			hh=1;
			for (int i=1;i<u;i++) {
				ans[i]=yu[i];
				//cout<<k[i]<<" ";
			}
			//cout<<endl;
			return;
		}
		//return;
	}
	yu[u]=1;
	dfs(u+1);
	yu[u]=2;
	dfs(u+1);
	return;
}
signed main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int cjx,t;
	cin>>cjx>>t;
	while (t--) {
		hh=0;
		memset(ans,0,sizeof(ans));
		memset(ss,0,sizeof(ss));
		memset(yu,0,sizeof(yu));
		memset(k,0,sizeof(k));
		cin>>n>>m;
		head=1;
		tail=0;
		tag=0;
		for (int i=1;i<=n;i++) {
			cin>>a[i];
			tail++;
			ss[tail]=a[i];
		}
		int hg=0;
		for (int i=1;i<=m;i++) {
			cin>>b[i];
			if (a[i]!=b[i]) {
				hg=1;
			}
		}
		if (hg==0&&n==m) {
			cout<<"Yes"<<endl;
		}
		else if (m==1) {
			int num=a[1],numm=b[1];
			for (int i=2;i<=n;i++) {
				num^=a[i];
			}
			for (int i=2;i<=m;i++) {
				numm^=b[i];
			}
			if (num==numm) {
				cout<<"Yes"<<endl;
				for (int i=1;i<=n-m;i++) {
					cout<<"1"<<" ";
				}
				cout<<endl;
			}
			else cout<<"No"<<endl;
		}
		else {
			dfs(1);
			if (ans[1]==0) {
				cout<<"No"<<endl;
			}
			else {
				cout<<"Yes"<<endl;
				for (int i=1;i<=n-m;i++) {
					cout<<ans[i]<<" ";
				}
				cout<<endl;
			}
		}
	}
	return 0;
}
