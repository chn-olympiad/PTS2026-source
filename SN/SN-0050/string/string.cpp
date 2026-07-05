#include<bits/stdc++.h>
//#define int long long
using namespace std;
const int N=5e3+3;
const int mod=998244353;
int C,T,n,k,minn=114514;
string s;
string ans;
int a[N];
void dfs(int id,bool op){
	if(id>minn)return ;
	if(id>n){
		if(!op)
		for(int i=1;i<id;i++){
			bool opp=true;
			for(int j=0;j<n;j++){
				if(s[j]-'0'!=a[i+j]){opp=false;break;}
			}
			if(opp){
				op=true;
				break;
			}
		}
		if(op){
			int cnt=0;
			for(int l=1;l<id;l++){
				string t;
				for(int r=l;r<id;r++){
					t=t+char(a[r]+'0');
					if(t<s)++cnt;
					if(cnt>k)break;
				}
				if(cnt>k)break;
			}
			if(cnt==k){
				minn=min(minn,id-1);
				if(minn==id-1){
					ans="";
					for(int i=1;i<id;i++)ans=ans+char(a[i]+'0');
				}
			}
			else if(cnt>k)return ;
		}
		if(id>15)return ;
	}
	a[id]=0;
	dfs(id+1,op);
	a[id]=1;
	dfs(id+1,op);
}
int dp[105][2005][51];
int lst[105][2005][51];
int maxn[105][2005];
int pos[105][2005];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n>>k>>s;
		if(C<=3){
			minn=114514;ans="";
			dfs(1,false);
			if(minn==114514)cout<<"Impossible"<<endl;
			else cout<<ans<<endl;
		}
		else if(4<=C&&C<=6){
			if(k==0)cout<<s<<endl;
			else cout<<"Impossible"<<endl;
		}
		else if(7<=C&&C<=9){
			int cnt=(n+1)*n/2-1;
			if(cnt>k){
				cout<<"Impossible"<<endl;
				continue;
			}
			for(int i=1;i<=100;i++){
				for(int j=0;j<=k;j++)for(int l=0;l<=n;l++)dp[i][j][l]=dp[i][j][l]=0,lst[i][j][l]=0;
			}
			if(cnt==k){
				cout<<s<<endl;
				continue;
			}
			dp[0][cnt][n]=1;
			for(int i=1;i<=100;i++){
				for(int j=cnt;j<=k;j++)
				{
					maxn[i-1][j]=0;
					for(int l=0;l<=n;l++)
					{
						if(dp[i-1][j][l])maxn[i-1][j]=1,pos[i-1][j]=l;
					}
				}
				for(int j=cnt;j<=k;j++){
					for(int l=0;l<=n;l++){
						if(l==0){
							if(j>=(n+i)&&maxn[i-1][j-(n+i)])
							dp[i][j][l]=true,lst[i][j][l]=pos[i-1][j-n-i];
						}
						else{
							if(j>=min(n-1,l)&&dp[i-1][j-min(l,n-1)][min(l,n-1)])
							dp[i][j][l]=true,lst[i][j][l]=1;
						}
					}
				}
			}
			int op=0;
			int h=0;
			for(int i=1;i<=100;i++){
				for(int l=0;l<=n;l++)
				if(dp[i][k][l]){
					op=i;h=l;
				}
			}
			if(!op)cout<<"Impossible"<<endl;
			else{
				
			}
		}
	}
	return 0;
}
