#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005,Mod=998244353;
int c,t,n,k,f,QwQ[2005];
pair<int,int> dp[2005][2005];
string s;
void dfs(int step,int awa,string t){
	if(f==1)
		return;
	if(step==awa){
		int qwq=1;
		for(int i=0;i<=awa-n+1;i++){
			if(t.substr(i,n)==s){
				qwq=0;
				break;
			}
		}
		if(qwq==0){
			int cnt=0;
			for(int i=0;i<awa;i++)
				for(int j=i;j<awa;j++){
					if(t.substr(i,j-i+1)<s)
						cnt++;
				}
			if(cnt==k){
				cout<<t<<"\n";
				f=1;
			}
		}
		return;
	}
	dfs(step+1,awa,t+'0');
	dfs(step+1,awa,t+'1');
}
void solve(){
	cin>>n>>k>>s;
	if(c==1||c==2||c==3){
		f=0;
		for(int i=n;i<=15;i++){
			if(f==1)
				break;
			dfs(0,i,"");
		}
		if(f==0)
			cout<<"Impossible\n";
	}
	if(c==4||c==5||c==6){
		for(int i=1;i<=2000;i++)
			QwQ[i]=0;
		int cnt=0;
		for(int i=1;i<n;i++)
			QwQ[++cnt]=i*(i+1)/2;
		if(QwQ[n-1]>k){
			cout<<"Impossible\n";
			return ;
		}
		for(int i=n;i<=k;i++){
			if(i*n-i-(n-1)*(n-2)/2>k)
				break;
			QwQ[++cnt]=i*(n-1)-(n-1)*(n-2)/2;
		}
		for(int i=0;i<=2000;i++)
			for(int j=0;j<=2000;j++)
				dp[i][j]={0,0};
		for(int i=0;i<=cnt;i++)
			dp[i][0]={1,0};
		for(int i=1;i<=cnt;i++){
			for(int j=1;j<=k;j++)
				dp[i][j]=dp[i-1][j];
			for(int j=QwQ[i];j<=k;j++){
				if(dp[i-1][j-QwQ[i]].first==1)
					dp[i][j]={1,i};
			}
		}
		if(dp[cnt][k].first==0)
			cout<<"Impossible\n";
		else{
			int x=cnt,y=k;
			while(y>0){
				int w=dp[x][y].second;
				for(int i=1;i<=w;i++)
					cout<<0;
				cout<<1;
				x--;
				y-=QwQ[w];
			}
			cout<<"\n";
		}
	}
}
signed main(){ 
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--)
		solve();
	return 0;
}
