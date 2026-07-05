#include <bits/stdc++.h>
#define int long long
using namespace std;
inline void chkmin(int &x,int y){
	if(y<x) x=y;
}
namespace SolSmall{
	int n,m,a[25],b[25],X;
	int val[65],l,r;
	void solve(){
		cin>>n>>m; X=0;
		for(int i=1;i<=n;i++) cin>>a[i],X^=a[i];
		for(int i=1;i<=m;i++) cin>>b[i],X^=b[i];
		if(X!=0){
			cout<<"No\n";
			return ;
		}
		for(int i=0;i<(1<<(n-m));i++){
			l=20,r=20+n-1;
			for(int j=l;j<=r;j++) val[j]=a[j-l+1];
			for(int j=0;j<n-m;j++){
				if((i>>j)&1){
					val[l-1]=val[r]^val[r-1];
					l--,r-=2;
				}
				else{
					val[r+1]=val[l]^val[l+1];
					r++,l+=2;
				}
			}
			bool ok=1;
			for(int j=l;j<=r;j++) ok&=(val[j]==b[j-l+1]);
			if(ok){
				cout<<"Yes\n";
				if(n==m) cout<<"\n";
				for(int j=0;j<n-m;j++) cout<<((i>>j)&1)+1<<" \n"[j==(n-m-1)];
				return ;
			}
		}
		cout<<"No\n";
	}
}
namespace SolBig{
	int iddd=0;
	int n,m,a[255],b[255],X;
	int getnxt[255][255][3];
	int dp[255][3],frm[255][3];
	pair<int,int> seg[255];
	int fr1[255][255],fr2[255][255];
	void init(){
		{
			queue<pair<int,int>> q;
			fr1[1][0]=-1; q.push({1,0});
			while(!q.empty()){
				auto f=q.front(); q.pop();
				if(f.first){
					pair<int,int> df={f.first-1,f.second+2};
					if(f.second>250) continue;
					if(!fr1[df.first][df.second]){
						fr1[df.first][df.second]=2;
						q.push(df);
					}
				}
				if(f.second){
					pair<int,int> df={f.first+2,f.second-1};
					if(f.first>250) continue;
					if(!fr1[df.first][df.second]){
						fr1[df.first][df.second]=1;
						q.push(df);
					}
				}
			}
		}
		{
			queue<pair<int,int>> q;
			fr2[0][1]=-1; q.push({0,1});
			while(!q.empty()){
				auto f=q.front(); q.pop();
				if(f.first){
					pair<int,int> df={f.first-1,f.second+2};
					if(f.second>250) continue;
					if(!fr2[df.first][df.second]){
						fr2[df.first][df.second]=2;
						q.push(df);
					}
				}
				if(f.second){
					pair<int,int> df={f.first+2,f.second-1};
					if(f.first>250) continue;
					if(!fr2[df.first][df.second]){
						fr2[df.first][df.second]=1;
						q.push(df);
					}
				}
			}
		}
	}
	vector<int> ret;
	void operate(int szl,int szr,int tl,int tr,int tp){
		if(tp==1){
			while(szl!=tl||szr!=tr){
				ret.push_back(fr1[szl][szr]);
				if(fr1[szl][szr]==1) szl-=2,szr++;
				else szr-=2,szl++;
			}
		}
		else{
			while(szl!=tl||szr!=tr){
				ret.push_back(fr2[szl][szr]);
				if(fr2[szl][szr]==1) szl-=2,szr++;
				else szr-=2,szl++;
			}
		}
	}
	void solve(){
		ret.clear();
		// iddd++;
		// cerr<<iddd<<"\n";
		cin>>n>>m; X=0;
		for(int i=1;i<=n;i++) cin>>a[i],X^=a[i]; a[n+1]=a[n+2]=-1;
		for(int i=1;i<=m;i++) cin>>b[i],X^=b[i];
		// if(iddd==160){
		// 	cerr<<n<<" "<<m<<"\n";
		// 	for(int i=1;i<=n;i++) cerr<<a[i]<<" \n"[i==n];
		// 	for(int i=1;i<=m;i++) cerr<<b[i]<<" \n"[i==m];
		// }
		if(X!=0){
			cout<<"No\n";
			return ;
		}
		for(int i=1;i<=m;i++){
			for(int j=1;j<=n;j++){
				getnxt[i][j][0]=getnxt[i][j][1]=getnxt[i][j][2]=n+1;
				int nX=a[j],len=1;
				for(int k=j+1;k<=n;k++){
					nX^=a[k]; len++; if(len==3) len=0;
					if(len==1&&getnxt[i][j][1]==n+1&&nX==b[i]) getnxt[i][j][1]=k;
					if(len==2&&getnxt[i][j][2]==n+1&&nX==b[i]) getnxt[i][j][2]=k;
					if(getnxt[i][j][1]!=n+1&&getnxt[i][j][2]!=n+1) break;
				}
				if(a[j]==b[i]) getnxt[i][j][0]=j;
				// cout<<getnxt[i][j][0]<<" "<<getnxt[i][j][1]<<" "<<getnxt[i][j][2]<<"  ";
			}
			// cout<<"\n";
			getnxt[i][n+1][0]=getnxt[i][n+1][1]=getnxt[i][n+1][2]=n+1;
			getnxt[i][n+2][0]=getnxt[i][n+2][1]=getnxt[i][n+2][2]=n+1;
		}
		bool fd=0;
		int si=0,sj=0,stp=0,sd=0;
		for(int i=1;i<=m;i++){
			{
				int tot=((m-i)*1+(i-1)*2)%3;
				int lft=(n-tot+3)%3;
				int fr=(lft+1)*2%3;
				for(int j=fr;j<=n;j+=3){
					for(int k=i+1;k<=m;k++) dp[k][0]=dp[k][1]=dp[k][2]=n+1;
					dp[i][0]=dp[i][1]=dp[i][2]=j;
					for(int k=i+1;k<=m;k++){
						dp[k][0]=getnxt[k][dp[k-1][0]+1][1];
						if(dp[k-1][0]<=n&&a[dp[k-1][0]+1]==b[k]){
							int ia=dp[k-1][0]+1,ib=k;
							while(ia+1<=n&&ib+1<=m&&a[ia+1]==b[ib+1]) ia++,ib++;
							dp[ib][1]=min(dp[ib][1],ia);
						}
						// cout<<dp[k-1][0]<<" "<<dp[k-1][1]<<" "<<dp[k-1][2]<<"\n";
						dp[k][1]=min({dp[k][1],getnxt[k][dp[k-1][0]+1][0],getnxt[k][dp[k-1][1]+1][0]});
						dp[k][2]=min({dp[k][2],getnxt[k][dp[k-1][1]+1][1],getnxt[k][dp[k-1][2]+1][1]});
					}
					int now=min({dp[m][0],dp[m][1],dp[m][2]});
					for(int k=1;k<i;k++) now=getnxt[k][now+1][2];
					if(j==1){
						if(now<n){
							fd=1; si=i,sj=j,stp=0; sd=1;
							break;
						}
						else{
							for(int k=i+1;k<=m;k++) dp[k][0]=dp[k][1]=dp[k][2]=n+1;
							dp[i][0]=n+1,dp[i][1]=dp[i][2]=j;
							for(int k=i+1;k<=m;k++){
								dp[k][0]=getnxt[k][dp[k-1][0]+1][1];
								if(dp[k-1][0]<=n&&a[dp[k-1][0]+1]==b[k]){
									int ia=dp[k-1][0]+1,ib=k;
									while(ia+1<=n&&ib+1<=m&&a[ia+1]==b[ib+1]) ia++,ib++;
									dp[ib][1]=min(dp[ib][1],ia);
								}
								dp[k][1]=min({dp[k][1],getnxt[k][dp[k-1][0]+1][0],getnxt[k][dp[k-1][1]+1][0]});
								dp[k][2]=min({dp[k][2],getnxt[k][dp[k-1][1]+1][1],getnxt[k][dp[k-1][2]+1][1]});
								// cout<<dp[k][0]<<" "<<dp[k][1]<<" "<<dp[k][2]<<"\n";
							}
							int now=min({dp[m][0],dp[m][1],dp[m][2]});
							for(int k=1;k<i;k++) now=getnxt[k][now+1][2];
							if(now<=n){
								fd=1; si=i,sj=j,stp=1; sd=1;
								break;
							}
						}
						continue;
					}
					if(j==0&&now==n) continue;
					if(now!=n+1){
						fd=1; //cout<<i<<" "<<j<<" ";
						si=i,sj=j; sd=1;
						break;
					}
				}
			}
			if(fd==1) break;
			{
				int tot=((m-i)*2+(i-1)*1)%3;
				int lft=(n-tot+3)%3;
				int fr=(lft+2)*2%3;
				for(int j=fr;j<=n;j+=3){
					int now=j;
					for(int k=i+1;k<=m;k++) now=getnxt[k][now+1][2];
					for(int k=1;k<i;k++) dp[k][0]=dp[k][1]=dp[k][2]=n+1;
					dp[0][0]=dp[0][1]=dp[0][2]=now;
					for(int k=1;k<i;k++){
						dp[k][0]=getnxt[k][dp[k-1][0]+1][1];
						if(dp[k-1][0]<=n&&a[dp[k-1][0]+1]==b[k]){
							int ia=dp[k-1][0]+1,ib=k;
							while(ia+1<=n&&ib+1<i&&a[ia+1]==b[ib+1]) ia++,ib++;
							dp[ib][1]=min(dp[ib][1],ia);
						}
						dp[k][1]=min({dp[k][1],getnxt[k][dp[k-1][0]+1][0],getnxt[k][dp[k-1][1]+1][0]});
						dp[k][2]=min({dp[k][2],getnxt[k][dp[k-1][1]+1][1],getnxt[k][dp[k-1][2]+1][1]});
					}
					if(j==0){
						if(min(dp[i-1][0],dp[i-1][1])<=n-1||dp[i-1][2]<=n-2){
							si=i,sj=j; sd=2;
							fd=1; //cout<<now<<" "<<i<<" "<<j<<" ";
							break;
						}
						continue;
					}
					now=min({dp[i-1][0],dp[i-1][1],dp[i-1][2]});
					if(now!=n+1){
						si=i,sj=j; sd=2;
						fd=1; //cout<<now<<" "<<i<<" "<<j<<" ";
						break;
					}
				}
			}
			if(fd==1) break;
		}
		if(fd){
			// cout<<si<<" "<<sj<<" "<<stp<<" "<<sd<<"\n";
			cout<<"Yes\n"; int i=si,j=sj;
			if(sd==1){
				seg[i]={-1,-1};
				if(stp==0){
					for(int k=i+1;k<=m;k++) dp[k][0]=dp[k][1]=dp[k][2]=n+1,frm[k][0]=frm[k][1]=frm[k][2]=-1;
					dp[i][0]=dp[i][1]=dp[i][2]=j;
					for(int k=i+1;k<=m;k++){
						dp[k][0]=getnxt[k][dp[k-1][0]+1][1]; frm[k][0]=0;
						if(dp[k-1][0]<=n&&a[dp[k-1][0]+1]==b[k]){
							int ia=dp[k-1][0]+1,ib=k;
							while(ia+1<=n&&ib+1<=m&&a[ia+1]==b[ib+1]) ia++,ib++;
							if(ia<dp[ib][1]) dp[ib][1]=ia,frm[ib][1]=-k;
						}
						// cout<<dp[k-1][0]<<" "<<dp[k-1][1]<<" "<<dp[k-1][2]<<"\n";
						if(getnxt[k][dp[k-1][0]+1][0]<dp[k][1]) dp[k][1]=getnxt[k][dp[k-1][0]+1][0],frm[k][1]=0;
						if(getnxt[k][dp[k-1][1]+1][0]<dp[k][1]) dp[k][1]=getnxt[k][dp[k-1][1]+1][0],frm[k][1]=1;
						if(getnxt[k][dp[k-1][1]+1][1]<dp[k][2]) dp[k][2]=getnxt[k][dp[k-1][1]+1][1],frm[k][2]=1;
						if(getnxt[k][dp[k-1][2]+1][1]<dp[k][2]) dp[k][2]=getnxt[k][dp[k-1][2]+1][1],frm[k][2]=2;
					}
					int now=min({dp[m][0],dp[m][1],dp[m][2]}),sel=0;
					if(dp[m][0]==now) sel=0;
					if(dp[m][1]==now) sel=1;
					if(dp[m][2]==now) sel=2;
					for(int k=m;k>i;k--){
						if(frm[k][sel]>=0){
							seg[k]={dp[k-1][frm[k][sel]]+1,dp[k][sel]};
							sel=frm[k][sel];
						}
						else{
							int t=-frm[k][sel];
							for(int tk=t;tk<=k;tk++) seg[tk]={1,1};
							k=t; sel=0;
						}
					}
					for(int k=1;k<i;k++){
						seg[k]={now+1,getnxt[k][now+1][2]};
						now=getnxt[k][now+1][2];
					}
					int sl=i,sr=m+1;
					operate(j,n-now,0,2,1);
					for(int k=i+1;k<=m;k++){
						if(seg[k].first==seg[k].second) break; sl++;
						operate(seg[k].second-seg[k].first+1,0,0,2,1);
					}
					for(int k=sl;k>=i;k--) ret.push_back(2);
					for(int k=i-1;k>=1;k--) operate(0,seg[k].second-seg[k].first+1,1,0,1);
					for(int k=m;k>sl;k--){
						if(seg[k].first==seg[k].second) break; sr--;
						operate(0,seg[k].second-seg[k].first+1,2,0,2);
					}
					for(int k=sr;k<=m;k++) ret.push_back(1);
				}
				else{
					for(int k=i+1;k<=m;k++) dp[k][0]=dp[k][1]=dp[k][2]=n+1,frm[k][0]=frm[k][1]=frm[k][2]=-1;
					dp[i][0]=n+1,dp[i][1]=dp[i][2]=j;
					for(int k=i+1;k<=m;k++){
						dp[k][0]=getnxt[k][dp[k-1][0]+1][1]; frm[k][0]=0;
						if(dp[k-1][0]<=n&&a[dp[k-1][0]+1]==b[k]){
							int ia=dp[k-1][0]+1,ib=k;
							while(ia+1<=n&&ib+1<=m&&a[ia+1]==b[ib+1]) ia++,ib++;
							if(ia<dp[ib][1]) dp[ib][1]=ia,frm[ib][1]=-k;
						}
						if(getnxt[k][dp[k-1][0]+1][0]<dp[k][1]) dp[k][1]=getnxt[k][dp[k-1][0]+1][0],frm[k][1]=0;
						if(getnxt[k][dp[k-1][1]+1][0]<dp[k][1]) dp[k][1]=getnxt[k][dp[k-1][1]+1][0],frm[k][1]=1;
						if(getnxt[k][dp[k-1][1]+1][1]<dp[k][2]) dp[k][2]=getnxt[k][dp[k-1][1]+1][1],frm[k][2]=1;
						if(getnxt[k][dp[k-1][2]+1][1]<dp[k][2]) dp[k][2]=getnxt[k][dp[k-1][2]+1][1],frm[k][2]=2;
						// cout<<dp[k][0]<<" "<<dp[k][1]<<" "<<dp[k][2]<<"\n";
					}
					int now=min({dp[m][0],dp[m][1],dp[m][2]}),sel=0;
					if(dp[m][0]==now) sel=0;
					if(dp[m][1]==now) sel=1;
					if(dp[m][2]==now) sel=2;
					for(int k=m;k>i;k--){
						if(frm[k][sel]>=0){
							seg[k]={dp[k-1][frm[k][sel]]+1,dp[k][sel]};
							sel=frm[k][sel];
						}
						else{
							int t=-frm[k][sel];
							for(int tk=t;tk<=k;tk++) seg[tk]={1,1};
							k=t; sel=0;
						}
					}
					for(int k=1;k<i;k++){
						seg[k]={now+1,getnxt[k][now+1][2]};
						now=getnxt[k][now+1][2];
					}
					int sl=i,sr=m+1;
					operate(j,n-now,1,0,1);
					for(int k=i-1;k>=1;k--) operate(0,seg[k].second-seg[k].first+1,1,0,1);
					for(int k=m;k>sl;k--){
						if(seg[k].first==seg[k].second) break; sr--;
						operate(0,seg[k].second-seg[k].first+1,2,0,2);
					}
					for(int k=sr;k<=m;k++) ret.push_back(1);
				}
			}
			else{
				seg[i]={-1,-1};
				int now=j;
				for(int k=i+1;k<=m;k++){
					seg[k]={now+1,getnxt[k][now+1][2]};
					now=getnxt[k][now+1][2];
				}
				for(int k=1;k<i;k++) dp[k][0]=dp[k][1]=dp[k][2]=n+1;
				dp[0][0]=dp[0][1]=dp[0][2]=now;
				for(int k=1;k<i;k++){
					dp[k][0]=getnxt[k][dp[k-1][0]+1][1]; frm[k][0]=0;
					if(dp[k-1][0]<=n&&a[dp[k-1][0]+1]==b[k]){
						int ia=dp[k-1][0]+1,ib=k;
						while(ia+1<=n&&ib+1<i&&a[ia+1]==b[ib+1]) ia++,ib++;
						if(ia<dp[ib][1]) dp[ib][1]=ia,frm[ib][1]=-k;
					}
					if(getnxt[k][dp[k-1][0]+1][0]<dp[k][1]) dp[k][1]=getnxt[k][dp[k-1][0]+1][0],frm[k][1]=0;
					if(getnxt[k][dp[k-1][1]+1][0]<dp[k][1]) dp[k][1]=getnxt[k][dp[k-1][1]+1][0],frm[k][1]=1;
					if(getnxt[k][dp[k-1][1]+1][1]<dp[k][2]) dp[k][2]=getnxt[k][dp[k-1][1]+1][1],frm[k][2]=1;
					if(getnxt[k][dp[k-1][2]+1][1]<dp[k][2]) dp[k][2]=getnxt[k][dp[k-1][2]+1][1],frm[k][2]=2;
					// cout<<dp[k][0]<<" "<<dp[k][1]<<" "<<dp[k][2]<<"\n";
				}
				int sel=-1;
				if(dp[i-1][0]<=n-1) now=dp[i-1][0],sel=0;
				else if(dp[i-1][1]<=n-1) now=dp[i-1][1],sel=1;
				else now=dp[i-1][2],sel=2; //cout<<now<<" "<<sel<<"\n";
				for(int k=i-1;k>=1;k--){
					if(frm[k][sel]>=0){
						seg[k]={dp[k-1][frm[k][sel]]+1,dp[k][sel]};
						sel=frm[k][sel];
					}
					else{
						int t=-frm[k][sel];
						for(int tk=t;tk<=k;tk++) seg[tk]={1,1};
						k=t; sel=0;
					}
				}
				// for(int k=1;k<=m;k++) cout<<seg[k].first<<" "<<seg[k].second<<"  "; cout<<"\n";
				int sl=0,sr=i;
				if(now!=(n-1)||j!=0){
					operate(j,n-now,2,0,2);
					for(int k=i-1;k>=1;k--){
						if(seg[k].first==seg[k].second) break; sr--;
						operate(0,seg[k].second-seg[k].first+1,2,0,2);
					}
					for(int k=sr;k<=i;k++) ret.push_back(1);
				}
				for(int k=i+1;k<=m;k++) operate(seg[k].second-seg[k].first+1,0,0,1,2);
				for(int k=1;k<sr;k++){
					if(seg[k].first==seg[k].second) break; sl++;
					operate(seg[k].second-seg[k].first+1,0,0,2,1);
				}
				for(int k=sl;k>=1;k--) ret.push_back(2);
			}
			for(int k=0;k<ret.size();k++) cout<<ret[k]<<" \n"[k==(ret.size()-1)];
			if(ret.size()==0) cout<<"\n";
		}
		else{
			cout<<"No\n";
		}
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	SolBig::init();
	int cid,t; cin>>cid>>t;
	while(t--){
		if(cid<=2) SolSmall::solve();
		else SolBig::solve();
	}
	return 0;
}