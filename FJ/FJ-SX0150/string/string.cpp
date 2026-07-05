#include<bits/stdc++.h>

using namespace std;

int c,T,n,k,ans,A[105],f[2005],F[2005],g[155][2005][2][2];
struct node{
	int a,b,c,d,e,f;
}G[155][2005][2][2];
string s,Ans;
void check(int m) {
	if(m>=ans) return;
	int flag=0;
	for(int i=1;i<=m-n+1;i++) {
		int Flag=1;
		for(int j=1;j<=n;j++) Flag&=(s[j]-'0'==A[i+j-1]);
		flag|=Flag;
	}
	if(!flag) return;
	int cnt=0;
	for(int i=1;i<=m;i++) {
		int now=0;
		for(int j=i;j<=m;j++) {
			if(j-i+1>n&&now==0) now=-1;
			else if(j-i+1<=n&&s[j-i+1]-'0'!=A[j]&&now==0) {
				if(A[j]==1) now=-1;
				else now=1;
			}
			if(now==1||(now==0&&j-i+1<n)) cnt++;
		}
	}
	if(cnt==k) {
		ans=m,Ans="";
		for(int i=1;i<=m;i++) Ans+=char(A[i]+'0');
	} 
}
void dfs(int step) {
	if(step>n) check(step-1);
	if(step==16) return;
	A[step]=1,dfs(step+1),A[step]=0,dfs(step+1);
}
void print(int a,int b,int c,int d) {
	if(a==0) return;
	for(int i=1;i<=G[a][b][c][d].e;i++) cout<<G[a][b][c][d].f;
	print(G[a][b][c][d].a,G[a][b][c][d].b,G[a][b][c][d].c,G[a][b][c][d].d);
}
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--) {
		cin>>n>>k>>s,s=" "+s;
		if(c==1||c==2||c==3) {
			ans=1e9,dfs(1);
			if(ans==1e9) cout<<"Impossible\n";
			else cout<<Ans<<"\n";
			continue;
		}
		if(c==4||c==5||c==6) {
			if(n==1) {
				if(k>0) cout<<"Impossible\n";
				else cout<<"0\n";
				continue;
			}
			if(n*(n+1)/2-1>k) {
				cout<<"Impossible\n";
				continue;
			}
			k-=(n*(n+1)/2-1),memset(f,0x3f,sizeof f),f[0]=0,ans=1e9;
			for(int i=1;i<=n;i++) cout<<s[i];
			int id=0;
			for(int i=1;i<n;i++) for(int j=i*(i+1)/2;j<=k;j++) if(f[j-i*(i+1)/2]+i+1<f[j]) f[j]=f[j-i*(i+1)/2]+i+1,F[j]=i;
			for(int i=0;i<=k/(n-1);i++) if(i+f[k-i*(n-1)]<ans) ans=i+f[k-i*(n-1)],id=i;
			for(int i=1;i<=id;i++) cout<<'0';
			k-=id*(n-1);
			while(k) {
				cout<<'1';
				for(int i=1;i<=F[k];i++) cout<<'0';
				k-=F[k]*(F[k]+1)/2;
			}
			cout<<"\n";
			continue;
		}
		if(c==7||c==8||c==9) {
			if(n*(n+1)/2-1>k) {
				cout<<"Impossible\n";
				continue;
			}
			memset(g,0,sizeof g),g[0][0][0][0]=g[0][0][1][0]=1;
			for(int i=0;i<150;i++) for(int j=0;j<k;j++) for(int op=0;op<=1;op++) for(int Op=0;Op<=1;Op++) if(g[i][j][op][Op]) {
				if(op==0) for(int l=n;l+i<=150;l++) {
					if(j+(n-1)*i+(l-n+1)*(n-1)+(n-1)*n/2<=k&&g[l+i][j+(n-1)*i+(l-n+1)*(n-1)+(n-1)*n/2][op^1][1]==0) {
						g[l+i][j+(n-1)*i+(l-n+1)*(n-1)+(n-1)*n/2][op^1][1]=1;
						G[l+i][j+(n-1)*i+(l-n+1)*(n-1)+(n-1)*n/2][op^1][1]={i,j,op,Op,l,1};
					}
				}
				else for(int l=1;l+i<=150;l++) {
					if(j+l*(l+1)/2+l*i<=k&&g[l+i][j+l*(l+1)/2+l*i][op^1][Op]==0) {
						g[l+i][j+l*(l+1)/2+l*i][op^1][Op]=1;
						G[l+i][j+l*(l+1)/2+l*i][op^1][Op]={i,j,op,Op,l,0};
					}
				}
			}
			int flag=0;
			for(int i=n;i<=150;i++) {
				if(g[i][k][0][1]) {
					print(i,k,0,1),flag=1;
					break;
				}
				if(g[i][k][1][1]) {
					print(i,k,1,1),flag=1;
					break;
				}
			}
			if(!flag) cout<<"Impossible";
			cout<<"\n";
			continue;
		}
	}
	return 0;
}