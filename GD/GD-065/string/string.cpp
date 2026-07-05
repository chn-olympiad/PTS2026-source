#include<bits/stdc++.h>
using namespace std;
const int N=3e3+5;
int c,t,n,k,dp[N],sum[N],fr[N],dp1[N][N][2],fr1[N][N][2],tt;
string s,s1;
vector<int>v;
int get(){
	int m=s1.size(),as=0,op=0;
	for(int i=0;i<m;i++){
		int f=1;
		for(int j=i;j<m;j++){
			if(j-i>=n)as++;
			else{
				if(f==1){
					if(s[j-i]=='1'&&s1[j]=='0')f=0;
					else{
						if(s[j-i]=='0'&&s1[j]=='1')break;
						if(j-i+1==n){
							op=1;
							break;
						}
					}
				}
				as++;
			}
		}
	}
	return as*op;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		for(int i=1;i<N;i++){
			sum[i]=0;
			for(int j=1;j<=min(i,n-1);j++)sum[i]+=i-j+1;
		}
		if(n==1)sum[2]=1e9;
		if(c<=3){
			string f="Impossible";
			for(int as=1;as<=15;as++){
				for(int i=0;i<(1<<as);i++){
					s1="";
					for(int j=0;j<as;j++){
						if((i>>j)&1)s1+='1';
						else s1+='0'; 
					}
					if(get()==k){
						f=s1;
						break;
					}
				}
				if(f!="Impossible")break;
			}
			cout<<f<<"\n";
			continue;
		}
		else if(c<=6){
			if(n==1){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=0;i<=k;i++)dp[i]=1e9;
			for(int i=n;sum[i]<=k;i++)dp[sum[i]]=i,fr[sum[i]]=i;
			for(int i=1;sum[i]<=k;i++){
				for(int j=sum[i];j<=k;j++){
					if(dp[j]>dp[j-sum[i]]+i+1)dp[j]=dp[j-sum[i]]+i+1,fr[j]=i;
				}
			}
			if(dp[k]==1e9){
				cout<<"Impossible\n";
				continue;
			}
			while(k){
				for(int i=1;i<=fr[k];i++)cout<<"0";
				k-=sum[fr[k]];
				if(k!=0)cout<<"1";
			}
			cout<<"\n";
		}
		else if(c<=9){
			for(int i=0;i<=k;i++){
				for(int j=0;j<=k;j++)dp1[i][j][0]=dp1[i][j][1]=1e9;
			}
			dp1[1][1][0]=1,fr1[1][1][0]=0;
			for(int i=1;sum[i]<=k;i++){
				dp1[sum[i]][min(n-1,i)][(i>=n)]=i;
				fr1[sum[i]][min(n-1,i)][(i>=n)]=i;
				if(i>=n)fr1[sum[i]][min(n-1,i)][(i>=n)]=-i;
			}
			for(int i=1;i<N;i++)sum[i]+=i;
			for(int i=0;i<=k;i++){
				for(int j=0;j<=k;j++){
					for(int o=0;o<=1;o++){
						if(dp1[i][j][o]==1e9)continue;
						if(i+j+1<=k&&dp1[i+j+1][j+1][o]>dp1[i][j][o]+1){
							fr1[i+j+1][j+1][o]=0;
							dp1[i+j+1][j+1][o]=dp1[i][j][o]+1; 
						}
						for(int I=1;j*I+j+sum[I]+i+1<=k;I++){
							if(dp1[i+j*I+j+sum[I]+1][min(n,I+1)+j][(i>=n)|o]>dp1[i][j][o]+I+1){
								dp1[i+j*I+j+sum[I]+1][min(n,I+1)+j][(i>=n)|o]=dp1[i][j][o]+I+1;
								fr1[i+j*I+j+sum[I]+1][min(n,I+1)+j][(i>=n)|o]=I;
								if(i>=n&&o==0)fr1[i+j*I+j+sum[I]+1][min(n,I+1)+j][(i>=n)|o]=-I;
							}
						}
					}
				}
			}
			int op=0,vis=1;
			for(int i=1;i<=k;i++){
				if(dp1[k][op][1]>dp1[k][i][1])op=i;
			}
			if(dp1[k][op][1]==1e9){
				cout<<"Impossible\n";
				continue;
			}
			v.clear();
			while(k>0||op>0){
				int x=fr1[k][op][vis];
				v.push_back(abs(x));
				if(x<0)vis=0,x=-x;
				op=op-min(x+1,n);
				k=k-sum[x]-1-op*(x+1);
			}
			for(int i=v.size()-1;i>=0;i--){
				if(v[i]==0)cout<<"0";
				else{
					if(i!=v.size()-1)cout<<"0";
					for(int j=1;j<=v[i];j++)cout<<"1";
				}
			}
			cout<<"\n";
		}
	}
	return 0;
}
