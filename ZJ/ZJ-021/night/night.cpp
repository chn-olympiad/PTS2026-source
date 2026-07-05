#include <bits/stdc++.h>
using namespace std;
int ID;
int n,m,a[255],b[255];
namespace solve1{
	int c[105];
	void solve(){
		for(int i=0;i<(1<<(n-m));i++){
			int l=20,r=l+n-1;
			for(int j=1;j<=n;j++) c[j+l-1]=a[j];
			for(int j=0;j<n-m;j++){
				if((i>>j)&1) c[--l]=c[r]^c[r-1],r-=2;
				else c[++r]=c[l]^c[l+1],l+=2;
			}
			int flag=1;
			for(int j=1;j<=m;j++) if(c[j+l-1]!=b[j]){flag=0;break;}
			if(flag){
				cout<<"Yes\n";
				for(int j=0;j<n-m;j++) cout<<((i>>j)&1)+1<<" ";
				cout<<"\n";
				return;
			}
		}
		cout<<"No\n";
	}
}
string work(int x,int y){
	string res;
	while(x+y!=1){
		if(y>=2) res+='2',y-=2,x++;
		else res+='1',x-=2,y++;
	}
	return res;
}
void print(string res){
	cout<<"Yes\n";
	for(int i=0;res[i];i++) cout<<res[i]<<" ";
	cout<<"\n";
}
namespace solve2{
	void solve(){
		if(m==1){
			cout<<"Yes\n";
			for(int i=1;i<n;i++) cout<<"1 ";
			cout<<"\n";
			return;
		}
		int x=0;
		for(int i=1;i<n;i++){
			x^=a[i];
			int y=0;
			for(int j=1;i+j<n;j++){
				y^=a[n-j+1];
				if((x^y)==b[1]&&((i-j)%3+3)%3==1&&(n-i-j)%3==1){
					print(work(i,j)+work(0,n-i-j));
					return;
				}
				if((x^y)==b[2]&&((j-i)%3+3)%3==1&&(n-i-j)%3==1){
					print(work(i,j)+work(n-i-j,0));
					return;
				}
			}
			if(x==b[1]&&i%3==1&&(n-i)%3==1){
				print(work(i,0)+work(0,n-i));
				return;
			}
			if(x==b[2]&&i%3==2&&(n-i)%3==2){
				print(work(i,0)+work(n-i,0));
				return;
			}
		}
		cout<<"No\n";
	}
}
namespace solve3{
	int dp[255][255][2],pre[255][255][2];
	vector<int>len,_len;
	void solve(){
		memset(dp,0,sizeof(dp)),memset(pre,0,sizeof(pre));
		dp[n+1][m+1][0]=1,pre[n+1][m+1][0]=n+1;
		int xx=0;
		for(int k=n;k>3;k--){
			xx^=a[k];
			if((n-k+1)%3==0) dp[k][m+1][0]=1,pre[k][m+1][0]=n+1;
		}
		for(int i=n+1;i>3;i--){
			for(int j=m+1;j>3;j--) if(dp[i][j][0]||dp[i][j][1]){
				int x=0;
				for(int k=i-1;k>=3;k--){
					x^=a[k];
					if(x==b[j-1]){
						if((i-k)%3!=1) continue;
						if(dp[i][j][0]||(dp[i][j][1]&&i-k==1)){
							dp[k][j-1][(i-k)==1]=1;
							pre[k][j-1][(i-k)==1]=(dp[i][j][0]?i:-i);
						}
					}
				}
			}
		}
		if(!dp[3][3][0]&&!dp[3][3][1]){
			cout<<"No\n";
			return;
		}
		len.clear();
		int _x=3,_op=(dp[3][3][0]?0:1);
		for(int i=3;i<=m+1;i++){
			int tmp=pre[_x][i][_op];
			len.emplace_back(abs(tmp)-_x);
			_x=abs(tmp),_op=(tmp<0);
		}
		reverse(len.begin(),len.end());
		_len.clear();
		string ans="";
		for(auto p:len){
			if(p%3==0){
				int x=1,y=p;
				while(y){
					if(y>=2) y-=2,x++,ans+='2';
					else x-=2,y++,ans+='1';
				}
				_len.emplace_back(x);
			}
			else if(p!=1){
				int x=0,y=p;
				while(y){
					if(y>=2) y-=2,x++,ans+='2';
					else x-=2,y++,ans+='1';
				}
				_len.emplace_back(x);
			}
		}
		for(int i=(int)_len.size()-1;i>=0;i--){
			ans+=work(_len[i],0);
		}
		print(ans);
	}
}
void solve(){
	cin>>n>>m;
	int sa=0,sb=0;
	for(int i=1;i<=n;i++) cin>>a[i],sa^=a[i];
	for(int i=1;i<=m;i++) cin>>b[i],sb^=b[i];
	a[n+1]=0;
	if(sa!=sb){cout<<"No\n";return;}
	if(ID==1||ID==2){solve1::solve();return;}
	if(m<=2){solve2::solve();return;}
	if(7<=ID&&ID<=11){solve3::solve();return;}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int Ca;cin>>ID>>Ca;while(Ca--)solve();
	return 0;
}