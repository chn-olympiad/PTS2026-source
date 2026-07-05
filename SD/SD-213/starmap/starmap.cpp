#include "starmap.h"
#include<bits/stdc++.h>
#define fi first
#define se second
using namespace std;
using pii=pair<int,int>;
const int N=505;
pii f[N][N];vector<pii> tt;
int ee[N][N],d[N];
void init(int c,int t){return;}
vector<int> pans[N*N],p1,p2;int pcnt;queue<int> q;
int sk1[N],sk2[N],cnt1,cnt2;

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	for(int N=k+1;N<=n;N++){
		for(int i=0;i<=N;i++) f[N][i]={0,0};
		f[N][0]={-1,-1};q.push(0);
		while(!q.empty()){
			int u=q.front();q.pop();
			for(int k1=0,k2=k-1;k1<k;k1++,k2--){
				if(k1<=u&&k2<=N-1-u){
					if(f[N][u-k1+k2]==(pii){0,0}){
						f[N][u-k1+k2]={k1,k2};
						q.push(u-k1+k2);
					}
				}
			}
		}
	}
	for(int i=1;i<=n;i++){
		d[i]=0;
		for(int j=1;j<=n;j++) ee[i][j]=0;
	}
	for(int i=0;i<m;i++){
		d[u[i]]++;d[v[i]]++;
		ee[u[i]][v[i]]=ee[v[i]][u[i]]=1;
	}
	while(pcnt) pans[pcnt--].clear();
	if(k&1){
		tt.clear();
		for(int i=1;i<=n;i++) if((n-1-d[i])&1){
			for(int j=i+1;j<=n;j++) if((n-1-d[j])&1){
				if(ee[i][j]){
					ee[i][j]=ee[j][i]=0;
					d[i]--;d[j]--;
				}
				else{
					ee[i][j]=ee[j][i]=1;
					d[i]++;d[j]++;
				}
				tt.emplace_back(i,j);
				break;
			}
		}
		for(int i=n;i>k;i--){cnt1=cnt2=0;
			for(int j=1;j<i;j++){
				if(ee[i][j]) sk1[++cnt1]=j;
				else sk2[++cnt2]=j;
			}
			while(cnt2){
				pcnt++;
				pans[pcnt].emplace_back(i);
				int x1=f[i][cnt2].fi,x2=f[i][cnt2].se;
				p1.clear();p2.clear();
				while(x1){
					x1--;
					p1.emplace_back(sk1[cnt1--]);
				}
				while(x2){
					x2--;
					p2.emplace_back(sk2[cnt2--]);
				}
				for(auto j:p1){
					pans[pcnt].emplace_back(j);
					sk2[++cnt2]=j;
				}
				for(auto j:p2){
					pans[pcnt].emplace_back(j);
					sk1[++cnt1]=j;
				}
				for(int i=0;i<k;i++) for(int j=i+1;j<k;j++){
					ee[pans[pcnt][i]][pans[pcnt][j]]^=1;
					ee[pans[pcnt][j]][pans[pcnt][i]]^=1;
				} 
			}
		}
		int cnt=0;
		for(int i=1;i<=k;i++) for(int j=i+1;j<=k;j++) cnt+=ee[i][j];
		if(k*(k-1)/2-cnt>cnt){
			pcnt++;for(int i=1;i<=k;i++) pans[pcnt].emplace_back(i);
			for(int i=1;i<=k;i++) for(int j=i+1;j<=k;j++){ee[i][j]^=1;ee[j][i]^=1;}
		}
		for(auto i:tt){ee[i.fi][i.se]^=1;ee[i.se][i.fi]^=1;}
	}
	else{
		for(int i=n;i>k;i--){cnt1=cnt2=0;
			for(int j=1;j<i;j++){
				if(ee[i][j]) sk1[++cnt1]=j;
				else sk2[++cnt2]=j;
			}
			while(cnt2){
				pcnt++;
				pans[pcnt].emplace_back(i);
				int x1=f[i][cnt2].fi,x2=f[i][cnt2].se;
				p1.clear();p2.clear();
				while(x1){
					x1--;
					p1.emplace_back(sk1[cnt1--]);
				}
				while(x2){
					x2--;
					p2.emplace_back(sk2[cnt2--]);
				}
				for(auto j:p1){
					pans[pcnt].emplace_back(j);
					sk2[++cnt2]=j;
				}
				for(auto j:p2){
					pans[pcnt].emplace_back(j);
					sk1[++cnt1]=j;
				}
				for(int i=0;i<k;i++) for(int j=i+1;j<k;j++){
					ee[pans[pcnt][i]][pans[pcnt][j]]^=1;
					ee[pans[pcnt][j]][pans[pcnt][i]]^=1;
				} 
			}
		}
		int cnt=0;
		for(int i=1;i<=k;i++) for(int j=i+1;j<=k;j++) cnt+=ee[i][j];
		if(k*(k-1)/2-cnt>cnt){
			pcnt++;for(int i=1;i<=k;i++) pans[pcnt].emplace_back(i);
			for(int i=1;i<=k;i++) for(int j=i+1;j<=k;j++){ee[i][j]^=1;ee[j][i]^=1;}
		}
//		for(int i=1;i<=k;i++) for(int j=1;j<=k;j++) printf("%d%c",ee[i][j]," \n"[j==k]);
//		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) if(k<j) assert(ee[i][j]);
//		for(int i=1;i<=pcnt;i++){
//			for(auto j:pans[i]) printf("%d ",j);
//			printf("\n");
//		}
	}
	if(k>3){
		bool f1=((k-1)&1),f2=((k*(k-1))&1);
		for(int i=1;i<=n;i++) d[i]=0;
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) if(i!=j) d[i]+=ee[i][j];
		int cnt=0;for(int i=1;i<=n;i++) if((n-1-d[i])&1) cnt++;
		int sum=0;for(int i=1;i<=n;i++) sum+=d[i];
		int ans=n*(n-1)/2;
		if(f1) ans-=cnt/2;
		if(f2&&(ans&1)!=(sum&1)) ans--;
		report(ans);
		return ; 
	}
//	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) printf("%d%c",ee[i][j]," \n"[j==n]);
	int cnt=0;for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) cnt+=ee[i][j];
	report(cnt);
	for(int i=1;i<=pcnt;i++) invert(pans[i]);
}
