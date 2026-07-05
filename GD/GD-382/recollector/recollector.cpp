# include<bits/stdc++.h>
# define int long long
# define mod 998244353
using namespace std;
int ip1,ip2;//f:¸ÅÂÊ 
vector<int>ege[5005],son[5005];
int mdeap[5005],deap[5005],n,qzh[5005];
int siz[5005],QW[5005],f[5005][5005],VAL1[5005][5005],VAL2[5005][5005],inv[5005],ans,t,c;
int Pow(int x,int y){return!y?1:Pow(x*x%mod,y>>1)*(y&1?x:1)%mod;}
void DP(int x,int fa){
	siz[x]=1;
	if(ege[x].size()-(fa!=0)==0){
		//Ò¶×Ó 
		mdeap[x]=deap[x],f[x][1]=1;
	}
	else{
		for(int i : ege[x])if(i!=fa)deap[i]=deap[x]+1,
		son[x].push_back(i),DP(i,x),mdeap[x]=max(mdeap[x],mdeap[i]),siz[x]+=siz[i];
		for(int i = 0;i<=(int)son[x].size()+1;i++)memset(VAL1[i],0,sizeof(VAL1[i])),memset(VAL2[i],0,sizeof(VAL2[i]));
		VAL1[0][0]=1,VAL2[son[x].size()+1][0]=1,memset(qzh,0,sizeof(qzh));
		int sum1=0,i;
		for(int I = 0;I<(int)son[x].size();I++){
			i=son[x][I],qzh[I+1]=qzh[I]+mdeap[i]-deap[x];
			for(int j=0;j<=mdeap[i]-deap[x];j++)if(f[i][j])for(int k=0;k<=sum1;k++)
			VAL1[I+1][j+k]=(VAL1[I+1][j+k]+VAL1[I][k]*f[i][j])%mod;
			sum1+=mdeap[i]-deap[x];
		}
		sum1=0;
		for(int I = (int)son[x].size()-1;~I;I--){
			i=son[x][I];
			for(int j=0;j<=mdeap[i]-deap[x];j++)if(f[i][j])for(int k=0;k<=sum1;k++)
			VAL2[I+1][j+k]=(VAL2[I+1][j+k]+VAL2[I+2][k]*f[i][j])%mod;
			sum1+=mdeap[i]-deap[x];
		}
		for(int I = 0;I<(int)son[x].size();I++){
			memset(QW,0,sizeof(QW));
			for(int i=0;i<=qzh[I];i++)if(VAL1[I][i])for(int j = 0;j<=sum1-qzh[I+1];j++)
			QW[i+j]=(QW[i+j]+VAL1[I][i]*VAL2[I+2][j])%mod;
			long long QWQ=0;
			for(int i = 0;i<=mdeap[son[x][I]]-deap[x];i++)if(f[son[x][I]][i])
			for(int j = 0;j<=sum1-(mdeap[son[x][I]]-deap[x]);j++){
				long long s=f[son[x][I]][i]*QW[j]%mod*i%mod*inv[i+j]%mod;
				(f[x][i+1]+=s)%=mod,(QWQ+=s)%=mod;
			}
			(ans+=(1-QWQ)*siz[son[x][I]])%=mod;
		}
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--){
		for(int i = 1;i<=5000;i++)ege[i].clear(),son[i].clear();
		memset(f,0,sizeof(f)),ans=0;
		cin>>n;
		for(int i = 1;i<=n;i++)inv[i]=Pow(i,mod-2);
		for(int i = 1;i<n;i++)cin>>ip1>>ip2,
		ege[ip1].push_back(ip2),ege[ip2].push_back(ip1);
		deap[1]=1,DP(1,0);
		cout<<(ans+mod)%mod<<"\n";
	}
}
