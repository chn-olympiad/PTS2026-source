#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return x*f;
}
bool mbs;
const int maxn=220;
const int maxm=3020;
int T,n,K,c;
char s[maxn];
namespace subtask1{
	char t[maxn],rec[maxn];
	int ans;
	inline void chk(int len){
		int res=0,flag=0;
		for(int i=1;i<=len;i++){
			for(int j=i;j<=len;j++){
				int h=0;
				for(int k=i;k<=j;k++){
					if(s[k-i+1]>t[k]){h=1;break;}
					if(s[k-i+1]<t[k]){h=0;break;}
				}
				res+=h;
				if(j-i+1<n){
					h=1;
					for(int k=i;k<=j;k++) if(s[k-i+1]!=t[k]){h=0;break;}
					res+=h;
//					if(h) cout<<i<<' '<<j<<'\n';
				}
				if(j-i+1!=n) continue;
				h=1;
				for(int k=i;k<=j;k++){
					if(s[k-i+1]!=t[k]){h=0;break;}
				}
				flag|=h;
			}
		}
		if(ans<=len||res!=K||!flag) return;
		ans=len;
		for(int i=1;i<=ans;i++) rec[i]=t[i];
	}
	void dfs(int now){
		if(now>ans||now>15) return;
		chk(now);
//		if(now==1) cout<<now<<' '<<val<<' '<<flag<<'\n';
		t[now+1]='0';
		dfs(now+1);
		t[now+1]='1';
		dfs(now+1);
	}
	inline void run(){
		ans=INT_MAX,s[n+1]='/';
//		t[1]='0',t[2]='0',t[3]='1',t[4]='0';
//		chk(4);
		dfs(0);
		if(ans!=INT_MAX){
//			cout<<ans<<'\n';
			for(int i=1;i<=ans;i++) cout<<rec[i];
			cout<<'\n';
		}
		else cout<<"Impossible\n";
	}
}
inline void Min(int &x,int y){x=min(x,y);}
namespace subtask2{
	int dp[maxm][maxm][2][2];
	inline pair<int,int> get(int x,int k,int cnt){
		int res=0,las=x;res+=cnt*x;
		if(c>=4&&c<=6){
			if(k==0&&n!=1){
				if(cnt<n) res+=(cnt+1)*cnt/2;
				else res+=(n-1)*n/2+(n-1)*(cnt-n+1);
			}
		}
		else{
			if(k==0) res+=(cnt+1)*cnt/2,las+=cnt;
			else if(n!=1){
				if(cnt<n) las+=cnt,res+=(cnt+1)*cnt/2;
				else las+=n-1,res+=(n-1)*(2*cnt-(n-2))/2;
			}
		}
		
		return {res,las};
	}
	struct node{int x,y,f,_,cnt,who;}pre[maxm][maxm][2][2];
	int ans=INT_MAX;
	char rec[maxm];
	inline void run(){
		ans=INT_MAX;
		memset(dp,0x3f,sizeof(dp));
		dp[0][0][0][0]=dp[0][0][0][1]=0;
		for(int i=0;i<K;i++){
			for(int j=0;j<=K;j++){
				for(int f=0;f<=1;f++){
					for(int _=0;_<=1;_++){
						if(dp[i][j][f][_]==0x3f3f3f3f) continue;
						for(int x=1;x<=K;x++){
							auto now=get(j,_^1,x);
							if(i+now.first>K) break;
							int k;
							if(c>=4&&c<=6) k=(f|(_==1&&x>=n));
							else k=(f|(_==0&&x>=n));
							if(dp[i+now.first][now.second][k][_^1]>dp[i][j][f][_]+x){
								pre[i+now.first][now.second][k][_^1]={i,j,f,_,x,_^1};
								dp[i+now.first][now.second][k][_^1]=dp[i][j][f][_]+x;
							}
						}
					}
				}
			}
		}
		for(int i=0;i<=K;i++) ans=min({ans,dp[K][i][1][0],dp[K][i][1][1]});
		if(ans==0x3f3f3f3f) cout<<"Impossible\n";
		else{
			int fir,sec,thr,fr,now=0;
			for(int i=0;i<=K;i++){
				if(ans==dp[K][i][1][0]){fir=K,sec=i,thr=1,fr=0;break;}
				if(ans==dp[K][i][1][1]){fir=K,sec=i,thr=1,fr=1;break;}
			}
			while(fir!=0||sec!=0||thr!=0){
				auto cur=pre[fir][sec][thr][fr];
				for(int i=1;i<=cur.cnt;i++) rec[++now]=(char)(cur.who+'0');
				fir=cur.x,sec=cur.y,thr=cur.f,fr=cur._;
			}
			for(int i=ans;i;i--) cout<<rec[i];
			cout<<'\n';
		}
	}
}

