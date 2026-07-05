#include<bits/stdc++.h>
using namespace std;

int cid,T,n,K,kmp[205],to[205][3],cnt[205][3],sum[205][3];
string s;bool a[205],ans[6005];
bitset<3005>B[6005][205][2];

int mtch(int x,bool c){
	if(x==-1)return 0;
	if(x<n&&a[x+1]==c)return x+1;
	return mtch(kmp[x],c);
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>cid>>T;
	while(T--){
		cin>>n>>K>>s;
		for(int i=1;i<=n;i++)a[i]=(s[i-1]=='1');
		kmp[0]=-1;for(int i=1;i<=n;i++)kmp[i]=mtch(kmp[i-1],a[i]);
		for(int i=0;i<=n;i++){
			to[i][0]=i;cnt[i][0]=sum[i][0]=0;
			while(to[i][0]!=-1){
				if(to[i][0]==n)sum[i][0]+=n-1;
				else if(a[to[i][0]+1]){cnt[i][0]++;sum[i][0]+=to[i][0];}
				to[i][0]=kmp[to[i][0]];
			}
			to[i][0]=mtch(i,0);
			to[i][1]=i;cnt[i][1]=sum[i][1]=0;
			while(to[i][1]!=-1){
				if(to[i][1]==n)sum[i][1]+=n-1;
				else if(!a[to[i][1]+1])sum[i][1]+=to[i][1];
				to[i][1]=kmp[to[i][1]];
			}
			to[i][1]=mtch(i,1);
			to[i][2]=i;cnt[i][2]=sum[i][2]=0;
			while(to[i][2]!=-1){
				if(to[i][2]==n)sum[i][2]+=n-1;else sum[i][2]+=to[i][2];
				to[i][2]=kmp[to[i][2]];
			}
		}
		for(int i=0;i<=n;i++)if(sum[i][2]<=K)B[0][i][i==n][sum[i][2]]=1;
		bool satis=0;int len=-1,ii=0,oo=1,kk=K;
		for(int r=1;r<=2*K;r++){
			for(int i=0;i<=n;i++)for(int o=0;o<2;o++){
				if(sum[i][0]+r*cnt[i][0]<=K)B[r][i][o|(i==n)]|=(B[r-1][to[i][0]][o]<<(sum[i][0]+r*cnt[i][0]));
				if(sum[i][1]<=K)B[r][i][o|(i==n)]|=(B[r-1][to[i][1]][o]<<sum[i][1]);
			}
			if(B[r][0][1][K]==1){satis=1;len=r;break;}
		}
		if(!satis)cout<<"Impossible\n";
		else{
			for(int r=len;r>=1;r--){
				if(ii==n&&oo==1&&sum[ii][0]+r*cnt[ii][0]<=kk&&B[r-1][to[ii][0]][0][kk-sum[ii][0]-r*cnt[ii][0]]==1){
					ans[r]=0;kk-=sum[ii][0]+r*cnt[ii][0];ii=to[ii][0];oo=0;continue;
				}
				if(sum[ii][0]+r*cnt[ii][0]<=kk&&B[r-1][to[ii][0]][oo][kk-sum[ii][0]-r*cnt[ii][0]]==1){
					ans[r]=0;kk-=sum[ii][0]+r*cnt[ii][0];ii=to[ii][0];continue;
				}
				if(ii==n&&oo==1&&sum[ii][1]<=kk&&B[r-1][to[ii][1]][0][kk-sum[ii][1]]==1){
					ans[r]=1;kk-=sum[ii][1];ii=to[ii][1];oo=0;continue;
				}
				ans[r]=1;kk-=sum[ii][1];ii=to[ii][1];
			}
			for(int r=len;r>=1;r--)cout<<ans[r];
			cout<<'\n';
		}
		for(int r=0;r<=2*K;r++)for(int i=0;i<=n;i++)for(int o=0;o<2;o++)B[r][i][o]=0;
	}
	return 0;
}

/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
