#include<bits/stdc++.h>
using namespace std;
int c,t,n,kk,now,m,maxn,jg,tmp1,tmp2,x,kkk;
int dp[3005],co[85],ge[85],us[3005][3005],usid[3005];
double tmp3;
string s,mk,tr,trr;
bool flag,ok;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	if(c>=1&&c<=3){
		while(t--){
			cin>>n>>kk>>s;
			m=15-n;
			mk="000000000000000";
			now=1;
			ok=false;
			maxn=pow(2,m+1);
			for(int i=1;i<=maxn&&now+n<=15;i++){
				for(int j=0;j<=now;j++){
					tr="";
					for(int k=now-1;k>=j;k--)
						tr+=mk[k];
					tr+=s;
					for(int k=j-1;k>=0;k--)
						tr+=mk[k];
					jg=0;
//						cout<<tr<<'\n';
					for(int l=0;l<now+n;l++){
						flag=true;
						for(int r=l,rr=0;rr<n&&r<now+n;r++,rr++)
							if(tr[r]<s[rr]){
								jg+=now+n-l;
								flag=false;
								break;
							}else if(tr[r]>s[rr]){
								jg+=r-l;
								flag=false;
								break;
							}
						if(flag){
							if(n+now-l>=n)
								jg+=n-1;
							else
								jg+=now+n-l;
						}
//						cout<<l<<" "<<jg<<'\n';
					}
					if(jg==kk){
						cout<<tr<<'\n';
						ok=true;
						break;
					}
//					else{
//						cout<<tr<<" "<<jg<<'\n';
//					}
				}
				if(ok)
					break;
				mk[0]++;
				for(int j=0;j<=now;j++){
					if(mk[j]>'1'){
						mk[j]--;
						mk[j+1]++;
					}else if(mk[j]=='1'&&j==now){
						now++;
						mk="000000000000000";
						break;
					}else
						break;
				}
			}
			if(!ok)
				cout<<"Impossible"<<'\n';
		}
	}else if(c>=4&&c<=6){
		for(int i=1;i<=80;i++){
			co[i]=i+1;
			ge[i]=(i+1)*i/2;
		}
//		(2x-n+2)(n-1)/2
		while(t--){
			cin>>n>>kk>>s;
			tmp1=-n+2;
			tmp2=n-1;
			tmp3=(((double)kk*(double)2)/((double)tmp2)-((double)tmp1))/(double)2;
			x=floor(tmp3);
			if(x<n)
				cout<<"Impossible"<<'\n';
			else{
				tr="2";
				for(int ll=max(n,x-3);ll<=x;ll++){
					memset(usid,0,sizeof usid);
					memset(dp,0x3f,sizeof dp);
					dp[0]=0;
					trr="";
					for(int i=1;i<=ll;i++)
						trr+='0';
					kkk=kk-(2*ll+tmp1)*tmp2/2;
					for(int i=1;i<n;i++)
						for(int j=ge[i];j<=kkk;j++)
							if(dp[j-ge[i]]+co[i]<dp[j]){
								dp[j]=dp[j-ge[i]]+co[i];
								usid[j]=usid[j-ge[i]];
								for(int k=1;k<=usid[j];k++)
									us[j][k]=us[j-ge[i]][k];
								us[j][++usid[j]]=i;
							}
					for(int i=usid[kkk];i>0;i--){
						trr+='1';
						while(us[kkk][i]--)
							trr+='0';
					}
					if(trr.size()<tr.size()||tr[0]=='2')
						tr=trr;
					else if(trr.size()==tr.size())
						trr=min(trr,tr);
				}
				cout<<tr<<'\n';
			}
		}
	}
	return 0;
}
