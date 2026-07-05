#include<bits/stdc++.h>//Çó 45 pts 
using namespace std;
int c,t,n,m,fl=0,dp[2005],g[2005];
string s,q,anss;
int get(string q,int y){
	int ans=0;
	for(int i=0;i<y;i++){
		for(int now=0,j=i;j<y&&now<n;j++,now++){
			if(s[now]=='1'&&q[j]=='0'){
				ans+=y-j;
				break;
			}else if(s[now]=='0'&&q[j]=='1')break;
			else if(now!=n-1)ans++;
		}
	}
	return ans;
}
void dfs(int x,int y,bool op){
	if(x==y){
		if(get(q,y)==m){
			fl=1;
			anss=q;
		}
		return ;
	}
	if(!op){
		for(int i=x;i<=x+n-1;i++)q[i]=s[i-x];
		dfs(x+1,y,1);
	}
	if(!op&&y-n==x)return ;
	q[x]='0';
	dfs(x+1,y,op);
	q[x]='1';
	dfs(x+1,y,op);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m>>s;
		if(c>=1&&c<=3){
			fl=0;
			q="               ";
			for(int i=s.size();i<=15;i++){
				dfs(0,i,0);
				if(fl){
					cout<<anss<<"\n";
					break;
				}
			}
			if(!fl)cout<<"Impossible\n";
		}if(c>=4&&c<=6){
			m-=n*(n+1)/2-1;
			if(m<0||n==1){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=1;i<=2000;i++){
				dp[i]=1e9;
				for(int j=1;j*(j+1)/2<=i&&j<n;j++){
					if(dp[i-j*(j+1)/2]+1+j<dp[i])dp[i]=dp[i-j*(j+1)/2]+1+j,g[i]=j;
				}
	//			cout<<dp[i]<<"\n";
			}
			int cnt0=0,ans=1e9,a1=0;
			while(m-cnt0*(n-1)>=0){
				int te=m-cnt0*(n-1);
				if(cnt0+dp[te]<ans){
					a1=cnt0;
					ans=cnt0+dp[te];
				}
				cnt0++;
			}
			for(int i=1;i<=a1;i++)s+='0';
			int now=m-a1*(n-1);
			while(now){
				s+='1';
				for(int i=1;i<=g[now];i++)s+='0';
				now-=g[now]*(g[now]+1)/2;
			}
			cout<<s<<'\n';
		}
		if(c>=7&&c<=9){
			int a1,a2,a3,ans=1e9;
			for(int i=0;i<=500;i++){
				for(int j=n;j<=500;j++){
					for(int k=0;k<=500;k++){
						int te=(2*j+2*k+i+1)*i/2;
						int tem=n*(n+1)/2-1+(j-n)*(n-1)+(n-1)*k;
						int temp=(k+1)*k/2;
						if(te+tem+temp==m&&i+j+k<=ans){
							ans=i+j+k;
							a1=i,a2=j,a3=k;
						}
					}
				}
			}
			if(ans==1e9){
				cout<<"Impossible\n";
				continue;
			}
			string te;
			for(int i=1;i<=a1;i++)te+="0";
			for(int i=1;i<=a2;i++)te+="1";
			for(int i=1;i<=a3;i++)te+="0";
			cout<<te<<'\n';
		}
	}
	return 0;
}
