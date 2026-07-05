#include<bits/stdc++.h>
using namespace std;

bool st;
int c,t,n,m;
string s;
int num[205],pre[4005];
int temp[205],dp[4005][4005];
bool ed;
	
signed main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>c>>t;
	for(int i=1;i<=4000;i++) pre[i]=(i+1)*i/2;		
	while(t--) {
		cin>>n>>m>>s;
		for(int i=0;i<n;i++) num[i+1]=s[i]-'0';
		if(c<=3) {
			bool flag=0;
			for(int i=n;i<=15;i++) {
				for(int j=0;j<(1<<i);j++) {
					for(int k=0;k<i;k++) {
						if((j>>k)&1) temp[k]=1;
						else temp[k]=0;
					}
					bool x=0;
					for(int l=0;l+n-1<i;l++) {
						for(int y=l;y<=l+n-1;y++) {
							if(temp[y]!=num[y-l+1]) {break;}
							if(y==l+n-1) {x=1;} 
						}
						if(x) {break;}
					}
					if(!x) continue;
					int cnt=0;
					for(int l=0;l<i;l++) {
						for(int r=l;r<i;r++) {
							x=0;int z=1;
							for(int y=l;y<=min(l+n-1,r);y++) {
								if(temp[y]!=num[y-l+1]) z=0;
								if(temp[y]>num[y-l+1]) {x=1;break;}
								if(temp[y]<num[y-l+1]) {break;}
							}
							if(!x) {
								if(z&&(r-l+1)<n) cnt++;
								if(!z) cnt++;
							}
						}
					}
					if(cnt==m) {
						flag=1;
						for(int l=0;l<i;l++) cout<<temp[l];
						cout<<'\n';
					} 
					if(flag) break;
				}
				if(flag) break;
			}
			if(!flag) {cout<<"Impossible\n";}
		}else if(c<=6) {
			if(n*(n+1)/2-1>m) {cout<<"Impossible\n";continue;}
			memset(dp,0x3f,sizeof(dp));
			dp[pre[n]-1][0]=n;
			for(int i=pre[n]-1;i<=m;i++) {
				for(int j=1;j<n;j++) {
					if(i+pre[j]>m) break;
					dp[i+pre[j]][0]=min(dp[i][0]+1+j,dp[i+pre[j]][0]);
				}
				if(n!=1) for(int j=0;j<(m-pre[n]+1)/(n-1);j++) dp[i+n-1][j+1]=min(dp[i][j]+1,dp[i+n-1][j+1]);
			}int res=m+2*(m-pre[n]+1),id;
			if(n==1) id=0;
			else {
				for(int i=0;i<=(m-pre[n]+1)/(n-1);i++) {
					if(dp[m][i]<res) {
						id=i,res=dp[m][i];
					}
				}
			}
			for(int i=1;i<=id+n;i++) cout<<0;
			int last=m-id*(n-1)-pre[n]+1;
			while(last) {
				int x=upper_bound(pre+1,pre+n+1,last)-pre-1;
				cout<<1;
				for(int i=1;i<=x;i++) cout<<0;
				last-=pre[x];
			}
			cout<<'\n';
		}else {cout<<"Impossible\n";}
	}
	return 0;
}