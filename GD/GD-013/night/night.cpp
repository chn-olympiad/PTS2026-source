#include <bits/stdc++.h>
using namespace std;
int t,cid,n,m,a[255],b[255],s[255],f[255][255][255],g[255][255][255],h[255][255][255],dp[255][255][255];
int lst[255][3][255],nxt[255][3][255];
void sol1(){
	if(s[n]^b[1]) return cout<<"No\n",void();
	cout<<"Yes\n";
	for(int i=1;i<=n-m;i++) cout<<"1 ";
	cout<<'\n';
}
void sol2(){
	for(int i=0;i<(1<<n-m);i++){
		deque<int> dq;
		for(int j=1;j<=n;j++) dq.push_back(a[j]);
		for(int k=0;k<n-m;k++)
			if(i>>k&1){
				int x=dq.front();dq.pop_front();
				int y=dq.front();dq.pop_front();
				dq.push_back(x^y);
			}
			else{
				int x=dq.back();dq.pop_back();
				int y=dq.back();dq.pop_back();
				dq.push_front(x^y);
			}
		bool flg=1;
		for(int i=1;i<=m;i++){
			if(dq.front()!=b[i]){
				flg=0;
				break;
			}
			dq.pop_front();
		}
		if(flg){
			cout<<"Yes\n";
			for(int k=0;k<n-m;k++)
				cout<<2-(i>>k&1)<<' ';
			cout<<'\n';
			return ;
		}
	}
	cout<<"No\n";
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>cid>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i],s[i]=s[i-1]^a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(m==1){sol1();continue;}
		if(n<=16){sol2();continue;}
		for(int i=1;i<=n;i++){
			for(int j=1;j<=m;j++){
				for(int k=0;k<3;k++) nxt[i][k][j]=n+1;
				for(int k=i;k<=n;k++)
					if(s[k]==(b[j]^s[i-1])&&nxt[i][k%3][j]==n+1)
						nxt[i][k%3][j]=k;
			}
		}
		for(int i=1;i<=n;i++){
			for(int j=1;j<=m;j++){
				for(int k=0;k<3;k++) lst[i][k][j]=-1;
				for(int k=i;~k;k--)
					if(s[k]==(b[j]^s[i])&&lst[i][k%3][j]==-1)
						lst[i][k%3][j]=k;
			}
		}
		memset(f,-1,sizeof(f)),memset(g,-1,sizeof(g));
		memset(h,63,sizeof(h)),memset(dp,63,sizeof(dp));
		for(int i=0;i<=n+1;i++){
			g[i][0][m+1]=dp[i][0][m+1]=i;
			for(int j=1;j<=m+1;j++)
				f[i][j][j-1]=h[i][j][j-1]=i;
		}
		for(int i=1;i<=n;i++){
			for(int l=1;l<=m;l++)
				for(int r=l;r<=m&&r-l+1<=i;r++)
					if(lst[i][(i+2)%3][r]>=0)
						f[i][l][r]=f[lst[i][(i+2)%3][r]][l][r-1];
			for(int l=0;l<=m;l++)
				for(int r=l+1;r<=m+1;r++){
					if(!l) g[i][l][r]=f[i][r][m];
					else if(lst[i][(i+1)%3][l]>=0)
						g[i][l][r]=g[lst[i][(i+1)%3][l]][l-1][r];
				}
		}
		for(int i=1;i<=n;i++){
			for(int l=1;l<=m;l++)
				for(int r=l;r<=m&&r-l+1<=i;r++)
					if(nxt[i][i%3][l]<=n)
						h[i][l][r]=h[nxt[i][i%3][l]+1][l+1][r];
			for(int l=0;l<=m;l++)
				for(int r=l+1;r<=m+1;r++){
					if(r==m+1) dp[i][l][r]=h[i][1][l];
					else if(nxt[i][(i+1)%3][l]<=n)
						dp[i][l][r]=dp[nxt[i][(i+1)%3][l]+1][l][r+1];
				}
		}
		array<int,4> ans={0,0,0,0};
		for(int i=1;i<n&&!ans[0];i++){
			for(int x=1;x<=m;x++)
				for(int y=x-1;y<=m;y++){
					int v=h[i+1][x][y];
					if(v>n+1) continue;
//					cerr<<i<<' '<<x<<' '<<y<<' '<<v<<'\n';
					if(y<m){
						int v2=g[i][x-1][y+2];
						if(v2<0) continue;
						if(s[v2]^s[n]^s[v-1]^b[y+1]) continue;
						if(abs((n-v2+1)%3-(v)%3)!=1) continue;
						ans={i,x,y,0};
						break;
					}
					else{
						if(x==1) continue;
						int v2=f[i][2][x-1];
						if(v2<0) continue;
						if(s[v2]^s[n]^s[v-1]^b[1]) continue;
						if(abs((n-v2+1)%3-(v)%3)!=1) continue;
						ans={i,x,y,0};
					}
				}
			for(int x=1;x<=m;x++)
				for(int y=x-1;y<=m;y++){
					int v=f[i][x][y];
					if(v<0) continue;
//					i==2&&x==1&&y==1&&
					if(x>1){
						int v2=dp[i][x-2][y+1];
						if(v2>n+1) continue;
						if(s[v]^s[n]^s[v2-1]^b[x-1]) continue;
						if(abs((n-v2)%3-(v+1)%3)!=1) continue;
						ans={i,x,y,1};
						break;
					}
					else{
						if(y==m) continue;
						int v2=h[i][y+1][m-1];
						if(v2>n+1) continue;
						if(s[v]^s[n]^s[v2-1]^b[m]) continue;
						if(abs((n-v2)%3-(v+1)%3)!=1) continue;
						ans={i,x,y,1};
						break;
					}
				}
		}
//		cout<<"???\n";
		if(!ans[0]) cout<<"No\n";
		else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<"1 ";
			cout<<'\n';
		}
	}	
	return 0;
}
/*
0 1
7 2
3 3 5 6 1 2 8
11 3
*/
