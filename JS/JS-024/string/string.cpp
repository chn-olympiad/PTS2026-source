#include<bits/stdc++.h>
using namespace std;
int cc,t,n,m;
string s;
int a[15005],b[15005],f[2005][2005][2][2],g[2005][2005][2][2],val[4005];
pair<int,pair<int,int>> from[2005][2005][2][2];
inline bool check(int len){
	int ans=0,flg=0;
	b[len+1]=-1;
	for(int i=1;i<=len;i++){
		for(int j=1;j<=min(n,len-i+1);j++){
			if(b[i+j-1] != a[j]){
				if(!b[i+j-1]){
					ans+=(len-(i+j-1)+1);
				}
				break;
			}
			ans++;
			if(j==n){
				ans--,flg=1;
			}
		}
	}
	return ((ans==m) & flg);
}
inline int findsa(int ii,int jj,int hist,int ops){
	if(f[ii][jj][hist][ops]==0) return 0;
	
	int oo=findsa(from[ii][jj][hist][ops].first,from[ii][jj][hist][ops].second.first,from[ii][jj][hist][ops].second.second,!ops);
//	cout<<"||"<<ii<<" "<<jj<<" "<<hist<<' '<<ops<<" "<<oo<<"!\n";
	for(int i=1;i<=f[ii][jj][hist][ops]-oo;i++) cout<<(!ops);
	return f[ii][jj][hist][ops];
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d %d",&cc,&t);
	while(t--){
		scanf("%d %d",&n,&m);
		cin>>s;
		for(int i=1;i<=n;i++){
			a[i]=s[i-1]-'0';
		}
		if(cc<=3){
			int flg=0;
			for(int len=n;len<=15 && !flg;len++){
				for(int j=0;j<(1<<len) && !flg;j++){
					for(int i=1;i<=len;i++){
						b[i]=(j>>(i-1))&1;
					}
					if(check(len)){
						flg=1;
						for(int i=1;i<=len;i++) cout<<b[i];
						cout<<"\n";
						break;
					}
				}
			}
			if(!flg) cout<<"Impossible\n";
		}else if(cc<=6){
			for(int i=1;i<=4000;i++){
				val[i]=val[i-1]+min(i,n-1);
//				if(abs(m-val[i])<=20) cout<<i<<" "<<val[i]<<"#\n";
			}
			memset(f,0x3f,sizeof(f));
			f[0][0][0][1]=f[0][0][0][0]=0;
			int ii,jj,flg=0;
			for(int i=0;i<m;i++){
				for(int j=0;j<=m;j++){
					for(int ops=1;ops>=0;ops--){
						if(f[i][j][0][ops]==0x3f3f3f3f && f[i][j][1][ops]==0x3f3f3f3f) continue;
						for(int len=1;i+j*len<=m && len<=4000-ops*3999;len++){
							
							flg=0;
							if(ops==0){
								if(len>=n) flg=1;
								jj=j;
								ii=i+j*len+val[len];
//								if(len>=330) cout<<ii<<' '<<jj<<" "<<len<<"--\n";
								if(ii>m) break;
								if(f[ii][jj][1][1]>f[i][j][1][0]+len){
									f[ii][jj][1][1]=f[i][j][1][0]+len;
									from[ii][jj][1][1]=make_pair(i,make_pair(j,1));
								}
								if(f[ii][jj][flg][1]>f[i][j][0][0]+len){
									f[ii][jj][flg][1]=f[i][j][0][0]+len;
									from[ii][jj][flg][1]=make_pair(i,make_pair(j,0));
								}
							}else{
								jj=j;
								ii=i+j*len;
								if(f[ii][jj][1][0]>f[i][j][1][1]+len){
									f[ii][jj][1][0]=f[i][j][1][1]+len;
									from[ii][jj][1][0]=make_pair(i,make_pair(j,1));
								}
								if(f[ii][jj][0][0]>f[i][j][0][1]+len){
									f[ii][jj][0][0]=f[i][j][0][1]+len;
									from[ii][jj][0][0]=make_pair(i,make_pair(j,0));
								}
							}
						}
					}
				}
			}
//			cout<<f[1989][0][1][1]<<" "<<f[1989][0][1][0]<<" "<<f[1999][0][1][1]<<" "<<f[1999][0][1][0]<<" "<<f[2000][0][1][1]<<"n";
			int ans=0x3f3f3f3f;
			int ops,hist;
			for(int i=0;i<=m;i++){
				if(f[m][i][1][0]<ans){
					ans=f[m][i][1][0];
					ii=m,jj=i,hist=1,ops=0;
				}if(f[m][i][1][1]<ans){
					ans=f[m][i][1][1];
					ii=m,jj=i,hist=1,ops=1;
				}
			}
			if(ans==0x3f3f3f3f) cout<<"Impossible\n";
			else{
				findsa(ii,jj,hist,ops);
				cout<<"\n";
			}
		}else if(cc<=9){
			for(int i=1;i<=4000;i++){
				val[i]=val[i-1]+min(i,n-1);
//				if(abs(m-val[i])<=20) cout<<i<<" "<<val[i]<<"#\n";
			}
			memset(f,0x3f,sizeof(f));
			f[0][0][0][1]=f[0][0][0][0]=0;
			int ii,jj,flg=0;
//			return 0;
			for(int i=0;i<m;i++){
				for(int j=0;j<=m;j++){
					for(int ops=1;ops>=0;ops--){
						if(f[i][j][0][ops]==0x3f3f3f3f && f[i][j][1][ops]==0x3f3f3f3f) continue;
						for(int len=1;i+j*len<=m && len<=4000;len++){
							flg=0;
							if(ops==0){
								jj=j+len;
								ii=i+j*len+(len)*(len+1)/2;
//								cout<<i<<" "<<j<<" "<<ops<<" "<<len<<' '<<i<<' '<<j<<"(\n";
//								if(len>=330) cout<<ii<<' '<<jj<<" "<<len<<"--\n";
								if(ii>m) break;
								if(f[ii][jj][1][1]>f[i][j][1][0]+len){
									f[ii][jj][1][1]=f[i][j][1][0]+len;
									from[ii][jj][1][1]=make_pair(i,make_pair(j,1));
								}
								if(f[ii][jj][0][1]>f[i][j][0][0]+len){
									f[ii][jj][0][1]=f[i][j][0][0]+len;
									from[ii][jj][0][1]=make_pair(i,make_pair(j,0));
								}
							}else{
								if(len>=n) flg=1;
								jj=j+min(len,n-1);
								ii=i+j*len+val[len];
								if(ii>m) break;
								if(f[ii][jj][1][0]>f[i][j][1][1]+len){
									f[ii][jj][1][0]=f[i][j][1][1]+len;
									from[ii][jj][1][0]=make_pair(i,make_pair(j,1));
								}
								if(f[ii][jj][flg][0]>f[i][j][0][1]+len){
									f[ii][jj][flg][0]=f[i][j][0][1]+len;
									from[ii][jj][flg][0]=make_pair(i,make_pair(j,0));
								}
							}
						}
					}
				}
			}
//			return 0;
//			cout<<f[1989][0][1][1]<<" "<<f[1989][0][1][0]<<" "<<f[1999][0][1][1]<<" "<<f[1999][0][1][0]<<" "<<f[2000][0][1][1]<<"n";
			int ans=0x3f3f3f3f;
			int ops,hist;
			for(int i=0;i<=m;i++){
				if(f[m][i][1][0]<ans){
					ans=f[m][i][1][0];
					ii=m,jj=i,hist=1,ops=0;
				}if(f[m][i][1][1]<ans){
					ans=f[m][i][1][1];
					ii=m,jj=i,hist=1,ops=1;
				}
			}
			if(ans==0x3f3f3f3f) cout<<"Impossible\n";
			else{
//				cout<<ans<<"\n";
//				return 0;
				findsa(ii,jj,hist,ops);
				cout<<"\n";
			}
		}
	}
	
	
	
	
	
	return 0;
}
//kmp?kmp?kmp?
