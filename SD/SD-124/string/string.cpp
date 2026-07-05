#include<bits/stdc++.h>
//#define int long long
using namespace std;
const int N=1e6+5;
int f[505][505][52][2],c,T,n,k,nxt[5005][2],lst[505][505][52][2][4],co[505][505][52][2],pre1[5005][2],pre2[5005][2];
string s;
void print(int a,int b,int c,int d){
	if(co[a][b][c][d]==-1) return ;
	print(lst[a][b][c][d][0],lst[a][b][c][d][1],lst[a][b][c][d][2],lst[a][b][c][d][3]);
	cout<<co[a][b][c][d];
}
int f1[2005][52][2],lst1[2005][52][2][4],co1[2005][52][2];
void print1(int a,int c,int d){
	if(co1[a][c][d]==-1) return ;
	print1(lst1[a][c][d][0],lst1[a][c][d][2],lst1[a][c][d][3]);
	cout<<co1[a][c][d];
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;//ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	if(c>=4&&c<=6){
		while(T--){
			memset(f1,0x3f,sizeof f1);
			cin>>n>>k;f1[0][0][0]=0;co1[0][0][0]=-1;
			cin>>s;s=" "+s+" ";
			for(int i=0;i<=n;i++){
				for(int x=0;x<=1;x++){
					nxt[i][x]=0;pre1[i][x]=pre2[i][x]=0;
					char ch=x+'0';
					for(int j=i+1;j>=1;j--){
						if(s.substr(1,j-1)==s.substr(i-j+2,j-1)&&s[j]==ch) {
							nxt[i][x]=j;
							break;
						}
					}
					for(int j=i+1;j>=1;j--){
						if(s.substr(1,j-1)!=s.substr(i-(j-1)+1,j-1)) continue;
						string str1=s.substr(1,j),str2=s.substr(i-(j-1)+1,j-1)+ch;
						if(str2<str1) pre1[i][x]++;
						if(str2!=s.substr(1,n)&&str2<=str1) pre2[i][x]++; 
					}
				}
				
			}
			for(int i=0;i<=k;i++){
				for(int p=0;p<=n;p++){
					for(int state=0;state<=1;state++){
						if(f1[i][p][state]>1e9) continue;
						for(int x=0;x<=1;x++){
							int nxtp=nxt[p][x];
							int nxti=i+pre2[p][x];
							if(nxti<=k) {
								if(f1[nxti][nxtp][state|(nxtp==n)]>f1[i][p][state]+1){
									lst1[nxti][nxtp][state|(nxtp==n)][0]=i;
									lst1[nxti][nxtp][state|(nxtp==n)][2]=p;
									lst1[nxti][nxtp][state|(nxtp==n)][3]=state;
									co1[nxti][nxtp][state|(nxtp==n)]=x;
								}
								f1[nxti][nxtp][state|(nxtp==n)]=min(f1[nxti][nxtp][state|(nxtp==n)],f1[i][p][state]+1); 
							}
						}
					}	
				}
			}
			int ans=2e9,pp;
			for(int p=0;p<=n;p++) {
				if(f1[k][p][1]<ans){
					pp=p;
				}
				ans=min(ans,f1[k][p][1]);
			}
			if(ans>1e9) cout<<"Impossible";
			else print1(k,pp,1);
			cout<<'\n';
		}
		return 0;
	}
	while(T--){
		memset(f,0x3f,sizeof f);
		cin>>n>>k;f[0][0][0][0]=0;co[0][0][0][0]=-1;
		cin>>s;s=" "+s+" ";
		for(int i=0;i<=n;i++){
			for(int x=0;x<=1;x++){
				nxt[i][x]=0;pre1[i][x]=pre2[i][x]=0;
				char ch=x+'0';
				for(int j=i+1;j>=1;j--){
					if(s.substr(1,j-1)==s.substr(i-j+2,j-1)&&s[j]==ch) {
						nxt[i][x]=j;
						break;
					}
				}
				for(int j=i+1;j>=1;j--){
					if(s.substr(1,j-1)!=s.substr(i-(j-1)+1,j-1)) continue;
					string str1=s.substr(1,j),str2=s.substr(i-(j-1)+1,j-1)+ch;
					if(str2<str1) pre1[i][x]++;
					if(str2!=s.substr(1,n)&&str2<=str1) pre2[i][x]++; 
				}
			}
			
		}
		for(int i=0;i<=k;i++){
			for(int j=0;j<=k;j++){
				for(int p=0;p<=n;p++){
					for(int state=0;state<=1;state++){
						if(f[i][j][p][state]>1e9) continue;
						for(int x=0;x<=1;x++){
							int nxtp=nxt[p][x];
							int nxtj=j+pre1[p][x];
							int nxti=i+j+pre2[p][x];
//							if(i==6&&j==2&&p==2&&state==0&&x==1) cout<<nxti<<' '<<nxtj<<' '<<nxtp<<' '<<'\n';
							if(nxti<=k) {
								if(f[nxti][nxtj][nxtp][state|(nxtp==n)]>f[i][j][p][state]+1){
									lst[nxti][nxtj][nxtp][state|(nxtp==n)][0]=i;
									lst[nxti][nxtj][nxtp][state|(nxtp==n)][1]=j;
									lst[nxti][nxtj][nxtp][state|(nxtp==n)][2]=p;
									lst[nxti][nxtj][nxtp][state|(nxtp==n)][3]=state;
									co[nxti][nxtj][nxtp][state|(nxtp==n)]=x;
								}
								f[nxti][nxtj][nxtp][state|(nxtp==n)]=min(f[nxti][nxtj][nxtp][state|(nxtp==n)],f[i][j][p][state]+1); 
							}
						}
					}
					
				}
			}
		}
//		cout<<f[6][2][2][0]<<'\n'; 
		int ans=2e9,pj,pp;
		for(int j=0;j<=k;j++) {
			for(int p=0;p<=n;p++) {
				if(f[k][j][p][1]<ans){
					pj=j;
					pp=p;
				}
				ans=min(ans,f[k][j][p][1]);
			}
		}
		if(ans>1e9) cout<<"Impossible";
		else print(k,pj,pp,1);
		cout<<'\n';
	}
//	cout<<1.0*clock()/CLOCKS_PER_SEC;
	return 0;
}
/*
0 1
4 17
1100

011100

0 1
3 9
101

0101
*/

