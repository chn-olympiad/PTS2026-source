#include<bits/stdc++.h>
#define bug puts("!!!!!!!!!");
using namespace std;
int c,t,n,k;
string s,s1,s2;
int w[55][2005],wt[85],ans,dp[2005],limt[60];
string ss[20];
bool isans=0;
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	if(c>=1&&c<=3){
		ss[1]="0";
		ss[2]="00";
		ss[3]="000";
		ss[4]="0000";
		ss[5]="00000";
		ss[6]="000000";
		ss[7]="0000000";
		ss[8]="00000000";
		ss[9]="000000000";
		ss[10]="0000000000";
		ss[11]="00000000000";
		ss[12]="000000000000";
		ss[13]="0000000000000";
		ss[14]="00000000000000";
		ss[15]="000000000000000";
		while(t--){
			cin>>n>>k;
			cin>>s;
			isans=0;
			for(int siz=n;siz<=15;siz++){
				for(int xt=1,tt,cntt;xt<(1<<siz);xt++){
					tt=xt;
					cntt=siz-1;
					s1=ss[siz];
					while(tt!=0){
						if(tt&1){
							s1[cntt]='1';
						}
						tt/=2;
						cntt--;
					}
					bool flag=0;
					for(int i=0;i+n<=siz;i++){
						s2=s1.substr(i,n);
						if(s2==s){
							flag=1;
							break;
						}
					}
					if(!flag){
						continue;
					}
					cntt=0;
					for(int sizz=1;sizz<=siz;sizz++){
						for(int i=0;i+sizz-1<siz;i++){
							s2=s1.substr(i,sizz);
							if(s2<s){
								cntt++;
							}
						}
					}
					if(cntt==k){
						cout<<s1<<endl;
						isans=1;
						break;
					}
				}
				if(isans){
					break;
				} 
			}
			if(!isans){
				cout<<"Impossible"<<'\n';
			}
		}
	}
	if(c>=4&&c<=6||c==0){
//		w[1]/=0;
		wt[1]=1;
		int uct; 
		for(int i=2;i<=52;i++){
			w[i][1]=1;
			for(int j=2;j<=2005;j++){
				w[i][j]=w[i][j-1]+min(i-1,j);
				if(w[i][j]>2000){
					limt[i]=j;
					break;
				}
			}
		}
//		for(int i=1;i<=2000;i++){
//			if(w[4][i]>2000){
//				cout<<i;    668
//				return 0;
//			}
//		}
//		cout<<w[7][334];
//		return 0;
		for(int i=1;i<=80;i++){
			wt[i]=wt[i-1]+i;
			if(wt[i]>2000){
				break;
				uct=i;
			}
		}
		while(t--){
			cin>>n>>k;
			cin>>s;
//		bug
//		return 0;
			int cqt=n;
			ans=0;
			if(k<wt[n]-1){
				cout<<"Impossible"<<'\n';
				continue;
			}
			if(n<=3){
				while(k!=0){
					for(int i=1;i<=2000;i++){
						if(k<w[n][i]){
							k-=w[n][i-1];
							ans+=i;
							for(int j=1;j<=i-1;j++){
								cout<<'0';
							}
							if(k!=0){
								cout<<'1';
							}
//							cout<<k<<"  "<<w[n][i-1]<<"    "<<i<<'\n';
							break;
						}
					}
				}
				cout<<'\n';
			}
			else{
				memset(dp,0x3f3f3f3f,sizeof(dp));
				dp[0]=0;
				for(int i=1;i<=limt[n];i++){
					for(int j=k;j>=w[n][i];j--){
						dp[j]=min(dp[j],dp[j-w[n][i]]+i+1);
					}
				}
				int ji1=dp[k],ji2=k,pdk=0;
				while(ji1!=0){
					for(int i=1;i<=ji1;i++){
						if(dp[w[n][i]]+dp[ji2-w[n][i]]==ji1){
							ji1=dp[ji2-w[n][i]];
							ji2=ji2-w[n][i];
							pdk=max(pdk,i);
						}
					}
				}
				if(pdk<n){
					while(k!=0){
						for(int i=1;i<=2000;i++){
							if(k<w[n][i]){
								k-=w[n][i-1];
								ans+=i;
								for(int j=1;j<=i-1;j++){
									cout<<'0';
								}
								if(k!=0){
									cout<<'1';
								}
//								cout<<k<<"  "<<w[n][i-1]<<"    "<<i<<'\n';
								break;
							}
						}
					}
					cout<<'\n';
					continue;
				}
				ji1=dp[k],ji2=k,pdk=0;
				while(ji1!=0){
					for(int i=1;i<=ji1;i++){
						if(dp[w[n][i]]+dp[ji2-w[n][i]]==ji1){
							ji1=dp[ji2-w[n][i]];
							ji2=ji2-w[n][i];
							for(int j=1;j<=i;j++){
								cout<<0;
							}
							if(ji1!=0){
								cout<<1;
							}
						}
					}
				}
				cout<<'\n';
//				cout<<dp[k]<<"   "<<dp[w[n][334]]+dp[2000-w[n][334]];
			}
//			ans--;
//			cout<<ans<<'\n';
		}
	}
	return 0;
}

