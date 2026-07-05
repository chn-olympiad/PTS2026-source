#include<iostream>
#include<cstdio>
#include<cstring>
#include<string.h>
#include<algorithm>
#include<vector>
#define ll long long
using namespace std;
string s;
int n,k;
const int MAXN=205,N=3505;
pair<int,pair<int,int> >to[MAXN][2];
vector<pair<int,ll> >dp[N][MAXN][2];
void upd(int x,int y,int z,int w,int v1,ll v2){
	if(x>k)return ; 
//	printf("%d %d %d %d\n",x,y,z,w);
	while(dp[x][y][z].size()<=w)dp[x][y][z].push_back({1e9,0});
	dp[x][y][z][w]=min(dp[x][y][z][w],{v1,v2});
}
void did(){
	scanf("%d%d",&n,&k);
	cin>>s;
	s=' '+s+' ';
	for(int i=0;i<=n;i++){
		for(int j=0;j<2;j++){
			string s1="";s1+=(char)(j+'0');string s2="";
			pair<int,pair<int,int> >ret={-1,{0,0}};
			ret.first=0;
			if(s[1]==j+'0'){
				if(s[2]!=' ')ret.second.second++;
				ret.first=1;
			}
//			printf("%c %c\n",j+'0',s[1]);
			if(j+'0'<s[1]){
				ret.second.first++;
				ret.second.second++;
			}
			for(int k=i;k>=1;k--){
				s2=s[k]+s2;s1=s[k]+s1;
				if(s2==s.substr(1,i-k+1)){
					if(s1==s.substr(1,s1.length())){
						if(s1<s.substr(1,n))ret.second.second++;
						ret.first=s1.length();
					}else{
						if(s1<s.substr(1,s1.length())){
							ret.second.first++;ret.second.second++;
						}
					}
				}
			}
			to[i][j]=ret;
//			printf("%d %d %d %d %d\n",i,j,ret.first,ret.second.first,ret.second.second);
		}
	}
	for(int i=0;i<=k;i++){
		for(int j=0;j<=n;j++){
			dp[i][j][0].clear();dp[i][j][1].clear();
		}
	}
	dp[0][0][0].push_back({0,0});
	for(int i=0;i<=k;i++){
		for(int opt=0;opt<2;opt++){
			for(int j=n;j>=0;j--){
				for(int p=0;p<dp[i][j][opt].size();p++){
					for(int c=0;c<2;c++){
						if(p+to[j][c].second.second==0&&(opt||to[j][c].first!=n)&&j==to[j][c].first)continue;
//						printf("%d %d\n",j,c);
//						if(i==3&&j==1&&opt==0&&p==1&&c==0){
//						printf("%d %d %d %d %d ??%d %d\n",i,j,opt,p,c,i+p+to[j][c].second.second,to[j][c].first);
//						}
						upd(i+p+to[j][c].second.second,to[j][c].first,opt|(to[j][c].first==n),p+to[j][c].second.first,
						dp[i][j][opt][p].first+1,i+j*(k+1)+(c*2+opt)*(n+1)*(k+1)+p*4ll*(n+1)*(k+1));
					}
				}
			}
		}
	}
//	if(dp[6][2][0].size()>=3)printf("%d\n",dp[6][2][0][2].first);
	pair<int,ll>ret={1e9,0};
	string ans="";
	for(int i=0;i<=n;i++){
		for(int opt=1;opt<=1;opt++){
			for(int p=0;p<dp[k][i][opt].size();p++){
				ret=min(ret,dp[k][i][opt][p]);
			}
		}
	}
	int nk=k;
	ll v=ret.second;
	if(ret.first>k*2+5){
		printf("Impossible\n");
		return ;
	}
	int i=n,j,opt,p;
	while(nk||opt||i||j||p){
		i=v%(k+1);
		v/=(k+1);
		j=v%(n+1);
		v/=(n+1);
		opt=v&1;v>>=1;
		int ch=v&1;v>>=1;
		p=v;
		ans+=(ch+'0');
		v=dp[i][j][opt][p].second;
		nk=i;
	}
	string tmp="";
	for(int i=ans.size()-1;i>=0;i--){
		printf("%c",ans[i]);
//		tmp+=ans[i];
	}
//	int cnt=0;
//	for(int i=0;i<tmp.length();i++){
//		for(int j=i;j<tmp.length();j++){
//			cnt+=(tmp.substr(i,j-i+1)<s.substr(1,n));
//		}
//	}
	printf("\n");
//	printf("%d\n",tmp.length());
//	if(cnt!=k)printf("!-\n");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	scanf("%d%d",&c,&T);
	while(T--){
		did();
	}	
}
