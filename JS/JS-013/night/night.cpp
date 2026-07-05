#include<bits/stdc++.h>
using namespace std;
int ok[255][255], sum[255], T, tc, n, m, a[255], b[255], dp[255][255][3], c[255];
pair<int,int> las[255][255][3];
int chk(int l, int r, int p){
	int L=l+p, R=r+p;
	if(R<=n)return ok[r-l+1][0];
	if(L>n){
		return ok[0][r-l+1];
	}
	return ok[n-L+1][R-n];
}
vector <pair<int,int> > V;
vector <int> ans;
void dfs(int x, int y, int z){
	if(!x)return;
	// assert(dp[x][y][z]);
	int t=las[x][y][z].first, p=las[x][y][z].second;
	V.push_back({t+1,y});
	dfs(x-1,t,p);
}
void chg(int l, int r, int tp, int p){
	// cout<<l<<' '<<r<<' '<<tp<<' '<<p<<'\n';
	if(!tp){
		int L=l+p, R=r+p, t1, t2;
		if(R<=n)t1=r-l+1, t2=0;
		else t1=n-L+1, t2=R-n;
		// int t1=r-l+1, t2=0;
		while(t1+t2>2){
			while(t1>1)ans.push_back(2), t1-=2, t2++;
			while(t2>2)ans.push_back(1), t1++, t2-=2;
		}
		// assert(t2==2&&t1==0);
	}
	if(tp==1){
		int t1=0, t2=r-l+1;
		while(t1+t2>1){
			while(t1>1)ans.push_back(2), t1-=2, t2++;
			while(t2>1)ans.push_back(1), t1++, t2-=2;
		}
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ok[0][1]=2,ok[1][0]=1;
	for(int s=0; s<=250; s++)for(int i=0; i<=s; i++){
		int j=s-i;
		if(i>=2)ok[i][j]|=ok[i-2][j+1];
		if(j>=2)ok[i][j]|=ok[i+1][j-2];
	}
	cin>>tc>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1; i<=n; i++)cin>>a[i];
		for(int i=1; i<=m; i++)cin>>b[i];
		for(int p=0; p<=n; p++){
			for(int i=p+1; i<=n; i++)c[i-p]=a[i];
			for(int i=1; i<=p; i++)c[i+n-p]=a[i];
			for(int i=1; i<=n; i++)sum[i]=sum[i-1]^c[i];
			if(tc==10||tc==11||tc==15||tc==16){
				if(c[1]!=1)continue;
			}
			memset(dp,0,sizeof dp);
			dp[0][0][0]=1;
			for(int i=1; i<=m; i++){  
				for(int j=1; j<=n; j++){
					for(int k=0; k<j; k++)if((sum[j]^sum[k])==b[i]&&chk(k+1,j,p)==1){
						// cout<<k<<' '<<j<<' '<<dp[i-1][k][0]<<' '<<dp[i-1][k][1]<<'\n';
						if(k+1==j){
							dp[i][j][1]|=dp[i-1][k][0]|dp[i-1][k][1];
							if(dp[i-1][k][0])las[i][j][1]={k,0};
							if(dp[i-1][k][1])las[i][j][1]={k,1};
						}
						else{
							dp[i][j][0]|=dp[i-1][k][0],dp[i][j][2]|=dp[i-1][k][1]|dp[i-1][k][2];
							if(dp[i-1][k][0])las[i][j][0]={k,0};
							if(dp[i-1][k][1])las[i][j][2]={k,1};
							if(dp[i-1][k][2])las[i][j][2]={k,2};
						}
					}
				}
			}
			if(dp[m][n][0]||dp[m][n][1]||dp[m][n][2]){
				cout<<"Yes\n";
				V.clear();ans.clear();
				int tp=(dp[m][n][0]?0:(dp[m][n][1]?1:2));
				dfs(m,n,tp);
				// cout<<p<<'\n';
				// for(auto y:V)cout<<y.first<<' '<<y.second<<'\n';
				int tmp=n-p, tot=0, flg=0;
				for(auto y:V){
					int l=y.first, r=y.second;
					if(l==r){
						flg=1;
						break;
					}
					if(l+p<=n){
						tot++;
						chg(l,r,0,p);
					}
				}
				for(int i=1; i<=tot; i++)ans.push_back(1);
				reverse(V.begin(),V.end());
				int t=0;
				// for(auto y:V){
					// assert((sum[y.second]^sum[y.first-1])==b[++t]);
				// }
				for(auto y:V){
					int l=y.first, r=y.second;
					if(l+p>n){
						chg(l,r,1,p);
					}
				}
				if(flg){
					for(auto y:V){
						int l=y.first, r=y.second;
						if(l==r)break;
						if(l+p<=n){
							chg(l,r,1,p);
						}
					}
				}
				for(auto y:ans)cout<<y<<' ';
				cout<<'\n';
				goto end;
			}
		}
		// cout<<"No\n";
		// continue;
		reverse(a+1,a+1+n);
		reverse(b+1,b+1+m);
		for(int p=0; p<=n; p++){
			for(int i=p+1; i<=n; i++)c[i-p]=a[i];
			for(int i=1; i<=p; i++)c[i+n-p]=a[i];
			for(int i=1; i<=n; i++)sum[i]=sum[i-1]^c[i];
			if(tc==10||tc==11||tc==15||tc==16){
				if(c[1]!=1)continue;
			}
			memset(dp,0,sizeof dp);
			dp[0][0][0]=1;
			for(int i=1; i<=m; i++){  
				for(int j=1; j<=n; j++){
					for(int k=0; k<j; k++)if((sum[j]^sum[k])==b[i]&&chk(k+1,j,p)==1){
						// cout<<k<<' '<<j<<' '<<dp[i-1][k][0]<<' '<<dp[i-1][k][1]<<'\n';
						if(k+1==j){
							dp[i][j][1]|=dp[i-1][k][0]|dp[i-1][k][1];
							if(dp[i-1][k][0])las[i][j][1]={k,0};
							if(dp[i-1][k][1])las[i][j][1]={k,1};
						}
						else{
							dp[i][j][0]|=dp[i-1][k][0],dp[i][j][2]|=dp[i-1][k][1]|dp[i-1][k][2];
							if(dp[i-1][k][0])las[i][j][0]={k,0};
							if(dp[i-1][k][1])las[i][j][2]={k,1};
							if(dp[i-1][k][2])las[i][j][2]={k,2};
						}
					}
				}
			}
			if(dp[m][n][0]||dp[m][n][1]||dp[m][n][2]){
				cout<<"Yes\n";
				V.clear();ans.clear();
				int tp=(dp[m][n][0]?0:(dp[m][n][1]?1:2));
				dfs(m,n,tp);
				// cout<<p<<'\n';
				// for(auto y:V)cout<<y.first<<' '<<y.second<<'\n';
				int tmp=n-p, tot=0, flg=0;
				for(auto y:V){
					int l=y.first, r=y.second;
					if(l==r){
						flg=1;
						break;
					}
					if(l+p<=n){
						tot++;
						chg(l,r,0,p);
					}
				}
				for(int i=1; i<=tot; i++)ans.push_back(1);
				reverse(V.begin(),V.end());
				for(auto y:V){
					int l=y.first, r=y.second;
					if(l+p>n){
						chg(l,r,1,p);
					}
				}
				if(flg){
					for(auto y:V){
						int l=y.first, r=y.second;
						if(l==r)break;
						if(l+p<=n){
							chg(l,r,1,p);
						}
					}
				}
				for(auto y:ans)cout<<y%2+1<<' ';
				cout<<'\n';
				goto end;
			}
		}
		cout<<"No\n";
		end:;
	}
	return 0;
}