#include<bits/stdc++.h>
using namespace std;

int cid,T,n,m,a[255],b[255],aa[755],stt,ed;
bool dp[255][255];int lst[255][255],stk[255],pt1;

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>cid>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(n<=16){
			int M=n-m;bool satis=0;
			for(int z=0;z<(1<<M);z++){
				stt=n+1;ed=2*n;for(int i=1;i<=n;i++)aa[i+n]=a[i];
				for(int i=0;i<M;i++){
					if((z>>i)&1){aa[--stt]=aa[ed-1]^aa[ed];ed-=2;}
					else{aa[++ed]=aa[stt+1]^aa[stt];stt+=2;}
				}
				bool sat=1;for(int j=1;j<=m;j++)sat&=(aa[stt+j-1]==b[j]);
				if(sat){
					satis=1;cout<<"Yes\n";
					for(int i=0;i<M;i++)cout<<((z>>i)&1)+1<<' ';
					cout<<'\n';break;
				}
			}
			if(!satis)cout<<"No\n";
			continue;
		}
		if(m==1){
			int tot=0;for(int i=1;i<=n;i++)tot^=a[i];
			if(tot==b[1]){
				cout<<"Yes\n";for(int i=1;i<n;i++)cout<<"1 ";
				cout<<'\n';
			}
			else cout<<"No\n";
			continue;
		}
		if(cid>=7&&cid<=11){
			if((n-m)%3){cout<<"No\n";continue;}
			for(int i=3;i<=m;i++){
				if(i==3||(dp[i-1][i-1]&&a[i]==b[i]))dp[i][i]=1;
			}
			for(int i=3;i<m;i++)for(int j=3;j<=n;j++)if(dp[i][j]){
				for(int k=j+4,cr=a[j+1];k<=n;k+=3){
					cr^=a[k-2]^a[k-1]^a[k];if(cr==b[i+1]){dp[i+1][k]=1;lst[i+1][k]=j;}
				}
			}
			if(dp[m][n]){
				int M=m,N=n;
				while(M!=N){
					int cnt=(N-lst[M][N]-4)/3;
					for(int i=1;i<=cnt;i++){stk[++pt1]=2;stk[++pt1]=2;stk[++pt1]=1;}
					stk[++pt1]=2;stk[++pt1]=2;
					N=lst[M][N];M--;
				}
				for(int i=M+1;i<=m;i++)stk[++pt1]=1;
				cout<<"Yes\n";for(int i=1;i<=n-m;i++)cout<<stk[i]<<' ';
				cout<<'\n';
			}
			else cout<<"No\n";
			memset(dp,0,sizeof(dp));memset(lst,0,sizeof(lst));
			pt1=0;
		}
	}
	return 0;
}

/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