//namespace subtask3{
//	int dp[maxm][maxm][2],val0,val1;
//	inline pair<int,int> get(int x,int cnt1,int cnt2){
//		int res=0,las=x;res=(cnt1+cnt2)*x;
//		if(cnt1<val0) res+=(cnt1+1)*cnt1/2;
//		else{
//			res+=val0*(val0-1)/2;
//			if(cnt2>=val1){
//				las+=cnt1-val0,res+=n-1+(cnt1-val0)*(2*n+1+cnt1-val0)/2;
//			}
//			else las+=cnt1-val0+1,res+=(cnt1-val0+1)*(val0+cnt1+2*cnt2)/2;
//		}
//		return {res,las};
//	}
//	struct node{int x,y,f,cnt1,cnt2;}pre[maxm][maxm][2];
//	int ans=INT_MAX;
//	char rec[maxm];
//	inline void run(){
//		for(int i=1;i<=n;i++) val0+=(s[i]=='0'),val1+=(s[i]=='1');
//		ans=INT_MAX;
//		memset(dp,0x3f,sizeof(dp));
//		dp[0][0][0]=0;
//		for(int i=0;i<K;i++){
//			for(int j=0;j<=K;j++){
//				for(int f=0;f<=1;f++){
//					if(dp[i][j][f]==0x3f3f3f3f) continue;
//					for(int x=1;x<=K;x++){
//						for(int y=1;y<=K;y++){
//							auto now=get(j,x,y);
//							if(now.first+i>K) break;
//							if(dp[i+now.first][now.second][f|(x>=val0&&y>=val1)]>dp[i][j][f]+x+y){
//								pre[i+now.first][now.second][f|(x>=val0&&y>=val1)]={i,j,f,x,y};
//								dp[i+now.first][now.second][f|(x>=val0&&y>=val1)]=dp[i][j][f]+x+y;
//							}
//						}	
//					}
//				}
//			}
//		}
//		for(int i=0;i<K;i++){
//			for(int j=1;j<=K;j++){
//				if(dp[i][j][1]==0x3f3f3f3f) continue;
//				for(int x=1;x<=K;x++){
//					auto now=get(j,x,0);
//					if(now.first+i>K) break;
//					if(dp[i+now.first][now.second][1]>dp[i][j][1]+x){
//						pre[i+now.first][now.second][1]={i,j,1,x,0};
//						dp[i+now.first][now.second][1]=dp[i][j][1]+x;
//					}
//				}
//			}
//		}
//		for(int i=0;i<=K;i++) ans=min(ans,dp[K][i][1]);
//		
//		if(ans==0x3f3f3f3f) cout<<"Impossible\n";
//		else{
//			cout<<ans<<'\n';
//			int fir,sec,thr,now=0;
//			for(int i=0;i<=K;i++){
//				if(ans==dp[K][i][1]){fir=K,sec=i,thr=1;break;}
//			}
//			while(fir!=0||sec!=0||thr!=0){
//				auto cur=pre[fir][sec][thr];
//				for(int i=1;i<=cur.cnt2;i++) rec[++now]='1';
//				for(int i=1;i<=cur.cnt1;i++) rec[++now]='0';
//				fir=cur.x,sec=cur.y,thr=cur.f;
//			}
//			for(int i=ans;i;i--) cout<<rec[i];
//			cout<<'\n';
//		}
//	}
//}
inline void solve(){
	cin>>n>>K>>(s+1);
	
	if(c>=1&&c<=3) subtask1::run();
	if(c>=4&&c<=9) subtask2::run();
//	if(c>=10&&c<=12) 
//	subtask3::run();
}
bool mbt;
int main(){
//	cerr<<(&mbs-&mbt)/1024.0/1024.0<<endl;
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--) solve(); 
	return 0;
}